#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::RandomValueLessThan
namespace GameEffects::Requirements {
class RandomValueLessThan : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2435590
    virtual ~RandomValueLessThan();  // virtual slot 0
    // XP2 declaration 0x254e690
    RandomValueLessThan();
    // XP2 declaration 0x2390e80
    static const char * GetTypeName();
    // XP2 declaration 0x2390e90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2390ea0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
