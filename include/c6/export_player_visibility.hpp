#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerVisibility
namespace GameCore::Exports {
class PlayerVisibility : public GameCore::Interfaces::IPlayerVisibility1 {
public:
    // XP2 declaration 0x2c914e0
    PlayerVisibility(GameCore::Map::Player::Visibility::Instance * pkPlayerVisibility);
    // XP2 declaration 0x2c91520
    PlayerVisibility(const GameCore::Cache::Map::Player::Visibility::Instance * pkPlayerVisibility);
    // XP2 declaration 0x2c91560
    ~PlayerVisibility();
    // XP2 declaration 0x2c91570
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c915e0
    virtual bool IsValid(const GameCore::PlotCoord & kLocation) const;  // virtual slot 2
    // XP2 declaration 0x2c91620
    virtual bool IsValid(int iX, int iY) const;  // virtual slot 3
    // XP2 declaration 0x2c91640
    virtual bool IsValid(uint uiPlotIndex) const;  // virtual slot 4
    // XP2 declaration 0x2c91660
    virtual bool IsRevealed(int iX, int iY) const;  // virtual slot 5
    // XP2 declaration 0x2c91680
    virtual bool IsRevealed(const GameCore::PlotCoord & kLocation) const;  // virtual slot 6
    // XP2 declaration 0x2c916a0
    virtual bool IsRevealed(uint uiPlotIndex) const;  // virtual slot 7
    // XP2 declaration 0x2c916c0
    virtual bool IsVisible(int iX, int iY) const;  // virtual slot 8
    // XP2 declaration 0x2c916e0
    virtual bool IsVisible(const GameCore::PlotCoord & kLocation) const;  // virtual slot 9
    // XP2 declaration 0x2c91700
    virtual bool IsVisible(uint uiPlotIndex) const;  // virtual slot 10
    // XP2 declaration 0x2c91720
    virtual bool IsLayerVisible(int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const;  // virtual slot 11
    // XP2 declaration 0x2c91740
    virtual bool IsLayerVisible(uint uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const;  // virtual slot 12
    // XP2 declaration 0x2c91760
    virtual void FillRevealedCache(bool * pkBuffer, uint uiBufferElementSize) const;  // virtual slot 13
    // XP2 declaration 0x2c91780
    virtual void FillLayerCache(uint uiLayerIndex, GameCore::Interfaces::IPlayerVisibility1::LayerEntryType * pkBuffer, uint uiBufferElementSize) const;  // virtual slot 14
    // XP2 declaration 0x2c917e0
    virtual int GetLayerValue(uint uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const;  // virtual slot 15
protected:
    GameCore::Map::Player::Visibility::Instance * m_pkPlayerVisibility;  // offset 0x8
    const GameCore::Cache::Map::Player::Visibility::Instance * m_pkCachePlayerVisibility;  // offset 0x10
    // XP2 declaration 0x2c915d0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c91840
    unsigned int IncrementReference();
    // XP2 declaration 0x2c91850
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c914c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c914d0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
