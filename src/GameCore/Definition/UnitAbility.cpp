#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c1a0
void UnitAbility::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x221c200
void UnitAbility::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x221c260
void UnitAbility::SetUnitAbilityType(const char* unitAbilityType) {
    m_UnitAbilityType = unitAbilityType ? unitAbilityType : "";
    m_UnitAbilityTypeHash = unitAbilityType ? GameCore::Utilities::MakeHash(unitAbilityType) : 0;
}

// Linux XP2 RVA 0x2275210
UnitAbility::UnitAbility() = default;

// Linux XP2 RVA 0x2281450
// Linux XP2 RVA 0x2281490
UnitAbility::~UnitAbility() = default;

// Linux XP2 RVA 0x231ee70
void UnitAbility::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295b9e0
const char* UnitAbility::GetName() const {
    return m_Name ? m_Name->c_str() : nullptr;
}

} // namespace GameCore::Definition
