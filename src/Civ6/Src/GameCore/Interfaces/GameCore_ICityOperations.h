#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class ICityOperations1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7c120
    static ::Types::GUID GetInterfaceId();
    virtual bool CanStart(const GameCore::Player::ComponentID &, GameCore::City::Operations::Types::TypeHash, const ::Data::TypedVariantMap &, bool, ::Data::TypedVariantMap *) = 0;
    virtual void Request(const GameCore::Player::ComponentID &, GameCore::City::Operations::Types::TypeHash, const ::Data::TypedVariantMap &) = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c7c120
inline ::Types::GUID ICityOperations1::GetInterfaceId() {
    static const ::Types::GUID id = {0xfc304958, 0x382d, 0x4918, {0x81, 0x6c, 0xd7, 0x78, 0x94, 0x50, 0xb8, 0x71}};
    return id;
}

} // namespace GameCore::Interfaces
