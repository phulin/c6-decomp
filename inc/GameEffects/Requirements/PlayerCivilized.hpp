#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerCivilized final : public GameEffects::Requirements::SimpleRequirement {
    int m_iClearedBanditCampValue;
    int m_iIgnoredBanditCampValue;
    int m_iCampToCityDistanceThreshold;
    int m_iTotalScoreThreshold;
    bool m_bBelowThreshold;
    GameCore::Message::Handle m_OnTurnStartedHandle;
public:
    // XP2 declaration 0x237c980
    // XP2 declaration 0x237c9e0
    virtual ~PlayerCivilized();
    // XP2 declaration 0x237c6f0
    static const char * GetTypeName();
    // XP2 declaration 0x237c700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237c710
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237ca00
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237cc00
    void OnTurnStarted(const GameEffects::PlayerReference player);
};

} // namespace GameEffects::Requirements
