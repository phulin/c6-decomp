#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerVisibilityManager1
namespace GameCore::Interfaces {
class IPlayerVisibilityManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c91e30
    IPlayerVisibilityManager1();
    // XP2 declaration 0x2c91e50
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::Interfaces::IPlayerVisibility1 * GetVisibility(GameCore::PlayerTypes) = 0;  // virtual slot 2
    // No separate body
    virtual const GameCore::Interfaces::IPlayerVisibility1 * GetVisibility(GameCore::PlayerTypes) const = 0;  // virtual slot 3
    // No separate body
    virtual bool IsValid(int, int) const = 0;  // virtual slot 4
    // No separate body
    virtual bool IsValid(GameCore::PlotCoord) const = 0;  // virtual slot 5
    // No separate body
    virtual bool IsValid(uint) const = 0;  // virtual slot 6
    // No separate body
    virtual bool IsRevealed(GameCore::PlayerTypes, int, int) const = 0;  // virtual slot 7
    // No separate body
    virtual bool IsVisible(GameCore::PlayerTypes, int, int) const = 0;  // virtual slot 8
    // No separate body
    virtual bool IsLayerVisible(GameCore::PlayerTypes, int, int, GameCore::VisibilityLayerTypes) const = 0;  // virtual slot 9
    // No separate body
    virtual bool IsVisibleToAnyHuman(int, int) const = 0;  // virtual slot 10
    // No separate body
    virtual bool IsVisibleToAnyPlayer(int, int) const = 0;  // virtual slot 11
    // No separate body
    virtual uint GetLayerCount() const = 0;  // virtual slot 12
    // No separate body
    virtual uint GetLayerIndexID(uint) const = 0;  // virtual slot 13
    // No separate body
    virtual int GetLayerValue(GameCore::PlayerTypes, uint, GameCore::VisibilityLayerTypes) const = 0;  // virtual slot 14
    // No separate body
    virtual int ChangeVisibilityCount(GameCore::PlayerTypes, uint, int) = 0;  // virtual slot 15
};
}
#endif // XP2 scaffold
