#pragma once

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/RegionEvaluator.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/CityPlanner.hpp"
#include "GameCore/AI/VictoryStrategy.hpp"
#include "GameCore/DefinitionIndexLists.hpp"
#include "GameCore/YieldIndexList.hpp"
#include "FixedPointT.hpp"
#include <list>
#include <string>
#include <utility>
#include <vector>

namespace Simulation::Regions {

// XP2 enumerates a single list, with contiguous runs for occupied hash buckets.
class KnownRegions {
public:
    KnownRegions() = default;
    KnownRegions(const KnownRegions&) = delete;
    KnownRegions& operator=(const KnownRegions&) = delete;
    void insert(unsigned int id);
    auto begin() const { return ids.begin(); }
    auto end() const { return ids.end(); }

private:
    std::list<unsigned int> ids;
    std::vector<decltype(ids)::iterator> heads{8, ids.end()};
};

} // namespace Simulation::Regions

namespace GameCore::AI {

template<>
struct RegionEvaluator<CitySettleSiteEvaluation, PlotEvaluation>
    : Platform::Job, RegionEvaluator<CitySettleSiteEvaluation, PlotEvaluation, Map::Plot::Instance> {
    using EvalFcn = Evaluate;
    using InitFcn = std::function<void(PlotEvaluation&)>;
    void Initialize(PlayerTypes owner, IDType id, EvalFcn evaluate, InitFcn initialize);
    void Execute(std::uint32_t threadId) override;
};

class GrandStrategic {
public:
    bool IsProjectFavored(GameCore::ProjectTypes project) const;
    GameCore::AI::CityPlanner & GetCityPlanner();
    GameCore::AI::UnitProduction & GetUnitProduction();
    int GetUnitPriorityBoost(GameCore::UnitTypes unit) const;
    const GameCore::AI::UnitProduction & GetUnitProduction() const;
    using SettlementValues = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    SettlementValues& EditSettlementValues();
    // XP2 declaration 0x210b410
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredAgendas();
    std::vector<int> & EditFavoredAgendas();
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredProjects();
    std::vector<int> & EditFavoredProjects();
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetPseudoyieldPriorityBoosts();
    std::vector<FixedPointT<8>> & GetPseudoyieldPriorityBoosts();
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>& GetYieldPriorityBoosts();
    // XP2 declaration 0x2110eb0
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetYieldSensitivities();
    std::vector<FixedPointT<8>> & GetYieldSensitivities();
    // XP2 declaration 0x2112870
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredCommemorations();
    std::vector<int> & EditFavoredCommemorations();
private:
    // XP2 declaration 0x211e180
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x211e2b0
    void Read(Serialization::IStream & stream);
public:
    GrandStrategic();
    void bind(Player::Instance& owner);
    bool boundTo(const Player::Instance& player) const { return m_pPlayer == &player; }
    VictoryStrategy& victoryStrategy() { return m_victoryManager.m_value; }
    auto& yieldSensitivityBoosts() { return m_yieldSensitivityBoost.m_value.edit(); }
    std::vector<FixedPointT<8>>& pseudoYieldAdjustments() { return m_pseudoYieldAdjustments.edit(); }
    std::vector<int>& unitPriorityBoosts() { return m_unitPriorityBoost; }
    ~GrandStrategic();
    // XP2 declaration 0x2120740
    void Initialize(GameCore::Player::Instance * pPlayer);
private:
    // XP2 declaration 0x21208b0
    void InitArchive();
    // XP2 declaration 0x2120ea0
    void InitializeSignals();
public:
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x21214c0
    void InitializePostLoad();
    // XP2 declaration 0x2121570
    void Uninitialize();
private:
    bool BeginTurn(GameCore::AI::Control::ControlPriority priority);
public:
    // XP2 declaration 0x2121790
    bool IsPursuingStrategy(int iStrategyIndex) const;
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    int GetBestSettleLocation(GameCore::PlotCoord & location, GameCore::PlotCoord excludeLocation) const;
private:
    // XP2 declaration 0x2122c30
    void CommemorateEraChange();
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x2123050
    void OnCityConverted(GameCore::City::Instance * city, GameCore::ReligionTypes from, GameCore::ReligionTypes to);
    // XP2 declaration 0x2123170
    void OnEraChanged(GameCore::EraTypes from, GameCore::EraTypes to);
    // XP2 declaration 0x2123270
    void OnPopulationChanged(const GameCore::City::Instance * city, int change);
    // XP2 declaration 0x21232e0
    GameCore::FixedPoint DesiredYieldBonus(GameCore::YieldTypes yield);
public:
    void OnFoundCity(const GameCore::City::Instance * city);
private:
    friend struct GrandStrategicTest;
    friend struct StrategicLifetimeTest;
    auto& settleEvaluators() { return m_settleCities.m_value; }
    friend struct CityManager;
    bool AddPrimaryRegion(GameCore::IDType regionId);
public:
    bool IsDoneOffTurn() const;
    int GetBestSettleLocationInArea(GameCore::PlotCoord & location, GameCore::IDType area) const;
    GameCore::FixedPoint GetSettleScoreFor(const GameCore::PlotCoord & location) const;
    FixedPointT<8> PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const;
    FixedPointT<8> YieldBonus(GameCore::YieldTypes yield) const;
    FixedPointT<8> GetPlayerDiscount() const;
    // DWARF: void CreateTertiaryRegions(const std::MSVC2012::unordered_set<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > & knownRegions);
    void CreateTertiaryRegions(const Simulation::Regions::KnownRegions& knownRegions);
    // XP2 declaration 0x2123ba0
    // DWARF: void GetBestSettleLocations(uint numSpots, GameCore::FixedPoint minScore, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & locations, Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1, 0> > & scores) const;
    void GetBestSettleLocations(unsigned int numSpots, GameCore::FixedPoint minScore, std::vector<int> & locations, std::vector<GameCore::AI::SettleScoreInformation> & scores) const;
    const GameCore::IdList & GetPrimaryRegions() const;
    const GameCore::IdList & GetSecondaryRegions() const;
    const GameCore::IdList & GetTertiaryRegions() const;
    const GameCore::AI::CityPlanner & GetCityPlanner() const;
    // XP2 declaration 0x21de290
    bool IsOnIsland() const;
    // XP2 declaration 0x2702e50
    // DWARF: const Types::Vector<Types::pair<String::BasicT<String::BasicStringAlloc, ASCII>, String::BasicT<String::BasicStringAlloc, ASCII> >, Types::LinearAlloc::Default<1, 0> > & GetScriptedUnitCommands() const;
    const std::vector<std::pair<std::string, std::string>> & GetScriptedUnitCommands() const;
    // XP2 declaration 0x29fbcc0
    int GetAgendaPreference(GameCore::AgendaTypes agenda) const;
private:
    ::FAutoArchiveClassContainer<GameCore::AI::GrandStrategic> m_syncArchive{*this, "AI::GrandStrategic"};  // 0x0
    GameCore::Player::Instance * m_pPlayer;  // 0x98
    ::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::GrandStrategic> m_priority;  // 0xa0
    GameCore::Message::Handle m_turnActivatedSignal;  // 0xb8
    GameCore::Message::Handle m_startTurnSignal;  // 0xc8
    GameCore::Message::Handle m_offTurnSignal;  // 0xd8
    using SettleEvaluator = RegionEvaluator<CitySettleSiteEvaluation, PlotEvaluation>;
    FAutoVariable<std::vector<SettleEvaluator>, GrandStrategic> m_settleCities;  // 0xe8
    FAutoVariable<CityPlanner, GrandStrategic> m_cityPlanner;  // 0x110
    UnitProduction m_unitProduction;  // 0x190
    FAutoVariable<GameCore::IdList, GameCore::AI::GrandStrategic> m_primaryRegions;  // 0x1c0
    FAutoVariable<GameCore::IdList, GameCore::AI::GrandStrategic> m_expansionRegions;  // 0x1e8
    FAutoVariable<GameCore::IdList, GameCore::AI::GrandStrategic> m_tertiaryRegions;  // 0x210
    ::FAutoVariable<bool, GameCore::AI::GrandStrategic> m_doneIslandCheck;  // 0x238
    ::FAutoVariable<bool, GameCore::AI::GrandStrategic> m_isOnIsland;  // 0x250
    ::FAutoVariable<bool, GameCore::AI::GrandStrategic> m_commemorateEra;  // 0x268
    FAutoVariable<VictoryStrategy, GrandStrategic> m_victoryManager;  // 0x280
    FAutoVariable<YieldIndexList<FixedPointT<8>>, GrandStrategic> m_yieldSensitivityBoost;  // 0x388
    std::vector<int> m_favoredAgendas;  // 0x3b8
    std::vector<int> m_favoredProjects;  // 0x3d0
    SettlementValues m_settlementValues;  // 0x3e8
    std::vector<int> m_unitPriorityBoost;  // 0x400
    std::vector<int> m_favoredCommemorations;  // 0x418
    GameCore::PseudoYieldIndexList<FixedPointT<8>> m_pseudoYieldPriorityBoost;  // 0x430
    GameCore::PseudoYieldIndexList<FixedPointT<8>> m_pseudoYieldAdjustments;  // 0x450
    GameCore::YieldIndexList<FixedPointT<8>> m_yieldSensitivity;  // 0x470
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>> m_yieldPriorityBoost;  // 0x490
    std::vector<std::pair<std::string, std::string>> m_scenarioSpecificCommands;  // 0x4a8
    GameCore::Message::Handle m_cityConverted;  // 0x4c0
    GameCore::Message::Handle m_eraChanged;  // 0x4d0
    GameCore::Message::Handle m_populationChangedHandle;  // 0x4e0
    GameCore::Message::Handle m_playerYieldBonus;  // 0x4f0
};

} // namespace GameCore::AI
