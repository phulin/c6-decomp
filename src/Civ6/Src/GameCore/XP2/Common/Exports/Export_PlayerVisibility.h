#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::Player::Visibility { class Instance; }
namespace GameCore::Map::Player::Visibility { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerVisibility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class PlayerVisibility : public GameCore::Interfaces::IPlayerVisibility1 {
protected:
    GameCore::Map::Player::Visibility::Instance * m_pkPlayerVisibility;
    const GameCore::Cache::Map::Player::Visibility::Instance * m_pkCachePlayerVisibility;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c914e0
    PlayerVisibility(GameCore::Map::Player::Visibility::Instance * pkPlayerVisibility);
    // XP2 declaration 0x2c91520
    PlayerVisibility(const GameCore::Cache::Map::Player::Visibility::Instance * pkPlayerVisibility);
    // XP2 declaration 0x2c91560
    ~PlayerVisibility();
    // XP2 declaration 0x2c91570
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c915e0
    virtual bool IsValid(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c91620
    virtual bool IsValid(int iX, int iY) const;
    // XP2 declaration 0x2c91640
    virtual bool IsValid(uint uiPlotIndex) const;
    // XP2 declaration 0x2c91660
    virtual bool IsRevealed(int iX, int iY) const;
    // XP2 declaration 0x2c91680
    virtual bool IsRevealed(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c916a0
    virtual bool IsRevealed(uint uiPlotIndex) const;
    // XP2 declaration 0x2c916c0
    virtual bool IsVisible(int iX, int iY) const;
    // XP2 declaration 0x2c916e0
    virtual bool IsVisible(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c91700
    virtual bool IsVisible(uint uiPlotIndex) const;
    // XP2 declaration 0x2c91720
    virtual bool IsLayerVisible(int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const;
    // XP2 declaration 0x2c91740
    virtual bool IsLayerVisible(uint uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const;
    // XP2 declaration 0x2c91760
    virtual void FillRevealedCache(bool * pkBuffer, uint uiBufferElementSize) const;
    // XP2 declaration 0x2c91780
    virtual void FillLayerCache(uint uiLayerIndex, GameCore::Interfaces::IPlayerVisibility1::LayerEntryType * pkBuffer, uint uiBufferElementSize) const;
    // XP2 declaration 0x2c917e0
    virtual int GetLayerValue(uint uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const;
protected:
    // XP2 declaration 0x2c915d0
    virtual void Destroy();
    // XP2 declaration 0x2c91840
    unsigned int IncrementReference();
    // XP2 declaration 0x2c91850
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c914c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c914d0
    static void * operator new(size_t bytes);
};

inline unsigned int PlayerVisibility::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerVisibility::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerVisibility::~PlayerVisibility() = default;
}
