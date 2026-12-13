#pragma once

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPopulationFromPlot */
public:
    // XP2 declaration 0x24a7f90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot> &&);
    // XP2 declaration 0x24a80b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a80d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a80e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a80f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a8100
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a8110
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a81c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPreventStructuralDamage */
public:
    // XP2 declaration 0x26092d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage> &&);
    // XP2 declaration 0x26093f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2609410
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2609420
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2609430
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2609440
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2609450
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2609500
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustProjectProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustProjectProduction */
public:
    // XP2 declaration 0x25912c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction> &&);
    // XP2 declaration 0x25913e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2591400
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2591410
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2591420
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2591430
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2591440
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25914f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer */
public:
    // XP2 declaration 0x2609830
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer> &&);
    // XP2 declaration 0x2609950
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2609970
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2609980
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2609990
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x26099a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x26099b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2609a60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustRandomEventNoUnitDamage */
public:
    // XP2 declaration 0x2609d90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage> &&);
    // XP2 declaration 0x2609eb0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2609ed0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2609ee0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2609ef0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2609f00
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2609f10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2609fc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers */
public:
    // XP2 declaration 0x260a2f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers> &&);
    // XP2 declaration 0x260a410
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260a430
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260a440
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260a450
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260a460
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260a470
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260a520
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustReligionAwardsEnvoy */
public:
    // XP2 declaration 0x24a84f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy> &&);
    // XP2 declaration 0x24a8610
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a8630
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a8640
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a8650
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a8660
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a8670
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a8720
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure */
public:
    // XP2 declaration 0x2591820
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure> &&);
    // XP2 declaration 0x2591940
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2591960
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2591970
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2591980
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2591990
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25919a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2591a50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustReligionBuildingDiscount */
public:
    // XP2 declaration 0x24a8a50
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount> &&);
    // XP2 declaration 0x24a8b70
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a8b90
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a8ba0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a8bb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a8bc0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a8bd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a8c80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustReligionEnableAutoSpread */
public:
    // XP2 declaration 0x24a8fb0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread> &&);
    // XP2 declaration 0x24a90d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a90f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a9100
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a9110
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a9120
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a9130
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a91e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustReligiousCombatLoss */
public:
    // XP2 declaration 0x24a9510
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss> &&);
    // XP2 declaration 0x24a9630
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a9650
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a9660
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a9670
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a9680
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a9690
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a9740
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustReligiousSpreadDistance */
public:
    // XP2 declaration 0x24a9a70
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance> &&);
    // XP2 declaration 0x24a9b90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a9bb0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a9bc0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a9bd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a9be0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a9bf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a9ca0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustReligiousSpreadStrength */
