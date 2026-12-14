#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IPlayerVisibility1.hpp"

namespace GameCore::Exports {

class PlayerVisibility : public GameCore::Interfaces::IPlayerVisibility1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    PlayerVisibility(GameCore::Map::Player::Visibility::Instance * pkPlayerVisibility);
    PlayerVisibility(const GameCore::Cache::Map::Player::Visibility::Instance * pkPlayerVisibility);
    ~PlayerVisibility();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c915e0
    bool IsValid(const GameCore::PlotCoord & kLocation) const override;
    // XP2 declaration 0x2c91620
    bool IsValid(int iX, int iY) const override;
    // XP2 declaration 0x2c91640
    bool IsValid(unsigned int uiPlotIndex) const override;
    // XP2 declaration 0x2c91660
    bool IsRevealed(int iX, int iY) const override;
    // XP2 declaration 0x2c91680
    bool IsRevealed(const GameCore::PlotCoord & kLocation) const override;
    // XP2 declaration 0x2c916a0
    bool IsRevealed(unsigned int uiPlotIndex) const override;
    // XP2 declaration 0x2c916c0
    bool IsVisible(int iX, int iY) const override;
    // XP2 declaration 0x2c916e0
    bool IsVisible(const GameCore::PlotCoord & kLocation) const override;
    // XP2 declaration 0x2c91700
    bool IsVisible(unsigned int uiPlotIndex) const override;
    // XP2 declaration 0x2c91720
    bool IsLayerVisible(int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const override;
    // XP2 declaration 0x2c91740
    bool IsLayerVisible(unsigned int uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const override;
    // XP2 declaration 0x2c91760
    void FillRevealedCache(bool * pkBuffer, unsigned int uiBufferElementSize) const override;
    // XP2 declaration 0x2c91780
    // DWARF: virtual void FillLayerCache(uint uiLayerIndex, GameCore::Interfaces::IPlayerVisibility1::LayerEntryType * pkBuffer, uint uiBufferElementSize) const;
    void FillLayerCache(unsigned int uiLayerIndex, xp2::Type<"GameCore::Interfaces::IPlayerVisibility1::LayerEntryType"> * pkBuffer, unsigned int uiBufferElementSize) const override;
    // XP2 declaration 0x2c917e0
    int GetLayerValue(unsigned int uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Map::Player::Visibility::Instance * m_pkPlayerVisibility;  // 0x8
    const GameCore::Cache::Map::Player::Visibility::Instance * m_pkCachePlayerVisibility;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
