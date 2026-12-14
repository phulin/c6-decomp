#include "xp2/GameCore/Map/Region/ContinentMarking.hpp"

namespace xp2::GameCore::Map::Region {

// XP2 pending 0x2d08f50
ContinentMarking::ContinentMarking() {
    /* XP2 assembly
    0x2d08f50: push   rbx
    0x2d08f51: mov    rbx,rdi
    0x2d08f54: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d08f59: mov    DWORD PTR [rbx+0x8],0x0
    0x2d08f60: pop    rbx
    0x2d08f61: ret
    */
    xp2::unimplemented(0x2d08f50);
}

// XP2 pending 0x2d08ff0
ContinentMarking::ContinentMarking(GameCore::Map::Region::ContinentMarking &&) {
    /* XP2 assembly
    0x2d08ff0: push   r14
    0x2d08ff2: push   rbx
    0x2d08ff3: push   rax
    0x2d08ff4: mov    rbx,rsi
    0x2d08ff7: mov    r14,rdi
    0x2d08ffa: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d08fff: mov    rax,QWORD PTR [rbx+0x8]
    0x2d09003: mov    QWORD PTR [r14+0x8],rax
    0x2d09007: add    rsp,0x8
    0x2d0900b: pop    rbx
    0x2d0900c: pop    r14
    0x2d0900e: ret
    */
    xp2::unimplemented(0x2d08ff0);
}

} // namespace xp2::GameCore::Map::Region
