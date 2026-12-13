#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerLeaderTypeMatches
namespace GameEffects::Requirements {
class PlayerLeaderTypeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2435320
    virtual ~PlayerLeaderTypeMatches();  // virtual slot 0
    // XP2 declaration 0x2532730
    PlayerLeaderTypeMatches();
    // XP2 declaration 0x2387250
    static const char * GetTypeName();
    // XP2 declaration 0x2387260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2387290
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
