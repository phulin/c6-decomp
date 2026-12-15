#include "GameEffects/Requirements/GameEraAtLeast.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x250ebd0
GameEraAtLeast::GameEraAtLeast(Simulation::Requirements::GameConditions& data) : data_(&data) {}

// Linux XP2 RVA 0x237a240
// Linux XP2 RVA 0x237a2a0
GameEraAtLeast::~GameEraAtLeast() { if (m_OnPlayerChangeEraEventHandle) m_OnPlayerChangeEraEventHandle(); }

// Linux XP2 RVA 0x237a000
void GameEraAtLeast::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x237a010
void GameEraAtLeast::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x237a010: push   rbx
    0x237a011: mov    rbx,rsi
    0x237a014: call   1f6b350 <GameEffects::Requirements::GameEraAtLeast::IsEraReached() const@plt>
    0x237a019: movzx  edi,al
    0x237a01c: add    edi,edi
    0x237a01e: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x237a023: mov    rdi,rbx
    0x237a026: mov    rsi,rax
    0x237a029: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x237a02e: mov    rdi,rbx
    0x237a031: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x237a036: lea    rdx,[rip+0xb23432]        # 2e9d46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d3f>
    0x237a03d: mov    rdi,rbx
    0x237a040: mov    esi,eax
    0x237a042: pop    rbx
    0x237a043: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    */
    ::xp2::unimplemented(0x237a010);
}

} // namespace GameEffects::Requirements
