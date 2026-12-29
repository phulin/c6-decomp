#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::AI {

struct CitySettleSiteEvaluation {
    GameCore::PlotCoord Location;
    GameCore::FixedPoint Score;
    // XP2 declaration 0x21281e0
    CitySettleSiteEvaluation();
    // XP2 declaration 0x211edb0
    AutoVariableString toString() const;
    // XP2 declaration 0x212d7f0
    bool operator<(const GameCore::AI::CitySettleSiteEvaluation & other) const;
};

} // namespace GameCore::AI

class AutoVariableString;
class GameAttribute;
namespace GameCore::AI { struct CitySettleSiteEvaluation; }
namespace GameCore::AI { struct CitySiteEvaluation; }
namespace GameCore::AI { struct PlotEvaluation; }
namespace GameCore::AI { struct SettleScoreInformation; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI { class CityPlanner; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::CityPlanner &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::CityPlanner &);
}

namespace GameCore::AI {

class CityPlanner {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::CityPlanner &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::CityPlanner &);
    using CityEvaluation = ::Types::Vector<GameCore::AI::CitySiteEvaluation, ::Types::LinearAlloc::Default<1, 0> >;
    GameCore::Player::Instance * m_player;
    int m_expansionScore;
    int m_turnsSinceCityFounding;
    GameCore::AI::CityPlanner::CityEvaluation m_settlePreferences;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_wonderPreferences;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_districtPreferences;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_defaultCitySpecializationOffsets;
public:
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
    void InitializeCityPriorities(const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & yieldAdvantages, ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & yieldPreferences) const;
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
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & EditDistrictPreferences();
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
};

} // namespace GameCore::AI

#include "Reconstruction/inc/MSVC2012.hpp"

namespace GameCore::AI { struct CitySettleSiteEvaluation; }
namespace GameCore::AI { struct PlotEvaluation; }
namespace GameCore::AI { struct SettleScoreInformation; }
namespace GameCore::City { class Instance; }
namespace GameCore::Definition { class PseudoYield; }
namespace GameCore::Definition { class Yield; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetPseudoYieldDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetYieldDefinitions.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI { class GrandStrategic; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::GrandStrategic &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::GrandStrategic &);
}

namespace GameCore::AI {

class GrandStrategic {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::GrandStrategic &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::GrandStrategic &);
    FAutoArchiveClassContainer<GameCore::AI::GrandStrategic> m_syncArchive;
    GameCore::Player::Instance * m_pPlayer;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::GrandStrategic> m_priority;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_startTurnSignal;
    GameCore::Message::Handle m_offTurnSignal;
    FAutoVariable<::Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GrandStrategic> m_settleCities;
    FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic> m_cityPlanner;
    GameCore::AI::UnitProduction m_unitProduction;
    FAutoVariable<::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GrandStrategic> m_primaryRegions;
    FAutoVariable<::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GrandStrategic> m_expansionRegions;
    FAutoVariable<::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GrandStrategic> m_tertiaryRegions;
    FAutoVariable<bool, GameCore::AI::GrandStrategic> m_doneIslandCheck;
    FAutoVariable<bool, GameCore::AI::GrandStrategic> m_isOnIsland;
    FAutoVariable<bool, GameCore::AI::GrandStrategic> m_commemorateEra;
    FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic> m_victoryManager;
    FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic> m_yieldSensitivityBoost;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_favoredAgendas;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_favoredProjects;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_settlementValues;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_unitPriorityBoost;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_favoredCommemorations;
    GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void> m_pseudoYieldPriorityBoost;
    GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void> m_pseudoYieldAdjustments;
    GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> m_yieldSensitivity;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_yieldPriorityBoost;
    ::Types::Vector<::Types::pair<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> >, ::Types::LinearAlloc::Default<1, 0> > m_scenarioSpecificCommands;
    GameCore::Message::Handle m_cityConverted;
    GameCore::Message::Handle m_eraChanged;
    GameCore::Message::Handle m_populationChangedHandle;
    GameCore::Message::Handle m_playerYieldBonus;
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
    void CreateTertiaryRegions(const std::MSVC2012::unordered_set<unsigned int, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<unsigned int> > & knownRegions);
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
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & EditFavoredProjects();
    // XP2 declaration 0x29fbcc0
    int GetAgendaPreference(GameCore::AgendaTypes agenda) const;
    // XP2 declaration 0x210b410
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & EditFavoredAgendas();
    // XP2 declaration 0x2123ba0
    void GetBestSettleLocations(uint numSpots, GameCore::FixedPoint minScore, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & locations, ::Types::Vector<GameCore::AI::SettleScoreInformation, ::Types::LinearAlloc::Default<1, 0> > & scores) const;
    // XP2 declaration 0x210f2a0
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GetPseudoyieldPriorityBoosts();
    // XP2 declaration 0x2110130
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GetYieldPriorityBoosts();
    // XP2 declaration 0x2110eb0
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GetYieldSensitivities();
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GetFavoredCommemorations() const;
    // XP2 declaration 0x2112870
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & EditFavoredCommemorations();
    // XP2 declaration 0x210a6c0
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & EditSettlementValues();
    // XP2 declaration 0x2702e50
    const ::Types::Vector<::Types::pair<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> >, ::Types::LinearAlloc::Default<1, 0> > & GetScriptedUnitCommands() const;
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
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x211e180
    void Write(::Serialization::OStream & stream) const;
    // XP2 declaration 0x2123400
    bool AddPrimaryRegion(GameCore::IDType regionId);
};

