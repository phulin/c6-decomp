#include "GameCore/Definition/building_replace.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed920
void BuildingReplace::SetCivUniqueBuildingType(const char* civUniqueBuildingType) {
    m_CivUniqueBuildingType = civUniqueBuildingType ? civUniqueBuildingType : "";
    m_CivUniqueBuildingTypeHash = civUniqueBuildingType ? c6::initialization::MakeHash(civUniqueBuildingType) : 0;
}

// Linux XP2 RVA 0x21ed960
void BuildingReplace::SetReplacesBuildingType(const char* replacesBuildingType) {
    m_ReplacesBuildingType = replacesBuildingType ? replacesBuildingType : "";
}

// Linux XP2 RVA 0x2226c40
BuildingReplace::BuildingReplace() = default;

// Linux XP2 RVA 0x2279450
// Linux XP2 RVA 0x2279480
BuildingReplace::~BuildingReplace() = default;

// Linux XP2 RVA 0x231b170
void BuildingReplace::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
