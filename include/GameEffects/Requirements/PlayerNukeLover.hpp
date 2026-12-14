#pragma once

#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"
#include "c6/requirements/requirements.hpp"

namespace GameEffects::Requirements {

class PlayerNukeLover : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2388290
    static const char * GetTypeName();
    // XP2 declaration 0x23882a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23882b0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x23884c0
    // XP2 declaration 0x2388520
    virtual ~PlayerNukeLover();
private:
    // XP2 declaration 0x2388540
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2388660
    void OnTurnStarted(const GameEffects::PlayerReference player);
public:
    // XP2 declaration 0x2534f90
    PlayerNukeLover();
private:
    int m_iUsedNukeValue;  // 0x88
    int m_iBuiltNukeValue;  // 0x8c
    int m_iTotalScoreThreshold;  // 0x90
    bool m_bBelowThreshold;  // 0x94
    GameCore::Message::Handle m_OnTurnStartedHandle;  // 0x98
};

} // namespace GameEffects::Requirements
