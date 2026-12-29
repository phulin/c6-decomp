#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::PlayerReligion::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IPlayerReligion1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c90310
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::FixedPoint GetFaithYield() const = 0;
    virtual GameCore::FixedPoint GetFaithBalance() const = 0;
    virtual bool CanAfford(uint, uint, GameCore::MilitaryFormationTypes) const = 0;
    virtual void FillCache(GameCore::PlayerReligion::Reflection::Variants1 *) const = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerReligion_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerReligion1::GetInterfaceId() {
    static const ::Types::GUID id = {0x286f6972, 0x1f1a, 0x4670,
            {0xa3, 0x9e, 0x3e, 0x2d, 0x50, 0x56, 0x89, 0x26}};
    return id;
}
}
