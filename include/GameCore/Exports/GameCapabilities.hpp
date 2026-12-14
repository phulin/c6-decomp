#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IGameCapabilities1.hpp"

namespace GameCore::Exports {

class GameCapabilities : public GameCore::Interfaces::IGameCapabilities1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    GameCapabilities(const GameCore::Game::Capabilities::Manager * pkGameCapabilities);
    ~GameCapabilities();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x293b290
    bool HasCapability(const char * pszCapability) const override;
    // XP2 declaration 0x293b2b0
    bool HasCapability(GameCore::Game::CapabilityTypes::Types eType) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    const GameCore::Game::Capabilities::Manager * m_pkGameCapabilities;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace GameCore::Exports
