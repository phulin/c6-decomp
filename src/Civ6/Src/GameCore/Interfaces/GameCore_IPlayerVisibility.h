#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IPlayerVisibility1 : public GameCore::Interfaces::ICvUnknown {
public:
    using LayerEntryType = int16;
    // XP2 declaration 0x2c91820
    static ::Types::GUID GetInterfaceId();
    virtual bool IsValid(const GameCore::PlotCoord &) const = 0;
    virtual bool IsValid(int, int) const = 0;
    virtual bool IsValid(uint) const = 0;
    virtual bool IsRevealed(int, int) const = 0;
    virtual bool IsRevealed(const GameCore::PlotCoord &) const = 0;
    virtual bool IsRevealed(uint) const = 0;
    virtual bool IsVisible(int, int) const = 0;
    virtual bool IsVisible(const GameCore::PlotCoord &) const = 0;
    virtual bool IsVisible(uint) const = 0;
    virtual bool IsLayerVisible(int, int, GameCore::VisibilityLayerTypes) const = 0;
    virtual bool IsLayerVisible(uint, GameCore::VisibilityLayerTypes) const = 0;
    virtual void FillRevealedCache(bool *, uint) const = 0;
    virtual void FillLayerCache(uint, GameCore::Interfaces::IPlayerVisibility1::LayerEntryType *, uint) const = 0;
    virtual int GetLayerValue(uint, GameCore::VisibilityLayerTypes) const = 0;
};

} // namespace GameCore::Interfaces
