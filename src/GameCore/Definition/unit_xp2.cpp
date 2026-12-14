#include "GameCore/Definition/unit_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e960
void Unit_XP2::SetResourceMaintenanceType(const char* resourceMaintenanceType) {
    if (resourceMaintenanceType) m_ResourceMaintenanceType = resourceMaintenanceType;
    else m_ResourceMaintenanceType.reset();
    m_ResourceMaintenanceTypeHash = resourceMaintenanceType ? c6::initialization::MakeHash(resourceMaintenanceType) : 0;
}

// Linux XP2 RVA 0x221e9e0
void Unit_XP2::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? c6::initialization::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2277420
Unit_XP2::Unit_XP2() = default;

// Linux XP2 RVA 0x2281be0
// Linux XP2 RVA 0x2281c10
Unit_XP2::~Unit_XP2() = default;

// Linux XP2 RVA 0x231ee10
void Unit_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ee40
const char* Unit_XP2::GetTypeName() const {
    return m_UnitType.c_str();
}

} // namespace GameCore::Definition
