#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game {

struct PossibleEvent {
    GameCore::RandomEventTypes m_eRandomEvent;
    GameCore::RandomEventSeverityTypes m_eSeverity;
    GameCore::NamedRiverTypes m_eRiver;
    GameCore::NamedVolcanoTypes m_eVolcano;
    GameCore::FeatureTypes m_eNaturalWonderVolcano;
    int m_iLocationPlotIndex;
    // XP2 declaration 0x2974690
    PossibleEvent();
};

} // namespace GameCore::Game

namespace GameCore::Game { struct PossibleEvent; }

namespace GameCore::Game {

using PossibleEventList = eastl::vector<GameCore::Game::PossibleEvent, eastl::allocator>;

} // namespace GameCore::Game

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Game {

struct HistoricalEvent {
    GameCore::RandomEventTypes m_eRandomEvent;
    GameCore::NamedRiverTypes m_eRiver;
    GameCore::NamedVolcanoTypes m_eVolcano;
    GameCore::FeatureTypes m_eNaturalWonderVolcano;
    int m_iStartPlot;
    int m_iCurrentPlot;
    GameCore::DirectionTypes m_eCurrentDirection;
    int m_iStartTurn;
    int m_iEndTurn;
    int m_iTilesDamaged;
    int m_iPopLost;
    int m_iUnitsLost;
    int m_iFertilityAdded;
    ::String::Basic m_szName;
    bool m_bSpread;
    // XP2 declaration 0x2a13760
    HistoricalEvent();
};

} // namespace GameCore::Game

namespace GameCore::Game { struct HistoricalEvent; }

namespace GameCore::Game {

using HistoricalEventList = eastl::vector<GameCore::Game::HistoricalEvent, eastl::allocator>;

} // namespace GameCore::Game

namespace GameCore::Game { class RandomEvents; }

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Array.h"

namespace GameCore::Game {

struct PlayerRandomDamageArray {
    friend class RandomEvents;
private:
    ::Types::StaticArray<::Types::StaticArray<int, 19>, 64> vValues;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_DistrictsPillaged;
public:
    // XP2 declaration 0x2a12d70
    PlayerRandomDamageArray();
    // XP2 declaration 0x2a12df0
    void SendSignal(GameCore::RandomEventTypes eRandomEvent);
    // XP2 declaration 0x2a130b0
    void AdjustFertility(GameCore::PlayerTypes iPlayer, int amount);
    // XP2 declaration 0x2a130e0
    int GetFertilityAdded(GameCore::PlayerTypes iPlayer) const;
    // XP2 declaration 0x2a12ee0
    int GetAffectedTilesCount(GameCore::PlayerTypes iPlayer) const;
    // XP2 declaration 0x2a12ff0
    int GetKilledPopCount(GameCore::PlayerTypes iPlayer) const;
    // XP2 declaration 0x2a13020
    int GetKilledUnitsCount(GameCore::PlayerTypes iPlayer) const;
    // XP2 declaration 0x2a13110
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GetDistrictsPillaged() const;
};

} // namespace GameCore::Game

