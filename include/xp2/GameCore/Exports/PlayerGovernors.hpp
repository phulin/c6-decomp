#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IPlayerGovernors1.hpp"

namespace xp2::GameCore::Exports {

class PlayerGovernors : public GameCore::Interfaces::IPlayerGovernors1 {
public:
    // XP2 declaration 0x2c8f690
    static void operator delete(void * p);
    // XP2 declaration 0x2c8f6a0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8f6b0
    PlayerGovernors(const GameCore::Player::Governors & governors);
    // XP2 declaration 0x2c8f6e0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c8f740
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8f750
    virtual int GetMinGovernorPromotionsEarned() const;
    // XP2 declaration 0x2c8f820
    virtual int GetMaxGovernorPromotionsEarned() const;
    // XP2 declaration 0x2c8f8f0
    virtual float GetAverageGovernorPromotionsEarned() const;
protected:
    // XP2 declaration 0x2c8f9e0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8f9f0
    unsigned int DecrementReference();
private:
    unsigned int m_uiRefCount;  // 0x8
    xp2::Type<"const GameCore::Player::Governors &"> m_Governors;  // 0x10
};

} // namespace xp2::GameCore::Exports
