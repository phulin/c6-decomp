#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerainOfX
namespace GameEffects::Requirements {
class PlayerIsSuzerainOfX : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2530d30
    PlayerIsSuzerainOfX();
    // XP2 declaration 0x2386de0
    // XP2 declaration 0x2386e50
    virtual ~PlayerIsSuzerainOfX();  // virtual slot 0
    // XP2 declaration 0x2386cb0
    static const char * GetTypeName();
    // XP2 declaration 0x2386cc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2386cd0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2386e70
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2386fa0
    void OnPlayerGaveInfluenceToken(const GameEffects::PlayerReference & givingPlayer, const GameEffects::PlayerReference & recipientPlayer);
    GameCore::Message::Handle m_OnPlayerGaveInfluenceTokenEventHandle;  // offset 0x88
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;  // offset 0x98
    GameCore::LeaderTypes m_eLeaderType;  // offset 0xa8
};
}
#endif // XP2 scaffold
