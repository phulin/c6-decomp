#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameIsMultiplayer
namespace GameEffects::Requirements {
class GameIsMultiplayer : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x250f5f0
    GameIsMultiplayer();
    // XP2 declaration 0x237a350
    virtual ~GameIsMultiplayer();  // virtual slot 0
    // XP2 declaration 0x237a320
    static const char * GetTypeName();
    // XP2 declaration 0x237a330
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237a340
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x237a370
    virtual GameEffects::RequirementState Test();  // virtual slot 23
};
}
#endif // XP2 scaffold
