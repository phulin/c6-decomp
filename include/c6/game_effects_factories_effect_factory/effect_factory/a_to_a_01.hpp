#pragma once

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::ActivateVolcanoes> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::ActivateVolcanoes */
public:
    // XP2 declaration 0x25e0f10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes> &&);
    // XP2 declaration 0x25e1030
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e1050
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e1060
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e1070
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e1080
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e1090
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e1140
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddBelief> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddBelief */
public:
    // XP2 declaration 0x24685e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief> &&);
    // XP2 declaration 0x2468700
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2468720
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2468730
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2468740
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2468750
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2468760
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2468810
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddCultureBombTrigger> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddCultureBombTrigger */
public:
    // XP2 declaration 0x2468b60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger> &&);
    // XP2 declaration 0x2468c80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2468ca0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2468cb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2468cc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2468cd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2468ce0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2468d90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddDiploActionOverride> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddDiploActionOverride */
public:
    // XP2 declaration 0x2571770
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride> &&);
    // XP2 declaration 0x2571890
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25718b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25718c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25718d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25718e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25718f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25719a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddDiploCombatModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddDiploCombatModifier */
public:
    // XP2 declaration 0x2571cd0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier> &&);
    // XP2 declaration 0x2571df0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2571e10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2571e20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2571e30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2571e40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2571e50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2571f00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddDiploMovementModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddDiploMovementModifier */
public:
    // XP2 declaration 0x2572230
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier> &&);
    // XP2 declaration 0x2572350
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2572370
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2572380
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2572390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25723a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25723b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2572460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddDiploVisibility> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddDiploVisibility */
public:
    // XP2 declaration 0x24690c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility> &&);
    // XP2 declaration 0x24691e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2469200
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2469210
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2469220
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2469230
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2469240
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24692f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddDiploYieldModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddDiploYieldModifier */
public:
    // XP2 declaration 0x2572790
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier> &&);
    // XP2 declaration 0x25728b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25728d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25728e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25728f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2572900
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2572910
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25729c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddExpendedGreatPersonTiles */
public:
    // XP2 declaration 0x2469620
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles> &&);
    // XP2 declaration 0x2469740
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2469760
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2469770
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2469780
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2469790
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24697a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2469850
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddFavor> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddFavor */
public:
    // XP2 declaration 0x25e1470
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor> &&);
    // XP2 declaration 0x25e1590
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e15b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e15c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e15d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e15e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e15f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e16a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddMountainPortal> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddMountainPortal */
public:
    // XP2 declaration 0x25e19d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal> &&);
    // XP2 declaration 0x25e1af0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e1b10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e1b20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e1b30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e1b40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e1b50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e1be0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddPlayerBeliefYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddPlayerBeliefYield */
public:
    // XP2 declaration 0x2469b80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield> &&);
    // XP2 declaration 0x2469ca0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2469cc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2469cd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2469ce0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2469cf0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2469d00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2469db0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddPlayerProjectAvailability */
public:
    // XP2 declaration 0x246a0d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability> &&);
    // XP2 declaration 0x246a1f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246a210
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246a220
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246a230
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246a240
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246a250
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246a300
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddReligiousBeliefYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddReligiousBeliefYield */
public:
    // XP2 declaration 0x246a630
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield> &&);
    // XP2 declaration 0x246a750
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246a770
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246a780
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246a790
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246a7a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246a7b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246a860
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddReligiousBuilding> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddReligiousBuilding */
public:
    // XP2 declaration 0x246ab80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding> &&);
    // XP2 declaration 0x246aca0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246acc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246acd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246ace0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246acf0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246ad00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246adb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddReligiousBuildingMultiplier */
public:
    // XP2 declaration 0x246b100
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier> &&);
    // XP2 declaration 0x246b220
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246b240
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246b250
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246b260
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246b270
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246b280
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246b330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddReligiousUnit> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddReligiousUnit */
public:
    // XP2 declaration 0x246b660
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit> &&);
    // XP2 declaration 0x246b780
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246b7a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246b7b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246b7c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246b7d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246b7e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246b890
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddSequesteredCarbon> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddSequesteredCarbon */
public:
    // XP2 declaration 0x25e1f10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon> &&);
    // XP2 declaration 0x25e2030
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e2050
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e2060
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e2070
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e2080
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e2090
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e2140
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest */
public:
    // XP2 declaration 0x2572ce0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest> &&);
    // XP2 declaration 0x2572e00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2572e20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2572e30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2572e40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2572e50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2572e60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2572ef0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAccumulatingBonus */
