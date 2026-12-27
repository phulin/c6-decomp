#pragma once

#include "Libraries.hpp"

namespace GameCore::Interfaces { class IPlayerVisibility1; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/VisibilityLayerTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class IPlayerVisibilityManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c91e50
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::Interfaces::IPlayerVisibility1 * GetVisibility(GameCore::PlayerTypes) = 0;
    virtual const GameCore::Interfaces::IPlayerVisibility1 * GetVisibility(GameCore::PlayerTypes) const = 0;
    virtual bool IsValid(int, int) const = 0;
    virtual bool IsValid(GameCore::PlotCoord) const = 0;
    virtual bool IsValid(uint) const = 0;
    virtual bool IsRevealed(GameCore::PlayerTypes, int, int) const = 0;
    virtual bool IsVisible(GameCore::PlayerTypes, int, int) const = 0;
    virtual bool IsLayerVisible(GameCore::PlayerTypes, int, int, GameCore::VisibilityLayerTypes) const = 0;
    virtual bool IsVisibleToAnyHuman(int, int) const = 0;
    virtual bool IsVisibleToAnyPlayer(int, int) const = 0;
    virtual uint GetLayerCount() const = 0;
    virtual uint GetLayerIndexID(uint) const = 0;
    virtual int GetLayerValue(GameCore::PlayerTypes, uint, GameCore::VisibilityLayerTypes) const = 0;
    virtual int ChangeVisibilityCount(GameCore::PlayerTypes, uint, int) = 0;
};

} // namespace GameCore::Interfaces
