#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221de70
void UnitReplace::SetCivUniqueUnitType(const char* civUniqueUnitType) {
    m_CivUniqueUnitType = civUniqueUnitType ? civUniqueUnitType : "";
    m_CivUniqueUnitTypeHash = civUniqueUnitType ? GameCore::Utilities::MakeHash(civUniqueUnitType) : 0;
}

// Linux XP2 RVA 0x221deb0
void UnitReplace::SetReplacesUnitType(const char* replacesUnitType) {
    m_ReplacesUnitType = replacesUnitType ? replacesUnitType : "";
}

// Linux XP2 RVA 0x2276a30
UnitReplace::UnitReplace() = default;

// Linux XP2 RVA 0x2281990
// Linux XP2 RVA 0x22819c0
UnitReplace::~UnitReplace() = default;

// Linux XP2 RVA 0x231f1a0
void UnitReplace::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f1d0
const char* UnitReplace::GetTypeName() const {
    return m_CivUniqueUnitType.c_str();
}

} // namespace GameCore::Definition
