#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerVisibilityManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlayerVisibilityManager1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::Interfaces::IPlayerVisibility1 * GetVisibility(GameCore::PlayerTypes ePlayer) = 0;
    virtual const GameCore::Interfaces::IPlayerVisibility1 * GetVisibility(GameCore::PlayerTypes ePlayer) const = 0;
    virtual bool IsValid(int iX, int iY) const = 0;
    virtual bool IsValid(GameCore::PlotCoord kLocation) const = 0;
    virtual bool IsValid(unsigned int uiPlotIndex) const = 0;
    virtual bool IsRevealed(GameCore::PlayerTypes ePlayer, int iX, int iY) const = 0;
    virtual bool IsVisible(GameCore::PlayerTypes ePlayer, int iX, int iY) const = 0;
    virtual bool IsLayerVisible(GameCore::PlayerTypes ePlayer, int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const = 0;
    virtual bool IsVisibleToAnyHuman(int iX, int iY) const = 0;
    virtual bool IsVisibleToAnyPlayer(int iX, int iY) const = 0;
    virtual unsigned int GetLayerCount() const = 0;
    virtual unsigned int GetLayerIndexID(unsigned int uiIndex) const = 0;
    virtual int GetLayerValue(GameCore::PlayerTypes ePlayer, unsigned int uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const = 0;
    virtual int ChangeVisibilityCount(GameCore::PlayerTypes ePlayer, unsigned int uiPlotIndex, int iDelta) = 0;
};

} // namespace GameCore::Interfaces
