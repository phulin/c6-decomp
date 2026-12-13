#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerTypeMatches
namespace GameEffects::Requirements {
class PlayerTypeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2435360
    virtual ~PlayerTypeMatches();  // virtual slot 0
    // XP2 declaration 0x2538220
    PlayerTypeMatches();
    // XP2 declaration 0x2389470
    static const char * GetTypeName();
    // XP2 declaration 0x2389480
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2389490
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
