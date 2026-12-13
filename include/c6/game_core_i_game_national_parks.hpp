#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IGameNationalParks1
namespace GameCore::Interfaces {
class IGameNationalParks1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c88a40
    IGameNationalParks1();
    // XP2 declaration 0x2c88a60
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual uint GetCount() const = 0;  // virtual slot 2
    // No separate body
    virtual void GetAtIndex(uint, GameCore::GameNationalParks::Reflection::ParkData1 *) const = 0;  // virtual slot 3
    // No separate body
    virtual bool GetAtLocation(const GameCore::PlotCoord &, GameCore::GameNationalParks::Reflection::ParkData1 *) const = 0;  // virtual slot 4
    // No separate body
    virtual bool FindParkID(GameCore::NationalParkID, GameCore::GameNationalParks::Reflection::ParkData1 *) const = 0;  // virtual slot 5
    // No separate body
    virtual bool HasParkAtLocation(const GameCore::PlotCoord &) const = 0;  // virtual slot 6
};
}
#endif // XP2 scaffold
