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

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IMapUnits1::GetInterfaceId() {
    static const ::Types::GUID id = {0xee392216, 0xe150, 0x4ba4,
            {0xbc, 0x71, 0xf5, 0xba, 0x7f, 0x68, 0x0d, 0xe4}};
    return id;
}
}
