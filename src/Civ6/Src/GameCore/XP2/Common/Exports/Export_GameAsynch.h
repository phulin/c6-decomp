#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game { class Instance; }
namespace GameCore::Game { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameAsynch.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Exports {

class GameAsynch : public GameCore::Interfaces::IGameAsynch1 {
protected:
    GameCore::Game::Instance * m_pkGame;
    const GameCore::Cache::Game::Instance * m_pkCacheGame;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c86bd0
    GameAsynch(GameCore::Game::Instance * pkGame);
    // XP2 declaration 0x2c86c10
    GameAsynch(const GameCore::Cache::Game::Instance * pkGame);
    // XP2 declaration 0x2c86c50
    ~GameAsynch();
    // XP2 declaration 0x2c86c60
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c86cf0
    virtual bool IsAiProcessing() const;
    // XP2 declaration 0x2c86d10
    virtual bool IsTurnProcessing() const;
    // XP2 declaration 0x2c86d30
    virtual bool NeedsTurnAdvance() const;
    // XP2 declaration 0x2c86d40
    virtual bool IsHumanFirstActivated() const;
    // XP2 declaration 0x2c86dc0
    virtual GameCore::PlayerTypes GetFirstTurnActiveHuman() const;
    // XP2 declaration 0x2c86de0
    virtual GameCore::PlayerTypes GetPlayerProcessingAutomation() const;
    // XP2 declaration 0x2c86d60
    virtual int GetCurrentPhase() const;
    // XP2 declaration 0x2c86d80
    virtual bool IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c86da0
    virtual bool IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c86df0
    virtual int GetCurrentTurn() const;
    // XP2 declaration 0x2c86e10
    virtual uint32 GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) const;
    // XP2 declaration 0x2c86e30
    virtual uint32 CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers) const;
    // XP2 declaration 0x2c86e50
    virtual uint32 GetBasePhaseTimeLimit() const;
    // XP2 declaration 0x2c86cd0
    virtual GameCore::PlayerTypes GetLocalPlayer() const;
protected:
    // XP2 declaration 0x2c86cc0
    virtual void Destroy();
    // XP2 declaration 0x2c86eb0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c86ec0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c86bb0
    static void operator delete(void * p);
    // XP2 declaration 0x2c86bc0
    static void * operator new(size_t bytes);
};

inline unsigned int GameAsynch::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int GameAsynch::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameAsynch::~GameAsynch() = default;
}