public:
    // XP2 declaration 0x2573220
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus> &&);
    // XP2 declaration 0x2573340
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2573360
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2573370
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2573380
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2573390
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25733a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2573450
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustActiveBuildingProduction */
public:
    // XP2 declaration 0x246bbc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction> &&);
    // XP2 declaration 0x246bce0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246bd00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246bd10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246bd20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246bd30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246bd40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246bdf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury */
public:
    // XP2 declaration 0x246c120
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury> &&);
    // XP2 declaration 0x246c240
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246c260
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246c270
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246c280
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246c290
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246c2a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246c350
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAdditionalPillaging */
public:
    // XP2 declaration 0x25e2470
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging> &&);
    // XP2 declaration 0x25e2590
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e25b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e25c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e25d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e25e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e25f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e26a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction */
public:
    // XP2 declaration 0x25e29d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction> &&);
    // XP2 declaration 0x25e2af0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e2b10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e2b20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e2b30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e2b40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e2b50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e2c00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction */
public:
    // XP2 declaration 0x25e2f30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction> &&);
    // XP2 declaration 0x25e3050
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e3070
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e3080
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e3090
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e30a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e30b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e3160
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAdjacentLevyCombatBonus */
public:
    // XP2 declaration 0x25e3490
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus> &&);
    // XP2 declaration 0x25e35b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e35d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e35e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e35f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e3600
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e3610
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e36c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAllBuildingProductionModifier */
public:
    // XP2 declaration 0x2573780
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier> &&);
    // XP2 declaration 0x25738a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25738c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25738d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25738e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25738f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2573900
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25739b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAllBuildingsPurchaseCost */
public:
    // XP2 declaration 0x2573ce0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost> &&);
    // XP2 declaration 0x2573e00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2573e20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2573e30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2573e40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2573e50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2573e60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2573f10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAllDistrictProductionModifier */
public:
    // XP2 declaration 0x246c680
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier> &&);
    // XP2 declaration 0x246c7a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246c7c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246c7d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246c7e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246c7f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246c800
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246c8b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAllDistrictsProduction */
public:
    // XP2 declaration 0x246cbe0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction> &&);
    // XP2 declaration 0x246cd00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246cd20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246cd30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246cd40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246cd50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246cd60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246ce10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAllDistrictsPurchaseCost */
public:
    // XP2 declaration 0x25e39f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost> &&);
    // XP2 declaration 0x25e3b10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e3b30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e3b40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e3b50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e3b60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e3b70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e3c20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAllGreatWorksTourismModifier */
public:
    // XP2 declaration 0x25e3f50
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier> &&);
    // XP2 declaration 0x25e4070
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e4090
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e40a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e40b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e40c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e40d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e4180
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAllGreatWorksYieldsModifier */
public:
    // XP2 declaration 0x25e44b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier> &&);
    // XP2 declaration 0x25e45d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e45f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e4600
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e4610
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e4620
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e4630
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e46e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAllProjectsProduction */
public:
    // XP2 declaration 0x246d140
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction> &&);
    // XP2 declaration 0x246d260
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246d280
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246d290
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246d2a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246d2b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246d2c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246d370
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAllUnitProductionModifier */
public:
    // XP2 declaration 0x2574240
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier> &&);
    // XP2 declaration 0x2574360
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2574380
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2574390
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25743a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25743b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25743c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2574470
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAllUnitsPurchaseCost */
public:
    // XP2 declaration 0x25e4a10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost> &&);
    // XP2 declaration 0x25e4b30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e4b50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e4b60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e4b70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e4b80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e4b90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e4c40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAlliancePlayerStrengthModifier */
public:
    // XP2 declaration 0x25747a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier> &&);
    // XP2 declaration 0x25748c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25748e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25748f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2574900
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2574910
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2574920
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25749d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAnyoneCondemnsFavor */
public:
    // XP2 declaration 0x25e4fa0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor> &&);
    // XP2 declaration 0x25e50c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e50e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e50f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e5100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e5110
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e5120
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e51d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAnyonePlunderFavor */
public:
    // XP2 declaration 0x25e5500
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor> &&);
    // XP2 declaration 0x25e5620
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e5640
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e5650
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e5660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e5670
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e5680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e5730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAnyoneTradeToFavor */
public:
    // XP2 declaration 0x25e5a60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor> &&);
    // XP2 declaration 0x25e5b80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e5ba0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e5bb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e5bc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e5bd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e5be0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e5c90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAttackerStrengthModifier */
