#include "GameCore/Definition/month.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22033e0
void Month::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2203400
void Month::SetMonthType(const char* monthType) {
    m_MonthType = monthType ? monthType : "";
    m_MonthTypeHash = monthType ? c6::initialization::MakeHash(monthType) : 0;
}

// Linux XP2 RVA 0x223f480
Month::Month() = default;

// Linux XP2 RVA 0x227e130
// Linux XP2 RVA 0x227e160
Month::~Month() = default;

// XP2 pending 0x231d090
void Month::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d090: push   r14
    0x231d092: push   rbx
    0x231d093: push   rax
    0x231d094: mov    r14,rsi
    0x231d097: mov    rbx,rdi
    0x231d09a: call   1ee0a40 <GameCore::Definition::Month::GetTypeName() const@plt>
    0x231d09f: mov    rdi,rbx
    0x231d0a2: mov    rsi,r14
    0x231d0a5: mov    rdx,rax
    0x231d0a8: add    rsp,0x8
    0x231d0ac: pop    rbx
    0x231d0ad: pop    r14
    0x231d0af: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d090);
}

// Linux XP2 RVA 0x231d0c0
const char* Month::GetTypeName() const {
    return m_MonthType.c_str();
}

// Linux XP2 RVA 0x29651a0
const char* Month::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition
