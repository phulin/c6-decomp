#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class CityHasCounterspy : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25007f0
    CityHasCounterspy() = default;
    // Linux XP2 RVA 0x2375810
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_HAS_COUNTERSPY"; }
private:
    Unsubscribe m_OnUnitDestroyedHandle{};
    Unsubscribe m_OnUnitMovedHandle{};

public:
    // XP2 declaration 0x2375820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2375830
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2375970
    // XP2 declaration 0x23759f0
    void Destruct();
    // XP2 declaration 0x2375a10
    GameEffects::RequirementState Test();
    // XP2 declaration 0x2375ba0
    void OnUnitDestroyed(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2375c30
    void OnUnitMoved(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kFrom, const GameCore::PlotCoord & kTo);
};

} // namespace c6::requirements
