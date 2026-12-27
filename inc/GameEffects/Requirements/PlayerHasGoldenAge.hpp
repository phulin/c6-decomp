#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerHasGoldenAge final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerGoldenAgeChanged;
public:
    // XP2 declaration 0x23bd610
    // XP2 declaration 0x23bd670
    virtual ~PlayerHasGoldenAge();
    // XP2 declaration 0x23bd540
    static const char * GetTypeName();
    // XP2 declaration 0x23bd550
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bd560
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bd690
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bd710
    void OnPlayerGoldenAgeChanged(GameCore::PlayerTypes player, bool hasGoldenAge);
};

} // namespace GameEffects::Requirements
