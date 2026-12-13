#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerCities1
namespace GameCore::Interfaces {
class IPlayerCities1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8d710
    IPlayerCities1();
    // XP2 declaration 0x2c8d730
    static Types::GUID GetInterfaceId();
private:
    using CityListConstIterator = void *;
public:
    // No separate body
    virtual int GetNetAmenities() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::Interfaces::ICity1 * Find(GameCore::IDType) const = 0;  // virtual slot 3
    // No separate body
    virtual uint GetSize() const = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator Begin() const = 0;  // virtual slot 5
    // No separate body
    virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator Next(GameCore::Interfaces::IPlayerCities1::CityListConstIterator) const = 0;  // virtual slot 6
    // No separate body
    virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator End() const = 0;  // virtual slot 7
    // No separate body
    virtual GameCore::Interfaces::ICity1 * Get(GameCore::Interfaces::IPlayerCities1::CityListConstIterator) const = 0;  // virtual slot 8
};
}
#endif // XP2 scaffold
