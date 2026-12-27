#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class ComponentID; }

#include "GameCore/City/Operations/Types/TypeHash.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class ICityOperations1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7c120
    static ::Types::GUID GetInterfaceId();
    virtual bool CanStart(const GameCore::Player::ComponentID &, GameCore::City::Operations::Types::TypeHash, const ::Data::TypedVariantMap &, bool, ::Data::TypedVariantMap *) = 0;
    virtual void Request(const GameCore::Player::ComponentID &, GameCore::City::Operations::Types::TypeHash, const ::Data::TypedVariantMap &) = 0;
};

} // namespace GameCore::Interfaces
