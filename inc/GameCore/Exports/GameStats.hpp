#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class Stats; }

#include "GameCore/Interfaces/IGameStats1.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Exports {

class GameStats : public GameCore::Interfaces::IGameStats1 {
    uint m_uiRefCount;
public:
    const GameCore::Game::Stats & m_Stats;
    // XP2 declaration 0x2c88c90
    GameStats(const GameCore::Game::Stats & stats);
    ~GameStats();
    // XP2 declaration 0x2c88cc0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c88d30
    virtual int GetTotalAlliancesFormed() const;
    // XP2 declaration 0x2c88d40
    virtual int GetTotalEmergencyAlliances() const;
    // XP2 declaration 0x2c88d50
    virtual int GetTotalFreeCities() const;
    // XP2 declaration 0x2c88d60
    virtual int GetSmallestEmergencyAllianceSize() const;
    // XP2 declaration 0x2c88d70
    virtual int GetLargestEmergencyAllianceSize() const;
    // XP2 declaration 0x2c88d80
    virtual float GetAverageEmergencyAllianceSize() const;
protected:
    // XP2 declaration 0x2c88d20
    virtual void Destroy();
    // XP2 declaration 0x2c88db0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c88dc0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c88c70
    static void operator delete(void * p);
    // XP2 declaration 0x2c88c80
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