public:
    // XP2 declaration 0x24a9fd0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength> &&);
    // XP2 declaration 0x24aa0f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24aa110
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24aa120
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24aa130
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24aa140
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24aa150
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24aa200
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustResourceYieldByCount */
public:
    // XP2 declaration 0x24aa530
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount> &&);
    // XP2 declaration 0x24aa650
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24aa670
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24aa680
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24aa690
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24aa6a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24aa6b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24aa760
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustRiverDistrictProduction */
public:
    // XP2 declaration 0x24aaa90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction> &&);
    // XP2 declaration 0x24aabb0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24aabd0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24aabe0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24aabf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24aac00
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24aac10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24aacc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustRiverWonderProduction */
public:
    // XP2 declaration 0x24aaff0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction> &&);
    // XP2 declaration 0x24ab110
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ab130
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ab140
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ab150
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ab160
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ab170
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ab220
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustRockBandLevelDistrict */
public:
    // XP2 declaration 0x260a850
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict> &&);
    // XP2 declaration 0x260a970
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260a990
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260a9a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260a9b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260a9c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260a9d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260aa80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustRockBandLevelImprovement */
public:
    // XP2 declaration 0x260adb0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement> &&);
    // XP2 declaration 0x260aed0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260aef0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260af00
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260af10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260af20
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260af30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260afe0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustRockBandLevelNationalPark */
public:
    // XP2 declaration 0x260b310
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark> &&);
    // XP2 declaration 0x260b430
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260b450
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260b460
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260b470
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260b480
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260b490
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260b540
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustRockBandLevelNaturalWonder */
public:
    // XP2 declaration 0x260b870
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder> &&);
    // XP2 declaration 0x260b990
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260b9b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260b9c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260b9d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260b9e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260b9f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260baa0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace */
public:
    // XP2 declaration 0x260bdd0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace> &&);
    // XP2 declaration 0x260bef0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260bf10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260bf20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260bf30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260bf40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260bf50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260c000
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustSettledForeignContinentUnitClass */
public:
    // XP2 declaration 0x260c330
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass> &&);
    // XP2 declaration 0x260c450
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260c470
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260c480
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260c490
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260c4a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260c4b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260c560
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustSpaceRaceProjectsProduction */
public:
    // XP2 declaration 0x24ab550
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction> &&);
    // XP2 declaration 0x24ab670
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ab690
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ab6a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ab6b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ab6c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ab6d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ab780
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost */
public:
    // XP2 declaration 0x260c890
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost> &&);
    // XP2 declaration 0x260c9b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260c9d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260c9e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260c9f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260ca00
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260ca10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260cac0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustSpyCounterspyEntireCity */
public:
    // XP2 declaration 0x260cdf0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity> &&);
    // XP2 declaration 0x260cf10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260cf30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260cf40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260cf50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260cf60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260cf70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260d020
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustSpyEstablishTime */
public:
    // XP2 declaration 0x24abab0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime> &&);
    // XP2 declaration 0x24abbd0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24abbf0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24abc00
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24abc10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24abc20
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24abc30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24abce0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustSpyOffensiveOperationTime */
public:
    // XP2 declaration 0x2591d80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime> &&);
    // XP2 declaration 0x2591ea0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2591ec0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2591ed0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2591ee0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2591ef0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2591f00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2591fb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustSpyOperationChance> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustSpyOperationChance */
public:
    // XP2 declaration 0x24ac010
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance> &&);
    // XP2 declaration 0x24ac130
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ac150
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ac160
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ac170
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ac180
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ac190
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ac240
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustSpyOperationTime> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustSpyOperationTime */
public:
    // XP2 declaration 0x24ac570
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime> &&);
    // XP2 declaration 0x24ac690
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ac6b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ac6c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ac6d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ac6e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ac6f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ac7a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTechnologyBoost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTechnologyBoost */
public:
    // XP2 declaration 0x24acad0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost> &&);
    // XP2 declaration 0x24acbf0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24acc10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24acc20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24acc30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24acc40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24acc50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24acd00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements */
public:
    // XP2 declaration 0x260d350
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements> &&);
    // XP2 declaration 0x260d470
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260d490
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260d4a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260d4b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260d4c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260d4d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260d580
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTourismBombConvertCity */
public:
    // XP2 declaration 0x260d8b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity> &&);
    // XP2 declaration 0x260d9d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260d9f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260da00
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260da10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260da20
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260da30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260dae0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTourismBombDistrict */
public:
    // XP2 declaration 0x260de10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict> &&);
    // XP2 declaration 0x260df30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260df50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260df60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260df70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260df80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260df90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260e040
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTourismBombNationalPark */
public:
    // XP2 declaration 0x260e370
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark> &&);
    // XP2 declaration 0x260e490
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260e4b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260e4c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260e4d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260e4e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260e4f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260e5a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTourismBombNaturalWonder */
public:
    // XP2 declaration 0x260e8d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder> &&);
    // XP2 declaration 0x260e9f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260ea10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260ea20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260ea30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260ea40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260ea50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260eb00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTourismBombRange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTourismBombRange */
public:
    // XP2 declaration 0x260ee30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange> &&);
    // XP2 declaration 0x260ef50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260ef70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260ef80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260ef90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260efa0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260efb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260f060
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTourismBombValueImprovement */
public:
    // XP2 declaration 0x260f390
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement> &&);
    // XP2 declaration 0x260f4b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260f4d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260f4e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260f4f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260f500
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260f510
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260f5c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTradeRouteCapacity */
public:
    // XP2 declaration 0x24ad030
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity> &&);
    // XP2 declaration 0x24ad150
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ad170
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ad180
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ad190
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ad1a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ad1b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ad260
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting */
public:
    // XP2 declaration 0x24ad590
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting> &&);
    // XP2 declaration 0x24ad6b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ad6d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ad6e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ad6f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ad700
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ad710
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ad7c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTradeRouteWaterRange */
public:
    // XP2 declaration 0x24adaf0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange> &&);
    // XP2 declaration 0x24adc10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24adc30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24adc40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24adc50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24adc60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24adc70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24add20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTradeRouteYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTradeRouteYield */
public:
    // XP2 declaration 0x24ae050
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield> &&);
    // XP2 declaration 0x24ae170
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ae190
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ae1a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ae1b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ae1c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ae1d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ae280
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTradeRouteYieldChange */
public:
    // XP2 declaration 0x25922e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange> &&);
    // XP2 declaration 0x2592400
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2592420
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2592430
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2592440
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2592450
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2592460
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2592510
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTradeRouteYieldForDomestic */
public:
    // XP2 declaration 0x24ae5f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic> &&);
    // XP2 declaration 0x24ae710
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ae730
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ae740
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ae750
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ae760
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ae770
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ae820
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTradeRouteYieldForInternational */
public:
    // XP2 declaration 0x24aeba0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational> &&);
    // XP2 declaration 0x24aecc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24aece0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24aecf0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24aed00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24aed10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24aed20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24aedd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTradeRouteYieldFromOthers */
public:
    // XP2 declaration 0x24af150
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers> &&);
    // XP2 declaration 0x24af270
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24af290
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24af2a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24af2b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24af2c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24af2d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24af380
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic */
public:
    // XP2 declaration 0x24af6f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic> &&);
    // XP2 declaration 0x24af810
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24af830
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24af840
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24af850
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24af860
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24af870
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24af920
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational */
public:
    // XP2 declaration 0x2592860
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational> &&);
    // XP2 declaration 0x2592980
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25929a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25929b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25929c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25929d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25929e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2592a90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTradeRouteYieldToOthers */
public:
    // XP2 declaration 0x2592e00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers> &&);
    // XP2 declaration 0x2592f20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2592f40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2592f50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2592f60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2592f70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2592f80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2593030
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustTraitAmenity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustTraitAmenity */
public:
    // XP2 declaration 0x25933b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity> &&);
    // XP2 declaration 0x25934d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25934f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2593500
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2593510
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2593520
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2593530
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25935e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitAdvancedCoastalRaid */
public:
    // XP2 declaration 0x260f8f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid> &&);
    // XP2 declaration 0x260fa10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260fa30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260fa40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260fa50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260fa60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260fa70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x260fb20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitAdvancedPillaging */
public:
    // XP2 declaration 0x24afc90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging> &&);
    // XP2 declaration 0x24afdb0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24afdd0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24afde0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24afdf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24afe00
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24afe10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24afec0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus */
public:
    // XP2 declaration 0x260fe50
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus> &&);
    // XP2 declaration 0x260ff70
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x260ff90
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x260ffa0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x260ffb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x260ffc0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x260ffd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2610080
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitAntiAirStrength */
public:
    // XP2 declaration 0x26103b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength> &&);
    // XP2 declaration 0x26104d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26104f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2610500
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2610510
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2610520
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2610530
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26105e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitAttackAndMove */
public:
    // XP2 declaration 0x24b01f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove> &&);
    // XP2 declaration 0x24b0310
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b0330
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b0340
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b0350
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b0360
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b0370
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b0420
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitAttackExperienceModifier */
public:
    // XP2 declaration 0x24b0750
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier> &&);
    // XP2 declaration 0x24b0870
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b0890
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b08a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b08b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b08c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b08d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b0980
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitAttackRange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitAttackRange */
public:
    // XP2 declaration 0x24b0cb0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange> &&);
    // XP2 declaration 0x24b0dd0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b0df0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b0e00
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b0e10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b0e20
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b0e30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b0ee0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitBarbarianCombat */
public:
    // XP2 declaration 0x24b1210
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat> &&);
    // XP2 declaration 0x24b1330
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b1350
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b1360
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b1370
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b1380
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b1390
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b1440
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitBuildCharges */
public:
    // XP2 declaration 0x24b1770
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges> &&);
    // XP2 declaration 0x24b1890
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b18b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b18c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b18d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b18e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b18f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b19a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitBypassCombatUnit */
public:
    // XP2 declaration 0x24b1cd0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit> &&);
    // XP2 declaration 0x24b1df0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b1e10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b1e20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b1e30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b1e40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b1e50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b1f00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitBypassWalls */
