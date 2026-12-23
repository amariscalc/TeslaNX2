#pragma once
#include <cstdio>
#include <cstring>
#include <cstddef>
#include <string>
#include <sys/stat.h>

// The includer supplies the SDK types and btmu functions (or host test doubles).
struct BleTest {
    static constexpr const char* labels[] = {
        "General 0001", "General FFFF", "Smart 1122 (22 11)", "Smart 1122 (11 22)"
    };
    struct Trial {
        unsigned events{}, rows{}, reads{}, elapsed{};
        unsigned testMatches{}, testLastSeen{};
        std::string status = "Not run";
        std::string lastRead = "--", stopCode = "--";
    } trials[4];
    unsigned mode = 2;
    bool opened = false, acquired = false, scanning = false, logged = false;
    Event event{};
    unsigned started{}, last{};
    static constexpr const char* path = "sdmc:/switch/TeslaNX2/ble.log";
    static std::string hex(Result rc) {
        char buf[16];
        std::snprintf(buf, sizeof buf, "0x%08X", unsigned(rc));
        return buf;
    }
    void log(const char* stage, const std::string& value) {
        if (!logged) return;
        auto& t = trials[mode];
        FILE* file = std::fopen(path, "a");
        if (!file) { logged = false; return; }
        int n = std::fprintf(file, "%s | %ums | %s %s | reads=%u events=%u rows=%u\n",
            labels[mode], t.elapsed, stage, value.c_str(), t.reads, t.events, t.rows);
        logged = std::fclose(file) == 0 && n > 0;
    }
    void stop(const char* reason = "Cancelled") {
        auto& t = trials[mode];
        if (scanning) {
            Result rc = mode < 2 ? btmuStopBleScanForGeneral() : btmuStopBleScanForSmartDevice();
            scanning = false;
            t.stopCode = hex(rc);
            t.status = reason;
            if (R_FAILED(rc)) t.status += " / stop failed";
            log("stop", t.stopCode + " / " + t.status);
        }
        if (acquired) { eventClose(&event); acquired = false; }
        if (opened) { btmuExit(); opened = false; }
    }
    bool check(const char* stage, Result rc) {
        log(stage, hex(rc));
        if (R_SUCCEEDED(rc)) return true;
        trials[mode].status = std::string(stage) + " " + hex(rc);
        stop();
        return false;
    }
    void start(unsigned now) {
        if (opened) return;
        auto& t = trials[mode];
        t = Trial{};
        mkdir("sdmc:/switch/TeslaNX2", 0777);
        logged = true;
        if (!check("init", btmuInitialize())) return;
        opened = true;
        if (!check("event", btmuAcquireBleScanEvent(&event))) return;
        acquired = true;
        if (mode < 2) {
            BtdrvBleAdvertisePacketParameter p{};
            if (!check("filter", btmuGetBleScanFilterParameter(mode == 0 ? 1 : 0xffff, &p))) return;
            if (!check("general start", btmuStartBleScanForGeneral(p))) return;
        } else {
            // Compare both orders because the SDK structure only specifies size.
            BtdrvGattAttributeUuid id{};
            id.size = 2;
            id.uuid[0] = mode == 2 ? 0x22 : 0x11;
            id.uuid[1] = mode == 2 ? 0x11 : 0x22;
            if (!check("smart start", btmuStartBleScanForSmartDevice(&id))) return;
        }
        scanning = true;
        started = last = now;
        t.status = "Scanning";
    }
    // libounce does not document the payload layout. Look only for the exact
    // complete-local-name AD marker of our deliberately configured test advertiser.
    // This is a byte-pattern observation, not a decoded address or device identity.
    static bool hasTestMarker(const BtdrvBleScanResult& item) {
        static constexpr char name[] = "TeslaNX2-Test";
        const auto* bytes = reinterpret_cast<const unsigned char*>(&item);
        constexpr std::size_t n = sizeof(name) - 1;
        for (std::size_t i = 0; i + 2 + n <= sizeof(item); ++i) {
            if (bytes[i] == n + 1 && bytes[i + 1] == 0x09 &&
                std::memcmp(bytes + i + 2, name, n) == 0) return true;
        }
        return false;
    }
    void tick(unsigned now) {
        if (!scanning) return;
        auto& t = trials[mode];
        t.elapsed = now - started;
        Result wait = eventWait(&event, 0);
        bool signal = R_SUCCEEDED(wait);
        if (signal) ++t.events;
        else if (wait != KERNELRESULT(TimedOut)) {
            log("wait", hex(wait));
            auto reason = "Wait failed " + hex(wait);
            stop(reason.c_str());
            return;
        }
        bool done = t.elapsed >= 30000;
        if (!done && now - last < (signal ? 100u : 1000u)) return;
        last = now;
        BtdrvBleScanResult items[10]{};
        u8 count = 0;
        Result rc = mode < 2 ? btmuGetBleScanResultsForGeneral(items, 10, &count)
                             : btmuGetBleScanResultsForSmartDevice(items, 10, &count);
        ++t.reads;
        t.lastRead = hex(rc);
        if (R_SUCCEEDED(rc)) {
            t.rows += count;
            // Keep the proven scan path intact. Only examine returned, bounded
            // entries for our lab marker in the working test filter.
            if (mode == 2) {
                for (unsigned i = 0; i < count && i < 10; ++i) {
                    if (hasTestMarker(items[i])) {
                        ++t.testMatches;
                        t.testLastSeen = t.elapsed;
                    }
                }
            }
        }
        log("read", t.lastRead + " | test_matches=" + std::to_string(t.testMatches) +
            " test_last_ms=" + std::to_string(t.testLastSeen));
        if (R_FAILED(rc)) stop("Read failed");
        else if (done) stop("Complete");
    }
};