inline CitySettleSiteEvaluation::CitySettleSiteEvaluation() : Score(-1) {}
}
namespace GameCore::AI {
inline bool CitySettleSiteEvaluation::operator<(const CitySettleSiteEvaluation& other) const {
    return Score > other.Score;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

inline int GameCore::AI::CityPlanner::GetExpansionScore() const {
    return m_expansionScore;
}
inline int GameCore::AI::CityPlanner::GetTurnsSinceLastCityFounding() const {
    return m_turnsSinceCityFounding;
}
namespace GameCore::AI {
inline GameCore::AI::BuildingPreference CityPlanner::GetDistrictPreference(GameCore::DistrictTypes district) const {
    if (m_districtPreferences[static_cast<std::uint64_t>(district)] > 0)
        return BuildingPreference::FAVORED;
    return static_cast<BuildingPreference>(m_districtPreferences[static_cast<std::uint64_t>(district)] >> 31);
}
}
namespace GameCore::AI {
inline GameCore::AI::BuildingPreference CityPlanner::GetWonderPreference(GameCore::BuildingTypes wonder) const {
    if (m_wonderPreferences[static_cast<std::uint64_t>(wonder)] > 0)
        return BuildingPreference::FAVORED;
    return static_cast<BuildingPreference>(m_wonderPreferences[static_cast<std::uint64_t>(wonder)] >> 31);
}
}
namespace GameCore::AI {
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CityPlanner::EditDistrictPreferences() {
    return m_districtPreferences;
}
}

namespace GameCore::AI {
inline CityPlanner::~CityPlanner() {
    Uninitialize();
}
}

namespace GameCore::AI {
inline void CityPlanner::SetBaseExpansionScore(int baseScore) {
    m_expansionScore = std::min(baseScore, m_expansionScore);
}
}

namespace GameCore::AI {
inline void CityPlanner::ChangeExpansionScore(int delta) {
    m_expansionScore = static_cast<int>(unsigned(m_expansionScore) + unsigned(delta));
}
}
inline GameCore::AI::CityPlanner::CityEvaluation & GameCore::AI::CityPlanner::GetSettlePreferences() { return m_settlePreferences; }

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe4760
inline GameCore::AI::UnitProduction & GrandStrategic::GetUnitProduction() {
    return m_unitProduction;
}

// Linux XP2 RVA 0x1fe3fc0
inline GameCore::AI::CityPlanner & GrandStrategic::GetCityPlanner() {
    return m_cityPlanner.edit();
}

// Linux XP2 RVA 0x210f2a0
inline ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetPseudoyieldPriorityBoosts() {
    return m_pseudoYieldPriorityBoost.edit();
}

// Linux XP2 RVA 0x2110eb0
inline ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetYieldSensitivities() {
    return m_yieldSensitivity.edit();
}

} // namespace GameCore::AI

namespace GameCore::AI {
inline bool GrandStrategic::IsProjectFavored(GameCore::ProjectTypes project) const {
    return m_favoredProjects[static_cast<std::int64_t>(project)] > 0;
}
}
namespace GameCore::AI {
inline int GrandStrategic::GetUnitPriorityBoost(GameCore::UnitTypes unit) const {
    return m_unitPriorityBoost[static_cast<std::int64_t>(unit)];
}
}
namespace GameCore::AI {
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::EditSettlementValues() {
    return m_settlementValues;
}
}
namespace GameCore::AI {
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::EditFavoredAgendas() {
    return m_favoredAgendas;
}
}
namespace GameCore::AI {
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::EditFavoredProjects() {
    return m_favoredProjects;
}
}
namespace GameCore::AI {
inline ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetYieldPriorityBoosts() {
    return m_yieldPriorityBoost;
}
}
namespace GameCore::AI {
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::EditFavoredCommemorations() {
    return m_favoredCommemorations;
}
}
namespace GameCore::AI {
inline int GrandStrategic::GetAgendaPreference(GameCore::AgendaTypes agenda) const {
    return m_favoredAgendas[static_cast<std::int64_t>(agenda)];
}
}
inline const GameCore::AI::CityPlanner & GameCore::AI::GrandStrategic::GetCityPlanner() const { return m_cityPlanner.get(); }
inline bool GameCore::AI::GrandStrategic::IsOnIsland() const { return m_isOnIsland.get(); }
inline const ::Types::Vector<::Types::pair<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> >, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::GrandStrategic::GetScriptedUnitCommands() const { return m_scenarioSpecificCommands; }

namespace GameCore::AI {

// Linux XP2 RVA 0x20def80
inline const GameCore::AI::UnitProduction & GrandStrategic::GetUnitProduction() const {
    return m_unitProduction;
}

// Linux XP2 RVA 0x213cd50
inline const GameCore::IdList& GrandStrategic::GetPrimaryRegions() const {
    return m_primaryRegions.get();
}

// Linux XP2 RVA 0x213cd60
inline const GameCore::IdList& GrandStrategic::GetSecondaryRegions() const {
    return m_expansionRegions.get();
}

// Linux XP2 RVA 0x213cd70
inline const GameCore::IdList& GrandStrategic::GetTertiaryRegions() const {
    return m_tertiaryRegions.get();
}

} // namespace GameCore::AI
