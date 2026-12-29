#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IMapImprovement1 : public GameCore::Interfaces::ICvUnknown {
public:
    using PropertyMap = ::Data::TypedVariantKeyedContainer;
    // XP2 declaration 0x2c8b790
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::ImprovementTypes GetType() const = 0;
    virtual GameCore::PlayerTypes GetOwner() const = 0;
    virtual GameCore::Player::ComponentID GetID() const = 0;
    virtual bool HasDirection(GameCore::DirectionTypes) const = 0;
    virtual uint GetDirections() const = 0;
    virtual bool IsPillaged() const = 0;
    virtual const GameCore::Interfaces::IMapImprovement1::PropertyMap & GetProperties() const = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8b790
inline ::Types::GUID IMapImprovement1::GetInterfaceId() {
    static const ::Types::GUID id = {0xbe854ee8, 0x7acf, 0x4228, {0xbf, 0x06, 0x4b, 0x3c, 0xef, 0xb1, 0x40, 0x53}};
    return id;
}

} // namespace GameCore::Interfaces