public:
    // XP2 declaration 0x2574d00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier> &&);
    // XP2 declaration 0x2574e20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2574e40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2574e50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2574e60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2574e70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2574e80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2574f30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots */
public:
    // XP2 declaration 0x25e5fc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots> &&);
    // XP2 declaration 0x25e60e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e6100
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e6110
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e6120
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e6130
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e6140
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e61f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustBannedDiplomaticActions */
public:
    // XP2 declaration 0x25e6520
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions> &&);
    // XP2 declaration 0x25e6640
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e6660
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e6670
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e6680
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e6690
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e66a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e6750
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization */
public:
    // XP2 declaration 0x25e6a80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization> &&);
    // XP2 declaration 0x25e6ba0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e6bc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e6bd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e6be0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e6bf0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e6c00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e6cb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustBlockEntryUnitType */
public:
    // XP2 declaration 0x25e6ff0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType> &&);
    // XP2 declaration 0x25e7110
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e7130
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e7140
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e7150
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e7160
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e7170
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e7220
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustBonusRate> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustBonusRate */
public:
    // XP2 declaration 0x2575280
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate> &&);
    // XP2 declaration 0x25753a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25753c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25753d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25753e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25753f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2575400
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25754b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustBoostAllSpies> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustBoostAllSpies */
public:
    // XP2 declaration 0x25e7550
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies> &&);
    // XP2 declaration 0x25e7670
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e7690
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e76a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e76b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e76c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e76d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e7780
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustBorderExpansion> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustBorderExpansion */
public:
    // XP2 declaration 0x246d6a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion> &&);
    // XP2 declaration 0x246d7c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246d7e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246d7f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246d800
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246d810
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246d820
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246d8d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustBuildingHousing> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustBuildingHousing */
public:
    // XP2 declaration 0x246dc00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing> &&);
    // XP2 declaration 0x246dd20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246dd40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246dd50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246dd60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246dd70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246dd80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246de30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustBuildingProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustBuildingProduction */
public:
    // XP2 declaration 0x246e160
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction> &&);
    // XP2 declaration 0x246e280
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246e2a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246e2b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246e2c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246e2d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246e2e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246e390
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustBuildingPurchaseCost */
public:
    // XP2 declaration 0x246e790
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost> &&);
    // XP2 declaration 0x246e8b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246e8d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246e8e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246e8f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246e900
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246e910
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246e9c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustBuildingSpreadCharges */
public:
    // XP2 declaration 0x246ecf0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges> &&);
    // XP2 declaration 0x246ee10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246ee30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246ee40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246ee50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246ee60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246ee70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246ef20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustBuildingYieldChange */
public:
    // XP2 declaration 0x25757e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange> &&);
    // XP2 declaration 0x2575900
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2575920
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2575930
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2575940
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2575950
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2575960
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2575a10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustBuildingYieldModifier */
public:
    // XP2 declaration 0x246f250
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier> &&);
    // XP2 declaration 0x246f370
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246f390
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246f3a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246f3b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246f3c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246f3d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246f480
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict */
public:
    // XP2 declaration 0x2575d40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict> &&);
    // XP2 declaration 0x2575e60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2575e80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2575e90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2575ea0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2575eb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2575ec0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2575f70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCanFaithPurchaseDistricts */
public:
    // XP2 declaration 0x25e8010
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts> &&);
    // XP2 declaration 0x25e8130
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e8150
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e8160
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e8170
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e8180
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e8190
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e8240
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor */
public:
    // XP2 declaration 0x25e8570
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor> &&);
    // XP2 declaration 0x25e8690
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e86b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e86c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e86d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e86e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e86f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e87a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCitiesFreshWaterBonus */
public:
    // XP2 declaration 0x246f7b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus> &&);
    // XP2 declaration 0x246f8d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246f8f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246f900
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246f910
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246f920
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246f930
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246f9e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCitiesUrbanDefenses */
public:
    // XP2 declaration 0x246fd10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses> &&);
    // XP2 declaration 0x246fe30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x246fe50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x246fe60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x246fe70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x246fe80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x246fe90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x246ff40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityAirDefenseBonus */
public:
    // XP2 declaration 0x25762a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus> &&);
    // XP2 declaration 0x25763c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25763e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25763f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2576400
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2576410
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2576420
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25764d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction */
public:
    // XP2 declaration 0x2470270
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction> &&);
    // XP2 declaration 0x2470390
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24703b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24703c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24703d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24703e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24703f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24704a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityAllYieldsChange */
public:
    // XP2 declaration 0x2576800
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange> &&);
    // XP2 declaration 0x2576920
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2576940
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2576950
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2576960
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2576970
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2576980
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2576a30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityAllowedImprovement */
public:
    // XP2 declaration 0x2576d60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement> &&);
    // XP2 declaration 0x2576e80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2576ea0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2576eb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2576ec0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2576ed0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2576ee0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2576f90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking */
public:
    // XP2 declaration 0x25772c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking> &&);
    // XP2 declaration 0x25773e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2577400
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2577410
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2577420
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2577430
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2577440
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25774f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityAlwaysLoyal */
public:
    // XP2 declaration 0x2577820
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal> &&);
    // XP2 declaration 0x2577940
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2577960
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2577970
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2577980
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2577990
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25779a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2577a50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityAmenitiesFromCityStates */
public:
    // XP2 declaration 0x24707f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates> &&);
    // XP2 declaration 0x2470910
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2470930
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2470940
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2470950
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2470960
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2470970
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2470a20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityAmenitiesFromGovernors */
public:
    // XP2 declaration 0x2577d80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors> &&);
    // XP2 declaration 0x2577ea0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2577ec0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2577ed0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2577ee0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2577ef0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2577f00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2577fb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople */
public:
    // XP2 declaration 0x2470d50
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople> &&);
    // XP2 declaration 0x2470e70
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2470e90
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2470ea0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2470eb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2470ec0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2470ed0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2470f80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityAmenitiesFromReligion */
public:
    // XP2 declaration 0x24712b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion> &&);
    // XP2 declaration 0x24713d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24713f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2471400
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2471410
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2471420
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2471430
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24714e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityAppeal> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityAppeal */
public:
    // XP2 declaration 0x2471810
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal> &&);
    // XP2 declaration 0x2471930
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2471950
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2471960
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2471970
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2471980
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2471990
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2471a40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityAttacksPerTurn */
public:
    // XP2 declaration 0x25782e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn> &&);
    // XP2 declaration 0x2578400
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2578420
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2578430
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2578440
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2578450
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2578460
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2578510
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityCanPurchaseDistricts */
public:
    // XP2 declaration 0x2578840
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts> &&);
    // XP2 declaration 0x2578960
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2578980
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2578990
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25789a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25789b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25789c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2578a70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityCombatBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityCombatBonus */
public:
    // XP2 declaration 0x2578da0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus> &&);
    // XP2 declaration 0x2578ec0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2578ee0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2578ef0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2578f00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2578f10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2578f20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2578fd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityCorpsArmyProduction */
public:
    // XP2 declaration 0x2471d70
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction> &&);
    // XP2 declaration 0x2471e90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2471eb0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2471ec0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2471ed0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2471ee0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2471ef0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2471fa0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityEntertainment> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityEntertainment */
public:
    // XP2 declaration 0x25e8ad0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment> &&);
    // XP2 declaration 0x25e8bf0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e8c10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e8c20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e8c30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e8c40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e8c50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e8d00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake */
public:
    // XP2 declaration 0x2472300
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake> &&);
    // XP2 declaration 0x2472420
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2472440
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2472450
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2472460
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2472470
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2472480
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2472530
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityExtraAccumulate */
public:
    // XP2 declaration 0x25e9030
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate> &&);
    // XP2 declaration 0x25e9150
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e9170
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e9180
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e9190
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e91a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e91b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e9260
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity */
public:
    // XP2 declaration 0x25e9590
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity> &&);
    // XP2 declaration 0x25e96b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e96d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e96e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e96f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e9700
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e9710
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e97c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource */
public:
    // XP2 declaration 0x25e9af0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource> &&);
    // XP2 declaration 0x25e9c10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e9c30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e9c40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e9c50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e9c60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e9c70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e9d20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity */
public:
    // XP2 declaration 0x25ea050
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity> &&);
    // XP2 declaration 0x25ea170
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ea190
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ea1a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ea1b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ea1c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25ea1d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ea280
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityExtraDistricts */
public:
    // XP2 declaration 0x2472860
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts> &&);
    // XP2 declaration 0x2472980
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24729a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24729b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24729c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24729d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24729e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2472a90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityFreePower> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityFreePower */
public:
    // XP2 declaration 0x25ea5b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower> &&);
    // XP2 declaration 0x25ea6d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ea6f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ea700
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ea710
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ea720
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25ea730
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ea7e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityFriendlyCombatBonus */
public:
    // XP2 declaration 0x25eab10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus> &&);
    // XP2 declaration 0x25eac30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25eac50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25eac60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25eac70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25eac80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25eac90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ead40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityGoldFromCitizens */
public:
    // XP2 declaration 0x2579300
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens> &&);
    // XP2 declaration 0x2579420
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2579440
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2579450
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2579460
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2579470
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2579480
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2579530
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityGreatPersonPointsModifier */
public:
    // XP2 declaration 0x2579860
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier> &&);
    // XP2 declaration 0x2579980
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25799a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25799b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25799c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25799d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25799e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2579a90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityGreatWorkYield */
public:
    // XP2 declaration 0x2472dc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield> &&);
    // XP2 declaration 0x2472ee0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2472f00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2472f10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2472f20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2472f30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2472f40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2472ff0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityGreenEnergyTourism */
public:
    // XP2 declaration 0x25eb070
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism> &&);
    // XP2 declaration 0x25eb190
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25eb1b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25eb1c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25eb1d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25eb1e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25eb1f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25eb2a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityGrowth> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityGrowth */
public:
    // XP2 declaration 0x2473320
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth> &&);
    // XP2 declaration 0x2473440
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2473460
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2473470
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2473480
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2473490
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24734a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2473550
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityHappinessGreatPerson */
public:
    // XP2 declaration 0x2473880
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson> &&);
    // XP2 declaration 0x24739a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24739c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24739d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24739e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24739f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2473a00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2473ab0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityHappinessYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityHappinessYield */
public:
    // XP2 declaration 0x2473e10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield> &&);
    // XP2 declaration 0x2473f30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2473f50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2473f60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2473f70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2473f80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2473f90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2474040
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityHitPoints> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityHitPoints */
public:
    // XP2 declaration 0x2468060
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints> &&);
    // XP2 declaration 0x2468180
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24681a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24681b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24681c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24681d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24681e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2468290
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityHousingFromGreatPeople */
public:
    // XP2 declaration 0x2474370
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople> &&);
    // XP2 declaration 0x2474490
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24744b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24744c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24744d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24744e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24744f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24745a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityHousingFromGreatWorks */
public:
    // XP2 declaration 0x24748d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks> &&);
    // XP2 declaration 0x24749f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2474a10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2474a20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2474a30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2474a40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2474a50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2474b00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityHousingPerDistrict */
public:
    // XP2 declaration 0x2579dc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict> &&);
    // XP2 declaration 0x2579ee0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2579f00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2579f10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2579f20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2579f30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2579f40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2579ff0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityIdentityPerCitizen */
public:
    // XP2 declaration 0x257a320
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen> &&);
    // XP2 declaration 0x257a440
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257a460
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257a470
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257a480
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257a490
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257a4a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257a550
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityIdentityPerTurn */
public:
    // XP2 declaration 0x257a8c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn> &&);
    // XP2 declaration 0x257a9e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257aa00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257aa10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257aa20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257aa30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257aa40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257aaf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityIdentityPressure */
public:
    // XP2 declaration 0x257ae20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure> &&);
    // XP2 declaration 0x257af40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257af60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257af70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257af80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257af90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257afa0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257b050
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityIdentityPressureFromAges */
public:
    // XP2 declaration 0x257b380
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges> &&);
    // XP2 declaration 0x257b4a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257b4c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257b4d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257b4e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257b4f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257b500
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257b5b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements */
public:
    // XP2 declaration 0x257b8e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements> &&);
    // XP2 declaration 0x257ba00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257ba20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257ba30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257ba40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257ba50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257ba60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257bb10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityImprovementTourism */
public:
    // XP2 declaration 0x25eb5d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism> &&);
    // XP2 declaration 0x25eb6f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25eb710
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25eb720
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25eb730
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25eb740
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25eb750
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25eb800
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold
