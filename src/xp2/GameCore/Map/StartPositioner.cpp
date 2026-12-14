#include "xp2/GameCore/Map/StartPositioner.hpp"
#include "xp2/GameCore/Map/StartPosInfo.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2d0cf00
StartPositioner::~StartPositioner() {
    /* XP2 assembly
    0x2d0cf00: push   rbx
    0x2d0cf01: mov    rbx,rdi
    0x2d0cf04: lea    rdi,[rbx+0xa0]
    0x2d0cf0b: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d0cf10: lea    rdi,[rbx+0x70]
    0x2d0cf14: call   1e57530 <eastl::rbtree<int, eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::less<int>, eastl::allocator, eastl::use_first<eastl::pair<int const, GameCore::Map::StartPosInfo> >, true, true>::~rbtree()@plt>
    0x2d0cf19: lea    rdi,[rbx+0x48]
    0x2d0cf1d: call   1e65260 <eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>::~vector()@plt>
    0x2d0cf22: lea    rdi,[rbx+0x28]
    0x2d0cf26: call   1e65260 <eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>::~vector()@plt>
    0x2d0cf2b: add    rbx,0x8
    0x2d0cf2f: mov    rdi,rbx
    0x2d0cf32: pop    rbx
    0x2d0cf33: jmp    1e2de10 <eastl::vector<GameCore::ContinentStartInfo, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2d0cf00);
}

// XP2 pending 0x2d0f550
GameCore::Map::StartPosInfo StartPositioner::GetStartPosInfo(int iPlot) const {
    /* XP2 assembly
    0x2d0f550: push   rbx
    0x2d0f551: sub    rsp,0x20
    0x2d0f555: mov    rbx,rdi
    0x2d0f558: mov    DWORD PTR [rsp+0xc],esi
    0x2d0f55c: add    rbx,0x70
    0x2d0f560: lea    rsi,[rsp+0xc]
    0x2d0f565: mov    rdi,rbx
    0x2d0f568: call   1e80120 <eastl::rbtree<int, eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::less<int>, eastl::allocator, eastl::use_first<eastl::pair<int const, GameCore::Map::StartPosInfo> >, true, true>::find(int const&) const@plt>
    0x2d0f56d: mov    QWORD PTR [rsp+0x10],rax
    0x2d0f572: mov    rdi,rbx
    0x2d0f575: call   1e97ab0 <eastl::rbtree<int, eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::less<int>, eastl::allocator, eastl::use_first<eastl::pair<int const, GameCore::Map::StartPosInfo> >, true, true>::end() const@plt>
    0x2d0f57a: mov    QWORD PTR [rsp+0x18],rax
    0x2d0f57f: lea    rdi,[rsp+0x10]
    0x2d0f584: lea    rsi,[rsp+0x18]
    0x2d0f589: call   1f0dc80 <bool eastl::operator!=<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&>(eastl::rbtree_iterator<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&> const&, eastl::rbtree_iterator<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&> const&)@plt>
    0x2d0f58e: test   al,al
    0x2d0f590: je     2d0f5a2
    0x2d0f592: lea    rdi,[rsp+0x10]
    0x2d0f597: call   1f32050 <eastl::rbtree_iterator<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&>::operator->() const@plt>
    0x2d0f59c: mov    rax,QWORD PTR [rax+0x4]
    0x2d0f5a0: jmp    2d0f5a7
    0x2d0f5a2: call   1fac340 <GameCore::Map::StartPosInfo::None()@plt>
    0x2d0f5a7: add    rsp,0x20
    0x2d0f5ab: pop    rbx
    0x2d0f5ac: ret
    */
    xp2::unimplemented(0x2d0f550);
}

