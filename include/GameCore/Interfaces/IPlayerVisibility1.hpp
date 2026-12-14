#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerVisibility1 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlayerVisibility1();
    static ::Types::GUID GetInterfaceId();

    virtual bool IsValid(const GameCore::PlotCoord & kLocation) const = 0;
    virtual bool IsValid(int iX, int iY) const = 0;
    virtual bool IsValid(unsigned int uiPlotIndex) const = 0;
    virtual bool IsRevealed(int iX, int iY) const = 0;
    virtual bool IsRevealed(const GameCore::PlotCoord & kLocation) const = 0;
    virtual bool IsRevealed(unsigned int uiPlotIndex) const = 0;
    virtual bool IsVisible(int iX, int iY) const = 0;
    virtual bool IsVisible(const GameCore::PlotCoord & kLocation) const = 0;
    virtual bool IsVisible(unsigned int uiPlotIndex) const = 0;
    virtual bool IsLayerVisible(int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const = 0;
    virtual bool IsLayerVisible(unsigned int uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const = 0;
    virtual void FillRevealedCache(bool * pkBuffer, unsigned int uiBufferElementSize) const = 0;
    virtual void FillLayerCache(unsigned int uiLayerIndex, xp2::Type<"GameCore::Interfaces::IPlayerVisibility1::LayerEntryType"> * pkBuffer, unsigned int uiBufferElementSize) const = 0;
    virtual int GetLayerValue(unsigned int uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const = 0;
};

} // namespace GameCore::Interfaces
