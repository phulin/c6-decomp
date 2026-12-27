#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerDiploVPLead final : public GameEffects::Requirements::SimpleRequirement {
    int m_MinimumDelta;
    float m_Ratio;
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;
public:
    // XP2 declaration 0x23f2910
    // XP2 declaration 0x23f2970
    virtual ~PlayerDiploVPLead();
    // XP2 declaration 0x23f2760
    static const char * GetTypeName();
    // XP2 declaration 0x23f2770
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23f2780
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23f2990
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23f2aa0
    void OnPlayerTurnStart(const GameEffects::PlayerReference & player);
};

} // namespace GameEffects::Requirements
