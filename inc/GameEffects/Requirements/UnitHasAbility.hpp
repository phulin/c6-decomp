#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/UnitAbilityTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Requirements {

class UnitHasAbility final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnUnitAbilityEarnedHandle;
    GameCore::Message::Handle m_OnUnitAbilityRevokedHandle;
    GameCore::UnitAbilityTypes m_AbilityType;
public:
    // XP2 declaration 0x2396e30
    // XP2 declaration 0x2396eb0
    virtual ~UnitHasAbility();
    // XP2 declaration 0x2396ca0
    static const char * GetTypeName();
    // XP2 declaration 0x2396cb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2396cc0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2396ed0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2396f20
    void OnUnitAbilityChanged(GameEffects::UnitReference unit, GameCore::UnitAbilityTypes ability);
};

} // namespace GameEffects::Requirements
