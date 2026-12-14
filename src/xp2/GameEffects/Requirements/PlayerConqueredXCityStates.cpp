#include "xp2/GameEffects/Requirements/PlayerConqueredXCityStates.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237cc60
void PlayerConqueredXCityStates::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237cc60: ret
    */
    xp2::unimplemented(0x237cc60);
}

// XP2 pending 0x237cc70
void PlayerConqueredXCityStates::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x237cc70: push   rbp
    0x237cc71: push   r15
    0x237cc73: push   r14
    0x237cc75: push   r12
    0x237cc77: push   rbx
    0x237cc78: mov    r14,rsi
    0x237cc7b: mov    r15,rdi
    0x237cc7e: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x237cc83: mov    rbp,rax
    0x237cc86: mov    rdi,QWORD PTR [rbp+0x0]
    0x237cc8a: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x237cc8f: mov    rbx,rax
    0x237cc92: test   rbx,rbx
    0x237cc95: je     237cd4b
    0x237cc9b: mov    rdi,QWORD PTR [rbp+0x0]
    0x237cc9f: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x237cca4: mov    r12,rax
    0x237cca7: test   r12,r12
    0x237ccaa: jne    237ccc1
    0x237ccac: mov    rdi,QWORD PTR [rbp+0x0]
    0x237ccb0: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x237ccb5: mov    r12,rax
    0x237ccb8: test   r12,r12
    0x237ccbb: je     237cd4b
    0x237ccc1: mov    rax,QWORD PTR [rbx]
    0x237ccc4: mov    rdi,rbx
    0x237ccc7: call   QWORD PTR [rax+0x8]
    0x237ccca: mov    rbx,rax
    0x237cccd: test   rbx,rbx
    0x237ccd0: je     237cd4b
    0x237ccd2: mov    rax,QWORD PTR [r12]
    0x237ccd6: mov    rdi,r12
    0x237ccd9: call   QWORD PTR [rax+0x8]
    0x237ccdc: mov    rbp,rax
    0x237ccdf: mov    rdi,rbp
    0x237cce2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x237cce7: mov    rdi,rbp
    0x237ccea: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x237ccef: mov    rdi,rax
    0x237ccf2: call   1e26c90 <GameCore::Player::Cities::GetNumCapturedCityStates() const@plt>
    0x237ccf7: mov    ebp,eax
    0x237ccf9: mov    rdi,r14
    0x237ccfc: mov    esi,ebp
    0x237ccfe: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x237cd03: mov    rdi,r14
    0x237cd06: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x237cd0b: lea    rdx,[rip+0xb1f47a]        # 2e9c18c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6a5c>
    0x237cd12: mov    rdi,r14
    0x237cd15: mov    esi,eax
    0x237cd17: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x237cd1c: mov    rdi,rbx
    0x237cd1f: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x237cd24: mov    rdi,rax
    0x237cd27: call   1e3f420 <GameCore::Player::Manager::GetWasEverAliveMinorsCount() const@plt>
    0x237cd2c: test   eax,eax
    0x237cd2e: jle    237cd54
    0x237cd30: add    r15,0x88
    0x237cd37: mov    rdi,r15
    0x237cd3a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x237cd3f: xor    edi,edi
    0x237cd41: cmp    ebp,eax
    0x237cd43: setge  dil
    0x237cd47: add    edi,edi
    0x237cd49: jmp    237cd59
    0x237cd4b: pop    rbx
    0x237cd4c: pop    r12
    0x237cd4e: pop    r14
    0x237cd50: pop    r15
    0x237cd52: pop    rbp
    0x237cd53: ret
    0x237cd54: mov    edi,0x3
    0x237cd59: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x237cd5e: mov    rdi,r14
    0x237cd61: mov    rsi,rax
    0x237cd64: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x237cd69: mov    rdi,r14
    0x237cd6c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x237cd71: lea    rdx,[rip+0xb206f7]        # 2e9d46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d3f>
    0x237cd78: mov    rdi,r14
    0x237cd7b: mov    esi,eax
    0x237cd7d: pop    rbx
    0x237cd7e: pop    r12
    0x237cd80: pop    r14
    0x237cd82: pop    r15
    0x237cd84: pop    rbp
    0x237cd85: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    */
    xp2::unimplemented(0x237cc70);
}

// XP2 pending 0x237cf30
PlayerConqueredXCityStates::~PlayerConqueredXCityStates() {
    /* XP2 assembly
    0x237cf30: push   rbx
    0x237cf31: mov    rbx,rdi
    0x237cf34: call   1eb5530 <GameEffects::Requirements::PlayerConqueredXCityStates::~PlayerConqueredXCityStates()@plt>
    0x237cf39: mov    rdi,rbx
    0x237cf3c: pop    rbx
    0x237cf3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x237cf30);
}

} // namespace xp2::GameEffects::Requirements
