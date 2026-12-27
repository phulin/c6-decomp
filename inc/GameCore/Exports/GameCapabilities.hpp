#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Capabilities { class Manager; }

#include "GameCore/Game/CapabilityTypes/Types.hpp"
#include "GameCore/Interfaces/IGameCapabilities1.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Exports {

class GameCapabilities : public GameCore::Interfaces::IGameCapabilities1 {
protected:
    const GameCore::Game::Capabilities::Manager * m_pkGameCapabilities;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x293b1e0
    GameCapabilities(const GameCore::Game::Capabilities::Manager * pkGameCapabilities);
    // XP2 declaration 0x293b210
    ~GameCapabilities() = default;
    // XP2 declaration 0x293b220
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x293b290
    virtual bool HasCapability(const char * pszCapability) const;
    // XP2 declaration 0x293b2b0
    virtual bool HasCapability(GameCore::Game::CapabilityTypes::Types eType) const;
protected:
    // XP2 declaration 0x293b280
    virtual void Destroy();
    // XP2 declaration 0x293b330
    unsigned int IncrementReference();
    // XP2 declaration 0x293b340
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x293b1c0
    static void operator delete(void * p);
    // XP2 declaration 0x293b1d0
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
