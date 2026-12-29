#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCommands.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class ICityCommands1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b570
    static ::Types::GUID GetInterfaceId();
    virtual bool CanStart(const GameCore::Player::ComponentID &, GameCore::City::Commands::Types::TypeHash, const ::Data::TypedVariantMap &, bool, ::Data::TypedVariantMap *) = 0;
    virtual void Request(const GameCore::Player::ComponentID &, GameCore::City::Commands::Types::TypeHash, const ::Data::TypedVariantMap &) = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c7b570
inline ::Types::GUID ICityCommands1::GetInterfaceId() {
    static const ::Types::GUID id = {0x3859ba96, 0x9c6e, 0x4b02, {0x80, 0xa2, 0xf1, 0xf2, 0xaf, 0xee, 0xac, 0x6a}};
    return id;
}

} // namespace GameCore::Interfaces
