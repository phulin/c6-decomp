#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class ComponentID; }

namespace GameCore::Game {

using GameID = GameCore::Player::ComponentID;

} // namespace GameCore::Game

namespace GameCore::Exports { class Game; }

namespace GameCore::AI { class GlobalAi; }
namespace GameCore::Analysis { class Manager; }
namespace GameCore::Context { class Instance; }
namespace GameCore::Game { class GlobalParameters; }
namespace GameCore::Game { class Processor; }
namespace GameCore::Game { class Signals; }
namespace GameCore::Game { class VictoryManager; }
namespace GameCore::GameSummary { class Instance; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Player { class Manager; }
namespace GameEffects { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantMap.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Game { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::Instance &);
}

namespace GameCore::Game {

class Instance : public GameCore::Game::IInstance {
    friend class ::GameCore::Exports::Game;
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::Instance &);
    friend class Processor;
    struct ComponentEntry;
    using ComponentRegistry = std::vector<GameCore::Game::Instance::ComponentEntry, std::allocator<GameCore::Game::Instance::ComponentEntry> >;
protected:
    FAutoArchiveClassContainer<GameCore::Game::Instance> m_syncArchive;
    FAutoVariable<int, GameCore::Game::Instance> m_iCurrentTurn;
    FAutoVariable<int, GameCore::Game::Instance> m_iMaxTurns;
    FAutoVariable<GameCore::Random, GameCore::Game::Instance> m_kSyncRandom;
    FAutoVariable<::Data::VariantMap, GameCore::Game::Instance> m_kKeyedParameters;
    FAutoVariable<::Data::TypedVariantMap, GameCore::Game::Instance> m_kProperties;
    FAutoVariable<bool, GameCore::Game::Instance> m_gamePaused;
private:
    struct ComponentEntry {
        uint m_uiID;
        ::String::BasicA m_szID;
        GameCore::Game::CreateComponentFunc m_kCreator;
    };
protected:
    GameCore::Game::Instance::ComponentRegistry m_kComponentRegistry;
    GameCore::Player::Manager * m_pkPlayers;
    GameCore::Map::Instance * m_pkMap;
    GameCore::AI::GlobalAi * m_pkGlobalAi;
    GameCore::Game::VictoryManager * m_pkVictoryManager;
    std::unique_ptr<GameEffects::Instance, std::default_delete<GameEffects::Instance> > m_GameEffects;
    GameCore::GameSummary::Instance * m_pkGameSummary;
    GameCore::Context::Instance * m_pkParent;
    GameCore::Game::GlobalParameters * m_pkFixedParameters;
    std::unique_ptr<GameCore::Game::Signals, std::default_delete<GameCore::Game::Signals> > m_pkGameSignals;
    GameCore::Analysis::Manager * m_pkAnalysisManager;
    GameCore::Message::Handle m_kMapInitializedSignal;
    uint m_uiGameStateLock;
    bool m_Initialized;
    bool m_Initializing;
    bool m_Uninitializing;
    bool m_autoPlayerGame;
public:
    // XP2 declaration 0x2660670
    Instance(GameCore::Context::Instance * pkParent);
    // XP2 declaration 0x2660a70
    // XP2 declaration 0x2660bf0
    virtual ~Instance();
    // XP2 declaration 0x2667a40
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2667a50
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2cb3d90
    GameCore::Game::GameID GetComponentID() const;
    // XP2 declaration 0x2661150
    bool Initialize();
    // XP2 declaration 0x2661530
    bool IsInitialized() const;
    bool IsInitializing() const;
    // XP2 declaration 0x2167500
    bool IsUninitializing() const;
    // XP2 declaration 0x2660fd0
    void Uninitialize();
    // XP2 declaration 0x2661ba0
    void Update();
    // XP2 declaration 0x2660fb0
    void Reset();
    // XP2 declaration 0x2661690
    bool RestoreVisualState();
    // XP2 declaration 0x26617c0
    bool InitializeVisualState();
    // XP2 declaration 0x26618f0
    bool RestoreVisibility();
    // XP2 declaration 0x2661910
    bool SwapVisibility(GameCore::PlayerTypes ePrevPlayer);
    // XP2 declaration 0x2661930
    void InitializeLocalPlayer();
    // XP2 declaration 0x2661af0
    GameCore::PlayerTypes GetLocalPlayer() const;
    // XP2 declaration 0x2661b00
    GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x2661b10
    bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2661ae0
    GameCore::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2661b20
    GameCore::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2661b30
    const GameCore::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2667730
    GameCore::Player::Manager & EditPlayerManager();
    // XP2 declaration 0x20e0670
    GameCore::Player::Manager & GetPlayerManager();
    // XP2 declaration 0x24251c0
    const GameCore::Player::Manager & GetPlayerManager() const;
    // XP2 declaration 0x2661b40
    int GetNumPlayersAlive() const;
    // XP2 declaration 0x2667800
    GameCore::GameSummary::Instance & EditGameSummary();
    // XP2 declaration 0x290d950
    GameCore::GameSummary::Instance & GetGameSummary();
    // XP2 declaration 0x2d7b500
    const GameCore::GameSummary::Instance & GetGameSummary() const;
    // XP2 declaration 0x214f390
    GameCore::Map::Instance & EditMap();
    // XP2 declaration 0x1fe2220
    GameCore::Map::Instance & GetMap();
    // XP2 declaration 0x2425350
    const GameCore::Map::Instance & GetMap() const;
    GameCore::Context::Instance * GetContext() const;
    // XP2 declaration 0x20de950
    const GameCore::Game::GlobalParameters & GetParameters();
    const ::Data::VariantMap & GetKeyedParameters();
    // XP2 declaration 0x21043e0
    GameCore::AI::GlobalAi & EditGlobalAi();
    // XP2 declaration 0x1fcc330
    GameCore::AI::GlobalAi & GetGlobalAi();
    // XP2 declaration 0x21043d0
    const GameCore::AI::GlobalAi & GetGlobalAi() const;
    // XP2 declaration 0x21043f0
    bool HasGlobalAi() const;
    // XP2 declaration 0x1fe3900
    GameCore::Game::Signals & GetSignals();
    // XP2 declaration 0x26677f0
    GameCore::Game::VictoryManager & EditVictoryManager();
    // XP2 declaration 0x2003820
    GameCore::Game::VictoryManager & GetVictoryManager();
    // XP2 declaration 0x242a320
    const GameCore::Game::VictoryManager & GetVictoryManager() const;
    // XP2 declaration 0x27a1060
    const GameCore::Analysis::Manager & GetAnalysisManager() const;
    // XP2 declaration 0x2667830
    GameCore::Analysis::Manager & EditAnalysisManager();
    // XP2 declaration 0x2d7b4d0
    const GameCore::Random & GetSyncRandom() const;
    // XP2 declaration 0x28e8af0
    GameCore::Random & GetSyncRandom();
    // XP2 declaration 0x2662460
    GameCore::Random & EditSyncRandom();
    // XP2 declaration 0x1fe5240
    GameCore::IntRange GetRandNum(GameCore::IntRange iNum, const char * pszLog);
    // XP2 declaration 0x2425200
    int GetMaxGameTurns() const;
    // XP2 declaration 0x1fe4810
    int GetCurrentGameTurn() const { return m_iCurrentTurn.get(); }
    // XP2 declaration 0x29fb730
    void SetCurrentGameTurn(int iTurn);
    // XP2 declaration 0x2661d50
    int GetGameStartTurn() const;
    // XP2 declaration 0x2661d60
    int GetGameEndTurn() const;
    // XP2 declaration 0x281b720
    bool IsPaused() const;
    // XP2 declaration 0x2661df0
    void SetPaused(bool gamePaused);
    // XP2 declaration 0x2661d30
    GameEffects::Instance * GetGameEffects();
    // XP2 declaration 0x2661d40
    const GameEffects::Instance * GetGameEffects() const;
    // XP2 declaration 0x2661bc0
    bool IsAiProcessing() const;
    // XP2 declaration 0x2661cb0
    bool IsTurnProcessing() const;
    // XP2 declaration 0x2661cc0
    bool IsHumanFirstActivated() const;
    // XP2 declaration 0x2421a60
    const ::Data::TypedVariantMap & GetDynamicProperties() const;
    // XP2 declaration 0x24212c0
    ::Data::TypedVariantMap & EditDynamicProperties();
    // XP2 declaration 0x2cb53a0
    GameCore::Random::SeedType GetRandomSeed() const;
    // XP2 declaration 0x2cb5400
    void SetRandomSeed(GameCore::Random::SeedType newSeed);
    // XP2 declaration 0x2661cd0
    int GetCurrentTurnPhase() const;
    // XP2 declaration 0x2661d00
    const char * GetCurrentTurnPhaseName() const;
    // XP2 declaration 0x2661d20
    const char * GetCurrentTurnSegmentName() const;
    // XP2 declaration 0x2661d10
    GameCore::TurnSegmentTypes GetCurrentTurnSegment() const;
    // XP2 declaration 0x2661ce0
    bool IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2661cf0
    bool IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2661dc0
    uint32 GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn);
    // XP2 declaration 0x2661dd0
    uint32 CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers);
    // XP2 declaration 0x2661de0
    uint32 GetBasePhaseTimeLimit();
    // XP2 declaration 0x2661e30
    void PostInitialize(bool bWasLoad);
    // XP2 declaration 0x2660e80
    uint RegisterComponent(const char * pszComponentName, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2660e50
    virtual void RegisterComponents();
    // XP2 declaration 0x2660c10
    virtual void CreateComponents();
    // XP2 declaration 0x2661590
    const GameCore::Context::Instance & GetParent() const;
    // XP2 declaration 0x2660e70
    GameCore::Context::Instance & EditParent();
    // XP2 declaration 0x289bdb0
    bool IsGameStateLocked() const;
    // XP2 declaration 0x2661e50
    uint IncrementGameStateLock();
    // XP2 declaration 0x2661e90
    uint DecrementGameStateLock();
    // XP2 declaration 0x2660620
    static const GameCore::Game::Instance & Get();
    // XP2 declaration 0x2660630
    static GameCore::Game::Instance & Edit();
    // XP2 declaration 0x2660640
    static bool IsInstanced();
private:
    Instance(const GameCore::Game::Instance &);
    Instance(GameCore::Game::Instance &&);
    GameCore::Game::Instance & operator=(const GameCore::Game::Instance &);
    GameCore::Game::Instance & operator=(GameCore::Game::Instance &&);
protected:
    // XP2 declaration 0x2661420
    int CalculateMaxTurn();
    // XP2 declaration 0x2661e40
    virtual void DoBeginTurn();
    // XP2 declaration 0x26614d0
    void OnMapInitialized(GameCore::Map::Instance * pkMap);
    // XP2 declaration 0x26615a0
    virtual GameCore::Player::Manager * CreatePlayerManager();
    // XP2 declaration 0x2661610
    virtual GameCore::Map::Instance * CreateMap();
    // XP2 declaration 0x26614e0
    virtual void InitializeComponents();
    // XP2 declaration 0x2661540
    virtual void UninitializeComponents();
};

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2425350
inline const GameCore::Map::Instance & Instance::GetMap() const {
    return *m_pkMap;
}

