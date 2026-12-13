#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerTrade
namespace GameCore::Exports {
class PlayerTrade : public GameCore::Interfaces::IPlayerTrade1 {
public:
    // XP2 declaration 0x2c90bf0
    PlayerTrade(GameCore::Player::Trade * pkTrade);
    // XP2 declaration 0x2c90c30
    PlayerTrade(const GameCore::Cache::Player::Trade * pkTrade);
    // XP2 declaration 0x2c90c70
    ~PlayerTrade();
    // XP2 declaration 0x2c90c80
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c90cf0
    virtual int GetNumOutgoingRoutes();  // virtual slot 2
    // XP2 declaration 0x2c90d10
    virtual int GetOutgoingRouteCapacity();  // virtual slot 3
    // XP2 declaration 0x2c90d30
    virtual void FillCache(GameCore::PlayerTrade::Reflection::Variants1 * pkBuffer);  // virtual slot 4
protected:
    GameCore::Player::Trade * m_pkPlayerTrade;  // offset 0x8
    const GameCore::Cache::Player::Trade * m_pkCachePlayerTrade;  // offset 0x10
    // XP2 declaration 0x2c90ce0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c90d80
    unsigned int IncrementReference();
    // XP2 declaration 0x2c90d90
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c90bd0
    static void operator delete(void * p);
    // XP2 declaration 0x2c90be0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
