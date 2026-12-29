#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class IPlayerVisibility1; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerVisibility.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerVisibilityManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0x1585d10b, 0x80ea, 0x4c4c,
            {0x91, 0x46, 0x21, 0xef, 0xc0, 0x9d, 0x03, 0xcf}};
    return id;
}
}
