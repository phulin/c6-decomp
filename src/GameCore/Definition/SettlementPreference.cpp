#include "GameCore/Definition/SettlementPreference.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217ac0
void SettlementPreference::SetPreferenceType(const char* preferenceType) {
    if (preferenceType) m_PreferenceType = preferenceType;
    else m_PreferenceType.reset();
    m_PreferenceTypeHash = preferenceType ? c6::initialization::MakeHash(preferenceType) : 0;
}

// Linux XP2 RVA 0x226e4c0
SettlementPreference::SettlementPreference() = default;

// Linux XP2 RVA 0x2280400
// Linux XP2 RVA 0x2280430
SettlementPreference::~SettlementPreference() = default;

// XP2 pending 0x231e3d0
void SettlementPreference::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e3d0: push   r14
    0x231e3d2: push   rbx
    0x231e3d3: push   rax
    0x231e3d4: mov    r14,rsi
    0x231e3d7: mov    rbx,rdi
    0x231e3da: call   1f19d40 <GameCore::Definition::SettlementPreference::GetTypeName() const@plt>
    0x231e3df: mov    rdi,rbx
    0x231e3e2: mov    rsi,r14
    0x231e3e5: mov    rdx,rax
    0x231e3e8: add    rsp,0x8
    0x231e3ec: pop    rbx
    0x231e3ed: pop    r14
    0x231e3ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231e3d0);
}

// Linux XP2 RVA 0x231e400
const char* SettlementPreference::GetTypeName() const {
    return m_PreferenceType ? m_PreferenceType->c_str() : nullptr;
}

} // namespace GameCore::Definition
