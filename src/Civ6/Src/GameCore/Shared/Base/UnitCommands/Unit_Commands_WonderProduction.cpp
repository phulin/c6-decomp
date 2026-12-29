#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_WonderProduction.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/WonderProduction.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d92210
void WonderProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d922f0
bool WonderProduction::CanStart(const GameCore::Unit::Instance* pkUnit,
                                const Command&,
                                bool,
                                ResultsType*) {
    if (pkUnit == nullptr || pkUnit->GetBuildCharges() <= 0 || pkUnit->IsGreatPerson() ||
        !pkUnit->CanMove() || GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnitModifiedWonderPercent() <= 0) return false;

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
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
        GameCore::Reporting::Event::Send(
            0xe23b112du, pkUnit->GetComponentID(),
            static_cast<int>(0xa2ae6a48u));
    }

    pkUnit->ChangeBuildCharges(-1);
    if (pkUnit->GetBuildCharges() <= 0) {
        GameCore::Reporting::Event::Send(
            0xc1300ee7u, pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    } else {
        pkUnit->FinishMoves();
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
