#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerCities
namespace GameCore::Exports {
class PlayerCities : public GameCore::Interfaces::IPlayerCities1 {
public:
    // XP2 declaration 0x2c8d280
    PlayerCities(GameCore::Player::Cities * pkPlayerCities);
    // XP2 declaration 0x2c8d2c0
    PlayerCities(const GameCore::Cache::Player::Cities * pkPlayerCities);
    // XP2 declaration 0x2c8d300
    ~PlayerCities();
    // XP2 declaration 0x2c8d310
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8d380
    virtual int GetNetAmenities() const;  // virtual slot 2
    // XP2 declaration 0x2c8d4f0
    virtual GameCore::Interfaces::ICity1 * Find(GameCore::IDType id) const;  // virtual slot 3
    // XP2 declaration 0x2c8d580
    virtual uint GetSize() const;  // virtual slot 4
    // XP2 declaration 0x2c8d5b0
    virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator Begin() const;  // virtual slot 5
    // XP2 declaration 0x2c8d630
    virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator Next(GameCore::Interfaces::IPlayerCities1::CityListConstIterator kIter) const;  // virtual slot 6
    // XP2 declaration 0x2c8d5f0
    virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator End() const;  // virtual slot 7
    // XP2 declaration 0x2c8d680
    virtual GameCore::Interfaces::ICity1 * Get(GameCore::Interfaces::IPlayerCities1::CityListConstIterator kIter) const;  // virtual slot 8
protected:
    GameCore::Player::Cities * m_pkPlayerCities;  // offset 0x8
    const GameCore::Cache::Player::Cities * m_pkCachePlayerCities;  // offset 0x10
    // XP2 declaration 0x2c8d370
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c8d750
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8d760
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8d260
    static void operator delete(void * p);
    // XP2 declaration 0x2c8d270
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
