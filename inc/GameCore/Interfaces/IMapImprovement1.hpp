#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Player { class ComponentID; }

#include "GameCore/DirectionTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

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
