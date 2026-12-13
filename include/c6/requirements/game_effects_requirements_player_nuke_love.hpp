#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerNukeLover
namespace GameEffects::Requirements {
class PlayerNukeLover : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2534f90
    PlayerNukeLover();
    // XP2 declaration 0x23884c0
    // XP2 declaration 0x2388520
    virtual ~PlayerNukeLover();  // virtual slot 0
    // XP2 declaration 0x2388290
    static const char * GetTypeName();
    // XP2 declaration 0x23882a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23882b0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2388540
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2388660
    void OnTurnStarted(const GameEffects::PlayerReference player);
    int m_iUsedNukeValue;  // offset 0x88
    int m_iBuiltNukeValue;  // offset 0x8c
    int m_iTotalScoreThreshold;  // offset 0x90
    bool m_bBelowThreshold;  // offset 0x94
    GameCore::Message::Handle m_OnTurnStartedHandle;  // offset 0x98
};
}
#endif // XP2 scaffold
