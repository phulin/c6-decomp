#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IGameHistoryManager1.hpp"

namespace xp2::GameCore::Exports {

class GameHistoryManager : public GameCore::Interfaces::IGameHistoryManager1 {
public:
    // XP2 declaration 0x2c884c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c884d0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c884e0
    GameHistoryManager(const GameCore::Game::History::Manager & gameHistoryManager);
    // XP2 declaration 0x2c88510
    ~GameHistoryManager();
    // XP2 declaration 0x2c88520
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c88580
    virtual void Destroy();
public:
    // XP2 declaration 0x2c88590
    virtual int GetMajorMomentCountByPlayer(GameCore::PlayerTypes ePlayer) const;
protected:
    // XP2 declaration 0x2c88610
    bool IsMajor(const GameCore::Game::History::Moment & moment) const;
public:
    // XP2 declaration 0x2c88650
    virtual int GetMinorMomentCountByPlayer(GameCore::PlayerTypes ePlayer) const;
protected:
    // XP2 declaration 0x2c886f0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c88700
    unsigned int DecrementReference();
private:
    xp2::Type<"const GameCore::Game::History::Manager &"> m_GameHistoryManager;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace xp2::GameCore::Exports
