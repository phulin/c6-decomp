#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerUnits
namespace GameCore::Exports {
class PlayerUnits : public GameCore::Interfaces::IPlayerUnits1 {
public:
    // XP2 declaration 0x2c91110
    PlayerUnits(GameCore::Player::Units * pkPlayerUnits);
    // XP2 declaration 0x2c91150
    PlayerUnits(const GameCore::Cache::Player::Units * pkPlayerUnits);
    // XP2 declaration 0x2c91190
    ~PlayerUnits();
    // XP2 declaration 0x2c911a0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c91210
    virtual GameCore::Interfaces::IUnit1 * Find(GameCore::IDType id) const;  // virtual slot 2
    // XP2 declaration 0x2c912a0
    virtual uint GetSize() const;  // virtual slot 3
    // XP2 declaration 0x2c912d0
    virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator Begin() const;  // virtual slot 4
    // XP2 declaration 0x2c91350
    virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator Next(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator kIter) const;  // virtual slot 5
    // XP2 declaration 0x2c91310
    virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator End() const;  // virtual slot 6
    // XP2 declaration 0x2c913a0
    virtual GameCore::Interfaces::IUnit1 * Get(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator kIter) const;  // virtual slot 7
protected:
    GameCore::Player::Units * m_pkPlayerUnits;  // offset 0x8
    const GameCore::Cache::Player::Units * m_pkCachePlayerUnits;  // offset 0x10
    // XP2 declaration 0x2c91200
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c91470
    unsigned int IncrementReference();
    // XP2 declaration 0x2c91480
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c910f0
    static void operator delete(void * p);
    // XP2 declaration 0x2c91100
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
