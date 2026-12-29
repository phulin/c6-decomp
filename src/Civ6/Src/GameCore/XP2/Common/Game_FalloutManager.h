#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

namespace GameCore::Game::Fallout {

class Instance {
public:
    int iTurnsRemaining;
    bool bPreventWork;
    // XP2 declaration 0x2752880
    Instance();
    // XP2 declaration 0x29aacc0
    AutoVariableString toString() const;
};

} // namespace GameCore::Game::Fallout

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Fallout {

struct NuclearReactors {
    int iPlotIndex;
    GameCore::PlayerTypes eBuildingOwner;
    int iBuildingAge;
    int iLastAccidentTurn;
    // XP2 declaration 0x29aaae0
    NuclearReactors();
};

} // namespace GameCore::Game::Fallout

namespace GameCore::Game::Fallout { struct NuclearReactors; }

namespace GameCore::Game::Fallout {

using ReactorList = eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>;

} // namespace GameCore::Game::Fallout

class AutoVariableString;
namespace GameCore::Cache::Game::Fallout { class Manager; }
namespace GameCore::City { class Instance; }
namespace GameCore::Game { struct HistoricalEvent; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { struct PossibleEvent; }
namespace GameCore::Map { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game::Fallout { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::Fallout::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::Fallout::Manager &);
}

namespace GameCore::Game::Fallout {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::Fallout::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::Fallout::Manager &);
    friend class GameCore::Cache::Game::Fallout::Manager;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
    FAutoArchiveClassContainer<GameCore::Game::Fallout::Manager> m_syncArchive;
    FAutoVariable<eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>, GameCore::Game::Fallout::Manager> m_Plots;
    FAutoVariable<int, GameCore::Game::Fallout::Manager> m_damageOverride;
    GameCore::Game::Fallout::ReactorList m_aNuclearReactors;
    GameCore::Message::Handle m_kMapInitializedSignal;
public:
    // XP2 declaration 0x29a8210
    static const GameCore::Game::Fallout::Manager & Get();
    // XP2 declaration 0x29a8230
    static GameCore::Game::Fallout::Manager & Edit();
    // XP2 declaration 0x29a8250
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x29a82d0
    static GameCore::Game::Fallout::Manager * CreateComponent();
    // XP2 declaration 0x29a8340
    Manager();
    // XP2 declaration 0x29a84b0
    // XP2 declaration 0x29a8510
    virtual ~Manager();
    // XP2 declaration 0x29a8530
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x29a8620
    virtual void Uninitialize();
    // XP2 declaration 0x29a8650
    virtual void Reset();
    // XP2 declaration 0x29a8670
    virtual void DoTurn();
    // XP2 declaration 0x29a8870
    bool AddFallout(int iPlotID, int iTurnsRemaining);
    // XP2 declaration 0x29a89f0
    void RemoveFallout(int iPlotID);
    // XP2 declaration 0x29a8690
    void UpdateFallout();
    // XP2 declaration 0x29a8ac0
    int GetFalloutTurnsRemaining(int iPlotID) const;
    // XP2 declaration 0x29a8b00
    void SetFalloutTurnsRemaining(int iPlotID, int iTurns);
    // XP2 declaration 0x29a8c00
    bool GetFalloutPreventsWork(int iPlotID) const;
    // XP2 declaration 0x29a8c40
    void SetFalloutPreventsWork(int iPlotID, bool bValue);
    // XP2 declaration 0x29a8d40
    bool HasFallout(int iPlotID) const;
    // XP2 declaration 0x29a8d80
    bool HasFallout(const GameCore::PlotCoord & location) const;
    // XP2 declaration 0x29a8dd0
    int GetFalloutDamage() const;
    // XP2 declaration 0x27526c0
    int GetFalloutDamageOverride() const;
    // XP2 declaration 0x2cb1c30
    void SetFalloutDamageOverride(int newOverride);
    // XP2 declaration 0x29aa2c0
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x29aa440
    virtual bool InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x29aa450
    void GetFalloutData(GameCore::Game::Fallout::Instance * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x29a8e10
    void AddNuclearReactor(int iPlotIndex, GameCore::PlayerTypes eOwner);
    // XP2 declaration 0x29a8e70
    void RemoveNuclearReactor(int iPlotIndex);
    // XP2 declaration 0x29a8ed0
    bool HasNuclearReactor(int iPlotIndex) const;
    // XP2 declaration 0x29a8830
    void UpdateNuclearReactorStatus();
    // XP2 declaration 0x29a8f30
    void ResetReactorAge(int iPlotIndex);
    // XP2 declaration 0x29a90b0
    int GetReactorAge(int iPlotIndex) const;
    // XP2 declaration 0x29a9110
    int GetReactorAge(const GameCore::City::Instance * pkCity) const;
    // XP2 declaration 0x29a91c0
    int PopulatePossibleNuclearAccidents(GameCore::RealismSettingTypes eRealism, GameCore::RandomEventTypes eEvent, GameCore::Game::PossibleEventList * pkEventList, GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList);
    // XP2 declaration 0x29a9690
    void TriggerNuclearAccident(GameCore::Game::PossibleEvent & kEvent, GameCore::Game::HistoricalEvent & kThisTurnEvent);
    // XP2 declaration 0x29a9cc0
    void SendNotification(const GameCore::City::Instance * pkCity, const GameCore::PlotCoord & kLocation, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost);
    // XP2 declaration 0x29aa4c0
    void GetReactorData(eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator> & aData) const;
    // XP2 declaration 0x2ceb110
    int GetReactorCount() const;
    // XP2 declaration 0x29aa4e0
    const GameCore::Game::Fallout::NuclearReactors * GetReactorByIndex(int iIndex) const;
    // XP2 declaration 0x29a9c20
    void SetReactorAccidentTurn(int iPlotIndex, int iTurn);
    // XP2 declaration 0x29a94b0
    GameCore::FixedPoint GetChanceOfNuclearAccident(const GameCore::City::Instance * city, int minimumSeverity) const;
    // XP2 declaration 0x29a8660
    static GameCore::Game::Fallout::Manager & GetInstance();
    // XP2 declaration 0x29aa510
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x29a85d0
    void OnMapInitialized(GameCore::Map::Instance * pkMap);
};

inline Instance::Instance() : iTurnsRemaining(0), bPreventWork(true) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game::Fallout {
inline AutoVariableString Instance::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("iTurnsRemaining=%i, bPreventWork=%i", iTurnsRemaining, bPreventWork);
    return text;
}
}

namespace GameCore::Game::Fallout {
inline NuclearReactors::NuclearReactors()
    : iPlotIndex(-1), eBuildingOwner(PlayerTypes::NO_PLAYER), iBuildingAge(0), iLastAccidentTurn(-1) {}
}

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
namespace GameCore::Game::Fallout {
inline int Manager::GetReactorCount() const {
    return static_cast<int>(m_aNuclearReactors.size());
}
}
inline int GameCore::Game::Fallout::Manager::GetFalloutDamageOverride() const { return m_damageOverride.get(); }
namespace GameCore::Game::Fallout {
inline void Manager::SetFalloutDamageOverride(int newOverride) {
    m_damageOverride = newOverride;
}
}

namespace GameCore::Game::Fallout {
inline int Manager::GetReactorAge(int plot) const {
    if (plot < 0) return 0;
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it)
        if (it->iPlotIndex == plot) return it->iBuildingAge;
    return 0;
}
}
