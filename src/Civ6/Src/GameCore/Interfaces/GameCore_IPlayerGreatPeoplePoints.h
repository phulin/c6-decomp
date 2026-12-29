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
