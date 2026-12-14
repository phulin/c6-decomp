#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e490
void Unit_MODE::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? GameCore::Utilities::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2277230
Unit_MODE::Unit_MODE() = default;

// Linux XP2 RVA 0x2281ae0
// Linux XP2 RVA 0x2281b10
Unit_MODE::~Unit_MODE() = default;

// Linux XP2 RVA 0x231ed20
void Unit_MODE::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ed50
const char* Unit_MODE::GetTypeName() const {
    return m_UnitType.c_str();
}

} // namespace GameCore::Definition
