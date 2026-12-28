#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Analysis/Manager.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "FixedPointT.inl"
#include "Platform/Functions.hpp"
#include "String/Basic.hpp"
#include "Telemetry/TagData.inl"
#include "au/GameCore/Analysis/Manager.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_PRODUCTION;
extern YieldTypes YIELD_SCIENCE;
extern YieldTypes YIELD_CULTURE;
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_FAITH;
}

namespace Platform {
int strcmp(const char*, const char*);
}

namespace Telemetry {
std::uint64_t GetSessionHash();
void PublishEvent(TagData&);
}

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21e1930
void Manager::InitializeLogging() {
    ::String::Basic header("Game Analysis");
    Context::Globals::GetLogging()->SetLogFileName(
        ANALYSIS_MANAGER_LOGGING, L"Analysis_Manager.csv", 0, header.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(ANALYSIS_MANAGER_LOGGING, true);
}

// Linux XP2 RVA 0x21e19c0
void Manager::SubscribeToSignals() {
    if (auto* game = Context::Globals::EditGame()) {
        m_onPlayerTurnStarted = game->GetSignals().OnPlayerTurnStarted.Subscribe(
            Message::Slot(this, &Manager::OnPlayerTurnStarted));
    }
}

// Linux XP2 RVA 0x21e1ab0
void Manager::Uninitialize() {
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x21e1ac0
void Manager::UnsubscribeFromSignals() {
    if (auto* game = Context::Globals::EditGame())
        game->GetSignals().OnPlayerTurnStarted.Unsubscribe(m_onPlayerTurnStarted);
}

// Linux XP2 RVA 0x21e1900
void Manager::Initialize() {
    InitializeLogging();
    m_Technology.Initialize();
    m_Civic.Initialize();
    SubscribeToSignals();
}

// Linux XP2 RVA 0x21e1a90
void Manager::InitializePostLoad() {
    m_Technology.Initialize();
    m_Civic.Initialize();
}

// Linux XP2 RVA 0x21e3290
void Manager::OnPlayerTurnStarted(const GameCore::Player::Instance * player) {
    RunPlayerEconomyAnalysis(player);
}

// Linux XP2 RVA 0x21e39e0
const GameCore::Analysis::Technology & Manager::GetTechnology() const { return m_Technology; }

// Linux XP2 RVA 0x21e3a40
const GameCore::Analysis::Civic & Manager::GetCivic() const { return m_Civic; }

// Linux XP2 RVA 0x21e2e10
void Manager::RunPlayerEconomyAnalysis(const GameCore::Player::Instance * player) {
    if (!player || !player->IsAlive() || !player->IsMajor()) return;

    auto* game = Context::Globals::GetGame();
    if (!game) return;
    const auto localPlayer = game->GetLocalPlayer();
    if (localPlayer == GameCore::PlayerTypes::NO_PLAYER || localPlayer != player->GetID()) return;

    const auto* configuration = Context::Globals::GetConfiguration();
    if (!configuration) return;
    const auto* era = Definitions::GetEraDefinitions().Find(static_cast<uint>(configuration->GetStartEra()));
    if (!era || Platform::strcmp(era->GetEraType(), "ERA_ANCIENT") != 0) return;
    const auto* gameSpeed = Definitions::GetGameSpeedDefinitions().Find(static_cast<uint>(configuration->GetGameSpeedType()));
    if (!gameSpeed || Platform::strcmp(gameSpeed->GetGameSpeedType(), "GAMESPEED_STANDARD") != 0) return;
    if (!player->GetConfiguration().GetCivilizationTypeName(false)) return;

    Telemetry::TagData event(4);
    event.SetTelemetryEventType("GameCore");
    event.SetTelemetryEventName("PlayerEconomySnapshot2");
    event.Add("Session", Telemetry::GetSessionHash());
    event.Add("Turn", static_cast<std::int64_t>(game->GetCurrentGameTurn()));
    event.Add("PlayerID", static_cast<std::int64_t>(player->GetID()));
    event.Add("Cities", static_cast<std::int64_t>(player->GetStats().GetNumCities()));
    event.Add("Population", static_cast<std::int64_t>(player->GetStats().GetPopulation()));
    event.Add("SpecialtyDistricts", static_cast<std::int64_t>(player->GetStats().GetNumDistrictsCompleted(true, true)));

    event.Add("GrossFoodRate", static_cast<std::int64_t>(GetEconomy().CalculatePlayerYieldGrossRate(player, YIELD_FOOD).AsInt()));
    event.Add("NetFoodRate", static_cast<std::int64_t>(GetEconomy().CalculatePlayerYieldNetRate(player, YIELD_FOOD).AsInt()));
    event.Add("ProductionRate", static_cast<std::int64_t>(GetEconomy().CalculatePlayerYieldGrossRate(player, YIELD_PRODUCTION).AsInt()));
    event.Add("ScienceRate", static_cast<std::int64_t>(GetEconomy().CalculatePlayerYieldGrossRate(player, YIELD_SCIENCE).AsInt()));
    event.Add("CultureRate", static_cast<std::int64_t>(GetEconomy().CalculatePlayerYieldGrossRate(player, YIELD_CULTURE).AsInt()));
    event.Add("GrossGoldRate", static_cast<std::int64_t>(GetEconomy().CalculatePlayerYieldGrossRate(player, YIELD_GOLD).AsInt()));
    event.Add("NetGoldRate", static_cast<std::int64_t>(GetEconomy().CalculatePlayerYieldNetRate(player, YIELD_GOLD).AsInt()));
    event.Add("FaithRate", static_cast<std::int64_t>(GetEconomy().CalculatePlayerYieldGrossRate(player, YIELD_FAITH).AsInt()));
    event.Add("TradeRoutesActive", static_cast<std::int64_t>(GetEconomy().CountOutgoingTradeRoutes(player)));
    event.Add("TradeRouteCapacity", static_cast<std::int64_t>(GetEconomy().GetOutgoingTradeRouteCapacity(player)));
    event.Add("EnvoysActive", static_cast<std::int64_t>(GetEconomy().CountEnvoysActive(player)));
    event.AddConfig("CurrentTurn", static_cast<std::int64_t>(game->GetCurrentGameTurn()));
    Telemetry::PublishEvent(event);
}

} // namespace GameCore::Analysis

namespace GameCore::Analysis {


} // namespace GameCore::Analysis

namespace GameCore::Analysis {
Manager::Manager() = default;
}
