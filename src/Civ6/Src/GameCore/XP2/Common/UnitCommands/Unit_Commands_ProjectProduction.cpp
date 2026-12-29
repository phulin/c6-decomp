#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_ProjectProduction.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "au/GameCore/Unit/Commands/ProjectProduction.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8f420
void ProjectProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8f500
bool ProjectProduction::CanStart(const GameCore::Unit::Instance* pkUnit,
                                 const Command& kRequest,
                                 bool bIsExclusionTest,
                                 ResultsType* pkResults) {
    if (!pkUnit || pkUnit->GetBuildCharges() <= 0 || pkUnit->IsGreatPerson() || !pkUnit->CanMove() || GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnitModifiedProjectPercent() <= 0) return false;

    const auto* plot = pkUnit->GetPlot();
    if (!plot) return false;
    if (plot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) &&
        plot->GetOwner() != pkUnit->GetOwner())
        return false;

    const auto district = plot->GetCityAttributes().GetDistrictType();
    if (district == static_cast<GameCore::DistrictTypes>(-1)) return false;
    auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    auto& queue = city->EditBuildQueue();
    const auto project = queue.GetCurrentProductionProject();
    if (project == static_cast<GameCore::ProjectTypes>(-1)) return false;
    const auto* definition = GameCore::Definitions::GetProjectDefinitions().Find(
        static_cast<uint32>(project));
    if (!definition) return false;
    const auto* required = definition->GetPrereqDistrictReference();
    if (!required) return false;
    const auto requiredDistrict = required->GetCollectionIndex();
    if (requiredDistrict != static_cast<uint32>(-1)) return GameCore::Rules::Districts::Get().AreSameOrReplacement(
               static_cast<GameCore::DistrictTypes>(requiredDistrict), district) &&
           !city->GetProjectProduction();
    return false;
}

// Linux XP2 RVA 0x2d8f660
void ProjectProduction::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* plot = pkUnit->GetPlot();
    auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    auto& queue = city->EditBuildQueue();
    const auto project = queue.GetCurrentProductionProject();
    const GameCore::FixedPoint productionPercent(
        player.GetUnitModifiedProjectPercent() * pkUnit->GetBuildCharges());
    const GameCore::FixedPoint cost(queue.GetProjectProductionCost(project));
    queue.AddProgress(cost * productionPercent / GameCore::FixedPoint(100),
                      GameCore::FixedPoint(0), true);
    city->SetProjectProduction(true);

    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x981a9186u, 0xb164c04cu), pkUnit->GetComponentID());
    }

    pkUnit->ChangeBuildCharges(pkUnit->GetBuildCharges());
    GameCore::Reporting::Event::Send(
        0xc1300ee7u, pkUnit->GetComponentID(), 0);
    player.EditUnits().DelayedDestroy(pkUnit);
    BaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands
