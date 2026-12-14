#pragma once

#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class GrandStrategic {
public:
    // XP2 declaration 0x1fe2950
    bool IsProjectFavored(GameCore::ProjectTypes project) const;
    // XP2 declaration 0x1fe3fc0
    GameCore::AI::CityPlanner & GetCityPlanner();
    // XP2 declaration 0x1fe4760
    GameCore::AI::UnitProduction & GetUnitProduction();
    // XP2 declaration 0x200dc10
    int GetUnitPriorityBoost(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x20def80
    const GameCore::AI::UnitProduction & GetUnitProduction() const;
    // XP2 declaration 0x210a6c0
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditSettlementValues();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & EditSettlementValues();
    // XP2 declaration 0x210b410
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredAgendas();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & EditFavoredAgendas();
    // XP2 declaration 0x210e3c0
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredProjects();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & EditFavoredProjects();
    // XP2 declaration 0x210f2a0
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetPseudoyieldPriorityBoosts();
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & GetPseudoyieldPriorityBoosts();
    // XP2 declaration 0x2110130
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetYieldPriorityBoosts();
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & GetYieldPriorityBoosts();
    // XP2 declaration 0x2110eb0
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetYieldSensitivities();
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & GetYieldSensitivities();
    // XP2 declaration 0x2112870
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredCommemorations();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & EditFavoredCommemorations();
private:
    // XP2 declaration 0x211e180
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x211e2b0
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x211fe30
    GrandStrategic();
    // XP2 declaration 0x21205d0
    ~GrandStrategic();
    // XP2 declaration 0x2120740
    void Initialize(GameCore::Player::Instance * pPlayer);
private:
    // XP2 declaration 0x21208b0
    void InitArchive();
    // XP2 declaration 0x2120ea0
    void InitializeSignals();
public:
    // XP2 declaration 0x2121260
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x21214c0
    void InitializePostLoad();
    // XP2 declaration 0x2121570
    void Uninitialize();
private:
    // XP2 declaration 0x2121710
    bool BeginTurn(GameCore::AI::Control::ControlPriority priority);
public:
    // XP2 declaration 0x2121790
    bool IsPursuingStrategy(int iStrategyIndex) const;
    // XP2 declaration 0x21217a0
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x2122b50
    int GetBestSettleLocation(GameCore::PlotCoord & location, GameCore::PlotCoord excludeLocation) const;
private:
    // XP2 declaration 0x2122c30
    void CommemorateEraChange();
    // XP2 declaration 0x2122f70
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
    // XP2 declaration 0x21232f0
    void OnFoundCity(const GameCore::City::Instance * city);
private:
    // XP2 declaration 0x2123400
    bool AddPrimaryRegion(GameCore::IDType regionId);
public:
    // XP2 declaration 0x21235f0
    bool IsDoneOffTurn() const;
    // XP2 declaration 0x2123670
    int GetBestSettleLocationInArea(GameCore::PlotCoord & location, GameCore::IDType area) const;
    // XP2 declaration 0x2123770
    GameCore::FixedPoint GetSettleScoreFor(const GameCore::PlotCoord & location) const;
    // XP2 declaration 0x2123840
    GameCore::FixedPoint PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const;
    // XP2 declaration 0x2123a00
    GameCore::FixedPoint YieldBonus(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2123af0
    GameCore::FixedPoint GetPlayerDiscount() const;
    // XP2 declaration 0x2123b20
    // DWARF: void CreateTertiaryRegions(const std::MSVC2012::unordered_set<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > & knownRegions);
    void CreateTertiaryRegions(const xp2::Type<"std::MSVC2012::unordered_set<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >"> & knownRegions);
    // XP2 declaration 0x2123ba0
    // DWARF: void GetBestSettleLocations(uint numSpots, GameCore::FixedPoint minScore, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & locations, Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1, 0> > & scores) const;
    void GetBestSettleLocations(unsigned int numSpots, GameCore::FixedPoint minScore, xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & locations, xp2::Type<"Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1, 0> >"> & scores) const;
    // XP2 declaration 0x213cd50
    const GameCore::IdList & GetPrimaryRegions() const;
    // XP2 declaration 0x213cd60
    const GameCore::IdList & GetSecondaryRegions() const;
    // XP2 declaration 0x213cd70
    const GameCore::IdList & GetTertiaryRegions() const;
    // XP2 declaration 0x21d65f0
    const GameCore::AI::CityPlanner & GetCityPlanner() const;
    // XP2 declaration 0x21de290
    bool IsOnIsland() const;
    // XP2 declaration 0x2702e50
    // DWARF: const Types::Vector<Types::pair<String::BasicT<String::BasicStringAlloc, ASCII>, String::BasicT<String::BasicStringAlloc, ASCII> >, Types::LinearAlloc::Default<1, 0> > & GetScriptedUnitCommands() const;
    const xp2::Type<"Types::Vector<Types::pair<String::BasicT<String::BasicStringAlloc, ASCII>, String::BasicT<String::BasicStringAlloc, ASCII> >, Types::LinearAlloc::Default<1, 0> >"> & GetScriptedUnitCommands() const;
    // XP2 declaration 0x29fbcc0
    int GetAgendaPreference(GameCore::AgendaTypes agenda) const;
private:
    ::c6::FAutoArchiveClassContainer<GameCore::AI::GrandStrategic> m_syncArchive{*this, "AI::GrandStrategic"};  // 0x0
    GameCore::Player::Instance * m_pPlayer;  // 0x98
    ::c6::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::GrandStrategic> m_priority;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_turnActivatedSignal;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_startTurnSignal;  // 0xc8
    xp2::Type<"GameCore::Message::Handle"> m_offTurnSignal;  // 0xd8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GrandStrategic>"> m_settleCities;  // 0xe8
    xp2::Type<"FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>"> m_cityPlanner;  // 0x110
    xp2::Type<"GameCore::AI::UnitProduction"> m_unitProduction;  // 0x190
    xp2::Type<"FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GrandStrategic>"> m_primaryRegions;  // 0x1c0
    xp2::Type<"FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GrandStrategic>"> m_expansionRegions;  // 0x1e8
    xp2::Type<"FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GrandStrategic>"> m_tertiaryRegions;  // 0x210
    ::c6::FAutoVariable<bool, GameCore::AI::GrandStrategic> m_doneIslandCheck;  // 0x238
    ::c6::FAutoVariable<bool, GameCore::AI::GrandStrategic> m_isOnIsland;  // 0x250
    ::c6::FAutoVariable<bool, GameCore::AI::GrandStrategic> m_commemorateEra;  // 0x268
    xp2::Type<"FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic>"> m_victoryManager;  // 0x280
    xp2::Type<"FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic>"> m_yieldSensitivityBoost;  // 0x388
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_favoredAgendas;  // 0x3b8
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_favoredProjects;  // 0x3d0
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_settlementValues;  // 0x3e8
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_unitPriorityBoost;  // 0x400
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_favoredCommemorations;  // 0x418
    xp2::Type<"GameCore::PseudoYieldIndexList<GameCore::FixedPoint>"> m_pseudoYieldPriorityBoost;  // 0x430
    xp2::Type<"GameCore::PseudoYieldIndexList<GameCore::FixedPoint>"> m_pseudoYieldAdjustments;  // 0x450
    xp2::Type<"GameCore::YieldIndexList<GameCore::FixedPoint>"> m_yieldSensitivity;  // 0x470
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_yieldPriorityBoost;  // 0x490
    xp2::Type<"Types::Vector<Types::pair<String::BasicT<String::BasicStringAlloc, ASCII>, String::BasicT<String::BasicStringAlloc, ASCII> >, Types::LinearAlloc::Default<1, 0> >"> m_scenarioSpecificCommands;  // 0x4a8
    xp2::Type<"GameCore::Message::Handle"> m_cityConverted;  // 0x4c0
    xp2::Type<"GameCore::Message::Handle"> m_eraChanged;  // 0x4d0
    xp2::Type<"GameCore::Message::Handle"> m_populationChangedHandle;  // 0x4e0
    xp2::Type<"GameCore::Message::Handle"> m_playerYieldBonus;  // 0x4f0
};

} // namespace GameCore::AI
