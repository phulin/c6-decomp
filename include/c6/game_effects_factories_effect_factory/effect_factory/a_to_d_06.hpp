#pragma once

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitHeal> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitHeal */
public:
    // XP2 declaration 0x24bbe40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal> &&);
    // XP2 declaration 0x24bbf60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24bbf80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24bbf90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24bbfa0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24bbfb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24bbfc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24bc070
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitHealingModifiers */
public:
    // XP2 declaration 0x24bc3a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers> &&);
    // XP2 declaration 0x24bc4c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24bc4e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24bc4f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24bc500
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24bc510
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24bc520
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24bc5d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitHealingReligionModifiers */
public:
    // XP2 declaration 0x24bc900
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers> &&);
    // XP2 declaration 0x24bca20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24bca40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24bca50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24bca60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24bca70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24bca80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24bcb30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitHiddenVisibility */
public:
    // XP2 declaration 0x24bce60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility> &&);
    // XP2 declaration 0x24bcf80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24bcfa0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24bcfb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24bcfc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24bcfd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24bcfe0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24bd090
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier */
public:
    // XP2 declaration 0x24bd3c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier> &&);
    // XP2 declaration 0x24bd4e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24bd500
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24bd510
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24bd520
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24bd530
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24bd540
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24bd5f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitIgnoreCliffWalls */
public:
    // XP2 declaration 0x24bd920
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls> &&);
    // XP2 declaration 0x24bda40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24bda60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24bda70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24bda80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24bda90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24bdaa0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24bdb50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty */
public:
    // XP2 declaration 0x2612eb0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty> &&);
    // XP2 declaration 0x2612fd0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2612ff0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2613000
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2613010
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2613020
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2613030
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26130e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance */
public:
    // XP2 declaration 0x24bde80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance> &&);
    // XP2 declaration 0x24bdfa0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24bdfc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24bdfd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24bdfe0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24bdff0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24be000
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24be0b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitIgnoreRivers */
public:
    // XP2 declaration 0x24be3e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers> &&);
    // XP2 declaration 0x24be500
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24be520
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24be530
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24be540
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24be550
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24be560
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24be610
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitIgnoreShores */
public:
    // XP2 declaration 0x24be940
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores> &&);
    // XP2 declaration 0x24bea60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24bea80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24bea90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24beaa0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24beab0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24beac0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24beb70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied */
public:
    // XP2 declaration 0x2613410
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied> &&);
    // XP2 declaration 0x2613530
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2613550
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2613560
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2613570
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2613580
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2613590
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2613640
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitIgnoreTerrainCost */
public:
    // XP2 declaration 0x24beea0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost> &&);
    // XP2 declaration 0x24befc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24befe0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24beff0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24bf000
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24bf010
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24bf020
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24bf0d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitIgnoreZoc */
public:
    // XP2 declaration 0x24bf410
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc> &&);
    // XP2 declaration 0x24bf530
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24bf550
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24bf560
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24bf570
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24bf580
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24bf590
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24bf640
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitInitiationYield */
public:
    // XP2 declaration 0x24bf970
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield> &&);
    // XP2 declaration 0x24bfa90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24bfab0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24bfac0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24bfad0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24bfae0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24bfaf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24bfba0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitInitiationYieldPopulation */
public:
    // XP2 declaration 0x2613970
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation> &&);
    // XP2 declaration 0x2613a90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2613ab0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2613ac0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2613ad0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2613ae0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2613af0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2613ba0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitJumpAbility */
