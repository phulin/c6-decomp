#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityLocationMatches
namespace GameEffects::Requirements {
class CityLocationMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2434fc0
    virtual ~CityLocationMatches();  // virtual slot 0
    // XP2 declaration 0x25049a0
    CityLocationMatches();
    // XP2 declaration 0x23776f0
    static const char * GetTypeName();
    // XP2 declaration 0x2377700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2377770
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
