#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class ComponentID; }

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IUnitCommands1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93ef0
    static ::Types::GUID GetInterfaceId();
    virtual bool CanStart(const GameCore::Player::ComponentID &, GameCore::Unit::Commands::Types::TypeHash, const ::Data::TypedVariantMap &, bool, ::Data::TypedVariantMap *) const = 0;
    virtual void Request(const GameCore::Player::ComponentID &, GameCore::Unit::Commands::Types::TypeHash, const ::Data::TypedVariantMap &) const = 0;
};

} // namespace GameCore::Interfaces
