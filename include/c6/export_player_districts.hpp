#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerDistricts
namespace GameCore::Exports {
class PlayerDistricts : public GameCore::Interfaces::IPlayerDistricts1 {
public:
    // XP2 declaration 0x2c8f200
    PlayerDistricts(GameCore::Player::Districts * pkPlayerDistricts);
    // XP2 declaration 0x2c8f240
    PlayerDistricts(const GameCore::Cache::Player::Districts * pkPlayerDistricts);
    // XP2 declaration 0x2c8f280
    ~PlayerDistricts();
    // XP2 declaration 0x2c8f290
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8f300
    virtual uint GetSize() const;  // virtual slot 3
    // XP2 declaration 0x2c8f330
    virtual GameCore::Interfaces::IDistrict1 * Find(GameCore::IDType id) const;  // virtual slot 2
    // XP2 declaration 0x2c8f3c0
    virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator Begin() const;  // virtual slot 4
    // XP2 declaration 0x2c8f440
    virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator Next(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator kIter) const;  // virtual slot 5
    // XP2 declaration 0x2c8f400
    virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator End() const;  // virtual slot 6
    // XP2 declaration 0x2c8f490
    virtual GameCore::Interfaces::IDistrict1 * Get(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator kIter) const;  // virtual slot 7
protected:
    GameCore::Player::Districts * m_pkPlayerDistricts;  // offset 0x8
    const GameCore::Cache::Player::Districts * m_pkCachePlayerDistricts;  // offset 0x10
    // XP2 declaration 0x2c8f2f0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c8f560
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8f570
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8f1e0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8f1f0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
