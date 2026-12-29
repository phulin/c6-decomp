#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::Definition { class HeroClass; }
namespace GameCore::Definition { class HeroClassProgression; }
namespace GameCore::District { class Instance; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit { class Hero; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Game { class HeroesManager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::HeroesManager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::HeroesManager &);
}

namespace GameCore::Game {

class HeroesManager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::HeroesManager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::HeroesManager &);
    struct HeroTrackingData;
    struct PlayerHeroesTrackingData;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    struct HeroTrackingData {
        GameCore::HeroClassTypes eClass;
        int iNumDiscoveries;
        int iNumAppearances;
        GameCore::PlayerTypes eClaimPlayer;
        // XP2 declaration 0x265a680
        HeroTrackingData();
        // XP2 declaration 0x265a700
        ~HeroTrackingData();
    };
    struct PlayerHeroesTrackingData {
        GameCore::PlayerTypes ePlayer;
        int iNumDiscovered;
        int iNumClaimed;
        int iNumRecalled;
        // XP2 declaration 0x265a630
        PlayerHeroesTrackingData();
        // XP2 declaration 0x265a670
        ~PlayerHeroesTrackingData();
    };
public:
    static const int GAME_HEROESMANAGER_LOGGING_PLAYERSTATS = 1591084984;
    static const int GAME_HEROESMANAGER_LOGGING_HEROSTATS = 1052090662;
    static const int GAME_HEROESMANAGER_LOGGING_EVENTS = 1869704621;
private:
    FAutoArchiveClassContainer<GameCore::Game::HeroesManager> m_syncArchive;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::HeroesManager> m_abHeroClaimPlayers;
    FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::HeroesManager> m_abValidHeroClasses;
    GameCore::Message::Handle m_kOnGameStarted;
    GameCore::Message::Handle m_kOnUnitInitialized;
    GameCore::Message::Handle m_kOnUnitDestroyed;
    GameCore::Message::Handle m_kOnUnitPropertyChanged;
    GameCore::Message::Handle m_kOnCityConquered;
    GameCore::Message::Handle m_kOnCombatOcurred;
    GameCore::Message::Handle m_kOnMetPlayerHandle;
    GameCore::Message::Handle m_kOnEncounterUnit;
    GameCore::Message::Handle m_kOnPlayerChangedEra;
    GameCore::Message::Handle m_kOnPlayerGaveInfluenceTokenHandle;
    GameCore::Message::Handle m_kOnTechnologyResearched;
    GameCore::Message::Handle m_kOnDistrictConstructed;
    GameCore::Message::Handle m_kOnUnitTriggerGoodyHutHandle;
    GameCore::Message::Handle m_kOnArtifactExtracted;
    GameCore::Message::Handle m_kOnFindWonder;
    GameCore::Message::Handle m_kOnFindNewContinent;
    GameCore::Message::Handle m_kOnUnitFindWonder;
    GameCore::Message::Handle m_kOnUnitFindNewContinent;
    GameCore::Message::Handle m_kOnCheckNewFaithPurchases;
    int m_iLowLifespanThreshold;
    uint m_uiGoodyHutImprovementHash;
public:
    // XP2 declaration 0x2654b60
    static const GameCore::Game::HeroesManager & Get();
    // XP2 declaration 0x2654b80
    static GameCore::Game::HeroesManager & Edit();
    // XP2 declaration 0x2654ba0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2654c20
    static GameCore::Game::HeroesManager * CreateComponent();
    // XP2 declaration 0x2654c90
    HeroesManager();
    // XP2 declaration 0x26550c0
    // XP2 declaration 0x26551e0
    virtual ~HeroesManager();
    HeroesManager(const GameCore::Game::HeroesManager &);
    GameCore::Game::HeroesManager & operator=(const GameCore::Game::HeroesManager &);
    // XP2 declaration 0x2655200
    static bool IsActive();
    // XP2 declaration 0x2655220
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2655da0
    virtual void Uninitialize();
    // XP2 declaration 0x2655280
    virtual void Reset();
    // XP2 declaration 0x2655ed0
    void InitializePostLoad();
    // XP2 declaration 0x2656090
    const GameCore::Game::Instance * GetParent() const;
    // XP2 declaration 0x26560a0
    GameCore::Game::Instance * EditParent();
    // XP2 declaration 0x26560b0
    bool IsAllowedToUse(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2656140
    virtual void DoTurn();
    // XP2 declaration 0x2657a00
    void LogEvent(GameCore::HeroClassTypes eHeroClass, GameCore::PlayerTypes ePlayer, ::String::Basic sEvent) const;
    // XP2 declaration 0x2655fc0
    void ValidatePlayerHeroDiscoveryOrders(bool bForceRebuild);
    // XP2 declaration 0x2655ee0
    void RebuildValidHeroClasses();
    // XP2 declaration 0x2658c00
    bool IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x269edc0
    bool IsHeroClassValid(const GameCore::HeroClassTypes eHeroClassType) const;
    // XP2 declaration 0x2658540
    static GameCore::HeroClassTypes GetUnitHeroClassType(const GameCore::UnitTypes eUnitType);
    // XP2 declaration 0x2658620
    static GameCore::UnitTypes GetHeroClassUnitType(const GameCore::HeroClassTypes eHeroClass);
    // XP2 declaration 0x2658c10
    bool CanTrain(const GameCore::City::Instance & kCity, GameCore::UnitTypes eUnit, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2656770
    GameCore::PlayerTypes GetHeroClaimPlayer(const GameCore::HeroClassTypes eHeroClassType) const;
    // XP2 declaration 0x2658dd0
    GameCore::Player::CityID GetHeroOriginCityID(const GameCore::HeroClassTypes eHeroClassType) const;
    // XP2 declaration 0x2658d70
    void SetHeroClaimPlayer(const GameCore::HeroClassTypes eHeroClassType, const GameCore::PlayerTypes ePlayerType);
    // XP2 declaration 0x2658ed0
    bool CreateHero(GameCore::PlayerTypes eRecipient, GameCore::HeroClassTypes eHeroClass, const GameCore::PlotCoord & kLocation, GameCore::BuildingTypes eAtBuildingType);
    // XP2 declaration 0x2657b50
    void ApplyHeroClassProgression(GameCore::Unit::Instance * pkUnit, const GameCore::Definition::HeroClassProgression & kProgression) const;
    // XP2 declaration 0x2657f80
    void CreateHeroEpicGreatWork(GameCore::PlayerTypes eActingPlayer, const GameCore::Unit::Hero & kHero, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2658020
    void CreateHeroAntiquitySite(GameCore::PlayerTypes eActingPlayer, const GameCore::Unit::Hero & kHero, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2659750
    bool TryAddHeroArtifactToBuilding(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2659d70
    void OnCityBuildingOverrideAdded(GameCore::City::Instance & kCity, GameCore::BuildingTypes eOldBuilding, GameCore::BuildingTypes eNewBuilding) const;
    // XP2 declaration 0x2659980
    bool IsHeroProject(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x2659990
    GameCore::HeroClassTypes GetProjectHeroClass(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x2659a30
    bool CanAdvanceProject(const GameCore::City::Instance & kCity, GameCore::ProjectTypes eProject, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2659b00
    GameCore::FixedPoint CalculateLoyaltyChangePerTurn(const GameCore::City::Instance & kCity, const GameCore::Unit::Instance * pUnit) const;
    // XP2 declaration 0x2659bf0
    static int GetHeroClassBaseCharges(GameCore::HeroClassTypes eHeroClassType);
    // XP2 declaration 0x2659c60
    static bool CanStartCommand(const uint32 uiCommandHash, const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2658660
    static bool CanResurrectKill(const GameCore::Unit::Instance * pkHeroUnit, const GameCore::Unit::Instance * pkVictimUnit);
    // XP2 declaration 0x26586f0
    static void ResurrectKill(const GameCore::Unit::Instance * pkHeroUnit, const GameCore::Unit::Instance * pkVictimUnit, const GameCore::PlotCoord & kLocation, int iPreCombatDamage);
private:
    // XP2 declaration 0x26594f0
    bool TryPlaceHeroEpic(const GameCore::Unit::Hero & kHero, GameCore::GreatWorkListIndex iGreatWorkIndex);
    // XP2 declaration 0x2655360
    void SubscribeToSignals();
    // XP2 declaration 0x2655df0
    void UnsubscribeFromSignals();
    // XP2 declaration 0x26567b0
    void OnGameStarted();
    // XP2 declaration 0x26567c0
    void OnUnitInitialized(GameCore::Unit::Instance * pkUnit, const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2656bb0
    void OnUnitDestroyed(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2656d80
    void OnUnitPropertyChanged(GameCore::Unit::Instance * pkUnit, uint uiKey);
    // XP2 declaration 0x2656cf0
    void OnUnitTriggerGoodyHut(const GameCore::Unit::Instance * pkUnit, GameCore::GoodyHutTypes eGoodyHut);
    // XP2 declaration 0x2658530
    void OnMetPlayer(GameCore::Player::Instance * pkFirstPlayer, GameCore::Player::Instance * pkSecondPlayer);
    // XP2 declaration 0x2656f70
    void OnEncounterUnit(GameCore::PlayerTypes ePlayer, GameCore::UnitTypes eEncounteredUnitType);
    // XP2 declaration 0x26585d0
    void OnPlayerGaveInfluenceToken(GameCore::Player::Instance * pkFromPlayer, GameCore::Player::Instance * pkToPlayer, int iTokensReceived);
    // XP2 declaration 0x2657010
    void OnCityConquered(GameCore::PlayerTypes ePreviousOwner, const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2657100
    void OnCombatOcurred(const GameCore::Combat::Results & kResults);
    // XP2 declaration 0x26572d0
    void OnPlayerChangedEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eOldEra, GameCore::EraTypes eNewEra);
    // XP2 declaration 0x2657300
    void OnTechnologyResearched(GameCore::Player::Instance * pkPlayer, GameCore::TechTypes eTechType);
    // XP2 declaration 0x2657320
    void OnDistrictConstructed(GameCore::District::Instance * pkDistrict, bool bFirstBuild);
    // XP2 declaration 0x2657370
    void OnArtifactExtracted(GameCore::Unit::Instance * pkUnit, GameCore::Map::Plot::Instance * pkPlot, GameCore::GreatWorkTypes eGreatWork);
    // XP2 declaration 0x2657560
    void OnFindWonder(GameCore::PlayerTypes ePlayer, GameCore::FeatureTypes eNaturalWonderFeature, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2657600
    void OnUnitFindWonder(const GameCore::Unit::Instance * pkViewingUnit, GameCore::FeatureTypes eNaturalWonderFeature, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x26575b0
    void OnFindNewContinent(GameCore::PlayerTypes ePlayer, GameCore::ContinentTypes eContinent);
    // XP2 declaration 0x2657720
    void OnUnitFindNewContinent(const GameCore::Unit::Instance * pkViewingUnit, GameCore::ContinentTypes eContinent);
    // XP2 declaration 0x2657840
    void OnCheckNewFaithPurchases(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xNewFaithTotal, GameCore::FixedPoint xOldFaithTotal);
    // XP2 declaration 0x2655c50
    void InitializeLogging();
    // XP2 declaration 0x2657c60
    void SendHeroClaimedByPlayerNotifications(const GameCore::Player::Instance & kClaimingPlayer, const GameCore::Definition::HeroClass & kHeroInfo, const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2658930
    void SendHeroRecalledByPlayerNotifications(const GameCore::Player::Instance & kClaimingPlayer, const GameCore::Definition::HeroClass & kHeroInfo, const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2658210
    void SendHeroExpiredNotifications(const GameCore::Unit::Instance & pkHeroUnit, const GameCore::PlotCoord & kLocation, const bool bKilled) const;
    // XP2 declaration 0x2658840
    void SendCanFaithPurchaseHeroNotification(const GameCore::City::Instance & kCity, const GameCore::Definition::HeroClass & kHeroInfo) const;
};

} // namespace GameCore::Game
