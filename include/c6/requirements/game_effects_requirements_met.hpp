#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::Met
namespace GameEffects::Requirements {
class Met : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2430bc0
    virtual ~Met();  // virtual slot 0
    // XP2 declaration 0x24544c0
    Met();
    // XP2 declaration 0x233aa20
    static const char * GetTypeName();
    // XP2 declaration 0x233aa30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x233aa50
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
