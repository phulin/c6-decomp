#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Economy.h"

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

Manager::Manager() = default;
}

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21e1ac0
void Manager::UnsubscribeFromSignals() {
    if (auto* game = Context::Globals::EditGame())
        game->GetSignals().OnPlayerTurnStarted.Unsubscribe(m_onPlayerTurnStarted);
}

} // namespace GameCore::Analysis
