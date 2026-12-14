#include "xp2/GameEffects/Requirements/TeamConqueredXCityStates.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2391a70
void TeamConqueredXCityStates::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2391a70: ret
    */
    xp2::unimplemented(0x2391a70);
}

// XP2 pending 0x2391a80
void TeamConqueredXCityStates::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2391a80: push   rbp
    0x2391a81: push   r15
    0x2391a83: push   r14
    0x2391a85: push   r13
    0x2391a87: push   r12
    0x2391a89: push   rbx
    0x2391a8a: sub    rsp,0x18
    0x2391a8e: mov    r14,rsi
    0x2391a91: mov    r12,rdi
    0x2391a94: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2391a99: mov    rbx,rax
    0x2391a9c: mov    rdi,QWORD PTR [rbx]
    0x2391a9f: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2391aa4: mov    r15,rax
    0x2391aa7: test   r15,r15
    0x2391aaa: je     2391bda
    0x2391ab0: mov    rdi,QWORD PTR [rbx]
    0x2391ab3: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2391ab8: mov    r13,rax
    0x2391abb: test   r13,r13
    0x2391abe: jne    2391ad4
    0x2391ac0: mov    rdi,QWORD PTR [rbx]
    0x2391ac3: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2391ac8: mov    r13,rax
    0x2391acb: test   r13,r13
    0x2391ace: je     2391bda
    0x2391ad4: mov    rax,QWORD PTR [r15]
    0x2391ad7: mov    rdi,r15
    0x2391ada: call   QWORD PTR [rax+0x8]
    0x2391add: mov    r15,rax
    0x2391ae0: test   r15,r15
    0x2391ae3: je     2391bda
    0x2391ae9: mov    rax,QWORD PTR [r13+0x0]
    0x2391aed: mov    rdi,r13
    0x2391af0: call   QWORD PTR [rax+0x8]
    0x2391af3: mov    rbp,rax
    0x2391af6: test   rbp,rbp
    0x2391af9: je     2391bda
    0x2391aff: mov    DWORD PTR [rsp+0xc],0x0
    0x2391b07: mov    rdi,rbp
    0x2391b0a: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2391b0f: mov    rbx,rax
    0x2391b12: mov    rdi,rbp
    0x2391b15: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2391b1a: mov    r13,rax
    0x2391b1d: lea    rax,[rsp+0xc]
    0x2391b22: mov    QWORD PTR [rsp+0x10],rax
    0x2391b27: cmp    rbx,r13
    0x2391b2a: je     2391b54
    0x2391b2c: lea    rbp,[rsp+0x10]
    0x2391b31: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2391b40: mov    rsi,QWORD PTR [rbx]
    0x2391b43: mov    rdi,rbp
    0x2391b46: call   2407e90 <GameEffects::Requirements::TeamConqueredXCityStates::PushTextArguments(Localization::String&) const::$_276::operator()(GameCore::Player::Instance const*) const>
    0x2391b4b: add    rbx,0x8
    0x2391b4f: cmp    r13,rbx
    0x2391b52: jne    2391b40
    0x2391b54: mov    esi,DWORD PTR [rsp+0xc]
    0x2391b58: mov    rdi,r14
    0x2391b5b: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2391b60: mov    rdi,r14
    0x2391b63: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2391b68: lea    rdx,[rip+0xb0a61d]        # 2e9c18c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6a5c>
    0x2391b6f: mov    rdi,r14
    0x2391b72: mov    esi,eax
    0x2391b74: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2391b79: mov    rdi,r15
    0x2391b7c: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2391b81: mov    rdi,rax
    0x2391b84: call   1e3f420 <GameCore::Player::Manager::GetWasEverAliveMinorsCount() const@plt>
    0x2391b89: test   eax,eax
    0x2391b8b: jle    2391bac
    0x2391b8d: mov    ebx,DWORD PTR [rsp+0xc]
    0x2391b91: add    r12,0x88
    0x2391b98: mov    rdi,r12
    0x2391b9b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2391ba0: xor    edi,edi
    0x2391ba2: cmp    ebx,eax
    0x2391ba4: setge  dil
    0x2391ba8: add    edi,edi
    0x2391baa: jmp    2391bb1
    0x2391bac: mov    edi,0x3
    0x2391bb1: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x2391bb6: mov    rdi,r14
    0x2391bb9: mov    rsi,rax
    0x2391bbc: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x2391bc1: mov    rdi,r14
    0x2391bc4: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2391bc9: lea    rdx,[rip+0xb0b89f]        # 2e9d46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d3f>
    0x2391bd0: mov    rdi,r14
    0x2391bd3: mov    esi,eax
    0x2391bd5: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2391bda: add    rsp,0x18
    0x2391bde: pop    rbx
    0x2391bdf: pop    r12
    0x2391be1: pop    r13
    0x2391be3: pop    r14
    0x2391be5: pop    r15
    0x2391be7: pop    rbp
    0x2391be8: ret
    */
    xp2::unimplemented(0x2391a80);
}

// XP2 pending 0x2391f20
TeamConqueredXCityStates::~TeamConqueredXCityStates() {
    /* XP2 assembly
    0x2391f20: push   rbx
    0x2391f21: mov    rbx,rdi
    0x2391f24: call   1fb65a0 <GameEffects::Requirements::TeamConqueredXCityStates::~TeamConqueredXCityStates()@plt>
    0x2391f29: mov    rdi,rbx
    0x2391f2c: pop    rbx
    0x2391f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2391f20);
}

} // namespace xp2::GameEffects::Requirements
