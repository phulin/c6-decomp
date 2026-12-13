#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerDistricts1
namespace GameCore::Interfaces {
class IPlayerDistricts1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8f520
    IPlayerDistricts1();
    // XP2 declaration 0x2c8f540
    static Types::GUID GetInterfaceId();
private:
    using DistrictListConstIterator = void *;
public:
    // No separate body
    virtual GameCore::Interfaces::IDistrict1 * Find(GameCore::IDType) const = 0;  // virtual slot 2
    // No separate body
    virtual uint GetSize() const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator Begin() const = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator Next(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator) const = 0;  // virtual slot 5
    // No separate body
    virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator End() const = 0;  // virtual slot 6
    // No separate body
    virtual GameCore::Interfaces::IDistrict1 * Get(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator) const = 0;  // virtual slot 7
};
}
#endif // XP2 scaffold
