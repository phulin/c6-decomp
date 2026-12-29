#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class ComponentIDFixedVector; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IMapUnits1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8c270
    static ::Types::GUID GetInterfaceId();
    virtual int GetLayerCount() const = 0;
    virtual int GetLayerIDIndex(uint) const = 0;
    virtual uint GetLayerIndexID(int) const = 0;
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnits(int, int, uint) const = 0;
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnitsByIndex(int, int, int) const = 0;
    virtual uint GetUnitLayer(const GameCore::Player::ComponentID &, int, int) const = 0;
    virtual int GetUnitCount(int, int, uint) const = 0;
    virtual int GetUnitCountByIndex(int, int, int) const = 0;
};

} // namespace GameCore::Interfaces
