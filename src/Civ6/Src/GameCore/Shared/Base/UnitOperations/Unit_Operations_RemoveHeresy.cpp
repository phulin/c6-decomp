#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveHeresy.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/RemoveHeresy.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da9750
void RemoveHeresy::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da9cb0
Request RemoveHeresy::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da9850
bool RemoveHeresy::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (pkUnit->GetReligion().GetSpreadCharges() <= 0) return false;

    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (pkUnitDefinition && pkUnit->GetDefinition() &&
        !GameCore::Context::Globals::GetTags()->HasTag(
            pkUnit->GetDefinition()->GetTypeHash(), "CLASS_INQUISITOR")) return false;

    bool bCanStart = pkUnit->CanMove();
    if (!bCanStart || bIsExclusionTest) return bCanStart;

    if (!SpreadReligion::GetEligibleTargetCity(pkUnit, pkPlot)) {
        if (pkResults) {
            const auto & kDistrictDefinitions = GameCore::Definitions::GetDistrictDefinitions();
            const auto * pkDistrict = kDistrictDefinitions.Find(
                GameCore::Utilities::MakeHash("DISTRICT_CITY_CENTER"));
            if (pkDistrict) {
                Localization::String text = Localization::Lookup(
                    "LOC_TOOLTIP_BUILDING_REQUIRES_ADJACENT_DISTRICT");
                text << pkDistrict->GetName();
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        }
        return false;
    }
    if (pkResults) {
        int iNumFollowers = 0;
        GameCore::ReligionTypes eMajorityResult = static_cast<GameCore::ReligionTypes>(-1);
        const auto eReligion = pkUnit->GetReligion().GetReligionType();
        const auto xPressure = ComputePressure(pkUnit, pkUnit->GetOwner() != SpreadReligion::GetEligibleTargetCity(pkUnit, pkPlot)->GetOwner());
        SpreadReligion::GetEligibleTargetCity(pkUnit, pkPlot)->EditReligion().SimulateSpreadReligion(
            eReligion, pkUnit->GetReligion().GetEvictPercent(), xPressure,
            eMajorityResult, iNumFollowers);
        Localization::String majorityText;
        if (eMajorityResult == static_cast<GameCore::ReligionTypes>(-1)) {
            majorityText = Localization::Lookup(
                "LOC_OPERATION_SIMULATE_SPREAD_RELIGION_NO_MAJORITY");
        } else if (const auto * pkMajorityReligion =
                       GameCore::Game::Religion::Get().GetReligion(eMajorityResult)) {
            {
                const auto majorityLabel = Localization::Lookup(
                    "LOC_OPERATION_SIMULATE_SPREAD_RELIGION_MAJORITY");
                majorityText = majorityLabel;
            }
            majorityText << pkMajorityReligion->GetName().c_str();
        }
        Localization::String text = Localization::Lookup(
            "LOC_OPERATION_SIMULATE_SPREAD_RELIGION");
        text << iNumFollowers;
        const auto * const pkReligion = GameCore::Game::Religion::Get().GetReligion(eReligion);
        if (pkReligion) {
            text << pkReligion->GetName().c_str();
        } else {
            text << Localization::Lookup("LOC_RELIGION_CUSTOM");
        }
        text << majorityText;
        GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, text);
    }
    return true;
}

} // namespace GameCore::Unit::Operations
