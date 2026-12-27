#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerNukeLover final : public GameEffects::Requirements::SimpleRequirement {
    int m_iUsedNukeValue;
    int m_iBuiltNukeValue;
    int m_iTotalScoreThreshold;
    bool m_bBelowThreshold;
    GameCore::Message::Handle m_OnTurnStartedHandle;
public:
    // XP2 declaration 0x23884c0
    // XP2 declaration 0x2388520
    virtual ~PlayerNukeLover();
    // XP2 declaration 0x2388290
    static const char * GetTypeName();
    // XP2 declaration 0x23882a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23882b0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2388540
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2388660
    void OnTurnStarted(const GameEffects::PlayerReference player);
};

} // namespace GameEffects::Requirements
