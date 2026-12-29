#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class IUnitOperations1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94380
    static ::Types::GUID GetInterfaceId();
    virtual bool CanStart(const GameCore::Player::ComponentID &, GameCore::Unit::Operations::Types::TypeHash, const ::Data::TypedVariantMap &, bool, ::Data::TypedVariantMap *) const = 0;
    virtual void Request(const GameCore::Player::ComponentID &, GameCore::Unit::Operations::Types::TypeHash, const ::Data::TypedVariantMap &) const = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c94380
inline ::Types::GUID IUnitOperations1::GetInterfaceId() {
    static const ::Types::GUID id = {0xb27f0bf, 0x1f25, 0x45c6, {0xb1, 0x19, 0x4c, 0x71, 0xc5, 0x03, 0xfa, 0xbf}};
    return id;
}

} // namespace GameCore::Interfaces
