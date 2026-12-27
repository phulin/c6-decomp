#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerExplorationLead final : public GameEffects::Requirements::SimpleRequirement {
    int m_MinimumDelta;
    float m_ExplorationRatio;
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;
public:
    // XP2 declaration 0x237e900
    // XP2 declaration 0x237e960
    virtual ~PlayerExplorationLead();
    // XP2 declaration 0x237e750
    static const char * GetTypeName();
    // XP2 declaration 0x237e760
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237e770
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237e980
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237ea50
    void OnPlayerTurnStart(const GameEffects::PlayerReference & player);
};

} // namespace GameEffects::Requirements