namespace GameCore::Definition { class RandomEvent; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { struct PlayerRandomDamageArray; }
namespace GameCore::Player { class CityID; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game { class RandomEvents; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::RandomEvents &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::RandomEvents &);
}

namespace GameCore::Game {

class RandomEvents : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::RandomEvents &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::RandomEvents &);
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
public:
    static const uint GAME_RANDOM_EVENTS = 329037170;
private:
    FAutoArchiveClassContainer<GameCore::Game::RandomEvents> m_syncArchive;
    GameCore::FixedPoint m_xStormPercentChance;
    GameCore::FixedPoint m_xDroughtPercentChance;
    GameCore::FixedPoint m_xFirePercentChance;
    GameCore::FixedPoint m_xFloodPercentChance;
    GameCore::FixedPoint m_xOneOffPercentChance;
    GameCore::FixedPoint m_xEruptionPercentChance;
    GameCore::FixedPoint m_xStormClimateIncreasedChance;
    GameCore::FixedPoint m_xDroughtClimateIncreasedChance;
    GameCore::FixedPoint m_xFireClimateIncreasedChance;
    GameCore::FixedPoint m_xFloodClimateIncreasedChance;
    GameCore::FixedPoint m_xOneOffClimateIncreasedChance;
    GameCore::FixedPoint m_xEruptionClimateIncreasedChance;
    GameCore::RealismSettingTypes m_eRealismOverride;
    GameCore::Game::HistoricalEventList m_aHistoricalEvents;
    GameCore::Game::PossibleEventList m_aPossibleTriggerableEvents;
    GameCore::Game::PossibleEventList m_aPossibleEvents;
    GameCore::Utilities::WeightedVector<int, 1> m_aWeightedEvents;
public:
    // XP2 declaration 0x2a0ef80
    static const GameCore::Game::RandomEvents & Get();
    // XP2 declaration 0x2a0efa0
    static GameCore::Game::RandomEvents & Edit();
    // XP2 declaration 0x2a0efc0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a0f040
    static GameCore::Game::RandomEvents * CreateComponent();
    // XP2 declaration 0x2a0f0b0
    RandomEvents();
    // XP2 declaration 0x2a0f280
    // XP2 declaration 0x2a0f2e0
    virtual ~RandomEvents();
    RandomEvents(const GameCore::Game::RandomEvents &);
    GameCore::Game::RandomEvents & operator=(const GameCore::Game::RandomEvents &);
    // XP2 declaration 0x2a0f300
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2a0f450
    virtual void Uninitialize();
    // XP2 declaration 0x2a0f460
    virtual void Reset();
    // XP2 declaration 0x2a0f470
    virtual void DoTurn();
    // XP2 declaration 0x2a0fcb0
    void DealEventDamage(uint eRandomEvent_Damage_Index, int iPlotIndex, GameCore::Game::PlayerRandomDamageArray & vPlayerDamages);
    // XP2 declaration 0x2a11fe0
    float GetFrequency(GameCore::RealismSettingTypes eRealism, GameCore::RandomEventTypes eEvent) const;
    // XP2 declaration 0x2a11f30
    int GetExpectedGameTurns() const;
    // XP2 declaration 0x2a0fa00
    void ApplyEvent(const GameCore::Game::PossibleEvent & kEventIn);
    // XP2 declaration 0x2a125c0
    int PillageImprovement(int iPlotIndex);
    // XP2 declaration 0x2a125d0
    int DestroyImprovement(int iPlotIndex);
    // XP2 declaration 0x2a125e0
    int PillageDistrict(int iPlotIndex);
    // XP2 declaration 0x2cb7340
    GameCore::FixedPoint GetStormPercentChance() const;
    // XP2 declaration 0x2cb7360
    GameCore::FixedPoint GetDroughtPercentChance() const;
    // XP2 declaration 0x2cb73c0
    GameCore::FixedPoint GetFirePercentChance() const;
    // XP2 declaration 0x2cb7380
    GameCore::FixedPoint GetFloodPercentChance() const;
    // XP2 declaration 0x2cb73a0
    GameCore::FixedPoint GetEruptionPercentChance() const;
    // XP2 declaration 0x2cb73e0
    GameCore::FixedPoint GetStormClimateIncreasedChance() const;
    // XP2 declaration 0x2cb7400
    GameCore::FixedPoint GetDroughtClimateIncreasedChance() const;
    // XP2 declaration 0x2cb7460
    GameCore::FixedPoint GetFireClimateIncreasedChance() const;
    // XP2 declaration 0x2cb7420
    GameCore::FixedPoint GetFloodClimateIncreasedChance() const;
    // XP2 declaration 0x2cb7440
    GameCore::FixedPoint GetEruptionClimateIncreasedChance() const;
    // XP2 declaration 0x2a121a0
    eastl::vector<GameCore::Game::HistoricalEvent *, eastl::allocator> GetEventsForTurn(int iTurn);
    // XP2 declaration 0x2a12620
    bool IsPossibleEventOkayForTile(GameCore::Game::PossibleEvent & kPossibleEvent, int iTileLocation) const;
    // XP2 declaration 0x2a12ac0
    bool IsPossibleToTriggerEventForTile(GameCore::PlayerTypes eTriggerPlayer, int iTileLocation) const;
    // XP2 declaration 0x2a12c00
    GameCore::Game::PossibleEventList GetPossibleTriggerableEventsForTile(GameCore::PlayerTypes eTriggerPlayer, int iTileLocation) const;
    // XP2 declaration 0x2a12a00
    void GetLocationsForPossibleTriggerableEvents(GameCore::PlayerTypes eTriggerPlayer, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & possibleLocations, GameCore::PlayerTypes eTargetPlayer) const;
    // XP2 declaration 0x2a12120
    GameCore::Game::HistoricalEvent * GetCurrentTurnEventAtPlot(int kPlotIndex);
    // XP2 declaration 0x2a12240
    GameCore::Game::HistoricalEvent * GetCurrentTurnEvent();
    // XP2 declaration 0x2a122f0
    eastl::vector<GameCore::Player::CityID, eastl::allocator> GetCurrentAffectedCities();
    // XP2 declaration 0x2a12d20
    void SetRealism(GameCore::RealismSettingTypes newRealism);
    // XP2 declaration 0x2a0f570
    GameCore::RealismSettingTypes GetRealism() const;
private:
    // XP2 declaration 0x2a12090
    bool IsEventAllowed(const GameCore::Definition::RandomEvent & kEvent);
    // XP2 declaration 0x2a0f590
    bool ChangeVolcanoStatus(GameCore::RealismSettingTypes eRealism);
    // XP2 declaration 0x2a0e190
    void CompilePossibleEvents(GameCore::RealismSettingTypes eRealism);
    // XP2 declaration 0x2a0f720
    void LogPossibleEvents(GameCore::RealismSettingTypes eRealism);
    // XP2 declaration 0x2a0f990
    GameCore::Game::PossibleEvent ChooseEvent();
    // XP2 declaration 0x2a102b0
    int PillageImprovement(int iPlotIndex, GameCore::PlayerTypes & iAffectedPlayer);
    // XP2 declaration 0x2a10f70
    int PillageBuilding(int iPlotIndex, GameCore::PlayerTypes & iAffectedPlayer);
    // XP2 declaration 0x2a103a0
    int DestroyImprovement(int iPlotIndex, GameCore::PlayerTypes & iAffectedPlayer);
    // XP2 declaration 0x2a10500
    int PillageSpecifiedImprovement(int iPlotIndex, GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes & iAffectedPlayer);
    // XP2 declaration 0x2a10e40
    int DestroySpecifiedImprovement(int iPlotIndex, GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes & iAffectedPlayer);
    // XP2 declaration 0x2a107f0
    int PillageSpecifiedDistrict(int iPlotIndex, GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes & iAffectedPlayer);
    // XP2 declaration 0x2a10620
    int DestroySpecifiedBuilding(int iPlotIndex, GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes & iAffectedPlayer);
    // XP2 declaration 0x2a10af0
    int DamageSpecifiedUnit(int iPlotIndex, GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes & iAffectedPlayer, int iMin, int iMax);
    // XP2 declaration 0x2a110f0
    int PillageDistrict(int iPlotIndex, GameCore::PlayerTypes & iAffectedPlayer);
    // XP2 declaration 0x2a11440
    int LosePopulation(int iPlotIndex, GameCore::PlayerTypes & iAffectedPlayer);
    // XP2 declaration 0x2a11380
    int DestroyCity(int iPlotIndex, GameCore::PlayerTypes & iAffectedPlayer);
    // XP2 declaration 0x2a114d0
    int KillCivilian(int iPlotIndex, GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes & iAffectedPlayer);
    // XP2 declaration 0x2a116e0
    int DamageUnit(int iPlotIndex, GameCore::DomainTypes eDomain, int iMin, int iMax, GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes & iAffectedPlayer);
    // XP2 declaration 0x2a11a50
    int DamageGarrison(int iPlotIndex, int iMin, int iMax, GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes & iAffectedPlayer);
    // XP2 declaration 0x2a11bb0
    int DamageOuterDefenses(int iPlotIndex, int iMin, int iMax, GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes & iAffectedPlayer);
    // XP2 declaration 0x2a11d30
    int SpreadEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes & iAffectedPlayer);
};

