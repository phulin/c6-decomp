#include "Civ6/Src/GameCore/Shared/XP2/CityOperations/XP2_City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/City/Operations/XP2/Build.cpp.h"

namespace GameCore { extern YieldTypes YIELD_PRODUCTION; }

namespace GameCore::City::Operations::XP2 {

// Linux XP2 RVA 0x2824300
void Build::Register() {
    GameCore::City::Operations::Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x28243c0
void Build::Start(GameCore::City::Instance * pkCity, const GameCore::City::Operations::Request & kOperation) {
    const auto * parameters = GameCore::City::Operations::Build::GetParameters(kOperation);
    if (!parameters) return;

    auto & queue = pkCity->EditBuildQueue();
    bool canStart = false;
    switch (kOperation.eDirective) {
    case 0:
        canStart = queue.CanTrain(parameters->GetUnitType(), false, nullptr,
            GameCore::MilitaryFormationTypes(0), false, false);
        break;
    case 1:
        canStart = queue.CanConstruct(parameters->GetBuildingType(), false,
            parameters->GetLocation(), nullptr, false, false, false, false, false);
        break;
    case 2:
        canStart = queue.CanZone(parameters->GetDistrictType(), false,
            parameters->GetLocation(), nullptr);
        break;
    case 3:
        canStart = queue.CanAdvance(parameters->GetProjectType(), false, nullptr, false);
        break;
    case 7:
    case 8:
    case 9:
        canStart = true;
        break;
    default:
        return;
    }
    if (canStart) {
        queue.Add(kOperation, kOperation.eInsertMode,
            kOperation.iQueueDestinationLocation, kOperation.iQueueSourceLocation);
    }
}

// Linux XP2 RVA 0x28244f0
bool Build::CanStart(const GameCore::City::Instance * pkCity,
    const GameCore::City::Operations::Operation & kRequest, bool bIsExclusionTest,
    GameCore::City::Operations::ResultsType * pkResults) const {
    const auto * parameters = GameCore::City::Operations::Build::GetParameters(kRequest);
    if (!parameters) return false;

    const auto & queue = pkCity->GetBuildQueue();
    bool canStart = false;
    switch (kRequest.eDirective) {
    case 0:
        canStart = queue.CanTrain(parameters->GetUnitType(), bIsExclusionTest, pkResults,
            parameters->GetMilitaryFormationType(), false, false);
        if (canStart && !bIsExclusionTest &&
            parameters->GetUnitType() != static_cast<GameCore::UnitTypes>(-1)) {
            if (const auto * unit = GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<uint>(parameters->GetUnitType()))) {
                if (GameCore::Definition::Utility::NameToFormationClassType(
                        unit->GetFormationClassHash()) != GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN &&
                    GameCore::Context::Globals::GetPlayer(pkCity->GetOwner()).GetUnits().GetBannedProductionYield() ==
                        GameCore::YIELD_PRODUCTION) {
                    if (pkResults) {
                        Localization::String text("LOC_WORLD_CONGRESS_UNIT_ACCESS_BAN_PRODUCTION");
                        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
                    }
                    canStart = false;
                }
            }
        }
        break;
    case 1:
        canStart = queue.CanConstruct(parameters->GetBuildingType(), bIsExclusionTest,
            parameters->GetLocation(), pkResults, false, false, false, false, false);
        break;
    case 2:
        canStart = queue.CanZone(parameters->GetDistrictType(), bIsExclusionTest,
            parameters->GetLocation(), pkResults);
        break;
    case 3:
        canStart = queue.CanAdvance(parameters->GetProjectType(), bIsExclusionTest, pkResults, false);
        break;
    case 7:
    case 8:
    case 9:
        canStart = true;
        break;
    default:
        return false;
    }
    return canStart;
}
} // namespace GameCore::City::Operations::XP2
