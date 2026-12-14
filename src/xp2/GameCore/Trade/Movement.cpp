#include "xp2/GameCore/Trade/Movement.hpp"

namespace xp2::GameCore::Trade {

// XP2 pending 0x26677e0
GameCore::Trade::Movement & Movement::GetInstance() {
    /* XP2 assembly
    0x26677e0: mov    rax,QWORD PTR [rip+0x14a4229]        # 3b0ba10 <GameCore::Trade::Movement::ms_kInstance-0xfae60>
    0x26677e7: ret
    */
    xp2::unimplemented(0x26677e0);
}

// XP2 pending 0x2c0f420
Movement::Movement() {
    /* XP2 assembly
    0x2c0f420: xorps  xmm0,xmm0
    0x2c0f423: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2c0f427: movups XMMWORD PTR [rdi],xmm0
    0x2c0f42a: mov    DWORD PTR [rdi+0x20],0x1
    0x2c0f431: ret
    */
    xp2::unimplemented(0x2c0f420);
}

// XP2 pending 0x2c0f440
Movement::~Movement() {
    /* XP2 assembly
    0x2c0f440: add    rdi,0x8
    0x2c0f444: jmp    1ee6f70 <std::__1::__vector_base<std::__1::unique_ptr<GameCore::Trade::MovementPathFinder, std::__1::default_delete<GameCore::Trade::MovementPathFinder> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Trade::MovementPathFinder, std::__1::default_delete<GameCore::Trade::MovementPathFinder> > > >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2c0f440);
}

// XP2 pending 0x2c10730
int Movement::PathHeuristic(int iFromX, int iFromY, int iToX, int iToY, GameCore::FixedPoint cost) {
    /* XP2 assembly
    0x2c10730: push   rax
    0x2c10731: mov    rdi,QWORD PTR [rdi]
    0x2c10734: call   1eb8a80 <GameCore::Map::IInstance::GetPlotDistance(int, int, int, int) const@plt>
    0x2c10739: imul   eax,eax,0x64
    0x2c1073c: pop    rcx
    0x2c1073d: ret
    */
    xp2::unimplemented(0x2c10730);
}

} // namespace xp2::GameCore::Trade
