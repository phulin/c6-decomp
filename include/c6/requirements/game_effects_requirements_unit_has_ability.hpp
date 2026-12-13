#pragma once

#include "c6/requirements.hpp"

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
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitHasAbility
namespace GameEffects::Requirements {
class UnitHasAbility : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2396e30
    // XP2 declaration 0x2396eb0
    virtual ~UnitHasAbility();  // virtual slot 0
    // XP2 declaration 0x2396cb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2396cc0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2396ed0
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2396f20
    void OnUnitAbilityChanged(GameEffects::UnitReference unit, GameCore::UnitAbilityTypes ability);
    GameCore::Message::Handle m_OnUnitAbilityEarnedHandle;  // offset 0x88
    GameCore::Message::Handle m_OnUnitAbilityRevokedHandle;  // offset 0x98
    GameCore::UnitAbilityTypes m_AbilityType;  // offset 0xa8
};
}
#endif // XP2 scaffold
