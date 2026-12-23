#include <cassert>
#include <cstring>
using Result=unsigned;
using u8=unsigned char;
struct Event {};
struct BtdrvBleScanResult { unsigned char bytes[64]{}; };
struct BtdrvBleAdvertisePacketParameter {};
struct BtdrvGattAttributeUuid { unsigned size; u8 uuid[16]; };
#define R_FAILED(x) ((x)!=0)
#define R_SUCCEEDED(x) ((x)==0)
#define KERNELRESULT(x) 117u
unsigned mode, sessions, events, runs, fail;
Result btmuInitialize(){ ++sessions; return 0; }
void btmuExit(){ --sessions; }
Result btmuAcquireBleScanEvent(Event*){ if(fail==1)return 1; ++events;return 0; }
void eventClose(Event*){ --events; }
Result eventWait(Event*,int){return fail==2?2:fail==3?0:117;}
Result btmuGetBleScanFilterParameter(unsigned id,BtdrvBleAdvertisePacketParameter*){
    assert(id==(mode?65535u:1u));return 0;
}
Result btmuStartBleScanForGeneral(BtdrvBleAdvertisePacketParameter){assert(mode<2);++runs;return 0;}
Result btmuStartBleScanForSmartDevice(const BtdrvGattAttributeUuid* id){
    assert(mode>=2 && id->size==2 && id->uuid[0]==(mode==2?34:17) && id->uuid[1]==(mode==2?17:34));
    if(fail==4)return 4;
    ++runs;return 0;
}
Result btmuStopBleScanForGeneral(){assert(mode<2);--runs;return 0;}
Result btmuStopBleScanForSmartDevice(){assert(mode>=2);--runs;return 0;}
Result btmuGetBleScanResultsForGeneral(BtdrvBleScanResult*,u8,u8* n){assert(mode<2);*n=1;return 0;}
Result btmuGetBleScanResultsForSmartDevice(BtdrvBleScanResult* rows,u8,u8* n){
    assert(mode>=2);*n=2;
    const unsigned char marker[]={14,9,'T','e','s','l','a','N','X','2','-','T','e','s','t'};
    std::memcpy(rows[0].bytes+49,marker,sizeof marker);
    std::memcpy(rows[1].bytes,marker,sizeof marker);
    rows[1].bytes[1]=8; // Not a complete name AD field.
    return fail==5?5:0;
}
#include "../src/ble_test.hpp"

int main(){
    BleTest scan;
    for(mode=0;mode<4;++mode){
        scan.mode=mode;
        unsigned base=0xfffff000;
        scan.start(base);
        for(unsigned i=0;i<=30000;i+=100)scan.tick(base+i);
        auto& t=scan.trials[mode];
        assert(t.reads==30 && t.rows==(mode<2?30u:60u) && t.status=="Complete");
        assert(t.testMatches==(mode==2?30u:0u));
        assert(t.testLastSeen==(mode==2?30000u:0u));
        assert(!sessions && !events && !runs);
    }
    mode=3;
    for(fail=1;fail<=5;++fail){
        scan.start(0);
        scan.tick(1000);
        if(fail==3)assert(scan.trials[3].events==1 && scan.scanning);
        else assert(!scan.opened);
        scan.stop();
        assert(!sessions && !events && !runs);
    }
    assert(scan.trials[0].rows==30);
}
