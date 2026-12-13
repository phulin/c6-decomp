#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerLeaderTagMatches
namespace GameEffects::Requirements {
class PlayerLeaderTagMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2435300
    virtual ~PlayerLeaderTagMatches();  // virtual slot 0
    // XP2 declaration 0x2531f40
    PlayerLeaderTagMatches();
    // XP2 declaration 0x23870d0
    static const char * GetTypeName();
    // XP2 declaration 0x23870e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2387110
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