public:
    // XP2 declaration 0x2613ed0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility> &&);
    // XP2 declaration 0x2613ff0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2614010
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2614020
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2614030
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2614040
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2614050
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2614100
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitLandVictorySpread */
public:
    // XP2 declaration 0x24bfed0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread> &&);
    // XP2 declaration 0x24bfff0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c0010
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c0020
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c0030
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c0040
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c0050
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c0100
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitMaintenanceDiscount */
public:
    // XP2 declaration 0x24c0430
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount> &&);
    // XP2 declaration 0x24c0550
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c0570
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c0580
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c0590
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c05a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c05b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c0660
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitMaxLevel */
public:
    // XP2 declaration 0x24c0990
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel> &&);
    // XP2 declaration 0x24c0ab0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c0ad0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c0ae0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c0af0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c0b00
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c0b10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c0bc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitMilitaryFormation */
public:
    // XP2 declaration 0x24c0ef0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation> &&);
    // XP2 declaration 0x24c1010
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c1030
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c1040
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c1050
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c1060
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c1070
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c1120
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier */
public:
    // XP2 declaration 0x24c1450
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier> &&);
    // XP2 declaration 0x24c1570
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c1590
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c15a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c15b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c15c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c15d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c1680
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitMoveAndAttack */
public:
    // XP2 declaration 0x24c19b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack> &&);
    // XP2 declaration 0x24c1ad0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c1af0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c1b00
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c1b10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c1b20
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c1b30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c1be0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitMovement> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitMovement */
public:
    // XP2 declaration 0x24c1f10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement> &&);
    // XP2 declaration 0x24c2030
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c2050
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c2060
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c2070
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c2080
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c2090
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c2140
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitNWDeferredCharges */
public:
    // XP2 declaration 0x24c2470
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges> &&);
    // XP2 declaration 0x24c2590
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c25b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c25c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c25d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c25e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c25f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c26a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitNeighborCombatModifier */
public:
    // XP2 declaration 0x24c29d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier> &&);
    // XP2 declaration 0x24c2af0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c2b10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c2b20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c2b30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c2b40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c2b50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c2c00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitNoForeignSpread */
public:
    // XP2 declaration 0x24c2f30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread> &&);
    // XP2 declaration 0x24c3050
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c3070
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c3080
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c3090
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c30a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c30b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c3160
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitNoReductionForDamage */
public:
    // XP2 declaration 0x24c3490
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage> &&);
    // XP2 declaration 0x24c35b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c35d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c35e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c35f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c3600
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c3610
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c36c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitNumAttacks */
public:
    // XP2 declaration 0x24c39f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks> &&);
    // XP2 declaration 0x24c3b10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c3b30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c3b40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c3b50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c3b60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c3b70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c3c20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitOwner> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitOwner */
public:
    // XP2 declaration 0x24c3f50
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner> &&);
    // XP2 declaration 0x24c4070
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c4090
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c40a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c40b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c40c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c40d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c4180
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitParadropAbility */
public:
    // XP2 declaration 0x2595410
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility> &&);
    // XP2 declaration 0x2595530
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2595550
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2595560
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2595570
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2595580
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2595590
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2595640
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier */
public:
    // XP2 declaration 0x24c44b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier> &&);
    // XP2 declaration 0x24c45d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c45f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c4600
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c4610
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c4620
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c4630
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c46e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus */
public:
    // XP2 declaration 0x2614430
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus> &&);
    // XP2 declaration 0x2614550
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2614570
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2614580
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2614590
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x26145a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x26145b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2614660
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitPillageDistrictModifier */
public:
    // XP2 declaration 0x2595970
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier> &&);
    // XP2 declaration 0x2595a90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2595ab0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2595ac0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2595ad0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2595ae0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2595af0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2595ba0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitPillageImprovementModifier */
public:
    // XP2 declaration 0x2595ed0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier> &&);
    // XP2 declaration 0x2595ff0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2596010
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2596020
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2596030
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2596040
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2596050
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2596100
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitPlunderYields */
public:
    // XP2 declaration 0x24c4a10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields> &&);
    // XP2 declaration 0x24c4b30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c4b50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c4b60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c4b70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c4b80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c4b90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c4c40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitPostCombatHeal */
public:
    // XP2 declaration 0x24c4f70
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal> &&);
    // XP2 declaration 0x24c5090
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c50b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c50c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c50d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c50e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c50f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c51a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitPostCombatYield */
public:
    // XP2 declaration 0x2614990
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield> &&);
    // XP2 declaration 0x2614ab0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2614ad0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2614ae0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2614af0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2614b00
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2614b10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2614bc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitPostTourismBombLoyalty */
public:
    // XP2 declaration 0x2614f10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty> &&);
    // XP2 declaration 0x2615030
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2615050
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2615060
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2615070
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2615080
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2615090
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2615140
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitProduction */
public:
    // XP2 declaration 0x24c54d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction> &&);
    // XP2 declaration 0x24c55f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c5610
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c5620
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c5630
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c5640
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c5650
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c5700
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitPromoteNoFinishMoves */
public:
    // XP2 declaration 0x24c5ac0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves> &&);
    // XP2 declaration 0x24c5be0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c5c00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c5c10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c5c20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c5c30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c5c40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c5cf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitProperty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitProperty */
