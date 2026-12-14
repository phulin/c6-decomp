#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IPlayerCities1.hpp"

namespace GameCore::Exports {

class PlayerCities : public GameCore::Interfaces::IPlayerCities1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    PlayerCities(GameCore::Player::Cities * pkPlayerCities);
    PlayerCities(const GameCore::Cache::Player::Cities * pkPlayerCities);
    ~PlayerCities();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c8d380
    int GetNetAmenities() const override;
    // XP2 declaration 0x2c8d4f0
    GameCore::Interfaces::ICity1 * Find(GameCore::IDType id) const override;
    // XP2 declaration 0x2c8d580
    unsigned int GetSize() const override;
    // XP2 declaration 0x2c8d5b0
    // DWARF: virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator Begin() const;
    xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> Begin() const override;
    // XP2 declaration 0x2c8d5f0
    // DWARF: virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator End() const;
    xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> End() const override;
    // XP2 declaration 0x2c8d630
    // DWARF: virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator Next(GameCore::Interfaces::IPlayerCities1::CityListConstIterator kIter) const;
    xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> Next(xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> kIter) const override;
    // XP2 declaration 0x2c8d680
    // DWARF: virtual GameCore::Interfaces::ICity1 * Get(GameCore::Interfaces::IPlayerCities1::CityListConstIterator kIter) const;
    GameCore::Interfaces::ICity1 * Get(xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> kIter) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Player::Cities * m_pkPlayerCities;  // 0x8
    const GameCore::Cache::Player::Cities * m_pkCachePlayerCities;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
