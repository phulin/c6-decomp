#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/IInstance.hpp"

namespace xp2::GameCore::Player {

class Instance : public GameCore::Player::IInstance {
public:
    // XP2 declaration 0x1fcc8d0
    GameCore::AI::GrandStrategic & GetGrandStrategicAI();
    // XP2 declaration 0x1fcca90
    GameCore::AI::Control::Manager & GetAiControlManager();
    // XP2 declaration 0x1fccde0
    GameCore::AI::BehaviorTree::Manager & GetBehaviorTreeManager();
    // XP2 declaration 0x1fcce80
    GameCore::AI::Military & GetMilitaryAI();
    // XP2 declaration 0x1fcd150
    const GameCore::AI::Targets & GetTargets() const;
    // XP2 declaration 0x1fceb10
    GameCore::AI::CultureAi & GetCultureAI();
    // XP2 declaration 0x1fcebf0
    GameCore::AI::Research & GetResearchAI();
    // XP2 declaration 0x1fd02a0
    GameCore::Player::Signals & GetSignals();
    // XP2 declaration 0x1fe23c0
    const GameCore::AI::GrandStrategic & GetGrandStrategicAI() const;
    // XP2 declaration 0x1fe2560
    const GameCore::AI::Research & GetResearchAI() const;
    // XP2 declaration 0x1fe2580
    const GameCore::AI::CultureAi & GetCultureAI() const;
    // XP2 declaration 0x1fe2640
    const GameCore::AI::Military & GetMilitaryAI() const;
    // XP2 declaration 0x1fe50a0
    GameCore::AI::Economic & GetEconomicAI();
    // XP2 declaration 0x1fe5110
    const GameCore::AI::Diplomatic & GetDiplomaticAI() const;
    // XP2 declaration 0x1fe58f0
    const GameCore::AI::Control::Manager & GetAiControlManager() const;
    // XP2 declaration 0x2020230
    GameCore::AI::Planning::Manager & EditUnitPlanning();
    // XP2 declaration 0x2020280
    GameCore::AI::Diplomatic & GetDiplomaticAI();
    // XP2 declaration 0x20204a0
    GameCore::AI::Homeland & GetHomelandAI();
    // XP2 declaration 0x2020570
    GameCore::AI::Tactical & GetTacticalAI();
    // XP2 declaration 0x208ea40
    const GameCore::Player::WMDs & GetWMDs() const;
    // XP2 declaration 0x208ea90
    const GameCore::AI::Economic & GetEconomicAI() const;
    // XP2 declaration 0x20f31f0
    const GameCore::AI::BehaviorTree::Manager & GetBehaviorTreeManager() const;
    // XP2 declaration 0x21269d0
    const GameCore::AI::InfluenceMap & GetInfluenceMap() const;
    // XP2 declaration 0x2421ef0
    GameCore::Player::WMDs & EditWMDs();
    // XP2 declaration 0x24245b0
    GameCore::Player::Heroes & EditHeroes();
    // XP2 declaration 0x265a690
    const GameCore::Player::Heroes & GetHeroes() const;
    // XP2 declaration 0x27a30a0
    const GameCore::Player::NameManager & GetNameManager() const;
    // XP2 declaration 0x2974bb0
    GameCore::Player::NameManager & EditNameManager();
    // XP2 declaration 0x2b2f4a0
    virtual ~Instance();
protected:
    // XP2 declaration 0x2b30cd0
    void InitializeAiSystems();
public:
    // XP2 declaration 0x2b312f0
    bool RestoreVisualState();
    // XP2 declaration 0x2b31410
    bool RestoreVisibility();
    // XP2 declaration 0x2b31a90
    const char * GetName() const;
    // XP2 declaration 0x2b31ab0
    const char * GetCivilizationDescription() const;
    // XP2 declaration 0x2b32ae0
    GameCore::AI::Espionage & GetEspionageAI();
    // XP2 declaration 0x2b32b20
    const GameCore::AI::Espionage & GetEspionageAI() const;
    // XP2 declaration 0x2b32b60
    GameCore::AI::Religious & GetReligiousAI();
    // XP2 declaration 0x2b32ba0
    const GameCore::AI::Religious & GetReligiousAI() const;
    // XP2 declaration 0x2cd3630
    GameCore::Player::PlayerID GetComponentID() const;
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Instance>"> m_syncArchive;  // 0x38
    xp2::Type<"FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Instance>"> m_id;  // 0xd0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Instance>"> m_iModifiedTiles;  // 0xe8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Instance>"> m_iScore;  // 0x100
    xp2::Type<"FAutoVariable<int, GameCore::Player::Units>"> m_iModifiedPillageDistrict;  // 0x118
    xp2::Type<"FAutoVariable<int, GameCore::Player::Units>"> m_iModifiedPillageImprovement;  // 0x130
    xp2::Type<"FAutoVariable<int, GameCore::Player::Instance>"> m_iUnitModifiedDistrictPercent;  // 0x148
    xp2::Type<"FAutoVariable<int, GameCore::Player::Instance>"> m_iUnitModifiedProjectPercent;  // 0x160
    xp2::Type<"FAutoVariable<int, GameCore::Player::Instance>"> m_iUnitModifiedWonderPercent;  // 0x178
    xp2::Type<"FAutoVariable<int, GameCore::Player::Instance>"> m_iModifiedScoringScenario1;  // 0x190
    xp2::Type<"FAutoVariable<int, GameCore::Player::Instance>"> m_iModifiedScoringScenario2;  // 0x1a8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Instance>"> m_iModifiedScoringScenario3;  // 0x1c0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Instance>"> m_iModifiedLevyTokens;  // 0x1d8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Instance>"> m_iGoldenAgeAddTradeRoute;  // 0x1f0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Instance>"> m_iFoundForeignContinentCityAddTradeRoute;  // 0x208
    xp2::Type<"FAutoVariable<int, GameCore::Player::Instance>"> m_iIgnoreStrategicResourceLevied;  // 0x220
    xp2::Type<"FAutoVariable<int, GameCore::Player::Instance>"> m_iHealingFromDispersal;  // 0x238
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Instance>"> m_bIsAlive;  // 0x250
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Instance>"> m_bWasEverAlive;  // 0x268
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Instance>"> m_bIsTurnActive;  // 0x280
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Instance>"> m_bDynamicTurnsSimultaneousMode;  // 0x298
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Instance>"> m_bCircumnavigatedWorld;  // 0x2b0
    xp2::Type<"FAutoVariable<GameCore::HandicapTypes, GameCore::Player::Instance>"> m_eHandicap;  // 0x2c8
    xp2::Type<"FAutoVariable<GameCore::DistrictTypes, GameCore::Player::Instance>"> m_eMoveCapitalDistrict;  // 0x2e0
    xp2::Type<"FAutoVariable<GameCore::ProjectTypes, GameCore::Player::Instance>"> m_eMoveCapitalProject;  // 0x2f8
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance>"> m_abUnitsEncountered;  // 0x310
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance>"> m_abRevealedFeatures;  // 0x338
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance>"> m_abRevealedContinents;  // 0x360
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance>"> m_aAllowedImprovements;  // 0x388
    xp2::Type<"FAutoVariable<GameCore::IndexList<GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void>, GameCore::Player::Instance>"> m_goodyHutReplacements;  // 0x3b0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::RandomEventTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance>"> m_aRandomEventsAvoided;  // 0x3e0
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance>"> m_aTerrainWorkImpassable;  // 0x408
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance>"> m_aRandomEventNoUnitDamage;  // 0x430
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance>"> m_aRandomEventModifiedDamageOpposingPlayer;  // 0x458
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance>"> m_aPlayerAgendas;  // 0x480
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance>"> m_aAgendaVisibilities;  // 0x4a8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance>"> m_aFoundForeignContinentCityAddUnitClass;  // 0x4d0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance>"> m_aDistrictAddNavalUnit;  // 0x4f8
    xp2::Type<"FAutoVariable<Data::TypedVariantMap, GameCore::Player::Instance>"> m_kProperties;  // 0x520
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void>, GameCore::Player::Instance>"> m_viSpecialAllowedProjects;  // 0x588
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::ChopFeatureBehavior, eastl::allocator>, GameCore::Player::Instance>"> m_aChopBehaviors;  // 0x5b8
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::AdditionalPillaging, eastl::allocator>, GameCore::Player::Instance>"> m_aPillageAdditionals;  // 0x5e8
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Instance>"> m_aCO2GenerationReductions;  // 0x618
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Instance>"> m_bMilitaryCombatAdjacency;  // 0x640
    GameCore::AI::CityManager * m_pkCityAIManager;  // 0x658
    GameCore::AI::CultureAi * m_pkCultureAi;  // 0x660
    GameCore::AI::Diplomatic * m_pkDiplomaticAi;  // 0x668
    GameCore::AI::Economic * m_pkEconomicAI;  // 0x670
    GameCore::AI::GrandStrategic * m_pkGrandStrategicAI;  // 0x678
    GameCore::AI::Homeland * m_pkHomelandAI;  // 0x680
    GameCore::AI::Military * m_pkMilitaryAI;  // 0x688
    GameCore::AI::Research * m_pkResearchAI;  // 0x690
    GameCore::AI::Tactical * m_pkTacticalAI;  // 0x698
    GameCore::AI::Targets * m_pkTargetingAI;  // 0x6a0
    GameCore::AI::Planning::Manager * m_pkUnitPlanningManager;  // 0x6a8
    GameCore::AI::BehaviorTree::Manager * m_pkBehaviorMonitor;  // 0x6b0
    GameCore::AI::Control::Manager * m_pkAiControlManager;  // 0x6b8
    GameCore::AI::InfluenceMap * m_pkInfluenceMap;  // 0x6c0
    GameCore::Player::Trade * m_pkTrade;  // 0x6c8
    GameCore::Player::Units * m_pkUnits;  // 0x6d0
    GameCore::Player::Cities * m_pkCities;  // 0x6d8
    GameCore::Player::NameManager * m_pkNameManager;  // 0x6e0
    GameCore::Player::Diplomacy * m_pkDiplomacy;  // 0x6e8
    GameCore::Player::Districts * m_pkDistricts;  // 0x6f0
    GameCore::Player::Culture * m_pkCulture;  // 0x6f8
    GameCore::Player::Espionage * m_pkEspionage;  // 0x700
    GameCore::Player::Resources * m_pkResources;  // 0x708
    GameCore::Player::Scoring * m_pkScoring;  // 0x710
    GameCore::Player::Stats * m_pkStats;  // 0x718
    GameCore::Player::Techs * m_pkTechs;  // 0x720
    GameCore::Player::Religion * m_pkReligion;  // 0x728
    GameCore::Player::Formations * m_pkFormations;  // 0x730
    GameCore::Player::Goody_Hut * m_pkGoodyHut;  // 0x738
    GameCore::Player::Eras * m_pkEras;  // 0x740
    GameCore::Player::GreatPeoplePoints * m_pkGreatPeoplePoints;  // 0x748
    GameCore::Player::Influence * m_pkInfluence;  // 0x750
    GameCore::Player::Quests * m_pkQuests;  // 0x758
    GameCore::Player::WMDs * m_pkWMDs;  // 0x760
    GameCore::Player::Improvements * m_pkImprovements;  // 0x768
    GameCore::Player::Heroes * m_pkHeroes;  // 0x770
    GameCore::Player::CulturalIdentity * m_pkCulturalIdentity;  // 0x778
    GameCore::Player::StartingValues m_kStartingValues;  // 0x780
    GameCore::Player::Treasury * m_pkTreasury;  // 0x788
    GameCore::Player::TurnManager * m_pkTurnManager;  // 0x790
    GameCore::Player::EventManager * m_pkEventManager;  // 0x798
    xp2::Type<"std::__1::unique_ptr<GameCore::Player::Signals, std::__1::default_delete<GameCore::Player::Signals> >"> m_pkPlayerSignals;  // 0x7a0
    GameCore::EndTurnBlockingTypes m_eEndTurnBlockingType;  // 0x7a8
    xp2::Type<"GameCore::Message::Handle"> m_kCityDestroyedHandle;  // 0x7b0
    xp2::Type<"GameCore::Message::Handle"> m_kCityLiberatedHandle;  // 0x7c0
    xp2::Type<"GameCore::Message::Handle"> m_kCityLoyaltyChangedHandle;  // 0x7d0
    xp2::Type<"GameCore::Message::Handle"> m_kPlayerDefeatedHandle;  // 0x7e0
    xp2::Type<"GameCore::Message::Handle"> m_kPlayerLevyMilitaryHandle;  // 0x7f0
    xp2::Type<"GameCore::Message::Handle"> m_kPlayerGoldenAgeChangedHandle;  // 0x800
    xp2::Type<"GameCore::Message::Handle"> m_kCityFoundedNewContinentHandle;  // 0x810
    xp2::Type<"GameCore::Message::Handle"> m_kDistrictConstructedHandle;  // 0x820
    xp2::Type<"GameCore::Message::Handle"> m_kGreatPersonCreatedHandle;  // 0x830
    bool m_bIsScratch;  // 0x840
    bool m_bIsObserver;  // 0x841
    bool m_Initialized;  // 0x842
    bool m_bInUse;  // 0x843
    GameEffects::ModifierObjectReference m_ModifierObject;  // 0x848
};

} // namespace xp2::GameCore::Player
