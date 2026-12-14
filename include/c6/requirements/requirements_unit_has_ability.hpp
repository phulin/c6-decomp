#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class UnitHasAbility : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2559c00
    UnitHasAbility() = default;
    // Linux XP2 RVA 0x2396ca0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_UNIT_HAS_ABILITY"; }
private:
    Unsubscribe m_OnUnitAbilityEarnedHandle{};
    Unsubscribe m_OnUnitAbilityRevokedHandle{};
    std::int32_t m_AbilityType{};

public:
    // XP2 declaration 0x2396cb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2396cc0
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2396e30
    // XP2 declaration 0x2396eb0
    void Destruct();
    // XP2 declaration 0x2396ed0
    GameEffects::RequirementState Test();
    // XP2 declaration 0x2396f20
    void OnUnitAbilityChanged(GameEffects::UnitReference unit, GameCore::UnitAbilityTypes ability);
};

} // namespace c6::requirements