// Linux XP2 RVA 0x24212c0
inline ::Data::TypedVariantMap& Instance::EditDynamicProperties() {
    return m_kProperties.edit();
}

// Linux XP2 RVA 0x28e8af0
inline GameCore::Random & Instance::GetSyncRandom() {
    return m_kSyncRandom.edit();
}

// Linux XP2 RVA 0x2662460
inline GameCore::Random & Instance::EditSyncRandom() {
    return m_kSyncRandom.edit();
}

// Linux XP2 RVA 0x1fcc330
inline GameCore::AI::GlobalAi & Instance::GetGlobalAi() {
    return *m_pkGlobalAi;
}

// Linux XP2 RVA 0x20e0670
inline GameCore::Player::Manager & Instance::GetPlayerManager() {
    return *m_pkPlayers;
}

} // namespace GameCore::Game

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
namespace GameCore::Game {
inline GameCore::GameSummary::Instance & Instance::EditGameSummary() {
    return *m_pkGameSummary;
}
}
namespace GameCore::Game {
inline GameCore::GameSummary::Instance & Instance::GetGameSummary() {
    return *m_pkGameSummary;
}
}
namespace GameCore::Game {
inline const GameCore::GameSummary::Instance & Instance::GetGameSummary() const {
    return *m_pkGameSummary;
}
}
namespace GameCore::Game {
inline const GameCore::AI::GlobalAi & Instance::GetGlobalAi() const {
    return *m_pkGlobalAi;
}
}
namespace GameCore::Game {
inline bool Instance::HasGlobalAi() const {
    return m_pkGlobalAi != nullptr;
}
}
namespace GameCore::Game {
inline GameCore::Analysis::Manager & Instance::EditAnalysisManager() {
    return *m_pkAnalysisManager;
}
}
namespace GameCore::Game {
inline const GameCore::Random & Instance::GetSyncRandom() const {
    return m_kSyncRandom.get();
}
}
namespace GameCore::Game {
inline GameCore::Player::Manager & Instance::EditPlayerManager() {
    return *m_pkPlayers;
}
}
namespace GameCore::Game {
inline GameCore::Map::Instance & Instance::EditMap() {
    return *m_pkMap;
}
}
namespace GameCore::Game {
inline const GameCore::Game::GlobalParameters & Instance::GetParameters() {
    return *m_pkFixedParameters;
}
}
namespace GameCore::Game {
inline GameCore::AI::GlobalAi & Instance::EditGlobalAi() {
    return *m_pkGlobalAi;
}
}
namespace GameCore::Game {
inline GameCore::Game::VictoryManager & Instance::EditVictoryManager() {
    return *m_pkVictoryManager;
}
}
namespace GameCore::Game {
inline GameCore::Game::VictoryManager & Instance::GetVictoryManager() {
    return *m_pkVictoryManager;
}
}
namespace GameCore::Game {
inline const GameCore::Game::VictoryManager & Instance::GetVictoryManager() const {
    return *m_pkVictoryManager;
}
}
namespace GameCore::Game {
inline bool Instance::IsGameStateLocked() const {
    return m_uiGameStateLock != 0;
}
}
inline GameCore::Map::Instance& GameCore::Game::Instance::GetMap() {
    return *m_pkMap;
}
inline bool GameCore::Game::Instance::IsUninitializing() const { return m_Uninitializing; }
inline int GameCore::Game::Instance::GetMaxGameTurns() const { return m_iMaxTurns.get(); }
inline bool GameCore::Game::Instance::IsPaused() const { return m_gamePaused.get(); }
inline const ::Data::TypedVariantMap & GameCore::Game::Instance::GetDynamicProperties() const { return m_kProperties.get(); }
namespace GameCore::Game {
inline GameCore::Game::GameID Instance::GetComponentID() const {
    return GameCore::Game::GameID(GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME);
}
}
namespace GameCore::Game {
inline const GameCore::Analysis::Manager & Instance::GetAnalysisManager() const {
    return *m_pkAnalysisManager;
}
}

