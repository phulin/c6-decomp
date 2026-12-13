#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::CityPlanner
namespace GameCore::AI {
class CityPlanner {
public:
    // XP2 declaration 0x212e920
    GameCore::AI::CityPlanner & operator=(const GameCore::AI::CityPlanner &);
    // XP2 declaration 0x211ee60
    CityPlanner();
    // XP2 declaration 0x211eee0
    ~CityPlanner();
    // XP2 declaration 0x211ea90
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x211ef30
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x211ef20
    void Uninitialize();
    // XP2 declaration 0x211f030
    void DoTurnActivate(int turnLimit, int settlementDecrement);
    // XP2 declaration 0x211f060
    void InitializeCityPriorities(const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & yieldAdvantages, Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & yieldPreferences) const;
private:
    using CityEvaluation = Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1, 0> >;
public:
    // XP2 declaration 0x211f220
    bool EvaluateSettleLocation(const GameCore::Map::Plot::Instance * plot, GameCore::AI::CitySettleSiteEvaluation & evaluation, GameCore::AI::PlotEvaluation & scratchpad) const;
    // XP2 declaration 0x2127bd0
    int GetExpansionScore() const;
    // XP2 declaration 0x21d6600
    int GetTurnsSinceLastCityFounding() const;
    // XP2 declaration 0x211fab0
    bool DesiresTradeUnit() const;
    // XP2 declaration 0x1fe2510
    GameCore::AI::BuildingPreference GetDistrictPreference(GameCore::DistrictTypes district) const;
    // XP2 declaration 0x1fe5030
    GameCore::AI::BuildingPreference GetWonderPreference(GameCore::BuildingTypes wonder) const;
    // XP2 declaration 0x21127e0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditDistrictPreferences();
    // XP2 declaration 0x21135a0
    GameCore::AI::CityPlanner::CityEvaluation & GetSettlePreferences();
    // XP2 declaration 0x211f6e0
    GameAttribute ScorePlot(const GameCore::AI::PlotEvaluation & plotEval, GameCore::AI::SettleScoreInformation * info) const;
    // XP2 declaration 0x211fdf0
    void ResetExpansionScore(int baseScore, int perCity);
    // XP2 declaration 0x2127bc0
    void SetBaseExpansionScore(int baseScore);
    // XP2 declaration 0x2127d70
    void ChangeExpansionScore(int delta);
    // XP2 declaration 0x211ecc0
    AutoVariableString toString() const;
private:
    GameCore::Player::Instance * m_player;  // offset 0x0
    int m_expansionScore;  // offset 0x8
    int m_turnsSinceCityFounding;  // offset 0xc
    GameCore::AI::CityPlanner::CityEvaluation m_settlePreferences;  // offset 0x10
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_wonderPreferences;  // offset 0x28
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_districtPreferences;  // offset 0x40
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_defaultCitySpecializationOffsets;  // offset 0x58
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CitySettleSiteEvaluation
namespace GameCore::AI {
struct CitySettleSiteEvaluation {
public:
    // XP2 declaration 0x212bfa0
    CitySettleSiteEvaluation(GameCore::AI::CitySettleSiteEvaluation &&);
    // XP2 declaration 0x212d0b0
    GameCore::AI::CitySettleSiteEvaluation & operator=(const GameCore::AI::CitySettleSiteEvaluation &);
    // XP2 declaration 0x212d800
    GameCore::AI::CitySettleSiteEvaluation & operator=(GameCore::AI::CitySettleSiteEvaluation &&);
    // XP2 declaration 0x2134520
    CitySettleSiteEvaluation(const GameCore::AI::CitySettleSiteEvaluation &);
    GameCore::PlotCoord Location;  // offset 0x0
    GameCore::FixedPoint Score;  // offset 0x8
    // XP2 declaration 0x21281e0
    CitySettleSiteEvaluation();
    // XP2 declaration 0x211edb0
    AutoVariableString toString() const;
    // XP2 declaration 0x212d7f0
    bool operator<(const GameCore::AI::CitySettleSiteEvaluation & other) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrandStrategic
namespace GameCore::AI {
class GrandStrategic {
public:
    // XP2 declaration 0x211fe30
    GrandStrategic();
    // XP2 declaration 0x21205d0
    ~GrandStrategic();
    // XP2 declaration 0x2120740
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2121260
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x21214c0
    void InitializePostLoad();
    // XP2 declaration 0x2121570
    void Uninitialize();
    // XP2 declaration 0x21232f0
    void OnFoundCity(const GameCore::City::Instance * city);
    // XP2 declaration 0x1fe4760
    GameCore::AI::UnitProduction & GetUnitProduction();
    // XP2 declaration 0x20def80
    const GameCore::AI::UnitProduction & GetUnitProduction() const;
    // XP2 declaration 0x21235f0
    bool IsDoneOffTurn() const;
    // XP2 declaration 0x1fe3fc0
    GameCore::AI::CityPlanner & GetCityPlanner();
    // XP2 declaration 0x21d65f0
    const GameCore::AI::CityPlanner & GetCityPlanner() const;
    // XP2 declaration 0x2122b50
    int GetBestSettleLocation(GameCore::PlotCoord & location, GameCore::PlotCoord excludeLocation) const;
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
    // XP2 declaration 0x213cd50
    const GameCore::IdList & GetPrimaryRegions() const;
    // XP2 declaration 0x213cd60
    const GameCore::IdList & GetSecondaryRegions() const;
    // XP2 declaration 0x213cd70
    const GameCore::IdList & GetTertiaryRegions() const;
    // XP2 declaration 0x2123b20
    void CreateTertiaryRegions(const std::MSVC2012::unordered_set<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > & knownRegions);
    // XP2 declaration 0x200dc10
    int GetUnitPriorityBoost(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x21de290
    bool IsOnIsland() const;
    // XP2 declaration 0x2121790
    bool IsPursuingStrategy(int iStrategyIndex) const;
    // XP2 declaration 0x21217a0
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x1fe2950
    bool IsProjectFavored(GameCore::ProjectTypes project) const;
    // XP2 declaration 0x210e3c0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredProjects();
    // XP2 declaration 0x29fbcc0
    int GetAgendaPreference(GameCore::AgendaTypes agenda) const;
    // XP2 declaration 0x210b410
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredAgendas();
    // XP2 declaration 0x2123ba0
    void GetBestSettleLocations(uint numSpots, GameCore::FixedPoint minScore, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & locations, Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1, 0> > & scores) const;
    // XP2 declaration 0x210f2a0
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetPseudoyieldPriorityBoosts();
    // XP2 declaration 0x2110130
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetYieldPriorityBoosts();
    // XP2 declaration 0x2110eb0
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetYieldSensitivities();
    // No separate body
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetFavoredCommemorations() const;
    // XP2 declaration 0x2112870
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredCommemorations();
    // XP2 declaration 0x210a6c0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditSettlementValues();
    // XP2 declaration 0x2702e50
    const Types::Vector<Types::pair<String::BasicT<String::BasicStringAlloc, ASCII>, String::BasicT<String::BasicStringAlloc, ASCII> >, Types::LinearAlloc::Default<1, 0> > & GetScriptedUnitCommands() const;
private:
    // XP2 declaration 0x2120ea0
    void InitializeSignals();
    // XP2 declaration 0x2121710
    bool BeginTurn(GameCore::AI::Control::ControlPriority priority);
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
    // XP2 declaration 0x2122c30
    void CommemorateEraChange();
    // XP2 declaration 0x21208b0
    void InitArchive();
    // XP2 declaration 0x211e2b0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x211e180
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x2123400
    bool AddPrimaryRegion(GameCore::IDType regionId);
    FAutoArchiveClassContainer<GameCore::AI::GrandStrategic> m_syncArchive;  // offset 0x0
    GameCore::Player::Instance * m_pPlayer;  // offset 0x98
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::GrandStrategic> m_priority;  // offset 0xa0
    GameCore::Message::Handle m_turnActivatedSignal;  // offset 0xb8
    GameCore::Message::Handle m_startTurnSignal;  // offset 0xc8
    GameCore::Message::Handle m_offTurnSignal;  // offset 0xd8
    FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GrandStrategic> m_settleCities;  // offset 0xe8
    FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic> m_cityPlanner;  // offset 0x110
    GameCore::AI::UnitProduction m_unitProduction;  // offset 0x190
    FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GrandStrategic> m_primaryRegions;  // offset 0x1c0
    FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GrandStrategic> m_expansionRegions;  // offset 0x1e8
    FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GrandStrategic> m_tertiaryRegions;  // offset 0x210
    FAutoVariable<bool, GameCore::AI::GrandStrategic> m_doneIslandCheck;  // offset 0x238
    FAutoVariable<bool, GameCore::AI::GrandStrategic> m_isOnIsland;  // offset 0x250
    FAutoVariable<bool, GameCore::AI::GrandStrategic> m_commemorateEra;  // offset 0x268
    FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic> m_victoryManager;  // offset 0x280
    FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic> m_yieldSensitivityBoost;  // offset 0x388
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_favoredAgendas;  // offset 0x3b8
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_favoredProjects;  // offset 0x3d0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_settlementValues;  // offset 0x3e8
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_unitPriorityBoost;  // offset 0x400
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_favoredCommemorations;  // offset 0x418
    GameCore::PseudoYieldIndexList<GameCore::FixedPoint> m_pseudoYieldPriorityBoost;  // offset 0x430
    GameCore::PseudoYieldIndexList<GameCore::FixedPoint> m_pseudoYieldAdjustments;  // offset 0x450
    GameCore::YieldIndexList<GameCore::FixedPoint> m_yieldSensitivity;  // offset 0x470
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > m_yieldPriorityBoost;  // offset 0x490
    Types::Vector<Types::pair<String::BasicT<String::BasicStringAlloc, ASCII>, String::BasicT<String::BasicStringAlloc, ASCII> >, Types::LinearAlloc::Default<1, 0> > m_scenarioSpecificCommands;  // offset 0x4a8
    GameCore::Message::Handle m_cityConverted;  // offset 0x4c0
    GameCore::Message::Handle m_eraChanged;  // offset 0x4d0
    GameCore::Message::Handle m_populationChangedHandle;  // offset 0x4e0
    GameCore::Message::Handle m_playerYieldBonus;  // offset 0x4f0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SiteEvaluators::(anonymous class in GrandStrategic.cpp:457)
namespace GameCore::AI::SiteEvaluators {
class (anonymous class in GrandStrategic.cpp:457) {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SiteEvaluators::(anonymous class in GrandStrategic.cpp:458)
namespace GameCore::AI::SiteEvaluators {
class (anonymous class in GrandStrategic.cpp:458) {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SiteEvaluators::(anonymous class in GrandStrategic.cpp:459)
namespace GameCore::AI::SiteEvaluators {
class (anonymous class in GrandStrategic.cpp:459) {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SiteEvaluators::(anonymous class in GrandStrategic.cpp:460)
namespace GameCore::AI::SiteEvaluators {
class (anonymous class in GrandStrategic.cpp:460) {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SiteEvaluators::(anonymous class in GrandStrategic.cpp:474)
namespace GameCore::AI::SiteEvaluators {
class (anonymous class in GrandStrategic.cpp:474) {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SiteEvaluators::(anonymous class in GrandStrategic.cpp:488)
namespace GameCore::AI::SiteEvaluators {
class (anonymous class in GrandStrategic.cpp:488) {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SiteEvaluators::(anonymous class in GrandStrategic.cpp:489)
namespace GameCore::AI::SiteEvaluators {
class (anonymous class in GrandStrategic.cpp:489) {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SiteEvaluators::(anonymous class in GrandStrategic.cpp:490)
namespace GameCore::AI::SiteEvaluators {
class (anonymous class in GrandStrategic.cpp:490) {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SiteEvaluators::(anonymous class in GrandStrategic.cpp:504)
namespace GameCore::AI::SiteEvaluators {
class (anonymous class in GrandStrategic.cpp:504) {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SiteEvaluators::(anonymous class in GrandStrategic.cpp:518)
namespace GameCore::AI::SiteEvaluators {
class (anonymous class in GrandStrategic.cpp:518) {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SiteEvaluators::(anonymous class in GrandStrategic.cpp:548)
namespace GameCore::AI::SiteEvaluators {
class (anonymous class in GrandStrategic.cpp:548) {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SiteEvaluators::(anonymous class in GrandStrategic.cpp:562)
namespace GameCore::AI::SiteEvaluators {
class (anonymous class in GrandStrategic.cpp:562) {
};
}
#endif // XP2 scaffold
