#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IGameEras1.hpp"

namespace xp2::GameCore::Exports {

class GameEras : public GameCore::Interfaces::IGameEras1 {
public:
    // XP2 declaration 0x2c881c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c881d0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c881e0
    GameEras(const GameCore::Game::Eras & eras);
    // XP2 declaration 0x2c88210
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c88270
    virtual void Destroy();
public:
    // XP2 declaration 0x2c88280
    virtual int GetPlayerCurrentScore(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c88290
    virtual bool HasGoldenAge(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c882a0
    virtual bool HasDarkAge(GameCore::PlayerTypes ePlayer) const;
protected:
    // XP2 declaration 0x2c882d0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c882e0
    unsigned int DecrementReference();
private:
    unsigned int m_uiRefCount;  // 0x8
    xp2::Type<"const GameCore::Game::Eras &"> m_Eras;  // 0x10
};

} // namespace xp2::GameCore::Exports
