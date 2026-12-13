#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityIsOriginalCapital
namespace GameEffects::Requirements {
class CityIsOriginalCapital : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2434fa0
    virtual ~CityIsOriginalCapital();  // virtual slot 0
    // XP2 declaration 0x2503190
    CityIsOriginalCapital();
    // XP2 declaration 0x23771c0
    static const char * GetTypeName();
    // XP2 declaration 0x23771d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23771e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