public:
    // XP2 declaration 0x24c6020
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty> &&);
    // XP2 declaration 0x24c6140
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c6160
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c6170
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c6180
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c6190
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c61a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c6250
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitPurchaseCost */
public:
    // XP2 declaration 0x24c6580
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost> &&);
    // XP2 declaration 0x24c66a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c66c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c66d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c66e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c66f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c6700
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c67b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitRaiding> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitRaiding */
public:
    // XP2 declaration 0x24c6b80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding> &&);
    // XP2 declaration 0x24c6ca0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c6cc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c6cd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c6ce0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c6cf0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c6d00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c6db0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitRelicUponDeath */
public:
    // XP2 declaration 0x24c70e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath> &&);
    // XP2 declaration 0x24c7200
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c7220
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c7230
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c7240
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c7250
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c7260
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c7310
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitSeaMovement */
public:
    // XP2 declaration 0x24c7640
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement> &&);
    // XP2 declaration 0x24c7760
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c7780
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c7790
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c77a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c77b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c77c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c7870
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitSeeHidden */
public:
    // XP2 declaration 0x24c7ba0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden> &&);
    // XP2 declaration 0x24c7cc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c7ce0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c7cf0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c7d00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c7d10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c7d20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c7dd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitSeeThroughFeatures */
public:
    // XP2 declaration 0x24c8100
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures> &&);
    // XP2 declaration 0x24c8220
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c8240
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c8250
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c8260
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c8270
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c8280
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c8330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitSeeThroughTerrain */
public:
    // XP2 declaration 0x24c8660
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain> &&);
    // XP2 declaration 0x24c8780
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c87a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c87b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c87c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c87d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c87e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c8890
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitSight> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitSight */
public:
    // XP2 declaration 0x24c8bc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight> &&);
    // XP2 declaration 0x24c8ce0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c8d00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c8d10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c8d20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c8d30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c8d40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c8df0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitSpreadCharges */
public:
    // XP2 declaration 0x24c9120
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges> &&);
    // XP2 declaration 0x24c9240
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c9260
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c9270
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c9280
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c9290
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c92a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c9350
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity */
public:
    // XP2 declaration 0x2596430
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity> &&);
    // XP2 declaration 0x2596550
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2596570
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2596580
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2596590
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25965a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25965b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2596660
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier */
public:
    // XP2 declaration 0x24c9680
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier> &&);
    // XP2 declaration 0x24c97a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c97c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c97d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c97e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c97f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c9800
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c98b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitSupportBonusModifier */
public:
    // XP2 declaration 0x24c9be0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier> &&);
    // XP2 declaration 0x24c9d00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24c9d20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24c9d30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24c9d40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24c9d50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24c9d60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24c9e10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitTagEraProduction */
public:
    // XP2 declaration 0x24ca140
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction> &&);
    // XP2 declaration 0x24ca260
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ca280
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ca290
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ca2a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ca2b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ca2c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ca370
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity */
public:
    // XP2 declaration 0x24ca6d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity> &&);
    // XP2 declaration 0x24ca7f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ca810
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ca820
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ca830
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ca840
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ca850
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ca900
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitUpgradeGoodyHut */
public:
    // XP2 declaration 0x24cac30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut> &&);
    // XP2 declaration 0x24cad50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24cad70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24cad80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24cad90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24cada0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24cadb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24cae60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitValidTerrain */
public:
    // XP2 declaration 0x25969c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain> &&);
    // XP2 declaration 0x2596ae0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2596b00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2596b10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2596b20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2596b30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2596b40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2596bf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitWMDProtection */
public:
    // XP2 declaration 0x24cb190
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection> &&);
    // XP2 declaration 0x24cb2b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24cb2d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24cb2e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24cb2f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24cb300
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24cb310
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24cb3c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitWaterProtection */
public:
    // XP2 declaration 0x24cb6f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection> &&);
    // XP2 declaration 0x24cb810
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24cb830
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24cb840
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24cb850
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24cb860
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24cb870
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24cb920
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType */
public:
    // XP2 declaration 0x2615470
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType> &&);
    // XP2 declaration 0x2615590
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26155b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x26155c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x26155d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x26155e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x26155f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26156a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustValidFeaturesDistricts */
public:
    // XP2 declaration 0x24cbc50
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts> &&);
    // XP2 declaration 0x24cbd70
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24cbd90
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24cbda0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24cbdb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24cbdc0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24cbdd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24cbe80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustValidFeaturesWonders */
public:
    // XP2 declaration 0x24cc1b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders> &&);
    // XP2 declaration 0x24cc2d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24cc2f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24cc300
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24cc310
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24cc320
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24cc330
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24cc3e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustWMDMaintenanceModifier */
public:
    // XP2 declaration 0x2596f20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier> &&);
    // XP2 declaration 0x2597040
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2597060
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2597070
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2597080
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2597090
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25970a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2597150
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustWarWeariness> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustWarWeariness */
public:
    // XP2 declaration 0x24cc710
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness> &&);
    // XP2 declaration 0x24cc830
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24cc850
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24cc860
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24cc870
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24cc880
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24cc890
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24cc940
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustWaterHousing> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustWaterHousing */
public:
    // XP2 declaration 0x24ccc70
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing> &&);
    // XP2 declaration 0x24ccd90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ccdb0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ccdc0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ccdd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ccde0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ccdf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ccea0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction */
