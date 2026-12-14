#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/IPlotInterface.hpp"
#include "xp2/GameEffects/IRandomInterface.hpp"
#include "xp2/GameEffects/IUnitDeathInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class UnitDeath : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface, public GameEffects::IPlotInterface, public GameEffects::IUnitDeathInterface, public GameEffects::IRandomInterface {
public:
    // XP2 declaration 0x2373470
    virtual ~UnitDeath();
    // XP2 declaration 0x23734b0
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23734f0
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x2373650
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
private:
    int m_UniqueID;  // 0x118
    GameCore::UnitTypes m_VictimUnit;  // 0x11c
    GameCore::PlayerTypes m_VictimPlayer;  // 0x120
    GameCore::PlayerTypes m_KillingPlayer;  // 0x124
    GameCore::UnitTypes m_KillingUnit;  // 0x128
    GameCore::DistrictTypes m_KillingDistrict;  // 0x12c
    GameCore::PlotCoord m_PlotID;  // 0x130
    int m_Turn;  // 0x138
    xp2::Type<"int[3]"> m_RandNumbers;  // 0x13c
};

} // namespace xp2::GameEffects::Objects
