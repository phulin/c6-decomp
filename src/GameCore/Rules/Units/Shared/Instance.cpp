#include "Data/TypedVariant.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Rules/Units/Shared/Instance.hpp"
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

}

namespace GameCore::Rules::Units::Shared {

Instance::Instance() = default;

} // namespace GameCore::Rules::Units::Shared
