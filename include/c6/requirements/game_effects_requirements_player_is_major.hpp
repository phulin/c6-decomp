#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsMajor
namespace GameEffects::Requirements {
class PlayerIsMajor : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2435280
    virtual ~PlayerIsMajor();  // virtual slot 0
    // XP2 declaration 0x252e540
    PlayerIsMajor();
    // XP2 declaration 0x2386400
    static const char * GetTypeName();
    // XP2 declaration 0x2386410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2386420
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
