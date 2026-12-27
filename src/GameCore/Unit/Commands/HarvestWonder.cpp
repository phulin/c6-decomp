#include "GameCore/Unit/Commands/HarvestWonder.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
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

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d83530
void HarvestWonder::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d835b0
HarvestWonder* HarvestWonder::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_HarvestWonder.cpp",
        28, 51, 0) HarvestWonder();
}

// Linux XP2 RVA 0x2d835f0
HarvestWonder::HarvestWonder() {
    m_uiCommandTypeHash = Types::HARVEST_WONDER;
}

// Linux XP2 RVA 0x2d83610
bool HarvestWonder::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    return false;
}

// Linux XP2 RVA 0x2d83620
void HarvestWonder::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    const auto owner = pkUnit->GetOwner();
    auto& player = GameCore::Context::Globals::EditPlayer(owner);
    const auto* plot = pkUnit->GetPlot();
    const auto wonder = plot->GetCityAttributes().GetWonderType();
    auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    if (!city) return;

    auto& buildQueue = city->EditBuildQueue();
    const GameCore::FixedPoint progress(buildQueue.GetProgress(wonder));
    const GameCore::FixedPoint gold(progress * GameCore::FixedPoint(50) / GameCore::FixedPoint(100));
    const GameCore::FixedPoint addedProgress(progress * GameCore::FixedPoint(50) / GameCore::FixedPoint(100));
    player.GrantYield(GameCore::YIELD_GOLD, gold);
    buildQueue.AddProgress(addedProgress);
    buildQueue.RemoveBuilding(wonder);

    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
    }
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x981a9186u, 0xa2ae6a48u), pkUnit->GetComponentID());
    }

    pkUnit->ChangeBuildCharges(-1);
    if (pkUnit->GetBuildCharges() > 0) {
        pkUnit->FinishMoves();
    } else {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    }
    GameCore::Unit::Commands::BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d838d0
Request HarvestWonder::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::HARVEST_WONDER);
    return request;
}

} // namespace GameCore::Unit::Commands
