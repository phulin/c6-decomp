#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IGameTechs1.hpp"

namespace xp2::GameCore::Exports {

class GameTechs : public GameCore::Interfaces::IGameTechs1 {
public:
    // XP2 declaration 0x2c89310
    static void operator delete(void * p);
    // XP2 declaration 0x2c89320
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c89330
    GameTechs(const GameCore::Game::Techs & kGameTechs);
    // XP2 declaration 0x2c89370
    GameTechs(const GameCore::Cache::Game::Techs & kCacheGameTechs);
    // XP2 declaration 0x2c893b0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c89410
    virtual void Destroy();
public:
    // XP2 declaration 0x2c89420
    virtual bool HasTech(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2c89450
    virtual unsigned int GetNumTechs() const;
    // XP2 declaration 0x2c89480
    virtual int GetTechCost(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2c894b0
    virtual int GetActiveTechs(GameCore::Interfaces::TechList * pkOuput) const;
    // XP2 declaration 0x2c89550
    virtual int GetTechPrerequisites(GameCore::TechTypes eTech, GameCore::Interfaces::TechList * pkOuput) const;
protected:
    // XP2 declaration 0x2c89610
    unsigned int IncrementReference();
    // XP2 declaration 0x2c89620
    unsigned int DecrementReference();
private:
    unsigned int m_uiRefCount;  // 0x8
    const GameCore::Game::Techs * m_pkGameTechs;  // 0x10
    const GameCore::Cache::Game::Techs * m_pkCacheGameTechs;  // 0x18
};

} // namespace xp2::GameCore::Exports
