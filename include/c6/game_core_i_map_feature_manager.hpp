#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IMapFeatureManager1
namespace GameCore::Interfaces {
class IMapFeatureManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8b4b0
    IMapFeatureManager1();
private:
    using NamedVolcanoTypesVector = eastl::vector<GameCore::NamedVolcanoTypes, eastl::allocator>;
public:
    // XP2 declaration 0x2c8a850
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool IsVolcano(int) const = 0;  // virtual slot 2
    // No separate body
    virtual uint GetNumVolcanoes() const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::NamedVolcanoTypes GetVolcanoTypeAtIndex(uint) const = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::NamedVolcanoTypes GetVolcanoType(int) const = 0;  // virtual slot 5
    // No separate body
    virtual GameCore::Interfaces::IMapFeatureManager1::NamedVolcanoTypesVector GetVolcanosEffecting(int) const = 0;  // virtual slot 6
    // No separate body
    virtual Localization::String GetVolcanoName(int) const = 0;  // virtual slot 7
    // No separate body
    virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes) const = 0;  // virtual slot 8
    // No separate body
    virtual GameCore::PlotCoord GetVolcanoLocation(GameCore::NamedVolcanoTypes) const = 0;  // virtual slot 9
    // No separate body
    virtual int GetPercentVolcanoesActive() const = 0;  // virtual slot 10
    // No separate body
    virtual int GetNumActiveVolcanoes() const = 0;  // virtual slot 11
    // No separate body
    virtual int GetTotalVolcanoes() const = 0;  // virtual slot 12
    // No separate body
    virtual int GetNumNormalVolcanoes(bool) const = 0;  // virtual slot 13
    // No separate body
    virtual int GetNumEruptions() const = 0;  // virtual slot 14
    // No separate body
    virtual bool CanSufferEruption(int) const = 0;  // virtual slot 15
    // No separate body
    virtual bool IsActive(int) const = 0;  // virtual slot 16
    // No separate body
    virtual bool IsErupting(int, GameCore::RandomEventSeverityTypes *, int *) const = 0;  // virtual slot 17
    // No separate body
    virtual bool IsAffectedByEruption(int, GameCore::RandomEventSeverityTypes *, int *) const = 0;  // virtual slot 18
    // No separate body
    virtual GameCore::FixedPoint GetVolcanicPeriod(int, int) const = 0;  // virtual slot 19
};
}
#endif // XP2 scaffold
