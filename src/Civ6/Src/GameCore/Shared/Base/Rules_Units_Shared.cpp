#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "au/GameCore/Rules/Units/Shared/Instance.cpp.h"

namespace GameCore::Rules::Units::Shared {

// Linux XP2 RVA 0x26ae920
bool Instance::AreSameOrReplacement(UnitTypes first, UnitTypes second) {
    if (first == second) return true;

    const auto* firstRow = Definitions::GetUnitDefinitions().At(static_cast<uint>(first));
    if (firstRow) {
        for (const auto* link : firstRow->GetReplacedByCollection()) {
            if (!link) continue;
            const auto* replacement = link->GetReplacementUnitReference();
            if (replacement && static_cast<uint>(second) == replacement->GetCollectionIndex())
                return true;
        }
    }

    const auto* secondRow = Definitions::GetUnitDefinitions().At(static_cast<uint>(second));
    if (secondRow) {
        for (const auto* link : secondRow->GetReplacedByCollection()) {
            if (!link) continue;
            const auto* replacement = link->GetReplacementUnitReference();
            if (replacement && static_cast<uint>(first) == replacement->GetCollectionIndex())
                return true;
        }
    }
    return false;
}

} // namespace GameCore::Rules::Units::Shared

namespace GameCore::Rules::Units::Shared {

Instance::Instance() = default;

} // namespace GameCore::Rules::Units::Shared