// XP2 pending 0x2d0f5b0
GameCore::Map::StartPosType StartPositioner::GetStartPosType(int iPlot) const {
    /* XP2 assembly
    0x2d0f5b0: push   rbx
    0x2d0f5b1: sub    rsp,0x20
    0x2d0f5b5: mov    rbx,rdi
    0x2d0f5b8: mov    DWORD PTR [rsp+0xc],esi
    0x2d0f5bc: add    rbx,0x70
    0x2d0f5c0: lea    rsi,[rsp+0xc]
    0x2d0f5c5: mov    rdi,rbx
    0x2d0f5c8: call   1e80120 <eastl::rbtree<int, eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::less<int>, eastl::allocator, eastl::use_first<eastl::pair<int const, GameCore::Map::StartPosInfo> >, true, true>::find(int const&) const@plt>
    0x2d0f5cd: mov    QWORD PTR [rsp+0x10],rax
    0x2d0f5d2: mov    rdi,rbx
    0x2d0f5d5: call   1e97ab0 <eastl::rbtree<int, eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::less<int>, eastl::allocator, eastl::use_first<eastl::pair<int const, GameCore::Map::StartPosInfo> >, true, true>::end() const@plt>
    0x2d0f5da: mov    QWORD PTR [rsp+0x18],rax
    0x2d0f5df: lea    rdi,[rsp+0x10]
    0x2d0f5e4: lea    rsi,[rsp+0x18]
    0x2d0f5e9: call   1f0dc80 <bool eastl::operator!=<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&>(eastl::rbtree_iterator<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&> const&, eastl::rbtree_iterator<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&> const&)@plt>
    0x2d0f5ee: mov    ecx,eax
    0x2d0f5f0: xor    eax,eax
    0x2d0f5f2: test   cl,cl
    0x2d0f5f4: je     2d0f603
    0x2d0f5f6: lea    rdi,[rsp+0x10]
    0x2d0f5fb: call   1f32050 <eastl::rbtree_iterator<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&>::operator->() const@plt>
    0x2d0f600: mov    eax,DWORD PTR [rax+0x4]
    0x2d0f603: add    rsp,0x20
    0x2d0f607: pop    rbx
    0x2d0f608: ret
    */
    xp2::unimplemented(0x2d0f5b0);
}

// XP2 pending 0x2d0f750
bool StartPositioner::RestoreVisualState() {
    /* XP2 assembly
    0x2d0f750: push   rbp
    0x2d0f751: push   r15
    0x2d0f753: push   r14
    0x2d0f755: push   r13
    0x2d0f757: push   r12
    0x2d0f759: push   rbx
    0x2d0f75a: sub    rsp,0x18
    0x2d0f75e: call   1fa47e0 <GameCore::Context::Globals::GetPlayerVisibility()@plt>
    0x2d0f763: mov    rdi,rax
    0x2d0f766: call   1e538a0 <GameCore::Map::Player::Visibility::Manager::AreVisibilityUpdateMessagesDisabled() const@plt>
    0x2d0f76b: test   al,al
    0x2d0f76d: jne    2d0f7ed
    0x2d0f76f: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d0f774: mov    r13,rax
    0x2d0f777: mov    rdi,r13
    0x2d0f77a: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2d0f77f: mov    r14d,eax
    0x2d0f782: test   r14d,r14d
    0x2d0f785: jle    2d0f7ed
    0x2d0f787: xor    ebp,ebp
    0x2d0f789: lea    r15,[rsp+0x8]
    0x2d0f78e: lea    r12,[rsp+0x10]
    0x2d0f793: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d0f7a0: mov    rax,QWORD PTR [r13+0x0]
    0x2d0f7a4: mov    rdi,r13
    0x2d0f7a7: mov    esi,ebp
    0x2d0f7a9: call   QWORD PTR [rax+0x58]
    0x2d0f7ac: mov    rbx,rax
    0x2d0f7af: mov    rdi,rbx
    0x2d0f7b2: call   1fb9658 <GameCore::Map::Plot::Instance::IsStartingPlot() const@plt>
    0x2d0f7b7: test   al,al
    0x2d0f7b9: je     2d0f7e5
    0x2d0f7bb: mov    esi,0x9aeed0e9
    0x2d0f7c0: mov    edx,0xffed77c
    0x2d0f7c5: mov    rdi,r15
    0x2d0f7c8: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d0f7cd: mov    rdi,r12
    0x2d0f7d0: mov    rsi,rbx
    0x2d0f7d3: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d0f7d8: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d0f7dd: mov    rsi,r12
    0x2d0f7e0: call   1ed12f0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&)@plt>
    0x2d0f7e5: add    ebp,0x1
    0x2d0f7e8: cmp    r14d,ebp
    0x2d0f7eb: jne    2d0f7a0
    0x2d0f7ed: mov    al,0x1
    0x2d0f7ef: add    rsp,0x18
    0x2d0f7f3: pop    rbx
    0x2d0f7f4: pop    r12
    0x2d0f7f6: pop    r13
    0x2d0f7f8: pop    r14
    0x2d0f7fa: pop    r15
    0x2d0f7fc: pop    rbp
    0x2d0f7fd: ret
    */
    xp2::unimplemented(0x2d0f750);
}

} // namespace xp2::GameCore::Map
