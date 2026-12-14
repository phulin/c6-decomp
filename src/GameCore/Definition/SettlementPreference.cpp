#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217ac0
void SettlementPreference::SetPreferenceType(const char* preferenceType) {
    if (preferenceType) m_PreferenceType = preferenceType;
    else m_PreferenceType.reset();
    m_PreferenceTypeHash = preferenceType ? GameCore::Utilities::MakeHash(preferenceType) : 0;
}

// Linux XP2 RVA 0x226e4c0
SettlementPreference::SettlementPreference() = default;

// Linux XP2 RVA 0x2280400
// Linux XP2 RVA 0x2280430
SettlementPreference::~SettlementPreference() = default;

// Linux XP2 RVA 0x231e3d0
void SettlementPreference::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e400
const char* SettlementPreference::GetTypeName() const {
    return m_PreferenceType ? m_PreferenceType->c_str() : nullptr;
}

} // namespace GameCore::Definition
