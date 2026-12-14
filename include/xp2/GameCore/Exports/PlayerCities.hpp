#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IPlayerCities1.hpp"

namespace xp2::GameCore::Exports {

class PlayerCities : public GameCore::Interfaces::IPlayerCities1 {
public:
    // XP2 declaration 0x2c8d260
    static void operator delete(void * p);
    // XP2 declaration 0x2c8d270
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8d280
    PlayerCities(GameCore::Player::Cities * pkPlayerCities);
    // XP2 declaration 0x2c8d2c0
    PlayerCities(const GameCore::Cache::Player::Cities * pkPlayerCities);
    // XP2 declaration 0x2c8d300
    ~PlayerCities();
    // XP2 declaration 0x2c8d310
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c8d370
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8d380
    virtual int GetNetAmenities() const;
    // XP2 declaration 0x2c8d4f0
    virtual GameCore::Interfaces::ICity1 * Find(GameCore::IDType id) const;
    // XP2 declaration 0x2c8d580
    virtual unsigned int GetSize() const;
    // XP2 declaration 0x2c8d5b0
    // DWARF: virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator Begin() const;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> Begin() const;
    // XP2 declaration 0x2c8d5f0
    // DWARF: virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator End() const;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> End() const;
    // XP2 declaration 0x2c8d630
    // DWARF: virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator Next(GameCore::Interfaces::IPlayerCities1::CityListConstIterator kIter) const;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> Next(xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> kIter) const;
    // XP2 declaration 0x2c8d680
    // DWARF: virtual GameCore::Interfaces::ICity1 * Get(GameCore::Interfaces::IPlayerCities1::CityListConstIterator kIter) const;
    virtual GameCore::Interfaces::ICity1 * Get(xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> kIter) const;
protected:
    // XP2 declaration 0x2c8d750
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8d760
    unsigned int DecrementReference();
private:
    GameCore::Player::Cities * m_pkPlayerCities;  // 0x8
    const GameCore::Cache::Player::Cities * m_pkCachePlayerCities;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
