#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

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

Instance::Instance() = default;

} // namespace GameCore::Rules::Units::Shared

// Linux XP2 RVA 0x26aea30
int GameCore::Rules::Units::Shared::Instance::GetUnitBaseLifespan(UnitTypes type) {
    if (type == UnitTypes::NO_UNIT) return 0;
    const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(type));
    if (!unit) return 0;
    const auto* property = unit->FindProperty(0xb16c65f9);
    if (!property) return 0;
    const int turns = static_cast<int>(*property);
    return Economic::Get().AdjustForGameSpeed(turns, GameSpeed_ScalingTypes::SCALING_SLIGHT);
}

// Linux XP2 RVA 0x26aea90
GameCore::EraTypes GameCore::Rules::Units::Shared::Instance::GetUnitEraAvailable(UnitTypes type) const {
    if (type == UnitTypes::NO_UNIT) return GameCore::EraTypes::NO_ERA;

    const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(type));
    const auto* prereqTech = unit->GetPrereqTechReference();
    const auto* prereqCivic = unit->GetPrereqCivicReference();

    const char* eraType;
    if (prereqTech) {
        const uint techIndex = prereqTech->GetCollectionIndex();
        const auto* tech = Definitions::GetTechnologyDefinitions().At(techIndex);
        eraType = tech->GetEraType();
    } else if (prereqCivic) {
        const uint civicIndex = prereqCivic->GetCollectionIndex();
        const auto* civic = Definitions::GetCivicDefinitions().At(civicIndex);
        eraType = civic->GetEraType();
    } else {
        return GameCore::EraTypes::ERA_UNDEFINED;
    }

    const uint eraHash = Utilities::MakeHash(eraType);
    const auto* era = Definitions::GetEraDefinitions().Find(eraHash);
    if (!era) return GameCore::EraTypes::NO_ERA;
    return static_cast<GameCore::EraTypes>(era->GetCollectionIndex());
}
