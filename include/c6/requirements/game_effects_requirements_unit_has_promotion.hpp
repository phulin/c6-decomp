#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitHasPromotion
namespace GameEffects::Requirements {
class UnitHasPromotion : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2435690
    virtual ~UnitHasPromotion();  // virtual slot 0
    // XP2 declaration 0x255a630
    UnitHasPromotion();
    // XP2 declaration 0x2396fb0
    static const char * GetTypeName();
    // XP2 declaration 0x2396fc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2396fd0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
