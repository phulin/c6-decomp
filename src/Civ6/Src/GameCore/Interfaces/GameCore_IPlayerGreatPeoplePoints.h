#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::PlayerGreatPeoplePoints::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IPlayerGreatPeoplePoints1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8fbe0
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::FixedPoint GetPointsTotal(uint) = 0;
    virtual void SetPointsTotal(uint, GameCore::FixedPoint) = 0;
    virtual void ChangePointsTotal(uint, GameCore::FixedPoint) = 0;
    virtual GameCore::FixedPoint CalculatePointsPerTurn(uint) = 0;
    virtual void FillCache(GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 *) = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerGreatPeoplePoints_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerGreatPeoplePoints1::GetInterfaceId() {
    static const ::Types::GUID id = {0x82f77eb0, 0x13c0, 0x483c,
            {0xb4, 0x73, 0x7e, 0x33, 0x55, 0x7d, 0xd7, 0x86}};
    return id;
}
}
