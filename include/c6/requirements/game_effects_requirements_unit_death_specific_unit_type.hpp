#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitDeathSpecificUnitType
namespace GameEffects::Requirements {
class UnitDeathSpecificUnitType : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2435610
    virtual ~UnitDeathSpecificUnitType();  // virtual slot 0
    // XP2 declaration 0x2557460
    UnitDeathSpecificUnitType();
    // XP2 declaration 0x2396440
    static const char * GetTypeName();
    // XP2 declaration 0x2396450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2396460
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
