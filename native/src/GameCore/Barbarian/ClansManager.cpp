#include "GameCore/Barbarian/Manager.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263cdd0
TribeInstanceVector & Manager::EditTribes() {
    return m_tribes.edit();
}

} // namespace GameCore::Barbarian

#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/RegionEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/ParentPtr.inl"
#include "String/BasicT.inl"

// Linux XP2 RVA 0x2708f40
int GameCore::Barbarian::ClansManager::GetConversionPointThreshold() const {
    return m_iConversionPointThreshold;
}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x26376a0
void ClansManager::InitializeLogging() {
    ::String::Basic clanStatsHeader(
        "Turn, TribeIndex, TribeName, LocalFood, ConversionProgress, NumUnits, NumUniqueUnitClaims, "
        "RaidCount, HireCount, BribeCount, InciteCount, RansomCount");
    Context::Globals::GetLogging()->SetLogFileName(
        0xbd83c46cu, L"Barbarian_ClansMode_ClanStats.csv", 0, clanStatsHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0xbd83c46cu, true);

    ::String::Basic eventsHeader("Turn, TribeIndex, Event");
    Context::Globals::GetLogging()->SetLogFileName(
        0xcd7a5a71u, L"Barbarian_ClansMode_Events.csv", 0, eventsHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0xcd7a5a71u, true);
}

// Linux XP2 RVA 0x2636e20
ClansManager::ClansManager() = default;


// Linux XP2 RVA 0x2637890
bool ClansManager::IsActive() {
    return Game::Capabilities::Manager::Get().HasCapability(0x6e293fccu);
}

// Linux XP2 RVA 0x2637020
void ClansManager::Initialize(Manager * pkParent) {
    m_pBarbarianManager = ParentPtr<Manager>(pkParent);
    Reset();
    SubscribeToSignals();
    InitializeLogging();
}

// Linux XP2 RVA 0x26377a0
void ClansManager::Uninitialize() {
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x26377b0
void ClansManager::UnsubscribeFromSignals() {
    m_kOnTribeCreated.Unsubscribe();
    m_kOnTribeDestroyed.Unsubscribe();
    m_kOnTribeStoleTech.Unsubscribe();
    m_kOnTribeClaimedUniqueUnit.Unsubscribe();
    m_kOnTribeConvertedToCiv.Unsubscribe();
    m_kOnTribeRaided.Unsubscribe();
    m_kOnTribeHired.Unsubscribe();
    m_kOnTribeBribed.Unsubscribe();
    m_kOnTribeBribeExpired.Unsubscribe();
    m_kOnTribeRansomed.Unsubscribe();
    m_kOnTribeIncited.Unsubscribe();
    m_kOnGameTurnEnded.Unsubscribe();
    m_kOnCityBuilt.Unsubscribe();
}

// Linux XP2 RVA 0x2639bb0
int ClansManager::GetUniqueUnitClaimTribe(UnitTypes eUnitType) const {
    if (int(eUnitType) != -1)
        for (const auto& claim : m_aUniqueUnitClaims)
            if (claim.m_eUnitType == eUnitType) return claim.m_iTribeIndex;
    return -1;
}

// Linux XP2 RVA 0x2639f60
bool ClansManager::IsClanExcludeUnitType(UnitTypes eUnitType) const {
    if (int(eUnitType) == -1) return true;
    const auto* unit = Definitions::GetUnitDefinitions().At(uint(eUnitType));
    const auto* property = unit->FindProperty(0x850b3362u);
    return property && bool(*property);
}

// Linux XP2 RVA 0x2638d60
int ClansManager::GetTribePriorityForPlot(BarbarianTribeTypes eTribeType, Map::Plot::Instance * pkPlot) const {
    if (int(eTribeType) == -1 || !pkPlot) return 0;
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(uint(eTribeType));
    if (!tribe) return 0;
    Context::Globals::GetMap();
    const bool coastal = pkPlot->IsCoastalLand(-1);
    if (tribe->IsIsCoastal() && !coastal) return 0;
    int priority = 0;
    bool noConditions = true;
    for (auto* set : Definitions::GetBarbarianTribe_MapConditionSetDefinitions()) {
        if (set->GetTribeTypeHash() != tribe->GetTypeHash()) continue;
        noConditions = false;
        if (TestBarbarianTribeMapCondition(set, pkPlot) && set->GetPriority() > priority)
            priority = set->GetPriority();
    }
    if (noConditions) priority = 1;
    return coastal && tribe->IsIsCoastal() ? int(unsigned(priority) * 3u) : priority;
}

} // namespace GameCore::Barbarian
