#include "GameCore/Formation/Movement.hpp"

namespace GameCore::Formation {

// XP2 pending 0x294b940
// XP2 pending 0x294b950
void MovementPathFinder::Destruct() {
    /* XP2 assembly
    0x294b940: jmp    1ead6e0 <GameCore::Pathfinder::TwoLayer::~TwoLayer()@plt>
    */
    /* XP2 assembly
    0x294b950: push   rbx
    0x294b951: mov    rbx,rdi
    0x294b954: call   1f7f0a0 <GameCore::Formation::MovementPathFinder::~MovementPathFinder()@plt>
    0x294b959: mov    rdi,rbx
    0x294b95c: pop    rbx
    0x294b95d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x294b940);
}

// XP2 pending 0x2142ae0
GameCore::Formation::Movement & Movement::GetInstance() {
    /* XP2 assembly
    0x2142ae0: mov    rax,QWORD PTR [rip+0x19d3509]        # 3b15ff0 <GameCore::Formation::Movement::ms_kInstance-0xef3f0>
    0x2142ae7: ret
    */
    ::xp2::unimplemented(0x2142ae0);
}

// XP2 pending 0x2945f30
void Movement::Destruct() {
    /* XP2 assembly
    0x2945f30: add    rdi,0x10
    0x2945f34: jmp    1e90650 <std::__1::__vector_base<std::__1::unique_ptr<GameCore::Formation::MovementPathFinder, std::__1::default_delete<GameCore::Formation::MovementPathFinder> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Formation::MovementPathFinder, std::__1::default_delete<GameCore::Formation::MovementPathFinder> > > >::~__vector_base()@plt>
    */
    ::xp2::unimplemented(0x2945f30);
}

} // namespace GameCore::Formation
