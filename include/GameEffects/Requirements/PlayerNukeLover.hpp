#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerNukeLover : public GameEffects::Requirements::SimpleRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23882b0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    ~PlayerNukeLover() override;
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
