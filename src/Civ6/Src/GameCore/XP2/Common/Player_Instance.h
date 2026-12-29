#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player { class StartingValues; }
namespace Serialization {
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Instance &);
}

namespace GameCore::Player {

class StartingValues {
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Instance &);
    GameCore::PlotCoord m_kLocation;
public:
    // XP2 declaration 0x2b2c810
    void SetLocation(GameCore::Player::Instance & kParent, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2103f10
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x2b2c8e0
    void Initialize();
    // XP2 declaration 0x2b2c8f0
    void Uninitialize();
};

struct InitializationParameters {
    GameCore::PlayerTypes m_ePlayer;
    GameCore::HandicapTypes m_eHandicap;
    bool m_bAlive;
    bool m_bIsScratch;
    bool m_bIsObserver;
    bool m_bIsCandidate;
    bool m_bSerialization;
    // XP2 declaration 0x263d8b0
    InitializationParameters();
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct ChopFeatureBehavior {
    GameCore::FeatureTypes m_eFeatureType;
    bool m_bBan;
    GameCore::YieldTypes m_eYield;
    int m_iAmount;
    // XP2 declaration 0x2b35a90
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Player { struct ChopFeatureBehavior; }

namespace GameCore::Player {

using ChopFeatureBehaviorList = eastl::vector<GameCore::Player::ChopFeatureBehavior, eastl::allocator>;

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct AdditionalPillaging {
    GameCore::PlunderTypes m_ePlunderType;
    GameCore::ImprovementTypes m_eImprovementType;
    GameCore::DistrictTypes m_eDistrictType;
    int m_iAmount;
    // XP2 declaration 0x2b35af0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Player { struct AdditionalPillaging; }

namespace GameCore::Player {

using AdditionalPillagingList = eastl::vector<GameCore::Player::AdditionalPillaging, eastl::allocator>;

} // namespace GameCore::Player

namespace GameCore::Player { class ComponentID; }

namespace GameCore::Player {

using PlayerID = GameCore::Player::ComponentID;

} // namespace GameCore::Player

namespace Data { class TypedVariant; }

namespace GameCore::Player {

using PropertyValue = ::Data::TypedVariant;

} // namespace GameCore::Player

#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"

namespace GameCore::Player {

using PropertyKey = ::Data::VariantKey;

} // namespace GameCore::Player

namespace GameCore::Exports { class Player; }

namespace GameCore::AI::BehaviorTree { class Manager; }
namespace GameCore::AI { class CityManager; }
namespace GameCore::AI::Control { class Manager; }
namespace GameCore::AI { class CultureAi; }
namespace GameCore::AI { class Diplomatic; }
namespace GameCore::AI { class Economic; }
namespace GameCore::AI { class Espionage; }
namespace GameCore::AI { class GrandStrategic; }
namespace GameCore::AI { class Homeland; }
namespace GameCore::AI { class InfluenceMap; }
namespace GameCore::AI { class Military; }
namespace GameCore::AI::Planning { class Manager; }
namespace GameCore::AI { class Religious; }
namespace GameCore::AI { class Research; }
namespace GameCore::AI { class Tactical; }
namespace GameCore::AI { class Targets; }
namespace GameCore::Barbarian { class ClansManager; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::City { class Instance; }
namespace GameCore::Configuration::Player { class Instance; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Project; }
namespace GameCore::District { class Instance; }
namespace GameCore::Game { class Initializer; }
namespace GameCore::Map::Player::Visibility { class Instance; }
namespace GameCore::Player { class Cities; }
namespace GameCore::Player { class CulturalIdentity; }
namespace GameCore::Player { class Culture; }
namespace GameCore::Player { class Diplomacy; }
namespace GameCore::Player { class Districts; }
namespace GameCore::Player { class Eras; }
namespace GameCore::Player { class Espionage; }
namespace GameCore::Player { class EventManager; }
namespace GameCore::Player { class Formations; }
namespace GameCore::Player { class Goody_Hut; }
namespace GameCore::Player { class GreatPeoplePoints; }
namespace GameCore::Player { class Heroes; }
namespace GameCore::Player { class Improvements; }
namespace GameCore::Player { class Influence; }
namespace GameCore::Player { struct InitializationParameters; }
namespace GameCore::Player { class Manager; }
namespace GameCore::Player { class NameManager; }
namespace GameCore::Player { class Processor; }
namespace GameCore::Player { class Quests; }
namespace GameCore::Player { class Religion; }
namespace GameCore::Player { class Resources; }
namespace GameCore::Player { class Scoring; }
namespace GameCore::Player { class Signals; }
namespace GameCore::Player { class Stats; }
namespace GameCore::Player { class Techs; }
namespace GameCore::Player { class Trade; }
namespace GameCore::Player { class Treasury; }
namespace GameCore::Player { class TurnManager; }
namespace GameCore::Player { class Units; }
namespace GameCore::Player { class WMDs; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetProjectDefinitions.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Player { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Instance &);
}

namespace GameCore::Player {

class Instance : public GameCore::Player::IInstance {
    friend class ::GameCore::Exports::Player;
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Instance &);
    friend class GameCore::Cache::Player::Instance;
    friend class GameCore::Barbarian::ClansManager;
    friend class GameCore::Game::Initializer;
    friend class Processor;
    friend class Manager;
protected:
    FAutoArchiveClassContainer<GameCore::Player::Instance> m_syncArchive;
    FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Instance> m_id;
    FAutoVariable<int, GameCore::Player::Instance> m_iModifiedTiles;
    FAutoVariable<int, GameCore::Player::Instance> m_iScore;
    FAutoVariable<int, GameCore::Player::Units> m_iModifiedPillageDistrict;
    FAutoVariable<int, GameCore::Player::Units> m_iModifiedPillageImprovement;
    FAutoVariable<int, GameCore::Player::Instance> m_iUnitModifiedDistrictPercent;
    FAutoVariable<int, GameCore::Player::Instance> m_iUnitModifiedProjectPercent;
    FAutoVariable<int, GameCore::Player::Instance> m_iUnitModifiedWonderPercent;
    FAutoVariable<int, GameCore::Player::Instance> m_iModifiedScoringScenario1;
    FAutoVariable<int, GameCore::Player::Instance> m_iModifiedScoringScenario2;
    FAutoVariable<int, GameCore::Player::Instance> m_iModifiedScoringScenario3;
    FAutoVariable<int, GameCore::Player::Instance> m_iModifiedLevyTokens;
    FAutoVariable<int, GameCore::Player::Instance> m_iGoldenAgeAddTradeRoute;
    FAutoVariable<int, GameCore::Player::Instance> m_iFoundForeignContinentCityAddTradeRoute;
    FAutoVariable<int, GameCore::Player::Instance> m_iIgnoreStrategicResourceLevied;
    FAutoVariable<int, GameCore::Player::Instance> m_iHealingFromDispersal;
    FAutoVariable<bool, GameCore::Player::Instance> m_bIsAlive;
    FAutoVariable<bool, GameCore::Player::Instance> m_bWasEverAlive;
    FAutoVariable<bool, GameCore::Player::Instance> m_bIsTurnActive;
    FAutoVariable<bool, GameCore::Player::Instance> m_bDynamicTurnsSimultaneousMode;
    FAutoVariable<bool, GameCore::Player::Instance> m_bCircumnavigatedWorld;
    FAutoVariable<GameCore::HandicapTypes, GameCore::Player::Instance> m_eHandicap;
    FAutoVariable<GameCore::DistrictTypes, GameCore::Player::Instance> m_eMoveCapitalDistrict;
    FAutoVariable<GameCore::ProjectTypes, GameCore::Player::Instance> m_eMoveCapitalProject;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance> m_abUnitsEncountered;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance> m_abRevealedFeatures;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance> m_abRevealedContinents;
    FAutoVariable<::Types::Vector<GameCore::ImprovementTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance> m_aAllowedImprovements;
    FAutoVariable<GameCore::IndexList<GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void>, GameCore::Player::Instance> m_goodyHutReplacements;
    FAutoVariable<::Types::Vector<GameCore::RandomEventTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance> m_aRandomEventsAvoided;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance> m_aTerrainWorkImpassable;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance> m_aRandomEventNoUnitDamage;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance> m_aRandomEventModifiedDamageOpposingPlayer;
    FAutoVariable<::Types::Vector<GameCore::AgendaTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance> m_aPlayerAgendas;
    FAutoVariable<::Types::Vector<GameCore::DiplomaticVisibilityTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance> m_aAgendaVisibilities;
    FAutoVariable<::Types::Vector<GameCore::UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance> m_aFoundForeignContinentCityAddUnitClass;
    FAutoVariable<::Types::Vector<GameCore::DistrictTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance> m_aDistrictAddNavalUnit;
    FAutoVariable<::Data::TypedVariantMap, GameCore::Player::Instance> m_kProperties;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void>, GameCore::Player::Instance> m_viSpecialAllowedProjects;
    FAutoVariable<eastl::vector<GameCore::Player::ChopFeatureBehavior, eastl::allocator>, GameCore::Player::Instance> m_aChopBehaviors;
    FAutoVariable<eastl::vector<GameCore::Player::AdditionalPillaging, eastl::allocator>, GameCore::Player::Instance> m_aPillageAdditionals;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance> m_aCO2GenerationReductions;
    FAutoVariable<bool, GameCore::Player::Instance> m_bMilitaryCombatAdjacency;
    GameCore::AI::CityManager * m_pkCityAIManager;
    GameCore::AI::CultureAi * m_pkCultureAi;
    GameCore::AI::Diplomatic * m_pkDiplomaticAi;
    GameCore::AI::Economic * m_pkEconomicAI;
    GameCore::AI::GrandStrategic * m_pkGrandStrategicAI;
    GameCore::AI::Homeland * m_pkHomelandAI;
    GameCore::AI::Military * m_pkMilitaryAI;
    GameCore::AI::Research * m_pkResearchAI;
    GameCore::AI::Tactical * m_pkTacticalAI;
    GameCore::AI::Targets * m_pkTargetingAI;
    GameCore::AI::Planning::Manager * m_pkUnitPlanningManager;
    GameCore::AI::BehaviorTree::Manager * m_pkBehaviorMonitor;
    GameCore::AI::Control::Manager * m_pkAiControlManager;
    GameCore::AI::InfluenceMap * m_pkInfluenceMap;
    GameCore::Player::Trade * m_pkTrade;
    GameCore::Player::Units * m_pkUnits;
    GameCore::Player::Cities * m_pkCities;
    GameCore::Player::NameManager * m_pkNameManager;
    GameCore::Player::Diplomacy * m_pkDiplomacy;
    GameCore::Player::Districts * m_pkDistricts;
    GameCore::Player::Culture * m_pkCulture;
    GameCore::Player::Espionage * m_pkEspionage;
    GameCore::Player::Resources * m_pkResources;
    GameCore::Player::Scoring * m_pkScoring;
    GameCore::Player::Stats * m_pkStats;
    GameCore::Player::Techs * m_pkTechs;
    GameCore::Player::Religion * m_pkReligion;
    GameCore::Player::Formations * m_pkFormations;
    GameCore::Player::Goody_Hut * m_pkGoodyHut;
    GameCore::Player::Eras * m_pkEras;
    GameCore::Player::GreatPeoplePoints * m_pkGreatPeoplePoints;
    GameCore::Player::Influence * m_pkInfluence;
    GameCore::Player::Quests * m_pkQuests;
    GameCore::Player::WMDs * m_pkWMDs;
    GameCore::Player::Improvements * m_pkImprovements;
    GameCore::Player::Heroes * m_pkHeroes;
    GameCore::Player::CulturalIdentity * m_pkCulturalIdentity;
    GameCore::Player::StartingValues m_kStartingValues;
    GameCore::Player::Treasury * m_pkTreasury;
    GameCore::Player::TurnManager * m_pkTurnManager;
    GameCore::Player::EventManager * m_pkEventManager;
    std::unique_ptr<GameCore::Player::Signals, std::default_delete<GameCore::Player::Signals> > m_pkPlayerSignals;
    GameCore::EndTurnBlockingTypes m_eEndTurnBlockingType;
    GameCore::Message::Handle m_kCityDestroyedHandle;
    GameCore::Message::Handle m_kCityLiberatedHandle;
    GameCore::Message::Handle m_kCityLoyaltyChangedHandle;
    GameCore::Message::Handle m_kPlayerDefeatedHandle;
    GameCore::Message::Handle m_kPlayerLevyMilitaryHandle;
    GameCore::Message::Handle m_kPlayerGoldenAgeChangedHandle;
    GameCore::Message::Handle m_kCityFoundedNewContinentHandle;
    GameCore::Message::Handle m_kDistrictConstructedHandle;
    GameCore::Message::Handle m_kGreatPersonCreatedHandle;
    bool m_bIsScratch;
    bool m_bIsObserver;
    bool m_Initialized;
    bool m_bInUse;
    GameEffects::ModifierObjectReference m_ModifierObject;
public:
    // XP2 declaration 0x2b2c900
    Instance(GameCore::PlayerTypes eID);
    Instance(const GameCore::Player::Instance &);
    Instance(GameCore::Player::Instance &&);
    // XP2 declaration 0x2b2e9f0
    // XP2 declaration 0x2b2f4a0
    virtual ~Instance();
    // XP2 declaration 0x1fcc140
    GameCore::PlayerTypes GetID() const;
    // XP2 declaration 0x2cd3630
    GameCore::Player::PlayerID GetComponentID() const;
    // XP2 declaration 0x2b31a90
    const char * GetName() const;
    // XP2 declaration 0x2b31ab0
    const char * GetCivilizationDescription() const;
    // XP2 declaration 0x2b31ad0
    const char * GetCivilizationAdjective() const;
    // XP2 declaration 0x2b304c0
    GameCore::CivilizationTypes GetCivilizationType() const;
    // XP2 declaration 0x2b31af0
    GameCore::TeamTypes GetTeam() const;
    // XP2 declaration 0x2b31530
    bool IsHuman() const;
    // XP2 declaration 0x2b31550
    bool IsAI() const;
    // XP2 declaration 0x2b31580
    GameCore::PlayerControlTypes GetControlType() const;
    // XP2 declaration 0x2b31590
    bool IsBarbarian() const;
    // XP2 declaration 0x2b315b0
    bool IsFreeCities() const;
    // XP2 declaration 0x2b315c0
    bool IsMajor() const;
    // XP2 declaration 0x2b315d0
    bool IsMinor() const;
    // XP2 declaration 0x2b315a0
    GameCore::CivilizationLevelTypes GetLevel() const;
    // XP2 declaration 0x2b31610
    GameCore::MinorCivBonusTypes GetMinorCivBonus() const;
    // XP2 declaration 0x2b30480
    bool IsInitialized() const;
    bool IsInUse() const;
    // XP2 declaration 0x2b30490
    bool IsValid() const;
    // XP2 declaration 0x2b304e0
    void SetAlive(bool bIsAlive);
    // XP2 declaration 0x2003cb0
    bool IsAlive() const;
    // XP2 declaration 0x2103ff0
    bool WasEverAlive() const;
    // XP2 declaration 0x2020890
    bool IsParticipant() const;
    // XP2 declaration 0x21e3b40
    bool IsScratch() const;
    // XP2 declaration 0x21e3b30
    bool IsObserver() const;
    // XP2 declaration 0x2b315e0
    const GameCore::Configuration::Player::Instance & GetConfiguration() const;
    // XP2 declaration 0x2021030
    bool IsTurnActive() const;
    // XP2 declaration 0x2b316e0
    bool IsTurnActiveComplete() const;
    // XP2 declaration 0x2b31700
    bool CanUnreadyTurn() const;
    // XP2 declaration 0x2b316a0
    bool IsSimultaneousTurns() const;
    // XP2 declaration 0x2b31740
    bool IsAtWarWith(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b31760
    int GetScore() const;
    // XP2 declaration 0x2b31770
    GameCore::EraTypes GetEra() const;
    // XP2 declaration 0x1fcc600
    GameCore::HandicapTypes GetHandicap() const;
    // XP2 declaration 0x2103f00
    const GameCore::Player::StartingValues & GetStartingValues();
    // XP2 declaration 0x263d8d0
    GameCore::Player::StartingValues & EditStartingValues();
    // XP2 declaration 0x2b31780
    bool IsAgendaAllowed(GameCore::AgendaTypes agenda) const;
    // XP2 declaration 0x2b318a0
    bool AddAgenda(GameCore::AgendaTypes agenda, GameCore::DiplomaticVisibilityTypes visibility);
    // XP2 declaration 0x21de240
    const ::Types::Vector<GameCore::AgendaTypes, ::Types::LinearAlloc::Default<1, 0> > & GetAgendas() const;
    // XP2 declaration 0x2b31a00
    GameCore::DiplomaticVisibilityTypes GetVisibilityForAgenda(GameCore::AgendaTypes agenda) const;
    // XP2 declaration 0x2b31b00
    void GrantYield(GameCore::YieldTypes eYield, GameCore::FixedPoint xAmount);
    // XP2 declaration 0x2b31be0
    GameCore::FixedPoint GetYieldRate(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b31c90
    void ChangeYieldRate(GameCore::YieldTypes eYield, int iAmount);
    // XP2 declaration 0x2b31280
    GameCore::ContinentTypes GetCapitalContinent() const;
    // XP2 declaration 0x20a8cb0
    GameCore::Player::Cities & EditCities();
    // XP2 declaration 0x1fccc20
    const GameCore::Player::Cities & GetCities() const;
    // XP2 declaration 0x2974bb0
    GameCore::Player::NameManager & EditNameManager();
    // XP2 declaration 0x27a30a0
    const GameCore::Player::NameManager & GetNameManager() const;
    // XP2 declaration 0x206da80
    GameCore::Player::Diplomacy & EditDiplomacy();
    // XP2 declaration 0x1fe5670
    const GameCore::Player::Diplomacy & GetDiplomacy() const;
    // XP2 declaration 0x24243d0
    GameCore::Player::Districts & EditDistricts();
    // XP2 declaration 0x1fcccd0
    const GameCore::Player::Districts & GetDistricts() const;
    // XP2 declaration 0x2037910
    GameCore::Player::Culture & EditCulture();
    // XP2 declaration 0x1fe28b0
    const GameCore::Player::Culture & GetCulture() const;
    // XP2 declaration 0x24215d0
    GameCore::Player::Espionage & EditEspionage();
    // XP2 declaration 0x206f260
    const GameCore::Player::Espionage & GetEspionage() const;
    // XP2 declaration 0x241f780
    GameCore::Player::Religion & EditReligion();
    // XP2 declaration 0x1fe51f0
    const GameCore::Player::Religion & GetReligion() const;
    // XP2 declaration 0x2421650
    GameCore::Player::Resources & EditResources();
    // XP2 declaration 0x1fcd190
    const GameCore::Player::Resources & GetResources() const;
    // XP2 declaration 0x2907230
    GameCore::Player::Scoring & EditScoring();
    // XP2 declaration 0x2427bd0
    const GameCore::Player::Scoring & GetScoring() const;
    // XP2 declaration 0x2423e20
    GameCore::Player::Stats & EditStats();
    // XP2 declaration 0x1fe27b0
    const GameCore::Player::Stats & GetStats() const;
    // XP2 declaration 0x2189e70
    GameCore::Player::Techs & EditTechs();
    // XP2 declaration 0x1fcd110
    const GameCore::Player::Techs & GetTechs() const;
    // XP2 declaration 0x24212e0
    GameCore::Player::Treasury & EditTreasury();
    // XP2 declaration 0x206f340
    const GameCore::Player::Treasury & GetTreasury() const;
    // XP2 declaration 0x299e450
    GameCore::Player::TurnManager & EditTurnManager();
    // XP2 declaration 0x1fe4d90
    GameCore::Player::Units & EditUnits();
    // XP2 declaration 0x1fccc70
    const GameCore::Player::Units & GetUnits() const;
    // XP2 declaration 0x26b0d20
    GameCore::Player::Formations & EditFormations();
    // XP2 declaration 0x27ffd10
    const GameCore::Player::Formations & GetFormations() const;
    // XP2 declaration 0x263d320
    GameCore::Player::Goody_Hut & EditGoodyHut();
    // XP2 declaration 0x2b502f0
    const GameCore::Player::Goody_Hut & GetGoodyHut() const;
    // XP2 declaration 0x263d8e0
    GameCore::Player::Eras & EditEras();
    // XP2 declaration 0x2036930
    const GameCore::Player::Eras & GetEras() const;
    // XP2 declaration 0x24204c0
    GameCore::Player::Trade & EditTrade();
    // XP2 declaration 0x1fcd0f0
    const GameCore::Player::Trade & GetTrade() const;
    // XP2 declaration 0x2421350
    GameCore::Player::GreatPeoplePoints & EditGreatPeoplePoints();
    // XP2 declaration 0x20a1090
    const GameCore::Player::GreatPeoplePoints & GetGreatPeoplePoints() const;
    // XP2 declaration 0x208ec80
    GameCore::Player::Influence & EditInfluence();
    // XP2 declaration 0x208ec20
    const GameCore::Player::Influence & GetInfluence() const;
    // XP2 declaration 0x2b34bc0
    GameCore::Player::Quests & EditQuests();
    // XP2 declaration 0x2b50300
    const GameCore::Player::Quests & GetQuests() const;
    // XP2 declaration 0x2428ac0
    GameCore::Player::CulturalIdentity & EditCulturalIdentity();
    // XP2 declaration 0x27e3600
    const GameCore::Player::CulturalIdentity & GetCulturalIdentity() const;
    // XP2 declaration 0x2421bf0
    void EditUnitModifiedDistrictPercent(int iChange);
    // XP2 declaration 0x26d4560
    int GetUnitModifiedDistrictPercent() const;
    // XP2 declaration 0x2428e10
    void EditUnitModifiedProjectPercent(int iChange);
    // XP2 declaration 0x2d8f8d0
    int GetUnitModifiedProjectPercent() const;
    // XP2 declaration 0x2421c40
    void EditUnitModifiedWonderPercent(int iChange);
    // XP2 declaration 0x26d4550
    int GetUnitModifiedWonderPercent() const;
    // XP2 declaration 0x2421ef0
    GameCore::Player::WMDs & EditWMDs();
    // XP2 declaration 0x208ea40
    const GameCore::Player::WMDs & GetWMDs() const;
    // XP2 declaration 0x2b34bd0
    GameCore::Player::Improvements & EditImprovements();
    // XP2 declaration 0x20e0980
    const GameCore::Player::Improvements & GetImprovements() const;
    // XP2 declaration 0x24245b0
    GameCore::Player::Heroes & EditHeroes();
    // XP2 declaration 0x265a690
    const GameCore::Player::Heroes & GetHeroes() const;
    // XP2 declaration 0x24215a0
    void ChangeNumberOfModifiedCityTiles(int iModifier);
    // XP2 declaration 0x2882d20
    int GetNumberOfModifiedCityTiles() const;
    // XP2 declaration 0x2b31d70
    bool HasFoundAnyNewContinent() const;
    // XP2 declaration 0x2b31dd0
    bool HasFoundContinent(GameCore::ContinentTypes eContinentType) const;
    // XP2 declaration 0x2b31e10
    void SetHasFoundContinent(GameCore::ContinentTypes eContinentType, bool bRevealed);
    // XP2 declaration 0x2b31e60
    bool GetRevealedFeature(GameCore::FeatureTypes eFeatureType) const;
    // XP2 declaration 0x2b31ea0
    void SetRevealedFeature(GameCore::FeatureTypes eFeatureType, bool bRevealed);
    // XP2 declaration 0x242d2b0
    bool HasCircumnavigatedWorld() const;
    // XP2 declaration 0x2bc5860
    void SetHasCircumnavigatedWorld(bool bValue);
    // XP2 declaration 0x2cd60b0
    void ChangeScoringScenario1(int iDelta);
    // XP2 declaration 0x2cd60d0
    void ChangeScoringScenario2(int iDelta);
    // XP2 declaration 0x2cd60f0
    void ChangeScoringScenario3(int iDelta);
    // XP2 declaration 0x2b7c690
    int GetScoringScenario1() const;
    // XP2 declaration 0x2b7c6b0
    int GetScoringScenario2() const;
    // XP2 declaration 0x2b7c6d0
    int GetScoringScenario3() const;
    // XP2 declaration 0x2429020
    void ChangePillageDistrictModifiers(int iChange);
    // XP2 declaration 0x28e0b60
    int GetPillageDistrictModifiers() const;
    // XP2 declaration 0x2429050
    void ChangePillageImprovementModifiers(int iChange);
    // XP2 declaration 0x28e0b70
    int GetPillageImprovementModifiers() const;
    // XP2 declaration 0x1fd02a0
    GameCore::Player::Signals & GetSignals();
    // XP2 declaration 0x2b34bb0
    GameCore::Player::EventManager & EditEvents();
    GameCore::Player::EventManager & GetEvents();
    // XP2 declaration 0x2b31ef0
    const GameCore::Map::Player::Visibility::Instance & GetVisibility() const;
    // XP2 declaration 0x2b31f00
    GameCore::Map::Player::Visibility::Instance & EditVisibility();
    // XP2 declaration 0x2421a10
    const ::Data::TypedVariantMap & GetDynamicProperties() const;
    // XP2 declaration 0x2421870
    ::Data::TypedVariantMap & EditDynamicProperties();
    // XP2 declaration 0x2b32be0
    void InitializePostLoad();
    // XP2 declaration 0x2b312f0
    bool RestoreVisualState();
    // XP2 declaration 0x2b31410
    bool RestoreVisibility();
    // XP2 declaration 0x2b31f30
    bool HasEncountered(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2b31f50
    void SetHasEncountered(GameCore::UnitTypes eUnit, bool bNewValue);
    // XP2 declaration 0x2b32e10
    int GetFavor() const;
    // XP2 declaration 0x2b31f80
    void AddSpecialAllowedImprovement(GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x2b31fa0
    void RemoveSpecialAllowedImprovement(GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x2b32080
    bool GetSpecialAllowedImprovement(GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x263d2f0
    GameCore::ImprovementTypes GetModifiedGoody(GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x24213e0
    void RemoveModifiedGoody(GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x24213b0
    void SetModifiedGoody(GameCore::ImprovementTypes eBaseImprovement, GameCore::ImprovementTypes eGoodyHutImprovement);
    // XP2 declaration 0x2b320e0
    void AddSpecialAllowedProject(GameCore::ProjectTypes eImprovement);
    // XP2 declaration 0x2b32110
    void RemoveSpecialAllowedProject(GameCore::ProjectTypes eImprovement);
    // XP2 declaration 0x2b321f0
    bool GetSpecialAllowedProject(GameCore::ProjectTypes eImprovement) const;
    // XP2 declaration 0x2b32220
    void AddChopFeatureBehavior(GameCore::FeatureTypes eFeature, bool bBan, GameCore::YieldTypes eYield, int iAmount);
    // XP2 declaration 0x2b32260
    void RemoveChopFeatureBehavior(GameCore::FeatureTypes eFeature, bool bBan, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2b32350
    bool IsChopBanned(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2b323a0
    int GetChopExtraYield(GameCore::FeatureTypes eFeature, GameCore::YieldTypes eYield) const;
    ::Types::Vector<GameCore::RandomEventTypes, ::Types::LinearAlloc::Default<1, 0> > GetAvoidedRandomEvents() const;
    // XP2 declaration 0x2b32410
    bool GetAvoidedRandomEvents(GameCore::RandomEventTypes eEvent) const;
    // XP2 declaration 0x2b32470
    void RemoveAvoidedRandomEvents(GameCore::RandomEventTypes eEventRemove);
    // XP2 declaration 0x2b324e0
    void SetAvoidedRandomEvents(GameCore::RandomEventTypes eEvent);
    // XP2 declaration 0x28607b0
    GameCore::DistrictTypes GetMoveCapitalDistict() const;
    // XP2 declaration 0x242c280
    void SetMoveCapitalDistrict(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x285fdb0
    GameCore::ProjectTypes GetMoveCapitalProject() const;
    // XP2 declaration 0x242c2a0
    void SetMoveCapitalProject(GameCore::ProjectTypes eProject);
    int GetModifiedLevyTokens() const;
    // XP2 declaration 0x242d490
    void ChangeModifiedLevyTokens(int iChange);
    int GetGoldenAgeAddTradeRoute() const;
    // XP2 declaration 0x242d440
    void ChangeGoldenAgeAddTradeRoute(int iChange);
    int GetFoundForeignContinentCityTradeRoute() const;
    // XP2 declaration 0x242d410
    void ChangeFoundForeignContinentCityTradeRoute(int iChange);
    // XP2 declaration 0x242cf30
    void ChangeIgnoreStrategicResourceLevied(int iChange);
    // XP2 declaration 0x2c49690
    bool GetIgnoreStrategicResourceLevied() const;
    // XP2 declaration 0x242c960
    void ChangeTerrainWorkImpassable(int iDelta, GameCore::TerrainTypes eTerrain);
    // XP2 declaration 0x2870f70
    bool GetTerrainWorkImpassable(GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x2b32510
    void ChangeRandomEventNoUnitDamage(int iDelta, GameCore::RandomEventTypes eRandomEvent);
    // XP2 declaration 0x2b32560
    bool GetRandomEventNoUnitDamage(GameCore::RandomEventTypes eRandomEvent) const;
    // XP2 declaration 0x2b325b0
    void ChangeRandomEventModifiedDamageOpposingPlayer(int iDelta, GameCore::RandomEventTypes eRandomEvent);
    // XP2 declaration 0x2b32600
    int GetRandomEventModifiedDamageOpposingPlayer(GameCore::RandomEventTypes eRandomEvent) const;
    // XP2 declaration 0x2b35270
    ::Types::Vector<GameCore::UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0> > GetFoundForeignContinentCityAddUnitClasses() const;
    // XP2 declaration 0x2b32640
    void RemoveFoundForeignContinentCityAddUnitClasses(GameCore::UnitPromotionClassTypes eUnitClass);
    // XP2 declaration 0x242cc50
    void SetFoundForeignContinentCityAddUnitClasses(GameCore::UnitPromotionClassTypes eUnitClass);
    // XP2 declaration 0x2b35290
    ::Types::Vector<GameCore::DistrictTypes, ::Types::LinearAlloc::Default<1, 0> > GetDistrictAddNavalUnitsArray() const;
    // XP2 declaration 0x2b31290
    bool GetDistrictAddNavalUnits(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2b326b0
    void RemoveDistrictAddNavalUnits(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x242b600
    void SetDistrictAddNavalUnits(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2b32720
    void AddAdditionalPillaging(GameCore::PlunderTypes ePlunder, GameCore::ImprovementTypes eImprovement, GameCore::DistrictTypes eDistrict, int iAmount);
    // XP2 declaration 0x2b32770
    void RemoveAdditionalPillaging(GameCore::PlunderTypes ePlunder, GameCore::ImprovementTypes eImprovement, GameCore::DistrictTypes eDistrict, int iAmount);
    // XP2 declaration 0x2b32860
    ::Types::Vector<GameCore::PlunderTypes, ::Types::LinearAlloc::Default<1, 0> > GetAdditionalPillagingPlunderTypesImprovement(GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x2b328f0
    ::Types::Vector<GameCore::PlunderTypes, ::Types::LinearAlloc::Default<1, 0> > GetAdditionalPillagingPlunderTypesDistrict(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2b32980
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > GetAdditionalPillagingAmountImprovement(GameCore::ImprovementTypes eImprovement, GameCore::PlunderTypes ePlunderType) const;
    // XP2 declaration 0x2b32a30
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > GetAdditionalPillagingAmountDistrict(GameCore::DistrictTypes eDistrict, GameCore::PlunderTypes ePlunderType) const;
    // XP2 declaration 0x2b32e30
    int GetCO2GenerationReduction(GameCore::ResourceUsageType eUsageType) const;
    // XP2 declaration 0x2b32e50
    void ChangeCO2GenerationReduction(GameCore::ResourceUsageType eUsageType, int iDiscount);
    // XP2 declaration 0x263d330
    int GetHealingFromDispersal() const;
    // XP2 declaration 0x242c4f0
    void ChangeHealingFromDispersal(int iChange);
    // XP2 declaration 0x2be2330
    bool HasCombatAdjacency() const;
    // XP2 declaration 0x2423c00
    void SetCombatAdjacency(bool bNewValue);
    // XP2 declaration 0x1fd0e40
    GameCore::AI::CityManager & GetCityManager();
    // XP2 declaration 0x1fceb10
    GameCore::AI::CultureAi & GetCultureAI();
    // XP2 declaration 0x2020280
    GameCore::AI::Diplomatic & GetDiplomaticAI();
    // XP2 declaration 0x1fe50a0
    GameCore::AI::Economic & GetEconomicAI();
    // XP2 declaration 0x2b32ae0
    GameCore::AI::Espionage & GetEspionageAI();
    // XP2 declaration 0x1fcc8d0
    GameCore::AI::GrandStrategic & GetGrandStrategicAI();
    // XP2 declaration 0x20204a0
    GameCore::AI::Homeland & GetHomelandAI();
    // XP2 declaration 0x1fcce80
    GameCore::AI::Military & GetMilitaryAI();
    // XP2 declaration 0x2b32b60
    GameCore::AI::Religious & GetReligiousAI();
    // XP2 declaration 0x1fcebf0
    GameCore::AI::Research & GetResearchAI();
    // XP2 declaration 0x2020570
    GameCore::AI::Tactical & GetTacticalAI();
    // XP2 declaration 0x1fccde0
    GameCore::AI::BehaviorTree::Manager & GetBehaviorTreeManager();
    // XP2 declaration 0x1fcca90
    GameCore::AI::Control::Manager & GetAiControlManager();
    // XP2 declaration 0x2b31a80
    void UpdateInfluenceMap();
    // XP2 declaration 0x2020310
    GameCore::AI::Targets & EditTargets();
    // XP2 declaration 0x2020230
    GameCore::AI::Planning::Manager & EditUnitPlanning();
    // XP2 declaration 0x1fe58f0
    const GameCore::AI::Control::Manager & GetAiControlManager() const;
    // XP2 declaration 0x20f31f0
    const GameCore::AI::BehaviorTree::Manager & GetBehaviorTreeManager() const;
    // XP2 declaration 0x1fe2580
    const GameCore::AI::CultureAi & GetCultureAI() const;
    // XP2 declaration 0x1fe5110
    const GameCore::AI::Diplomatic & GetDiplomaticAI() const;
    // XP2 declaration 0x208ea90
    const GameCore::AI::Economic & GetEconomicAI() const;
    // XP2 declaration 0x2b32b20
    const GameCore::AI::Espionage & GetEspionageAI() const;
    // XP2 declaration 0x1fe23c0
    const GameCore::AI::GrandStrategic & GetGrandStrategicAI() const;
    const GameCore::AI::Homeland & GetHomelandAI() const;
    // XP2 declaration 0x1fe2640
    const GameCore::AI::Military & GetMilitaryAI() const;
    // XP2 declaration 0x2b32ba0
    const GameCore::AI::Religious & GetReligiousAI() const;
    // XP2 declaration 0x1fe2560
    const GameCore::AI::Research & GetResearchAI() const;
    // XP2 declaration 0x21269d0
    const GameCore::AI::InfluenceMap & GetInfluenceMap() const;
    // XP2 declaration 0x1fcd150
    const GameCore::AI::Targets & GetTargets() const;
    const GameCore::AI::Planning::Manager & GetUnitPlanning() const;
    // XP2 declaration 0x2b32de0
    GameEffects::ModifierObjectReference GetModifierObject() const;
    // XP2 declaration 0x2b2f450
    void SetModifierObject(GameEffects::ModifierObjectReference o) const;
protected:
    // XP2 declaration 0x2b2f4c0
    bool Initialize(const GameCore::Player::InitializationParameters & kParams);
    // XP2 declaration 0x2b305f0
    void Uninitialize();
    // XP2 declaration 0x2b30cd0
    void InitializeAiSystems();
    // XP2 declaration 0x2b30de0
    void InitializeAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x2b30eb0
    void InitializeCivilization();
    // XP2 declaration 0x2b30ec0
    void InitializeListeners();
    // XP2 declaration 0x2b30080
    void InitializeAliveState(bool bIsAlive);
    // XP2 declaration 0x2b30ef0
    bool Reset();
    // XP2 declaration 0x2b30a70
    void SharedClears();
    // XP2 declaration 0x2b30110
    void OnCityDestroyed(const GameCore::City::Instance * city);
    // XP2 declaration 0x2b30140
    void OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * city);
    // XP2 declaration 0x2b30170
    void OnPlayerDefeated(GameCore::PlayerTypes player, GameCore::DefeatTypes defeatType);
    // XP2 declaration 0x2b301a0
    void OnPlayerLevyMilitary(GameCore::PlayerTypes player1, GameCore::PlayerTypes player2);
    // XP2 declaration 0x2b301f0
    void OnPlayerGoldenAgeChanged(GameCore::PlayerTypes player, bool bStarted);
    // XP2 declaration 0x2b30220
    void OnCityFoundedNewContinent(GameCore::City::Instance * city, GameCore::ContinentTypes eContinentType);
    // XP2 declaration 0x2b30340
    void OnDistrictConstructed(GameCore::District::Instance * district, bool bFirst);
    // XP2 declaration 0x2b30400
    void OnGreatPersonCreated(GameCore::Unit::Instance * pUnit, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield, int iAmount);
};

} // namespace GameCore::Player

inline const GameCore::PlotCoord & GameCore::Player::StartingValues::GetLocation() const { return m_kLocation; }

namespace GameCore::Player {
inline InitializationParameters::InitializationParameters()
    : m_ePlayer(PlayerTypes::NO_PLAYER), m_eHandicap(GameCore::HandicapTypes::NO_HANDICAP),
      m_bAlive(true), m_bIsScratch(false), m_bIsObserver(false), m_bIsCandidate(false),
      m_bSerialization(false) {}
}

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString ChopFeatureBehavior::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eFeatureType=%i , m_bBan=%i, m_eYield=%i , m_iAmount=%i",
        m_eFeatureType, m_bBan, m_eYield, m_iAmount);
    return text;
}
}

namespace GameCore::Player {
inline AutoVariableString AdditionalPillaging::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlunderType: %i, m_eImprovementType: %i, m_eDistrictType: %i, m_iAmount: %i",
        m_ePlunderType, m_eImprovementType, m_eDistrictType, m_iAmount);
    return text;
}
}

namespace GameCore::Player {

// Linux XP2 RVA 0x1fcd0f0
inline const GameCore::Player::Trade & Instance::GetTrade() const {
    return *m_pkTrade;
}

// Linux XP2 RVA 0x1fd02a0
inline GameCore::Player::Signals & Instance::GetSignals() {
    return *m_pkPlayerSignals.get();
}

// Linux XP2 RVA 0x2907230
inline GameCore::Player::Scoring & Instance::EditScoring() {
    return *m_pkScoring;
}

// Linux XP2 RVA 0x1fccde0
inline GameCore::AI::BehaviorTree::Manager & Instance::GetBehaviorTreeManager() {
    return *m_pkBehaviorMonitor;
}

// Linux XP2 RVA 0x1fcc8d0
inline GameCore::AI::GrandStrategic & Instance::GetGrandStrategicAI() {
    return *m_pkGrandStrategicAI;
}

// Linux XP2 RVA 0x1fcca90
inline GameCore::AI::Control::Manager & Instance::GetAiControlManager() {
    return *m_pkAiControlManager;
}

// Linux XP2 RVA 0x2421870
inline ::Data::TypedVariantMap& Instance::EditDynamicProperties() {
    return m_kProperties.edit();
}

// Linux XP2 RVA 0x1fe58f0
inline const GameCore::AI::Control::Manager & Instance::GetAiControlManager() const {
    return *m_pkAiControlManager;
}

// Linux XP2 RVA 0x21269d0
inline const GameCore::AI::InfluenceMap & Instance::GetInfluenceMap() const {
    return *m_pkInfluenceMap;
}

// Linux XP2 RVA 0x1fcccd0
inline const GameCore::Player::Districts & Instance::GetDistricts() const {
    return *m_pkDistricts;
}

// Linux XP2 RVA 0x1fccc70
inline const GameCore::Player::Units & Instance::GetUnits() const {
    return *m_pkUnits;
}

// Linux XP2 RVA 0x1fccc20
inline const GameCore::Player::Cities & Instance::GetCities() const {
    return *m_pkCities;
}

// Linux XP2 RVA 0x27a30a0
inline const GameCore::Player::NameManager & Instance::GetNameManager() const {
    return *m_pkNameManager;
}

// Linux XP2 RVA 0x1fe5110
inline const GameCore::AI::Diplomatic & Instance::GetDiplomaticAI() const {
    return *m_pkDiplomaticAi;
}

// Linux XP2 RVA 0x1fe5670
inline const GameCore::Player::Diplomacy & Instance::GetDiplomacy() const {
    return *m_pkDiplomacy;
}

// Linux XP2 RVA 0x1fcd110
inline const GameCore::Player::Techs & Instance::GetTechs() const {
    return *m_pkTechs;
}

// Linux XP2 RVA 0x2189e70
inline GameCore::Player::Techs & Instance::EditTechs() {
    return *m_pkTechs;
}

// Linux XP2 RVA 0x1fcd150
inline const GameCore::AI::Targets & Instance::GetTargets() const {
    return *m_pkTargetingAI;
}

// Linux XP2 RVA 0x2020570
inline GameCore::AI::Tactical & Instance::GetTacticalAI() {
    return *m_pkTacticalAI;
}

// Linux XP2 RVA 0x20a8cb0
inline GameCore::Player::Cities & Instance::EditCities() {
    return *m_pkCities;
}

// Linux XP2 RVA 0x1fe4d90
inline GameCore::Player::Units & Instance::EditUnits() {
    return *m_pkUnits;
}

// Linux XP2 RVA 0x1fe28b0
inline const GameCore::Player::Culture & Instance::GetCulture() const {
    return *m_pkCulture;
}

// Linux XP2 RVA 0x2020280
inline GameCore::AI::Diplomatic & Instance::GetDiplomaticAI() {
    return *m_pkDiplomaticAi;
}

// Linux XP2 RVA 0x1fe27b0
inline const GameCore::Player::Stats & Instance::GetStats() const {
    return *m_pkStats;
}

// Linux XP2 RVA 0x208ec20
inline const GameCore::Player::Influence & Instance::GetInfluence() const {
    return *m_pkInfluence;
}

// Linux XP2 RVA 0x208ec80
inline GameCore::Player::Influence & Instance::EditInfluence() {
    return *m_pkInfluence;
}

// Linux XP2 RVA 0x24243d0
inline GameCore::Player::Districts & Instance::EditDistricts() {
    return *m_pkDistricts;
}

// Linux XP2 RVA 0x1fceb10
inline GameCore::AI::CultureAi & Instance::GetCultureAI() {
    return *m_pkCultureAi;
}

// Linux XP2 RVA 0x20e0980
inline const GameCore::Player::Improvements & Instance::GetImprovements() const {
    return *m_pkImprovements;
}

// Linux XP2 RVA 0x2421650
inline GameCore::Player::Resources & Instance::EditResources() {
    return *m_pkResources;
}

// Linux XP2 RVA 0x2423e20
inline GameCore::Player::Stats & Instance::EditStats() {
    return *m_pkStats;
}

// Linux XP2 RVA 0x27e3600
inline const GameCore::Player::CulturalIdentity & Instance::GetCulturalIdentity() const {
    return *m_pkCulturalIdentity;
}

// Linux XP2 RVA 0x1fe23c0
inline const GameCore::AI::GrandStrategic & Instance::GetGrandStrategicAI() const {
    return *m_pkGrandStrategicAI;
}

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
namespace GameCore::Player {
inline GameCore::AI::Homeland & Instance::GetHomelandAI() {
    return *m_pkHomelandAI;
}
}
namespace GameCore::Player {
inline const GameCore::Player::WMDs & Instance::GetWMDs() const {
    return *m_pkWMDs;
}
}
namespace GameCore::Player {
inline GameCore::Player::WMDs & Instance::EditWMDs() {
    return *m_pkWMDs;
}
}
namespace GameCore::Player {
inline GameCore::Player::Heroes & Instance::EditHeroes() {
    return *m_pkHeroes;
}
}
namespace GameCore::Player {
inline GameCore::AI::Research & Instance::GetResearchAI() {
    return *m_pkResearchAI;
}
}
namespace GameCore::Player {
inline GameCore::AI::CityManager & Instance::GetCityManager() {
    return *m_pkCityAIManager;
}
}
namespace GameCore::Player {
inline const GameCore::AI::Research & Instance::GetResearchAI() const {
    return *m_pkResearchAI;
}
}
namespace GameCore::Player {
inline const GameCore::AI::Military & Instance::GetMilitaryAI() const {
    return *m_pkMilitaryAI;
}
}
namespace GameCore::Player {
inline GameCore::AI::Economic & Instance::GetEconomicAI() {
    return *m_pkEconomicAI;
}
}
namespace GameCore::Player {
inline GameCore::AI::Planning::Manager & Instance::EditUnitPlanning() {
    return *m_pkUnitPlanningManager;
}
}
namespace GameCore::Player {
inline GameCore::AI::Targets & Instance::EditTargets() {
    return *m_pkTargetingAI;
}
}
namespace GameCore::Player {
inline bool Instance::IsParticipant() const {
    return m_bWasEverAlive.get();
}
}
namespace GameCore::Player {
inline const GameCore::Player::GreatPeoplePoints & Instance::GetGreatPeoplePoints() const {
    return *m_pkGreatPeoplePoints;
}
}
namespace GameCore::Player {
inline const GameCore::AI::BehaviorTree::Manager & Instance::GetBehaviorTreeManager() const {
    return *m_pkBehaviorMonitor;
}
}
namespace GameCore::Player {
inline const GameCore::Player::StartingValues & Instance::GetStartingValues() {
    return m_kStartingValues;
}
}
namespace GameCore::Player {
inline bool Instance::WasEverAlive() const {
    return m_bWasEverAlive.get();
}
}
namespace GameCore::Player {
inline const ::Types::Vector<GameCore::AgendaTypes, ::Types::LinearAlloc::Default<1, 0> > & Instance::GetAgendas() const {
    return m_aPlayerAgendas.get();
}
}
namespace GameCore::Player {
inline GameCore::Player::Trade & Instance::EditTrade() {
    return *m_pkTrade;
}
}
namespace GameCore::Player {
inline GameCore::Player::GreatPeoplePoints & Instance::EditGreatPeoplePoints() {
    return *m_pkGreatPeoplePoints;
}
}
namespace GameCore::Player {
inline void Instance::ChangeNumberOfModifiedCityTiles(int iModifier) {
    m_iModifiedTiles += iModifier;
}
}
namespace GameCore::Player {
inline const ::Data::TypedVariantMap & Instance::GetDynamicProperties() const {
    return m_kProperties.get();
}
}
namespace GameCore::Player {
inline void Instance::EditUnitModifiedDistrictPercent(int iChange) {
    m_iUnitModifiedDistrictPercent += iChange;
}
}
namespace GameCore::Player {
inline void Instance::EditUnitModifiedWonderPercent(int iChange) {
    m_iUnitModifiedWonderPercent += iChange;
}
}
namespace GameCore::Player {
inline void Instance::SetCombatAdjacency(bool bNewValue) {
    m_bMilitaryCombatAdjacency.edit() = bNewValue;
}
}
namespace GameCore::Player {
inline GameCore::Player::CulturalIdentity & Instance::EditCulturalIdentity() {
    return *m_pkCulturalIdentity;
}
}
namespace GameCore::Player {
inline void Instance::EditUnitModifiedProjectPercent(int iChange) {
    m_iUnitModifiedProjectPercent += iChange;
}
}
namespace GameCore::Player {
inline void Instance::ChangePillageDistrictModifiers(int iChange) {
    m_iModifiedPillageDistrict.edit() += iChange;
}
}
namespace GameCore::Player {
inline void Instance::ChangePillageImprovementModifiers(int iChange) {
    m_iModifiedPillageImprovement.edit() += iChange;
}
}
namespace GameCore::Player {
inline void Instance::SetDistrictAddNavalUnits(GameCore::DistrictTypes eDistrict) {
    m_aDistrictAddNavalUnit.edit().push_back(eDistrict);
}
}
namespace GameCore::Player {
inline void Instance::SetMoveCapitalDistrict(GameCore::DistrictTypes eDistrict) {
    m_eMoveCapitalDistrict = eDistrict;
}
}
namespace GameCore::Player {
inline void Instance::SetMoveCapitalProject(GameCore::ProjectTypes eProject) {
    m_eMoveCapitalProject = eProject;
}
}
namespace GameCore::Player {
inline void Instance::ChangeHealingFromDispersal(int iChange) {
    m_iHealingFromDispersal += iChange;
}
}
namespace GameCore::Player {
inline void Instance::ChangeTerrainWorkImpassable(int iDelta, GameCore::TerrainTypes eTerrain) {
    m_aTerrainWorkImpassable.edit()[static_cast<size_t>(eTerrain)] += iDelta;
}
}
namespace GameCore::Player {
inline void Instance::SetFoundForeignContinentCityAddUnitClasses(GameCore::UnitPromotionClassTypes eUnitClass) {
    m_aFoundForeignContinentCityAddUnitClass.edit().push_back(eUnitClass);
}
}
namespace GameCore::Player {
inline void Instance::ChangeIgnoreStrategicResourceLevied(int iChange) {
    m_iIgnoreStrategicResourceLevied += iChange;
}
}
namespace GameCore::Player {
inline bool Instance::HasCircumnavigatedWorld() const {
    return m_bCircumnavigatedWorld.get();
}
}
namespace GameCore::Player {
inline void Instance::ChangeFoundForeignContinentCityTradeRoute(int iChange) {
    m_iFoundForeignContinentCityAddTradeRoute += iChange;
}
}
namespace GameCore::Player {
inline void Instance::ChangeGoldenAgeAddTradeRoute(int iChange) {
    m_iGoldenAgeAddTradeRoute += iChange;
}
}
namespace GameCore::Player {
inline void Instance::ChangeModifiedLevyTokens(int iChange) {
    m_iModifiedLevyTokens += iChange;
}
}
namespace GameCore::Player {
inline GameCore::Player::Goody_Hut & Instance::EditGoodyHut() {
    return *m_pkGoodyHut;
}
}
namespace GameCore::Player {
inline GameCore::Player::StartingValues & Instance::EditStartingValues() {
    return m_kStartingValues;
}
}
namespace GameCore::Player {
inline GameCore::Player::Eras & Instance::EditEras() {
    return *m_pkEras;
}
}
namespace GameCore::Player {
inline int Instance::GetUnitModifiedWonderPercent() const {
    return m_iUnitModifiedWonderPercent.get();
}
}
namespace GameCore::Player {
inline int Instance::GetUnitModifiedDistrictPercent() const {
    return m_iUnitModifiedDistrictPercent.get();
}
}
namespace GameCore::Player {
inline const GameCore::Player::Formations & Instance::GetFormations() const {
    return *m_pkFormations;
}
}
namespace GameCore::Player {
inline GameCore::ProjectTypes Instance::GetMoveCapitalProject() const {
    return m_eMoveCapitalProject.get();
}
}
namespace GameCore::Player {
inline GameCore::DistrictTypes Instance::GetMoveCapitalDistict() const {
    return m_eMoveCapitalDistrict.get();
}
}
namespace GameCore::Player {
inline int Instance::GetNumberOfModifiedCityTiles() const {
    return m_iModifiedTiles.get();
}
}
namespace GameCore::Player {
inline int Instance::GetPillageDistrictModifiers() const {
    return m_iModifiedPillageDistrict.get();
}
}
namespace GameCore::Player {
inline int Instance::GetPillageImprovementModifiers() const {
    return m_iModifiedPillageImprovement.get();
}
}
namespace GameCore::Player {
inline GameCore::Player::NameManager & Instance::EditNameManager() {
    return *m_pkNameManager;
}
}
namespace GameCore::Player {
inline GameCore::Player::TurnManager & Instance::EditTurnManager() {
    return *m_pkTurnManager;
}
}
namespace GameCore::Player {
inline GameCore::Player::Quests & Instance::EditQuests() {
    return *m_pkQuests;
}
}
namespace GameCore::Player {
inline GameCore::Player::Improvements & Instance::EditImprovements() {
    return *m_pkImprovements;
}
}
namespace GameCore::Player {
inline const GameCore::Player::Goody_Hut & Instance::GetGoodyHut() const {
    return *m_pkGoodyHut;
}
}
namespace GameCore::Player {
inline const GameCore::Player::Quests & Instance::GetQuests() const {
    return *m_pkQuests;
}
}
namespace GameCore::Player {
inline void Instance::SetHasCircumnavigatedWorld(bool bValue) {
    m_bCircumnavigatedWorld = bValue;
}
}
namespace GameCore::Player {
inline bool Instance::HasCombatAdjacency() const {
    return m_bMilitaryCombatAdjacency.get();
}
}
namespace GameCore::Player {
inline bool Instance::GetIgnoreStrategicResourceLevied() const {
    return m_iIgnoreStrategicResourceLevied.get() > 0;
}
}
namespace GameCore::Player {
inline int Instance::GetUnitModifiedProjectPercent() const {
    return m_iUnitModifiedProjectPercent.get();
}
}
namespace GameCore::Player {
inline void Instance::SetModifiedGoody(GameCore::ImprovementTypes eBaseImprovement, GameCore::ImprovementTypes eGoodyHutImprovement) {
    m_goodyHutReplacements.edit()[static_cast<int>(eBaseImprovement)] = eGoodyHutImprovement;
}
}
namespace GameCore::Player {
inline void Instance::RemoveModifiedGoody(GameCore::ImprovementTypes eImprovement) {
    m_goodyHutReplacements.edit()[static_cast<int>(eImprovement)] = ImprovementTypes::NO_IMPROVEMENT;
}
}
namespace GameCore::Player {
inline GameCore::ImprovementTypes Instance::GetModifiedGoody(GameCore::ImprovementTypes eImprovement) const {
    return m_goodyHutReplacements.get()[static_cast<int>(eImprovement)];
}
}
namespace GameCore::Player {
inline GameCore::Player::PlayerID Instance::GetComponentID() const {
    return ComponentID(m_id.get(), 0, ComponentID::PLAYER);
}
}
inline bool GameCore::Player::Instance::IsTurnActive() const { return m_bIsTurnActive.get(); }
inline GameCore::HandicapTypes GameCore::Player::Instance::GetHandicap() const { return m_eHandicap.get(); }
inline int GameCore::Player::Instance::GetScoringScenario1() const { return m_iModifiedScoringScenario1.get(); }
inline int GameCore::Player::Instance::GetScoringScenario2() const { return m_iModifiedScoringScenario2.get(); }
inline int GameCore::Player::Instance::GetScoringScenario3() const { return m_iModifiedScoringScenario3.get(); }
inline int GameCore::Player::Instance::GetHealingFromDispersal() const { return m_iHealingFromDispersal.get(); }
namespace GameCore::Player {
inline bool Instance::GetTerrainWorkImpassable(TerrainTypes eTerrain) const {
    return m_aTerrainWorkImpassable.get()[static_cast<int>(eTerrain)] > 0;
}
}
namespace GameCore::Player {
inline void Instance::ChangeScoringScenario1(int iDelta) {
    m_iModifiedScoringScenario1 = static_cast<int>(
        static_cast<uint>(m_iModifiedScoringScenario1.get()) + iDelta);
}
}
namespace GameCore::Player {
inline void Instance::ChangeScoringScenario2(int iDelta) {
    m_iModifiedScoringScenario2 = static_cast<int>(
        static_cast<uint>(m_iModifiedScoringScenario2.get()) + iDelta);
}
}
namespace GameCore::Player {
inline void Instance::ChangeScoringScenario3(int iDelta) {
    m_iModifiedScoringScenario3 = static_cast<int>(
        static_cast<uint>(m_iModifiedScoringScenario3.get()) + iDelta);
}
}
namespace GameCore::Player {
inline const GameCore::AI::Economic & Instance::GetEconomicAI() const { return *m_pkEconomicAI; }
}
namespace GameCore::Player {
inline GameCore::Player::EventManager & Instance::EditEvents() {
    return *m_pkEventManager;
}
}

namespace GameCore::Player {
inline ::Types::Vector<GameCore::UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0> > Instance::GetFoundForeignContinentCityAddUnitClasses() const {
    return m_aFoundForeignContinentCityAddUnitClass.get();
}
}
namespace GameCore::Player {
inline ::Types::Vector<GameCore::DistrictTypes, ::Types::LinearAlloc::Default<1, 0> > Instance::GetDistrictAddNavalUnitsArray() const {
    return m_aDistrictAddNavalUnit.get();
}
}

namespace GameCore::Player {

// Linux XP2 RVA 0x1fcc140
inline GameCore::PlayerTypes Instance::GetID() const {
    return m_id.get();
}

// Linux XP2 RVA 0x2003cb0
inline bool Instance::IsAlive() const { return m_bIsAlive.get(); }

// Linux XP2 RVA 0x21e3b30
inline bool Instance::IsObserver() const {
    return m_bIsObserver;
}

// Linux XP2 RVA 0x21e3b40
inline bool Instance::IsScratch() const {
    return m_bIsScratch;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x206da80
inline GameCore::Player::Diplomacy & GameCore::Player::Instance::EditDiplomacy() {
    return *m_pkDiplomacy;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2037910
inline GameCore::Player::Culture & Instance::EditCulture() {
    return *m_pkCulture;
}

// Linux XP2 RVA 0x24215d0
inline GameCore::Player::Espionage & Instance::EditEspionage() {
    return *m_pkEspionage;
}

// Linux XP2 RVA 0x206f260
inline const GameCore::Player::Espionage & Instance::GetEspionage() const {
    return *m_pkEspionage;
}

// Linux XP2 RVA 0x241f780
inline GameCore::Player::Religion & Instance::EditReligion() {
    return *m_pkReligion;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x1fe51f0
inline const GameCore::Player::Religion& GameCore::Player::Instance::GetReligion() const {
    return *m_pkReligion;
}

// Linux XP2 RVA 0x1fcd190
inline const GameCore::Player::Resources & GameCore::Player::Instance::GetResources() const {
    return *m_pkResources;
}

// Linux XP2 RVA 0x2427bd0
inline const GameCore::Player::Scoring & GameCore::Player::Instance::GetScoring() const {
    return *m_pkScoring;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x24212e0
inline GameCore::Player::Treasury & Instance::EditTreasury() {
    return *m_pkTreasury;
}

// Linux XP2 RVA 0x206f340
inline const GameCore::Player::Treasury & Instance::GetTreasury() const {
    return *m_pkTreasury;
}

// Linux XP2 RVA 0x26b0d20
inline GameCore::Player::Formations & Instance::EditFormations() {
    return *m_pkFormations;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2036930
inline const GameCore::Player::Eras & GameCore::Player::Instance::GetEras() const {
    return *m_pkEras;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x265a690
inline const Heroes& Instance::GetHeroes() const {
    return *m_pkHeroes;
}

// Linux XP2 RVA 0x1fcce80
inline GameCore::AI::Military & Instance::GetMilitaryAI() {
    return *m_pkMilitaryAI;
}

// Linux XP2 RVA 0x1fe2580
inline const GameCore::AI::CultureAi & Instance::GetCultureAI() const {
    return *m_pkCultureAi;
}

} // namespace GameCore::Player
