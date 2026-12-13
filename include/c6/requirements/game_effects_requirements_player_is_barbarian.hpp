#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsBarbarian
namespace GameEffects::Requirements {
class PlayerIsBarbarian : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2435260
    virtual ~PlayerIsBarbarian();  // virtual slot 0
    // XP2 declaration 0x252cd20
    PlayerIsBarbarian();
    // XP2 declaration 0x2385e90
    static const char * GetTypeName();
    // XP2 declaration 0x2385ea0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2385eb0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
