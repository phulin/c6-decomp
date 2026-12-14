#include "GameCore/Definition/great_person_class.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc200
void GreatPersonClass::SetActionIcon(const char* actionIcon) {
    m_ActionIcon = actionIcon ? actionIcon : "";
}

// Linux XP2 RVA 0x21fc220
void GreatPersonClass::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21fc240
void GreatPersonClass::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
    m_GreatPersonClassTypeHash = greatPersonClassType ? c6::initialization::MakeHash(greatPersonClassType) : 0;
}

// Linux XP2 RVA 0x21fc280
void GreatPersonClass::SetIconString(const char* iconString) {
    m_IconString = iconString ? iconString : "";
}

// Linux XP2 RVA 0x21fc2a0
void GreatPersonClass::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21fc2c0
void GreatPersonClass::SetPseudoYieldType(const char* pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.reset();
}

// Linux XP2 RVA 0x21fc320
void GreatPersonClass::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? c6::initialization::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x22376a0
GreatPersonClass::GreatPersonClass() = default;

// Linux XP2 RVA 0x227cb90
// Linux XP2 RVA 0x227cc00
GreatPersonClass::~GreatPersonClass() = default;

// Linux XP2 RVA 0x231c6d0
void GreatPersonClass::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2c970d0
const char* GreatPersonClass::GetIconString() const {
    return m_IconString.c_str();
}

} // namespace GameCore::Definition
