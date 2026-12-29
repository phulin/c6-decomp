#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Capabilities { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Game_CapabilityTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameCapabilities.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
    ~GameCapabilities();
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

inline unsigned int GameCapabilities::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int GameCapabilities::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameCapabilities::~GameCapabilities() = default;
}
