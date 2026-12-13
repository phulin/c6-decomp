#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::NotMet
namespace GameEffects::Requirements {
class NotMet : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2430c00
    virtual ~NotMet();  // virtual slot 0
    // XP2 declaration 0x24554a0
    NotMet();
    // XP2 declaration 0x233aaa0
    static const char * GetTypeName();
    // XP2 declaration 0x233aab0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x233aad0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
