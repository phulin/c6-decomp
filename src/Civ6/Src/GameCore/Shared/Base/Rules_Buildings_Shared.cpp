#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Buildings_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Buildings.h"
#include "au/GameCore/Rules/Buildings/Shared/Instance.cpp.h"

namespace GameCore::Rules::Buildings::Shared {

// Linux XP2 RVA 0x26ac040
bool Instance::AreSameOrReplacement(BuildingTypes first, BuildingTypes second) {
    if (first == second) return true;

    const auto* firstRow = Definitions::GetBuildingDefinitions().At(static_cast<uint>(first));
    if (firstRow) {
        for (const auto* link : firstRow->GetReplacedByCollection()) {
            if (!link) continue;
            const auto* replacement = link->GetReplacementBuildingReference();
            if (replacement && replacement->GetCollectionIndex() == static_cast<uint>(second))
                return true;
        }
    }

    const auto* secondRow = Definitions::GetBuildingDefinitions().At(static_cast<uint>(second));
    if (secondRow) {
        for (const auto* link : secondRow->GetReplacedByCollection()) {
            if (!link) continue;
            const auto* replacement = link->GetReplacementBuildingReference();
            if (replacement && replacement->GetCollectionIndex() == static_cast<uint>(first))
                return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x26ac150
BuildingTypes Instance::GetGenericEquivalent(BuildingTypes type) {
    const auto* row = Definitions::GetBuildingDefinitions().At(static_cast<uint>(type));
    for (const auto* link : row->GetReplacesCollection())
        return static_cast<BuildingTypes>(link->GetBaseBuildingReference()->GetCollectionIndex());
    return type;
}

} // namespace GameCore::Rules::Buildings::Shared

namespace GameCore::Rules::Buildings::Shared {

Instance::Instance() = default;

} // namespace GameCore::Rules::Buildings::Shared