public:
    // XP2 declaration 0x26159d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction> &&);
    // XP2 declaration 0x2615af0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2615b10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2615b20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2615b30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2615b40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2615b50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2615c00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustWonderEraProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustWonderEraProduction */
public:
    // XP2 declaration 0x24cd1d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction> &&);
    // XP2 declaration 0x24cd2f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24cd310
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24cd320
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24cd330
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24cd340
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24cd350
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24cd400
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustWonderProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustWonderProduction */
public:
    // XP2 declaration 0x24cd730
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction> &&);
    // XP2 declaration 0x24cd850
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24cd870
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24cd880
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24cd890
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24cd8a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24cd8b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24cd960
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustWonderYieldChange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustWonderYieldChange */
public:
    // XP2 declaration 0x24cdc90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange> &&);
    // XP2 declaration 0x24cddb0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24cddd0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24cdde0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24cddf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24cde00
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24cde10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24cdec0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustYieldByNumberOfResources */
public:
    // XP2 declaration 0x24ce1f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources> &&);
    // XP2 declaration 0x24ce310
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ce330
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ce340
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ce350
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ce360
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ce370
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ce420
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustYieldPerTourismBomb */
public:
    // XP2 declaration 0x2615f30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb> &&);
    // XP2 declaration 0x2616050
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2616070
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2616080
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2616090
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x26160a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x26160b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2616160
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdoptAllyFoundedReligions */
public:
    // XP2 declaration 0x24ce750
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions> &&);
    // XP2 declaration 0x24ce870
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ce890
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ce8a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ce8b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ce8c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ce8d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ce980
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AssignCityProperty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AssignCityProperty */
public:
    // XP2 declaration 0x24cecb0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty> &&);
    // XP2 declaration 0x24cedd0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24cedf0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24cee00
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24cee10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24cee20
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24cee30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ceee0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AssignDistrictProperty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AssignDistrictProperty */
public:
    // XP2 declaration 0x24cf230
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty> &&);
    // XP2 declaration 0x24cf350
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24cf370
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24cf380
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24cf390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24cf3a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24cf3b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24cf460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AssignGameProperty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AssignGameProperty */
public:
    // XP2 declaration 0x24cf7b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty> &&);
    // XP2 declaration 0x24cf8d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24cf8f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24cf900
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24cf910
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24cf920
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24cf930
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24cf9e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AssignPlayerProperty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AssignPlayerProperty */
public:
    // XP2 declaration 0x24cfd30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty> &&);
    // XP2 declaration 0x24cfe50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24cfe70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24cfe80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24cfe90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24cfea0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24cfeb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24cff60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AssignUnitProperty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AssignUnitProperty */
public:
    // XP2 declaration 0x24d02b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty> &&);
    // XP2 declaration 0x24d03d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d03f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d0400
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d0410
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d0420
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d0430
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d04e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AttachModifierEffect> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AttachModifierEffect */
public:
    // XP2 declaration 0x24d0830
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect> &&);
    // XP2 declaration 0x24d0950
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d0970
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d0980
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d0990
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d09a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d09b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d0a60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AttachModifierIfPromotionClassMatches */
public:
    // XP2 declaration 0x26169e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches> &&);
    // XP2 declaration 0x2616b00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2616b20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2616b30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2616b40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2616b50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2616b60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2616c10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AttachModifierPlotUnitsEffect */
