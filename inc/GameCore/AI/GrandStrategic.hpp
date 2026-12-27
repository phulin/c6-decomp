#pragma once

#include "Libraries.hpp"
#include "MSVC2012.hpp"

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

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/CityPlanner.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/OffTurnProcessingStatus.hpp"
#include "GameCore/AI/RegionEvaluator.hpp"
#include "GameCore/AI/ShouldContinueFunction.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/VictoryStrategy.hpp"
#include "GameCore/AgendaTypes.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetPseudoYieldDefinitions.hpp"
#include "GameCore/Definitions/GetYieldDefinitions.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "GameCore/PseudoYieldTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "Types/pair.hpp"
#include "uint.hpp"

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
    ~GrandStrategic() = default;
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

} // namespace GameCore::AI
