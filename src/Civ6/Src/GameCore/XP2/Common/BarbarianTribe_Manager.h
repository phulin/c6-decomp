#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Barbarian { class Instance; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Barbarian {

using TribeInstanceVector = ::Types::Vector<GameCore::Barbarian::Instance, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Barbarian

class AutoVariableString;

namespace GameCore::Barbarian {

class CampLocation {
    int m_iPlotIndex;
public:
    // XP2 declaration 0x2833270
    AutoVariableString toString() const;
    // XP2 declaration 0x2832ce0
    CampLocation();
    CampLocation(const GameCore::Barbarian::CampLocation &);
    CampLocation(GameCore::Barbarian::CampLocation &&);
    // XP2 declaration 0x28337f0
    GameCore::Barbarian::CampLocation & operator=(const GameCore::Barbarian::CampLocation & rhs);
    // XP2 declaration 0x2839610
    GameCore::Barbarian::CampLocation & operator=(GameCore::Barbarian::CampLocation && rhs);
    // XP2 declaration 0x2831cf0
    void SetPlotIndex(int iIndex);
    // XP2 declaration 0x2831ce0
    int GetPlotIndex() const;
};

} // namespace GameCore::Barbarian

class AutoVariableString;

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Barbarian {

struct CampLocationEvaluation {
    GameCore::PlotCoord Location;
    GameCore::FixedPoint Score;
    // XP2 declaration 0x283cd90
    CampLocationEvaluation();
    // XP2 declaration 0x2831f50
    AutoVariableString toString() const;
    // XP2 declaration 0x283d580
    bool operator<(const GameCore::Barbarian::CampLocationEvaluation & other) const;
};

} // namespace GameCore::Barbarian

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

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
