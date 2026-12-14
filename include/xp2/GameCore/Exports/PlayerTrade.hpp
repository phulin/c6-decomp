#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IPlayerTrade1.hpp"

namespace xp2::GameCore::Exports {

class PlayerTrade : public GameCore::Interfaces::IPlayerTrade1 {
public:
    // XP2 declaration 0x2c90bd0
    static void operator delete(void * p);
    // XP2 declaration 0x2c90be0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c90bf0
    PlayerTrade(GameCore::Player::Trade * pkTrade);
    // XP2 declaration 0x2c90c30
    PlayerTrade(const GameCore::Cache::Player::Trade * pkTrade);
    // XP2 declaration 0x2c90c70
    ~PlayerTrade();
    // XP2 declaration 0x2c90c80
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c90ce0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c90cf0
    virtual int GetNumOutgoingRoutes();
    // XP2 declaration 0x2c90d10
    virtual int GetOutgoingRouteCapacity();
    // XP2 declaration 0x2c90d30
    virtual void FillCache(GameCore::PlayerTrade::Reflection::Variants1 * pkBuffer);
protected:
    // XP2 declaration 0x2c90d80
    unsigned int IncrementReference();
    // XP2 declaration 0x2c90d90
    unsigned int DecrementReference();
private:
    GameCore::Player::Trade * m_pkPlayerTrade;  // 0x8
    const GameCore::Cache::Player::Trade * m_pkCachePlayerTrade;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
