#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IPlayerCulturalIdentity1.hpp"

namespace xp2::GameCore::Exports {

class PlayerCulturalIdentity : public GameCore::Interfaces::IPlayerCulturalIdentity1 {
public:
    // XP2 declaration 0x2c8d7e0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8d7f0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8d800
    PlayerCulturalIdentity(const GameCore::Player::Instance & player);
    // XP2 declaration 0x2c8d830
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c8d890
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8d8a0
    virtual int GetMinIdentityPerTurn() const;
    // XP2 declaration 0x2c8d9a0
    virtual int GetMaxIdentityPerTurn() const;
    // XP2 declaration 0x2c8daa0
    virtual float GetAverageIdentityPerTurn() const;
    // XP2 declaration 0x2c8dbb0
    virtual int GetMinLoyalty() const;
    // XP2 declaration 0x2c8dcb0
    virtual int GetMaxLoyalty() const;
    // XP2 declaration 0x2c8ddb0
    virtual float GetAverageLoyalty() const;
    // XP2 declaration 0x2c8dea0
    virtual int GetMinLoyaltyPerTurn() const;
    // XP2 declaration 0x2c8dfa0
    virtual int GetMaxLoyaltyPerTurn() const;
    // XP2 declaration 0x2c8e0a0
    virtual float GetAverageLoyaltyPerTurn() const;
protected:
    // XP2 declaration 0x2c8e1b0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8e1c0
    unsigned int DecrementReference();
private:
    unsigned int m_uiRefCount;  // 0x8
    xp2::Type<"const GameCore::Player::Instance &"> m_Player;  // 0x10
};

} // namespace xp2::GameCore::Exports
