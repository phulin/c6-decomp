#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/RequirementSetReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class RequirementSetIsMet final : public GameEffects::Requirements::SimpleRequirement {
    GameEffects::RequirementSetReference m_RequirementSet;
    GameCore::Message::Handle m_OnRequirementSetStateChangedHandle;
public:
    // XP2 declaration 0x23913a0
    // XP2 declaration 0x2391430
    virtual ~RequirementSetIsMet();
    // XP2 declaration 0x23911d0
    static const char * GetTypeName();
    // XP2 declaration 0x23911e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2391470
    virtual bool References(const GameEffects::ModifierObjectReference & object) const;
private:
    // XP2 declaration 0x23911f0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2391450
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
