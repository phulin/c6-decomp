#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasGreatPerson
namespace GameEffects::Requirements {
class PlayerHasGreatPerson : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x25c5a20
    PlayerHasGreatPerson();
    // XP2 declaration 0x23bda60
    // XP2 declaration 0x23bdb30
    virtual ~PlayerHasGreatPerson();  // virtual slot 0
    // XP2 declaration 0x23bd7a0
    static const char * GetTypeName();
    // XP2 declaration 0x23bd7b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bd7c0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x23bdb50
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x23bdcc0
    void OnUnitChanged(GameCore::Unit::Instance * pkUnit);
    GameCore::Message::Handle m_OnGreatPersonCreated;  // offset 0x88
    GameCore::Message::Handle m_OnGreatPersonActivated;  // offset 0x98
    GameCore::Message::Handle m_OnUnitRetreated;  // offset 0xa8
    GameCore::Message::Handle m_OnUnitDestroyed;  // offset 0xb8
    GameCore::GreatPersonIndividualTypes m_eGreatPerson;  // offset 0xc8
};
}
#endif // XP2 scaffold
