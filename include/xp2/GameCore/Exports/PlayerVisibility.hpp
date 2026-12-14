#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IPlayerVisibility1.hpp"

namespace xp2::GameCore::Exports {

class PlayerVisibility : public GameCore::Interfaces::IPlayerVisibility1 {
public:
    // XP2 declaration 0x2c914c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c914d0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c914e0
    PlayerVisibility(GameCore::Map::Player::Visibility::Instance * pkPlayerVisibility);
    // XP2 declaration 0x2c91520
    PlayerVisibility(const GameCore::Cache::Map::Player::Visibility::Instance * pkPlayerVisibility);
    // XP2 declaration 0x2c91560
    ~PlayerVisibility();
    // XP2 declaration 0x2c91570
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c915d0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c915e0
    virtual bool IsValid(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c91620
    virtual bool IsValid(int iX, int iY) const;
    // XP2 declaration 0x2c91640
    virtual bool IsValid(unsigned int uiPlotIndex) const;
    // XP2 declaration 0x2c91660
    virtual bool IsRevealed(int iX, int iY) const;
    // XP2 declaration 0x2c91680
    virtual bool IsRevealed(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c916a0
    virtual bool IsRevealed(unsigned int uiPlotIndex) const;
    // XP2 declaration 0x2c916c0
    virtual bool IsVisible(int iX, int iY) const;
    // XP2 declaration 0x2c916e0
    virtual bool IsVisible(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c91700
    virtual bool IsVisible(unsigned int uiPlotIndex) const;
    // XP2 declaration 0x2c91720
    virtual bool IsLayerVisible(int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const;
    // XP2 declaration 0x2c91740
    virtual bool IsLayerVisible(unsigned int uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const;
    // XP2 declaration 0x2c91760
    virtual void FillRevealedCache(bool * pkBuffer, unsigned int uiBufferElementSize) const;
    // XP2 declaration 0x2c91780
    // DWARF: virtual void FillLayerCache(uint uiLayerIndex, GameCore::Interfaces::IPlayerVisibility1::LayerEntryType * pkBuffer, uint uiBufferElementSize) const;
    virtual void FillLayerCache(unsigned int uiLayerIndex, xp2::Type<"GameCore::Interfaces::IPlayerVisibility1::LayerEntryType"> * pkBuffer, unsigned int uiBufferElementSize) const;
    // XP2 declaration 0x2c917e0
    virtual int GetLayerValue(unsigned int uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const;
protected:
    // XP2 declaration 0x2c91840
    unsigned int IncrementReference();
    // XP2 declaration 0x2c91850
    unsigned int DecrementReference();
private:
    GameCore::Map::Player::Visibility::Instance * m_pkPlayerVisibility;  // 0x8
    const GameCore::Cache::Map::Player::Visibility::Instance * m_pkCachePlayerVisibility;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
