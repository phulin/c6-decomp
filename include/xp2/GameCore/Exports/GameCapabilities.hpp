#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IGameCapabilities1.hpp"

namespace xp2::GameCore::Exports {

class GameCapabilities : public GameCore::Interfaces::IGameCapabilities1 {
public:
    // XP2 declaration 0x293b1c0
    static void operator delete(void * p);
    // XP2 declaration 0x293b1d0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x293b1e0
    GameCapabilities(const GameCore::Game::Capabilities::Manager * pkGameCapabilities);
    // XP2 declaration 0x293b210
    ~GameCapabilities();
    // XP2 declaration 0x293b220
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x293b280
    virtual void Destroy();
public:
    // XP2 declaration 0x293b290
    virtual bool HasCapability(const char * pszCapability) const;
    // XP2 declaration 0x293b2b0
    virtual bool HasCapability(GameCore::Game::CapabilityTypes::Types eType) const;
protected:
    // XP2 declaration 0x293b330
    unsigned int IncrementReference();
    // XP2 declaration 0x293b340
    unsigned int DecrementReference();
private:
    const GameCore::Game::Capabilities::Manager * m_pkGameCapabilities;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace xp2::GameCore::Exports
