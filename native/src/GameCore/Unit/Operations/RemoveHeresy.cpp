#include "GameCore/Unit/Operations/RemoveHeresy.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da9750
void RemoveHeresy::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da9780
RemoveHeresy * RemoveHeresy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveHeresy.cpp",
        34, 51, 0) RemoveHeresy();
}

// Linux XP2 RVA 0x2da97f0
UnitOperationTypes RemoveHeresy::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da9820
RemoveHeresy::RemoveHeresy() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da9cb0
Request RemoveHeresy::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations

#include "FixedPointT.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/Functions.hpp"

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
    if (bCanStart) {
        if (bIsExclusionTest) {
            bCanStart = false;
        } else {
            auto * pkCity = SpreadReligion::GetEligibleTargetCity(pkUnit, pkPlot);
            bCanStart = pkCity != nullptr;
            if (bCanStart) {
                if (pkResults) {
                    int iNumFollowers = 0;
                    GameCore::ReligionTypes eMajorityResult = static_cast<GameCore::ReligionTypes>(-1);
                    const auto eReligion = pkUnit->GetReligion().GetReligionType();
                    const auto xPressure = ComputePressure(pkUnit, pkUnit->GetOwner() != pkCity->GetOwner());
                    pkCity->EditReligion().SimulateSpreadReligion(
                        eReligion, pkUnit->GetReligion().GetEvictPercent(), xPressure,
                        eMajorityResult, iNumFollowers);

                    Localization::String majorityText;
                    if (eMajorityResult == static_cast<GameCore::ReligionTypes>(-1)) {
                        const auto noMajorityText = Localization::Lookup(
                            "LOC_OPERATION_SIMULATE_SPREAD_RELIGION_NO_MAJORITY");
                        majorityText = noMajorityText;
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
                    if (const auto * pkReligion = GameCore::Game::Religion::Get().GetReligion(eReligion)) {
                        text << pkReligion->GetName().c_str();
                    } else {
                        text << Localization::Lookup("LOC_RELIGION_CUSTOM");
                    }
                    text << majorityText;
                    GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, text);
                }
            } else if (pkResults) {
                const auto * pkDistrict = GameCore::Definitions::GetDistrictDefinitions().Find(
                    GameCore::Utilities::MakeHash("DISTRICT_CITY_CENTER"));
                if (pkDistrict) {
                    Localization::String text = Localization::Lookup(
                        "LOC_TOOLTIP_BUILDING_REQUIRES_ADJACENT_DISTRICT");
                    text << pkDistrict->GetName();
                    GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
                }
            }
        }
    }
    return bCanStart;
}

} // namespace GameCore::Unit::Operations
