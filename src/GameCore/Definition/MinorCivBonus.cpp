#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202740
void MinorCivBonus::SetMinorCivBonusType(const char* minorCivBonusType) {
    m_MinorCivBonusType = minorCivBonusType ? minorCivBonusType : "";
    m_MinorCivBonusTypeHash = minorCivBonusType ? GameCore::Utilities::MakeHash(minorCivBonusType) : 0;
}

// Linux XP2 RVA 0x2202780
void MinorCivBonus::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x223ecc0
MinorCivBonus::MinorCivBonus() = default;

// Linux XP2 RVA 0x227df30
// Linux XP2 RVA 0x227df60
MinorCivBonus::~MinorCivBonus() = default;

// Linux XP2 RVA 0x231cf00
void MinorCivBonus::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295e370
const char* MinorCivBonus::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