public:
    // XP2 declaration 0x24b2230
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls> &&);
    // XP2 declaration 0x24b2350
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b2370
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b2380
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b2390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b23a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b23b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b2460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitBypassWallsPromotionClass */
public:
    // XP2 declaration 0x2610910
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass> &&);
    // XP2 declaration 0x2610a30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2610a50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2610a60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2610a70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2610a80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2610a90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2610b40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitCannotAttack */
public:
    // XP2 declaration 0x24b2790
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack> &&);
    // XP2 declaration 0x24b28b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b28d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b28e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b28f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b2900
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b2910
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b29c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitClearTerrainStartMovement */
public:
    // XP2 declaration 0x24b2cf0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement> &&);
    // XP2 declaration 0x24b2e10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b2e30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b2e40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b2e50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b2e60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b2e70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b2f20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitCombatCapture */
public:
    // XP2 declaration 0x24b3250
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture> &&);
    // XP2 declaration 0x24b3370
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b3390
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b33a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b33b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b33c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b33d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b3480
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitCombatStrength */
public:
    // XP2 declaration 0x24b37b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength> &&);
    // XP2 declaration 0x24b38d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b38f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b3900
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b3910
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b3920
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b3930
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b39e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitCombatStrengthForEra */
public:
    // XP2 declaration 0x24b3d10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra> &&);
    // XP2 declaration 0x24b3e30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b3e50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b3e60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b3e70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b3e80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b3e90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b3f40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitCombatUnitCapture */
public:
    // XP2 declaration 0x2593910
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture> &&);
    // XP2 declaration 0x2593a30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2593a50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2593a60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2593a70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2593a80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2593a90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2593b40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitConvertsBarbarians */
public:
    // XP2 declaration 0x24b4270
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians> &&);
    // XP2 declaration 0x24b43a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b43c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b43d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b43e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b43f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b4400
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b44b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitDamage> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitDamage */
public:
    // XP2 declaration 0x24b47e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage> &&);
    // XP2 declaration 0x24b4900
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b4920
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b4930
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b4940
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b4950
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b4960
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b4a10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitDiploVizCombatModifier */
public:
    // XP2 declaration 0x2593e90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier> &&);
    // XP2 declaration 0x2593fb0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2593fd0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2593fe0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2593ff0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2594000
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2594010
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25940c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitDirectLoyaltyDamage */
public:
    // XP2 declaration 0x25943f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage> &&);
    // XP2 declaration 0x2594510
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2594530
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2594540
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2594550
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2594560
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2594570
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2594620
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitDisasterCharges */
public:
    // XP2 declaration 0x2610e70
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges> &&);
    // XP2 declaration 0x2610f90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2610fb0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2610fc0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2610fd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2610fe0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2610ff0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26110a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitDomainProduction */
public:
    // XP2 declaration 0x24b4d40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction> &&);
    // XP2 declaration 0x24b4e60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b4e80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b4e90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b4ea0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b4eb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b4ec0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b4f70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitEnableWallAttack */
public:
    // XP2 declaration 0x24b52d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack> &&);
    // XP2 declaration 0x24b53f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b5410
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b5420
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b5430
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b5440
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b5450
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b5500
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass */
public:
    // XP2 declaration 0x26113d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass> &&);
    // XP2 declaration 0x26114f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2611510
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2611520
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2611530
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2611540
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2611550
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2611600
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame */
public:
    // XP2 declaration 0x2611930
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame> &&);
    // XP2 declaration 0x2611a50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2611a70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2611a80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2611a90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2611aa0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2611ab0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2611b60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass */
public:
    // XP2 declaration 0x2611e90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass> &&);
    // XP2 declaration 0x2611fb0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2611fd0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2611fe0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2611ff0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2612000
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2612010
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26120c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion */
public:
    // XP2 declaration 0x24b5830
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion> &&);
    // XP2 declaration 0x24b5950
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b5970
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b5980
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b5990
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b59a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b59b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b5a50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass */
public:
    // XP2 declaration 0x24b5d80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass> &&);
    // XP2 declaration 0x24b5ea0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b5ec0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b5ed0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b5ee0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b5ef0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b5f00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b5fb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement */
public:
    // XP2 declaration 0x26123f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement> &&);
    // XP2 declaration 0x2612510
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2612530
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2612540
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2612550
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2612560
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2612570
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2612620
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitEnterForeignLands */
public:
    // XP2 declaration 0x24b62e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands> &&);
    // XP2 declaration 0x24b6400
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b6420
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b6430
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b6440
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b6450
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b6460
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b6510
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitEraStrengthModifier */
public:
    // XP2 declaration 0x24b6840
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier> &&);
    // XP2 declaration 0x24b6960
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b6980
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b6990
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b69a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b69b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b69c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b6a70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitEscortMobility */
public:
    // XP2 declaration 0x24b6da0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility> &&);
    // XP2 declaration 0x24b6ec0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b6ee0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b6ef0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b6f00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b6f10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b6f20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b6fd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitEvictPercent */
public:
    // XP2 declaration 0x24b7300
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent> &&);
    // XP2 declaration 0x24b7420
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b7440
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b7450
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b7460
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b7470
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b7480
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b7530
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitExertZoc> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitExertZoc */
public:
    // XP2 declaration 0x24b7860
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc> &&);
    // XP2 declaration 0x24b7980
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b79a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b79b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b79c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b79d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b79e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b7a90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitExperienceLevel */
public:
    // XP2 declaration 0x24b7dc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel> &&);
    // XP2 declaration 0x24b7ee0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b7f00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b7f10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b7f20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b7f30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b7f40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b7ff0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitExperienceModifier */
public:
    // XP2 declaration 0x24b8320
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier> &&);
    // XP2 declaration 0x24b8440
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b8460
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b8470
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b8480
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b8490
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b84a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b8550
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitExtractSeaArtifacts */
public:
    // XP2 declaration 0x24b8880
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts> &&);
    // XP2 declaration 0x24b89a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b89c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b89d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b89e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b89f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b8a00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b8ab0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder */
public:
    // XP2 declaration 0x2594950
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder> &&);
    // XP2 declaration 0x2594a70
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2594a90
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2594aa0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2594ab0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2594ac0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2594ad0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2594b80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder */
public:
    // XP2 declaration 0x2594eb0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder> &&);
    // XP2 declaration 0x2594fd0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2594ff0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2595000
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2595010
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2595020
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2595030
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25950e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitFightWhileEmbarked */
public:
    // XP2 declaration 0x2612950
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked> &&);
    // XP2 declaration 0x2612a70
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2612a90
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2612aa0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2612ab0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2612ac0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2612ad0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2612b80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitFlankingBonusModifier */
public:
    // XP2 declaration 0x24b8de0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier> &&);
    // XP2 declaration 0x24b8f00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b8f20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b8f30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b8f40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b8f50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b8f60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b9010
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitForceRetreat */
public:
    // XP2 declaration 0x24b9340
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat> &&);
    // XP2 declaration 0x24b9460
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b9480
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b9490
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b94a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b94b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b94c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b9570
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitForeignSpread */
public:
    // XP2 declaration 0x24b98a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread> &&);
    // XP2 declaration 0x24b99c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b99e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b99f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b9a00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b9a10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b9a20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24b9ad0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat */
public:
    // XP2 declaration 0x24b9e00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat> &&);
    // XP2 declaration 0x24b9f20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24b9f40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24b9f50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24b9f60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24b9f70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24b9f80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ba030
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement */
public:
    // XP2 declaration 0x24ba360
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement> &&);
    // XP2 declaration 0x24ba480
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ba4a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ba4b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ba4c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ba4d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ba4e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ba590
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitGrantExperience */
public:
    // XP2 declaration 0x24ba8c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience> &&);
    // XP2 declaration 0x24ba9e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24baa00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24baa10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24baa20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24baa30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24baa40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24baaf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill */
public:
    // XP2 declaration 0x24bae20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill> &&);
    // XP2 declaration 0x24baf40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24baf60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24baf70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24baf80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24baf90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24bafa0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24bb050
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength */
public:
    // XP2 declaration 0x24bb380
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength> &&);
    // XP2 declaration 0x24bb4a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24bb4c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24bb4d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24bb4e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24bb4f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24bb500
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24bb5b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustUnitGreatPersonCharges */
public:
    // XP2 declaration 0x24bb8e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges> &&);
    // XP2 declaration 0x24bba00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24bba20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24bba30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24bba40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24bba50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24bba60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24bbb10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold
