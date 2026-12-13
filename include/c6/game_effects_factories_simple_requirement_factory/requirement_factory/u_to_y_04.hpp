#pragma once

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::Ally> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::Ally */
public:
    // XP2 declaration 0x24fc0a0
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally> &&);
    // XP2 declaration 0x24fc190
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x24fc1b0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x24fc1c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x24fc1d0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x24fc280
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x24fc3f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitDeathKilledByUnit */
public:
    // XP2 declaration 0x25565d0
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit> &&);
    // XP2 declaration 0x25566c0
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x25566e0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x25566f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x2556700
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x25567b0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x2556920
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitDeathSpecificUnitType */
public:
    // XP2 declaration 0x2556db0
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType> &&);
    // XP2 declaration 0x2556ea0
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x2556ec0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x2556ed0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x2556ee0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x2556f90
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x2557100
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitDeathXTurnsAgo */
public:
    // XP2 declaration 0x2557590
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo> &&);
    // XP2 declaration 0x2557680
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x25576a0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x25576b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x25576c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x2557770
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x25578e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitDomainMatches> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitDomainMatches */
public:
    // XP2 declaration 0x2557db0
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches> &&);
    // XP2 declaration 0x2557ea0
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x2557ec0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x2557ed0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x2557ee0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x2557f90
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x2558100
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitEmbarked> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitEmbarked */
public:
    // XP2 declaration 0x25ddb80
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked> &&);
    // XP2 declaration 0x25ddc70
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x25ddc90
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x25ddca0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x25ddcb0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x25ddd60
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x25dded0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitEraTypeMatches */
public:
    // XP2 declaration 0x2558590
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches> &&);
    // XP2 declaration 0x2558680
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x25586a0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x25586b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x25586c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x2558770
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x25588e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitFormationClassMatches */
public:
    // XP2 declaration 0x2558d70
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches> &&);
    // XP2 declaration 0x2558e60
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x2558e80
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x2558e90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x2558ea0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x2558f50
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x25590c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitHasAbility> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitHasAbility */
public:
    // XP2 declaration 0x2559550
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility> &&);
    // XP2 declaration 0x2559640
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x2559660
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x2559670
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x2559680
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x2559730
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x25598a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitHasPromotion> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitHasPromotion */
public:
    // XP2 declaration 0x2559f80
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion> &&);
    // XP2 declaration 0x255a070
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x255a090
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x255a0a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x255a0b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x255a160
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x255a2d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitInEmergencyTargetTerritory */
public:
    // XP2 declaration 0x25de390
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory> &&);
    // XP2 declaration 0x25de480
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x25de4a0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x25de4b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x25de4c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x25de570
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x25de6e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitInEnemyTerritory */
public:
    // XP2 declaration 0x255a760
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory> &&);
    // XP2 declaration 0x255a850
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x255a870
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x255a880
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x255a890
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x255a940
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x255aab0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitInFormation> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitInFormation */
public:
    // XP2 declaration 0x255af70
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation> &&);
    // XP2 declaration 0x255b060
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x255b080
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x255b090
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x255b0a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x255b150
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x255b2c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitInOwnerTerritory */
public:
    // XP2 declaration 0x255b780
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory> &&);
    // XP2 declaration 0x255b870
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x255b890
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x255b8a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x255b8b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x255b960
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x255bad0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitIsBarbarian> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitIsBarbarian */
public:
    // XP2 declaration 0x255bfc0
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian> &&);
    // XP2 declaration 0x255c0b0
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x255c0d0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x255c0e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x255c0f0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x255c1a0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x255c310
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitIsCombat> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitIsCombat */
public:
    // XP2 declaration 0x255c7a0
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat> &&);
    // XP2 declaration 0x255c890
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x255c8b0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x255c8c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x255c8d0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x255c980
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x255caf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitIsLevied> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitIsLevied */
public:
    // XP2 declaration 0x2634030
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied> &&);
    // XP2 declaration 0x2634120
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x2634140
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x2634150
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x2634160
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x2634210
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x2634380
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitNearReligiousCity */
public:
    // XP2 declaration 0x255cf80
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity> &&);
    // XP2 declaration 0x255d070
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x255d090
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x255d0a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x255d0b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x255d160
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x255d2d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitOnCoast> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitOnCoast */
public:
    // XP2 declaration 0x255d7e0
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast> &&);
    // XP2 declaration 0x255d8d0
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x255d8f0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x255d900
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x255d910
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x255d9c0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x255db30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitOnHomeContinent */
public:
    // XP2 declaration 0x255dff0
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent> &&);
    // XP2 declaration 0x255e0e0
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x255e100
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x255e110
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x255e120
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x255e1d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x255e340
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitPlotHasNationalPark */
public:
    // XP2 declaration 0x2634840
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark> &&);
    // XP2 declaration 0x2634930
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x2634950
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x2634960
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x2634970
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x2634a20
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x2634b90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitPromotionClassMatches */
public:
    // XP2 declaration 0x255e800
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches> &&);
    // XP2 declaration 0x255e8f0
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x255e910
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x255e920
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x255e930
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x255e9e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x255eb50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitTagMatches> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitTagMatches */
public:
    // XP2 declaration 0x255efe0
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches> &&);
    // XP2 declaration 0x255f0d0
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x255f0f0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x255f100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x255f110
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x255f1c0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x255f330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches>
namespace GameEffects::Factories {
class RequirementFactory<GameEffects::Requirements::UnitTypeMatches> : public GameEffects::IRequirementFactory {
private:
    /* template argument Requirement = GameEffects::Requirements::UnitTypeMatches */
public:
    // XP2 declaration 0x255f7c0
    RequirementFactory();
    // No separate body
    RequirementFactory(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches> &);
    // No separate body
    RequirementFactory(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches> &&);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches> & operator=(const GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches> &);
    // No separate body
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches> & operator=(GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches> &&);
    // XP2 declaration 0x255f8b0
    virtual ~RequirementFactory();  // virtual slot 0
    // XP2 declaration 0x255f8d0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x255f8e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 3
    // XP2 declaration 0x255f8f0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);  // virtual slot 4
    // XP2 declaration 0x255f9a0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 5
    // XP2 declaration 0x255fb10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;  // virtual slot 6
};
}
#endif // XP2 scaffold
