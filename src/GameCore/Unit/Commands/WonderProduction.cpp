#include "GameCore/Unit/Commands/WonderProduction.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "FixedPointT.inl"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d92210
void WonderProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d92290
WonderProduction* WonderProduction::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_WonderProduction.cpp",
        32, 51, 0) WonderProduction();
}

// Linux XP2 RVA 0x2d922d0
WonderProduction::WonderProduction() {
    m_uiCommandTypeHash = Types::WONDER_PRODUCTION;
}

// Linux XP2 RVA 0x2d922f0
bool WonderProduction::CanStart(const GameCore::Unit::Instance* pkUnit,
                                const Command&,
                                bool,
                                ResultsType*) {
    if (pkUnit == nullptr || pkUnit->GetBuildCharges() <= 0 || pkUnit->IsGreatPerson() ||
        !pkUnit->CanMove()) return false;
    if (GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnitModifiedWonderPercent() <= 0)
        return false;

    const auto* plot = pkUnit->GetPlot();
    if (plot == nullptr) return false;
    if (plot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) && plot->GetOwner() != pkUnit->GetOwner())
        return false;

    if (plot->GetCityAttributes().GetWonderType() == static_cast<GameCore::BuildingTypes>(-1) ||
        plot->GetCityAttributes().IsWonderComplete())
        return false;
    auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    const auto& queue = city->GetBuildQueue();
    if (queue.GetCurrentProductionBuilding() == static_cast<GameCore::BuildingTypes>(-1)) return false;
    if (queue.GetCurrentProductionBuilding() != plot->GetCityAttributes().GetWonderType()) return false;

    const auto* command = GameCore::Definitions::GetUnitCommandDefinitions().Find(GetHash());
    const auto maxEra = command->GetMaxEra();
    if (maxEra <= 0) return true;
    const auto* building = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<uint32>(queue.GetCurrentProductionBuilding()));
    if (building->GetPrereqCivicReference()) {
        const auto* civic = building->GetPrereqCivicReference();
        if (civic->GetEraReference()->GetChronologyIndex() > maxEra) return false;
    }
    if (building->GetPrereqTechReference()) {
        const auto* technology = building->GetPrereqTechReference();
        if (technology->GetEraReference()->GetChronologyIndex() > maxEra) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d924d0
void WonderProduction::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* plot = pkUnit->GetPlot();
    const auto wonder = plot->GetCityAttributes().GetWonderType();
    auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    auto& queue = city->EditBuildQueue();
    const GameCore::FixedPoint percent(player.GetUnitModifiedWonderPercent());
    const GameCore::FixedPoint cost(queue.GetBuildingProductionCost(
        wonder, static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::ResourceTypes>(-1)));
    queue.AddProgress(cost * percent / GameCore::FixedPoint(100), GameCore::FixedPoint(0), true);

    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
    }
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xe23b112du), pkUnit->GetComponentID(),
            static_cast<int>(0xa2ae6a48u));
    }

    pkUnit->ChangeBuildCharges(-1);
    if (pkUnit->GetBuildCharges() > 0) {
        pkUnit->FinishMoves();
    } else {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    }
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d926f0
Request WonderProduction::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::WONDER_PRODUCTION);
    return request;
}

} // namespace GameCore::Unit::Commands
