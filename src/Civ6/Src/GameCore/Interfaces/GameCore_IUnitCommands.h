#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class IUnitCommands1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93ef0
    static ::Types::GUID GetInterfaceId();
    virtual bool CanStart(const GameCore::Player::ComponentID &, GameCore::Unit::Commands::Types::TypeHash, const ::Data::TypedVariantMap &, bool, ::Data::TypedVariantMap *) const = 0;
    virtual void Request(const GameCore::Player::ComponentID &, GameCore::Unit::Commands::Types::TypeHash, const ::Data::TypedVariantMap &) const = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c93ef0
inline ::Types::GUID IUnitCommands1::GetInterfaceId() {
    static const ::Types::GUID id = {0x281d12e8, 0xafc, 0x4373, {0x89, 0x4e, 0xc7, 0x7e, 0x00, 0x63, 0xbd, 0x18}};
    return id;
}

} // namespace GameCore::Interfaces