public:
    // XP2 declaration 0x259aab0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect> &&);
    // XP2 declaration 0x259abd0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259abf0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259ac00
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259ac10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259ac20
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259ac30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259ace0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AttachModifierToAdjacentPlotUnits */
public:
    // XP2 declaration 0x259a500
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> &&);
    // XP2 declaration 0x259a620
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259a640
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259a650
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259a660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259a670
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259a680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259a730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AttachModifierToMinorCivBonusType */
public:
    // XP2 declaration 0x2616f60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType> &&);
    // XP2 declaration 0x2617080
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26170a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x26170b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x26170c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x26170d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x26170e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2617190
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AttachModifierToPlayerType> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AttachModifierToPlayerType */
public:
    // XP2 declaration 0x26174e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType> &&);
    // XP2 declaration 0x2617600
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2617620
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2617630
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2617640
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2617650
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2617660
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2617710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AttachUnitModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AttachUnitModifier */
public:
    // XP2 declaration 0x259b060
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier> &&);
    // XP2 declaration 0x259b180
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259b1a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259b1b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259b1c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259b1d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259b1e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259b290
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::BecomeCitySuzerain> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::BecomeCitySuzerain */
public:
    // XP2 declaration 0x24d1040
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain> &&);
    // XP2 declaration 0x24d1160
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d1180
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d1190
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d11a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d11b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d11c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d1270
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::ChangeUnitOperationAvailable */
public:
    // XP2 declaration 0x2617a60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable> &&);
    // XP2 declaration 0x2617b80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2617ba0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2617bb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2617bc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2617bd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2617be0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2617c90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::CityAdjustBuildingFeatureYieldChange */
public:
    // XP2 declaration 0x24d15c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> &&);
    // XP2 declaration 0x24d16e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d1700
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d1710
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d1720
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d1730
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d1740
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d17f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::CityGrantHero> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::CityGrantHero */
public:
    // XP2 declaration 0x24d1b20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero> &&);
    // XP2 declaration 0x24d1c40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d1c60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d1c70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d1c80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d1c90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d1ca0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d1d50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::CityGrantRandomResourceProduct */
public:
    // XP2 declaration 0x24d2080
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct> &&);
    // XP2 declaration 0x24d21a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d21c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d21d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d21e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d21f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d2200
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d22b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::CityLevyUnitsInTerritory */
public:
    // XP2 declaration 0x24d25e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory> &&);
    // XP2 declaration 0x24d2700
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d2720
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d2730
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d2740
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d2750
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d2760
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d2810
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::CityRecommissionReactor> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::CityRecommissionReactor */
public:
    // XP2 declaration 0x2617fc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor> &&);
    // XP2 declaration 0x26180e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2618100
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2618110
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2618120
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2618130
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2618140
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26181d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::CityRemoveOtherReligions> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::CityRemoveOtherReligions */
public:
    // XP2 declaration 0x24d2f10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions> &&);
    // XP2 declaration 0x24d3030
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d3050
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d3060
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d3070
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d3080
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d3090
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d3140
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaAmbiorixArmy */
public:
    // XP2 declaration 0x24d4010
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy> &&);
    // XP2 declaration 0x24d4130
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d4150
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d4160
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d4170
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d4180
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d4190
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d4240
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaAngevinEmpire */
public:
    // XP2 declaration 0x2618ae0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire> &&);
    // XP2 declaration 0x2618c00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2618c20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2618c30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2618c40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2618c50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2618c60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2618d10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaArchipelagicState */
public:
    // XP2 declaration 0x24d45e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState> &&);
    // XP2 declaration 0x24d4700
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d4720
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d4730
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d4740
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d4750
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d4760
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d4810
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaAyyubidDynasty */
public:
    // XP2 declaration 0x24d4bc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty> &&);
    // XP2 declaration 0x24d4ce0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d4d00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d4d10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d4d20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d4d30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d4d40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d4df0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaBlackQueen */
public:
    // XP2 declaration 0x24d5190
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen> &&);
    // XP2 declaration 0x24d52b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d52d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d52e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d52f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d5300
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d5310
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d53c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaBullMoose */
public:
    // XP2 declaration 0x24d3470
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose> &&);
    // XP2 declaration 0x24d3590
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d35b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d35c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d35d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d35e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d35f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d36a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaBushido */
public:
    // XP2 declaration 0x24d5760
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido> &&);
    // XP2 declaration 0x24d5880
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d58a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d58b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d58c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d58d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d58e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d5990
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary */
public:
    // XP2 declaration 0x26190b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary> &&);
    // XP2 declaration 0x26191d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26191f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2619200
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2619210
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2619220
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2619230
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26192e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold
