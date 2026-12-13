#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDiplomaticActionPreference
namespace GameEffects::Effects {
class AdjustDiplomaticActionPreference : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2431810
    // XP2 declaration 0x2431840
    virtual ~AdjustDiplomaticActionPreference();  // virtual slot 0
    // XP2 declaration 0x24808b0
    AdjustDiplomaticActionPreference();
    // XP2 declaration 0x2349e90
    static const char * GetTypeName();
    // XP2 declaration 0x2349ea0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2349eb0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2349fc0
    virtual bool Apply(GameEffects::PlayerReference player);  // virtual slot 13
    // XP2 declaration 0x234a050
    virtual bool Remove(GameEffects::PlayerReference player);  // virtual slot 14
private:
    bool m_favored;  // offset 0x8
    Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1, 0> > m_actions;  // offset 0x10
    GameEffects::PlayerReference m_owner;  // offset 0x28
};
}
#endif // XP2 scaffold
