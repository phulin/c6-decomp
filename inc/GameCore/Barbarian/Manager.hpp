#pragma once

#include "Libraries.hpp"

namespace GameCore::Barbarian { struct CampLocationEvaluation; }
namespace GameCore::Barbarian { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::Game { class IInstance; }
namespace GameCore { struct ImprovementInitializationParameters; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/RegionEvaluator.hpp"
#include "GameCore/Barbarian/CampLocation.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Barbarian/TribeInstanceVector.hpp"
#include "GameCore/BarbarianNameTypes.hpp"
#include "GameCore/BarbarianTribeTypes.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Definition/BarbarianAttackForceReference.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/CreateComponentFunc.hpp"
#include "GameCore/HandicapTypes.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Barbarian { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Barbarian::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Barbarian::Manager &);
}

namespace GameCore::Barbarian {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Barbarian::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Barbarian::Manager &);
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
public:
    static const int BARBARIAN_TRIBEMANAGER_LOGGING = -563505654;
    static const int BARBARIAN_TRIBEMANAGER_STATS_LOGGING = -1797625117;
private:
    FAutoArchiveClassContainer<GameCore::Barbarian::Manager> m_syncArchive;
    GameCore::Player::Instance * m_player;
    FAutoVariable<unsigned int, GameCore::Barbarian::Manager> m_desiredCamps;
    FAutoVariable<unsigned int, GameCore::Barbarian::Manager> m_numCamps;
    FAutoVariable<unsigned int, GameCore::Barbarian::Manager> m_totalCampsPlaced;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::Barbarian::Manager> m_priority;
    FAutoVariable<GameCore::ImprovementTypes, GameCore::Barbarian::Manager> m_campImprovement;
    FAutoVariable<::Types::Vector<GameCore::UnitTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Barbarian::Manager> m_defenderTypes;
    FAutoVariable<bool, GameCore::Barbarian::Manager> m_managingCampsDirectly;
    FAutoVariable<::Types::Vector<GameCore::Barbarian::Instance, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Barbarian::Manager> m_tribes;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Barbarian::Manager> m_allowedRaidOnPlayerTurn;
    FAutoVariable<eastl::vector<GameCore::Barbarian::CampLocation, eastl::allocator>, GameCore::Barbarian::Manager> m_aCampLocations;
    FAutoVariable<GameCore::Barbarian::ClansManager, GameCore::Barbarian::Manager> m_kClansManager;
    ::Types::Vector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>, ::Types::LinearAlloc::Default<1, 0> > m_campEvaluators;
    GameCore::Message::Handle m_behaviorTreeHandle;
    GameCore::Message::Handle m_campLocationHandle;
    GameCore::Message::Handle m_combatOccurredHandle;
    GameCore::Message::Handle m_gameStartedHandle;
    GameCore::Message::Handle m_improvementCreatedHandle;
    GameCore::Message::Handle m_improvementDestroyedHandle;
    GameCore::Message::Handle m_plotVisibilityHandle;
    GameCore::Message::Handle m_turnActivatedHandle;
    GameCore::Message::Handle m_pillageHandle;
public:
    // XP2 declaration 0x282dd00
    static const GameCore::Barbarian::Manager & Get();
    // XP2 declaration 0x282dd20
    static GameCore::Barbarian::Manager & Edit();
    // XP2 declaration 0x282dd40
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x282ddc0
    static GameCore::Barbarian::Manager * CreateComponent();
    // XP2 declaration 0x282de30
    Manager();
    // XP2 declaration 0x282e610
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x282e8e0
    virtual void Uninitialize();
    // XP2 declaration 0x282e720
    virtual void Reset();
    // XP2 declaration 0x282e920
    void InitializePostLoad();
    // XP2 declaration 0x282e4b0
    void InitializePlayer(GameCore::Player::Instance * pkBarbarianPlayer);
    // XP2 declaration 0x263d340
    const GameCore::Player::Instance * GetPlayer() const;
    // XP2 declaration 0x282e950
    GameCore::BarbarianNameTypes GetTribeType(int tribe) const;
    // XP2 declaration 0x282e990
    void ChangeSpawnRate(int tribe, int rate);
    // XP2 declaration 0x282e9e0
    void SetNeededSpawns(int tribe, const ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & neededUnitTags);
    // XP2 declaration 0x282ea30
    void AdjustForceNeeded(int tribe, uint & numMelee, uint & numRanged, uint & numSiege, uint & numSupport, GameCore::HandicapTypes handicap, bool raidingForce) const;
    // XP2 declaration 0x282eaa0
    int GetRaidScoreForTribe(int tribe) const;
    // XP2 declaration 0x282eac0
    void IncrementTurnsInTerritory(int tribe, bool resetToZero);
    // XP2 declaration 0x282eb00
    GameCore::Definition::BarbarianAttackForceReference GetAttackForceForTribe(int tribe, GameCore::HandicapTypes targetHandicap, bool raidingForce) const;
    // XP2 declaration 0x282eb60
    void GetRampagingTribes(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & tribeNumbers) const;
    // XP2 declaration 0x282ec00
    GameCore::PlayerTypes GetRampageTarget(int tribeNumber) const;
    // XP2 declaration 0x282f980
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x28304b0
    int CreateTribeOfType(GameCore::BarbarianTribeTypes tribeType, int plotIndex);
    // XP2 declaration 0x2830990
    int CreateSpecificTribe(GameCore::BarbarianNameTypes tribeType, int plotIndex);
    // XP2 declaration 0x2830b00
    bool CreateTribeUnits(int tribe, const char * tag, int number, int plotIndex, int range);
    // XP2 declaration 0x2830c30
    bool StartOperationWithCityTarget(int tribe, const char * operationName, GameCore::PlayerTypes cityOwner, GameCore::IDType cityIdNum);
    // XP2 declaration 0x2830ec0
    void RemoveTribe(int iTribeIndex);
    // XP2 declaration 0x2830fe0
    const GameCore::Barbarian::Instance * GetTribe(int iTribeIndex) const;
    // XP2 declaration 0x2831020
    GameCore::Barbarian::Instance * EditTribe(int iTribeIndex);
    // XP2 declaration 0x263cf10
    GameCore::Barbarian::Instance * GetTribe(int iTribeIndex);
    // XP2 declaration 0x2831070
    const GameCore::Barbarian::Instance * GetTribeByCampLocation(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x28310f0
    GameCore::Barbarian::Instance * EditTribeByCampLocation(GameCore::PlotCoord kLocation);
    // XP2 declaration 0x263d2a0
    GameCore::Barbarian::Instance * GetTribeByCampLocation(GameCore::PlotCoord kLocation);
    // XP2 declaration 0x263d3e0
    const GameCore::Barbarian::TribeInstanceVector & GetTribes() const;
    // XP2 declaration 0x263cdd0
    GameCore::Barbarian::TribeInstanceVector & EditTribes();
    // XP2 declaration 0x2830640
    GameCore::BarbarianNameTypes FindTribeOfType(GameCore::BarbarianTribeTypes tribeType, bool bAllowDuplicate) const;
    // XP2 declaration 0x282ec50
    bool IsDefender(GameCore::UnitTypes unitType) const;
    // XP2 declaration 0x282eca0
    bool CanTribeTrainUnitNow(int iTribeIndex, GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x282ee00
    const GameCore::Barbarian::Instance * GetRaidingTribe(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x282ee60
    const GameCore::Barbarian::Instance * GetAttackingTribe(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x282eec0
    const bool IsPlotBarbarianCamp(const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x263d2d0
    GameCore::Barbarian::ClansManager & EditClansManager();
    // XP2 declaration 0x21a36b0
    const GameCore::Barbarian::ClansManager & GetClansManager() const;
private:
    // XP2 declaration 0x282d5a0
    void InitializeSignals();
    // XP2 declaration 0x282dae0
    void InitializeCampEvaluators();
    // XP2 declaration 0x282f160
    void OnGameStarted();
    // XP2 declaration 0x282eee0
    void OnBehaviorTreeNotice(GameCore::IDType treeId, int tribeId);
    // XP2 declaration 0x282f740
    void OnCitySpotted(const GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x282efc0
    void OnCombatOccurred(const GameCore::Combat::Results & combat);
    // XP2 declaration 0x282f190
    void OnImprovementCreated(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & params);
    // XP2 declaration 0x282f500
    void OnImprovementDestroyed(GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes ePreviousOwner, GameCore::ImprovementTypes improvement, bool wasPillaged);
    // XP2 declaration 0x282f910
    void OnPillage(const GameCore::Unit::Instance * unit, GameCore::ImprovementTypes improvement, GameCore::BuildingTypes bulding, GameCore::DistrictTypes district, int plotIndex);
    // XP2 declaration 0x282ef30
    GameCore::PlotCoord GetCampForTribe(GameCore::PlayerTypes player, int tribeIndex);
    // XP2 declaration 0x2831180
    bool IsCoastalPlot(const GameCore::Map::Plot::Instance * plot) const;
    // XP2 declaration 0x282fa50
    void AcquireTechsAndCivics();
    // XP2 declaration 0x282fcb0
    void CreateCamps();
    // XP2 declaration 0x28312a0
    bool EvaluateCampLocation(const GameCore::Map::Plot::Instance * plot, GameCore::Barbarian::CampLocationEvaluation & eval) const;
    // XP2 declaration 0x2831640
    int GetPreviousCampDistanceFromPlot(int iPlotIndex) const;
};

} // namespace GameCore::Barbarian
