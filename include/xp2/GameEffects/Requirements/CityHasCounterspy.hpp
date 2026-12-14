#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasCounterspy : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2375820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2375830
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2375970
    // XP2 declaration 0x23759f0
    virtual ~CityHasCounterspy();
private:
    // XP2 declaration 0x2375a10
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2375ba0
    void OnUnitDestroyed(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2375c30
    void OnUnitMoved(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kFrom, const GameCore::PlotCoord & kTo);
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitDestroyedHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
