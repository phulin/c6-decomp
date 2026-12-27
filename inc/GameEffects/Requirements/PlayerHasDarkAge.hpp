#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerHasDarkAge final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerDarkAgeChanged;
public:
    // XP2 declaration 0x23bcbc0
    // XP2 declaration 0x23bcc20
    virtual ~PlayerHasDarkAge();
    // XP2 declaration 0x23bcaf0
    static const char * GetTypeName();
    // XP2 declaration 0x23bcb00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bcb10
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bcc40
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bccc0
    void OnPlayerDarkAgeChanged(GameCore::PlayerTypes player, bool hasGoldenAge);
};

} // namespace GameEffects::Requirements
