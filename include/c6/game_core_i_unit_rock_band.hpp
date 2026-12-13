#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IUnitRockBand1
namespace GameCore::Interfaces {
class IUnitRockBand1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c944f0
    IUnitRockBand1();
    // XP2 declaration 0x2c94510
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetRockBandLevel() const = 0;  // virtual slot 2
    // No separate body
    virtual int GetAlbumSales() const = 0;  // virtual slot 3
    // No separate body
    virtual bool IsMaxLevel() const = 0;  // virtual slot 4
    // No separate body
    virtual bool IsMaxPromotions() const = 0;  // virtual slot 5
    // No separate body
    virtual void FillCache(GameCore::UnitRockBand::Reflection::Variants1 *) = 0;  // virtual slot 6
};
}
#endif // XP2 scaffold
