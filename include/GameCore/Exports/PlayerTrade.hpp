#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IPlayerTrade1.hpp"

namespace GameCore::Exports {

class PlayerTrade : public GameCore::Interfaces::IPlayerTrade1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    PlayerTrade(GameCore::Player::Trade * pkTrade);
    PlayerTrade(const GameCore::Cache::Player::Trade * pkTrade);
    ~PlayerTrade();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c90cf0
    int GetNumOutgoingRoutes() override;
    // XP2 declaration 0x2c90d10
    int GetOutgoingRouteCapacity() override;
    // XP2 declaration 0x2c90d30
    void FillCache(GameCore::PlayerTrade::Reflection::Variants1 * pkBuffer) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Player::Trade * m_pkPlayerTrade;  // 0x8
    const GameCore::Cache::Player::Trade * m_pkCachePlayerTrade;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
