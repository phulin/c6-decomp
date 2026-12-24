#include "GameCore/Unit/Commands/ProjectProduction.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "FixedPointT.inl"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8f420
void ProjectProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8f4a0
ProjectProduction* ProjectProduction::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_ProjectProduction.cpp",
        32, 51, 0) ProjectProduction();
}

// Linux XP2 RVA 0x2d8f4e0
ProjectProduction::ProjectProduction() {
    m_uiCommandTypeHash = Types::PROJECT_PRODUCTION;
}

// Linux XP2 RVA 0x2d8f500
bool ProjectProduction::CanStart(const GameCore::Unit::Instance* pkUnit,
                                 const Command& kRequest,
                                 bool bIsExclusionTest,
                                 ResultsType* pkResults) {
    if (!pkUnit || pkUnit->GetBuildCharges() <= 0 || pkUnit->IsGreatPerson() || !pkUnit->CanMove())
        return false;
    if (GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnitModifiedProjectPercent() <= 0)
        return false;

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
    if (requiredDistrict == static_cast<uint32>(-1)) return false;
    return GameCore::Rules::Districts::Get().AreSameOrReplacement(
               static_cast<GameCore::DistrictTypes>(requiredDistrict), district) &&
           !city->GetProjectProduction();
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
            GameCore::Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
    }
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x981a9186u, 0xb164c04cu), pkUnit->GetComponentID());
    }

    pkUnit->ChangeBuildCharges(pkUnit->GetBuildCharges());
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);
    player.EditUnits().DelayedDestroy(pkUnit);
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d8f880
Request ProjectProduction::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::PROJECT_PRODUCTION);
    return request;
}

} // namespace GameCore::Unit::Commands
