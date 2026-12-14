#include "GameCore/Definition/TurnTimer.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221aca0
void TurnTimer::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x221acc0
void TurnTimer::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221ace0
void TurnTimer::SetTurnTimerType(const char* turnTimerType) {
    m_TurnTimerType = turnTimerType ? turnTimerType : "";
    m_TurnTimerTypeHash = turnTimerType ? c6::initialization::MakeHash(turnTimerType) : 0;
}

// Linux XP2 RVA 0x2273220
TurnTimer::TurnTimer() = default;

// Linux XP2 RVA 0x22810e0
// Linux XP2 RVA 0x2281120
TurnTimer::~TurnTimer() = default;

// XP2 pending 0x231ebe0
void TurnTimer::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ebe0: push   r14
    0x231ebe2: push   rbx
    0x231ebe3: push   rax
    0x231ebe4: mov    r14,rsi
    0x231ebe7: mov    rbx,rdi
    0x231ebea: call   1ea6920 <GameCore::Definition::TurnTimer::GetTypeName() const@plt>
    0x231ebef: mov    rdi,rbx
    0x231ebf2: mov    rsi,r14
    0x231ebf5: mov    rdx,rax
    0x231ebf8: add    rsp,0x8
    0x231ebfc: pop    rbx
    0x231ebfd: pop    r14
    0x231ebff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231ebe0);
}

// Linux XP2 RVA 0x231ec10
const char* TurnTimer::GetTypeName() const {
    return m_TurnTimerType.c_str();
}

// Linux XP2 RVA 0x2c85530
const char* TurnTimer::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
