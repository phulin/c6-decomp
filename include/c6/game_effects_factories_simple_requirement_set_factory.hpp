#pragma once

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll>
namespace GameEffects::Factories {
class RequirementSetFactory<GameEffects::RequirementSets::TestAll> : public GameEffects::IRequirementSetFactory {
private:
    /* template argument RequirementSet = GameEffects::RequirementSets::TestAll */
public:
    // XP2 declaration 0x244cd90
    RequirementSetFactory();
    // No separate body
    RequirementSetFactory(const GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll> &);
    // No separate body
    RequirementSetFactory(GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll> &&);
    // No separate body
    GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll> & operator=(const GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll> &);
    // No separate body
    GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll> & operator=(GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll> &&);
    // XP2 declaration 0x244d030
    virtual ~RequirementSetFactory();  // virtual slot 0
    // XP2 declaration 0x244d050
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x244d060
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x244d070
    virtual GameEffects::RequirementSetReference Create(const GameEffects::RequirementSetParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x244d120
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementSetDefinitionReference & definition) const;  // virtual slot 5
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny>
namespace GameEffects::Factories {
class RequirementSetFactory<GameEffects::RequirementSets::TestAny> : public GameEffects::IRequirementSetFactory {
private:
    /* template argument RequirementSet = GameEffects::RequirementSets::TestAny */
public:
    // XP2 declaration 0x244d560
    RequirementSetFactory();
    // No separate body
    RequirementSetFactory(const GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny> &);
    // No separate body
    RequirementSetFactory(GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny> &&);
    // No separate body
    GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny> & operator=(const GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny> &);
    // No separate body
    GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny> & operator=(GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny> &&);
    // XP2 declaration 0x244d650
    virtual ~RequirementSetFactory();  // virtual slot 0
    // XP2 declaration 0x244d670
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x244d680
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x244d690
    virtual GameEffects::RequirementSetReference Create(const GameEffects::RequirementSetParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x244d740
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementSetDefinitionReference & definition) const;  // virtual slot 5
};
}
#endif // XP2 scaffold
