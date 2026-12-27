#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class ComponentID; }

#include "GameCore/City/Commands/Types/TypeHash.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class ICityCommands1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b570
    static ::Types::GUID GetInterfaceId();
    virtual bool CanStart(const GameCore::Player::ComponentID &, GameCore::City::Commands::Types::TypeHash, const ::Data::TypedVariantMap &, bool, ::Data::TypedVariantMap *) = 0;
    virtual void Request(const GameCore::Player::ComponentID &, GameCore::City::Commands::Types::TypeHash, const ::Data::TypedVariantMap &) = 0;
};

} // namespace GameCore::Interfaces