// Linux XP2 RVA 0x2974690
inline PossibleEvent::PossibleEvent()
    : m_eRandomEvent(RandomEventTypes(-1)), m_eSeverity(RandomEventSeverityTypes(-1)),
      m_eRiver(NamedRiverTypes(-1)), m_eVolcano(NamedVolcanoTypes(-1)),
      m_eNaturalWonderVolcano(FeatureTypes(-1)), m_iLocationPlotIndex(-1) {}

inline HistoricalEvent::HistoricalEvent()
    : m_eRandomEvent(RandomEventTypes::NO_RANDOM_EVENT),
      m_eRiver(NamedRiverTypes::NO_NAMED_RIVER),
      m_eVolcano(NamedVolcanoTypes::NO_NAMED_VOLCANO),
      m_eNaturalWonderVolcano(FeatureTypes::NO_FEATURE),
      m_iStartPlot(-1), m_iCurrentPlot(-1), m_eCurrentDirection(DirectionTypes::NO_DIRECTION),
      m_iStartTurn(-1), m_iEndTurn(-1), m_iTilesDamaged(0), m_iPopLost(0),
      m_iUnitsLost(0), m_iFertilityAdded(0), m_bSpread(false) {}
}

namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetStormPercentChance() const { return m_xStormPercentChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetDroughtPercentChance() const { return m_xDroughtPercentChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetFloodPercentChance() const { return m_xFloodPercentChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetEruptionPercentChance() const { return m_xEruptionPercentChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetFirePercentChance() const { return m_xFirePercentChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetStormClimateIncreasedChance() const { return m_xStormClimateIncreasedChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetDroughtClimateIncreasedChance() const { return m_xDroughtClimateIncreasedChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetFloodClimateIncreasedChance() const { return m_xFloodClimateIncreasedChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetEruptionClimateIncreasedChance() const { return m_xEruptionClimateIncreasedChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetFireClimateIncreasedChance() const { return m_xFireClimateIncreasedChance; }
}

namespace GameCore::Game {
inline int RandomEvents::DestroyImprovement(int plot) {
    PlayerTypes owner;
    return DestroyImprovement(plot, owner);
}
}
