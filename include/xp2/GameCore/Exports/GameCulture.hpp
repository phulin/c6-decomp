#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IGameCulture1.hpp"

namespace xp2::GameCore::Exports {

class GameCulture : public GameCore::Interfaces::IGameCulture1 {
public:
    // XP2 declaration 0x2c87e90
    static void operator delete(void * p);
    // XP2 declaration 0x2c87ea0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c87eb0
    GameCulture(const GameCore::Game::Culture & kGameCulture);
    // XP2 declaration 0x2c87ef0
    GameCulture(const GameCore::Cache::Game::Culture & kCacheGameCulture);
    // XP2 declaration 0x2c87f30
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c87f90
    virtual void Destroy();
public:
    // XP2 declaration 0x2c87fa0
    virtual bool HasCivic(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2c87fd0
    virtual unsigned int GetNumCivics() const;
    // XP2 declaration 0x2c88000
    virtual int GetCivicCost(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2c88030
    virtual int GetActiveCivics(GameCore::Interfaces::CivicList * pkOuput) const;
    // XP2 declaration 0x2c880d0
    virtual int GetCivicPrerequisites(GameCore::CivicTypes eCivic, GameCore::Interfaces::CivicList * pkOuput) const;
protected:
    // XP2 declaration 0x2c88190
    unsigned int IncrementReference();
    // XP2 declaration 0x2c881a0
    unsigned int DecrementReference();
private:
    unsigned int m_uiRefCount;  // 0x8
    const GameCore::Game::Culture * m_pkGameCulture;  // 0x10
    const GameCore::Cache::Game::Culture * m_pkCacheGameCulture;  // 0x18
};

} // namespace xp2::GameCore::Exports
