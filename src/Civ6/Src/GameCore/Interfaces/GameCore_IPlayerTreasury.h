#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::PlayerTreasury::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IPlayerTreasury1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c910a0
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::FixedPoint GetGoldYield() const = 0;
    virtual GameCore::FixedPoint GetGoldBalance() const = 0;
    virtual int GetTotalMaintenance() const = 0;
    virtual int GetBuildingMaintenance() const = 0;
    virtual int GetDistrictMaintenance() const = 0;
    virtual int GetUnitMaintenance() const = 0;
    virtual int GetWMDMaintenance() const = 0;
    virtual bool CanAfford(uint, uint, GameCore::MilitaryFormationTypes) const = 0;
    virtual void FillCache(GameCore::PlayerTreasury::Reflection::Variants1 *) const = 0;
};

} // namespace GameCore::Interfaces
