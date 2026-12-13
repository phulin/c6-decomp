#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IFeatureLayout1
namespace GameCore::Interfaces {
class IFeatureLayout1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c85c40
    IFeatureLayout1();
    // XP2 declaration 0x2c85c60
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual const uint16 * GetPlots() const = 0;  // virtual slot 2
    // No separate body
    virtual uint GetPlotCount() const = 0;  // virtual slot 3
    // No separate body
    virtual uint GetLowestPlotIndex() const = 0;  // virtual slot 4
};
}
#endif // XP2 scaffold
