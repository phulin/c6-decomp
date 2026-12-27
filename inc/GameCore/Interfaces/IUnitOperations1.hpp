#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class ComponentID; }

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IUnitOperations1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94380
    static ::Types::GUID GetInterfaceId();
    virtual bool CanStart(const GameCore::Player::ComponentID &, GameCore::Unit::Operations::Types::TypeHash, const ::Data::TypedVariantMap &, bool, ::Data::TypedVariantMap *) const = 0;
    virtual void Request(const GameCore::Player::ComponentID &, GameCore::Unit::Operations::Types::TypeHash, const ::Data::TypedVariantMap &) const = 0;
};

} // namespace GameCore::Interfaces
