#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerVisibility1
namespace GameCore::Interfaces {
class IPlayerVisibility1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c91800
    IPlayerVisibility1();
private:
    using LayerEntryType = int16;
public:
    // XP2 declaration 0x2c91820
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool IsValid(const GameCore::PlotCoord &) const = 0;  // virtual slot 2
    // No separate body
    virtual bool IsValid(int, int) const = 0;  // virtual slot 3
    // No separate body
    virtual bool IsValid(uint) const = 0;  // virtual slot 4
    // No separate body
    virtual bool IsRevealed(int, int) const = 0;  // virtual slot 5
    // No separate body
    virtual bool IsRevealed(const GameCore::PlotCoord &) const = 0;  // virtual slot 6
    // No separate body
    virtual bool IsRevealed(uint) const = 0;  // virtual slot 7
    // No separate body
    virtual bool IsVisible(int, int) const = 0;  // virtual slot 8
    // No separate body
    virtual bool IsVisible(const GameCore::PlotCoord &) const = 0;  // virtual slot 9
    // No separate body
    virtual bool IsVisible(uint) const = 0;  // virtual slot 10
    // No separate body
    virtual bool IsLayerVisible(int, int, GameCore::VisibilityLayerTypes) const = 0;  // virtual slot 11
    // No separate body
    virtual bool IsLayerVisible(uint, GameCore::VisibilityLayerTypes) const = 0;  // virtual slot 12
    // No separate body
    virtual void FillRevealedCache(bool *, uint) const = 0;  // virtual slot 13
    // No separate body
    virtual void FillLayerCache(uint, GameCore::Interfaces::IPlayerVisibility1::LayerEntryType *, uint) const = 0;  // virtual slot 14
    // No separate body
    virtual int GetLayerValue(uint, GameCore::VisibilityLayerTypes) const = 0;  // virtual slot 15
};
}
#endif // XP2 scaffold