namespace GameCore::Game {
inline GameCore::IntRange Instance::GetRandNum(GameCore::IntRange iNum, const char * pszLog) {
    return m_kSyncRandom.edit().Get(iNum, pszLog);
}
}

namespace GameCore::Game {
inline void Instance::SetCurrentGameTurn(int iTurn) {
    CopyAssignment(m_iCurrentTurn, iTurn);
}
}
namespace GameCore::Game {
inline GameCore::Random::SeedType Instance::GetRandomSeed() const {
    return m_kSyncRandom.get().GetSeed();
}
}
namespace GameCore::Game {
inline void Instance::SetRandomSeed(GameCore::Random::SeedType newSeed) {
    m_kSyncRandom.edit().Reseed(newSeed);
}
}

namespace GameCore::Game {

// Linux XP2 RVA 0x24251c0
inline const GameCore::Player::Manager & Instance::GetPlayerManager() const {
    return *m_pkPlayers;
}

} // namespace GameCore::Game

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x1fe3900
inline Signals& Instance::GetSignals() {
    return *m_pkGameSignals.get();
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2667a40
inline bool Instance::IsKindOf(uint uiType) const { return uiType == 0; }

// Linux XP2 RVA 0x2667a50
inline bool Instance::IsFinalKindOf(uint uiType) const { return uiType == 0; }

} // namespace GameCore::Game
