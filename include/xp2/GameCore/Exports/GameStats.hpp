#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IGameStats1.hpp"

namespace xp2::GameCore::Exports {

class GameStats : public GameCore::Interfaces::IGameStats1 {
public:
    // XP2 declaration 0x2c88c70
    static void operator delete(void * p);
    // XP2 declaration 0x2c88c80
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c88c90
    GameStats(const GameCore::Game::Stats & stats);
    // XP2 declaration 0x2c88cc0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c88d20
    virtual void Destroy();
public:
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
    // XP2 declaration 0x2c88db0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c88dc0
    unsigned int DecrementReference();
private:
    unsigned int m_uiRefCount;  // 0x8
    xp2::Type<"const GameCore::Game::Stats &"> m_Stats;  // 0x10
};

} // namespace xp2::GameCore::Exports
