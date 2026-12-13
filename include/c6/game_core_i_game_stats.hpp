#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IGameStats1
namespace GameCore::Interfaces {
class IGameStats1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c88d90
    IGameStats1();
    // XP2 declaration 0x2c86b00
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetTotalAlliancesFormed() const = 0;  // virtual slot 2
    // No separate body
    virtual int GetTotalEmergencyAlliances() const = 0;  // virtual slot 3
    // No separate body
    virtual int GetTotalFreeCities() const = 0;  // virtual slot 4
    // No separate body
    virtual int GetSmallestEmergencyAllianceSize() const = 0;  // virtual slot 5
    // No separate body
    virtual int GetLargestEmergencyAllianceSize() const = 0;  // virtual slot 6
    // No separate body
    virtual float GetAverageEmergencyAllianceSize() const = 0;  // virtual slot 7
};
}
#endif // XP2 scaffold
