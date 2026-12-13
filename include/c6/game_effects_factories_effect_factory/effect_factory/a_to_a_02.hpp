#pragma once

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCO2GenerationReduction */
public:
    // XP2 declaration 0x25e7ab0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction> &&);
    // XP2 declaration 0x25e7bd0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25e7bf0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25e7c00
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25e7c10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25e7c20
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25e7c30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25e7ce0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityInnerDefense> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityInnerDefense */
public:
    // XP2 declaration 0x2474e30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense> &&);
    // XP2 declaration 0x2474f50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2474f70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2474f80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2474f90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2474fa0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2474fb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2475060
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityNationalParkTourism */
public:
    // XP2 declaration 0x25ebb30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism> &&);
    // XP2 declaration 0x25ebc50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ebc70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ebc80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ebc90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ebca0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25ebcb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ebd60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityOuterDefense> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityOuterDefense */
public:
    // XP2 declaration 0x2475390
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense> &&);
    // XP2 declaration 0x24754b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24754d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24754e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24754f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2475500
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2475510
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24755c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityPopulation> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityPopulation */
public:
    // XP2 declaration 0x24758f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation> &&);
    // XP2 declaration 0x2475a10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2475a30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2475a40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2475a50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2475a60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2475a70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2475b20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityPopulationCreateUnit */
public:
    // XP2 declaration 0x25ec090
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit> &&);
    // XP2 declaration 0x25ec1b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ec1d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ec1e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ec1f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ec200
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25ec210
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ec2c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityPreventBypassOuterDefenses */
public:
    // XP2 declaration 0x25ec5f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> &&);
    // XP2 declaration 0x25ec710
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ec730
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ec740
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ec750
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ec760
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25ec770
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ec800
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses */
public:
    // XP2 declaration 0x25ecb30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> &&);
    // XP2 declaration 0x25ecc50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ecc70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ecc80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ecc90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ecca0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25eccb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ecd40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityProductionBuilding */
public:
    // XP2 declaration 0x2475e50
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding> &&);
    // XP2 declaration 0x2475f70
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2475f90
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2475fa0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2475fb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2475fc0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2475fd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2476080
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityProductionDistrict */
public:
    // XP2 declaration 0x24763b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict> &&);
    // XP2 declaration 0x24764d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24764f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2476500
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2476510
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2476520
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2476530
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24765e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityProductionUnit> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityProductionUnit */
public:
    // XP2 declaration 0x2476910
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit> &&);
    // XP2 declaration 0x2476a30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2476a50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2476a60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2476a70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2476a80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2476a90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2476b40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityProperty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityProperty */
public:
    // XP2 declaration 0x2476e70
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty> &&);
    // XP2 declaration 0x2476f90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2476fb0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2476fc0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2476fd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2476fe0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2476ff0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24770a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityRangedStrike> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityRangedStrike */
public:
    // XP2 declaration 0x2477540
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike> &&);
    // XP2 declaration 0x2477660
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2477680
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2477690
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24776a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24776b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24776c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2477770
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityReligionExtraPromotions */
public:
    // XP2 declaration 0x2477aa0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions> &&);
    // XP2 declaration 0x2477bc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2477be0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2477bf0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2477c00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2477c10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2477c20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2477cd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityReligionIgnoreCombat */
public:
    // XP2 declaration 0x257be40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat> &&);
    // XP2 declaration 0x257bf60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257bf80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257bf90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257bfa0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257bfb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257bfc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257c070
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityReligionIgnorePressure */
public:
    // XP2 declaration 0x257c3a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure> &&);
    // XP2 declaration 0x257c4c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257c4e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257c4f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257c500
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257c510
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257c520
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257c5d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityReligionOnCapture */
public:
    // XP2 declaration 0x2478000
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture> &&);
    // XP2 declaration 0x2478120
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2478140
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2478150
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2478160
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2478170
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2478180
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2478230
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityReligionPressure> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityReligionPressure */
public:
    // XP2 declaration 0x257c900
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure> &&);
    // XP2 declaration 0x257ca20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257ca40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257ca50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257ca60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257ca70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257ca80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257cb30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityReligiousCombatBonus */
public:
    // XP2 declaration 0x257ce60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus> &&);
    // XP2 declaration 0x257cf80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257cfa0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257cfb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257cfc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257cfd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257cfe0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257d090
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityReligiousHeal */
public:
    // XP2 declaration 0x257d3c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal> &&);
    // XP2 declaration 0x257d4e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257d500
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257d510
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257d520
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257d530
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257d540
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257d5f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityRequiredPower> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityRequiredPower */
public:
    // XP2 declaration 0x25ed070
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower> &&);
    // XP2 declaration 0x25ed190
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ed1b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ed1c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ed1d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ed1e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25ed1f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ed2a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityResourceHarvestBonus */
public:
    // XP2 declaration 0x257d920
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus> &&);
    // XP2 declaration 0x257da40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257da60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257da70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257da80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257da90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257daa0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257db50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCitySettlerConsumePop */
public:
    // XP2 declaration 0x257de80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop> &&);
    // XP2 declaration 0x257dfa0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257dfc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257dfd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257dfe0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257dff0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257e000
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257e0b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCitySiegeProtection */
public:
    // XP2 declaration 0x257e3e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection> &&);
    // XP2 declaration 0x257e500
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257e520
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257e530
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257e540
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257e550
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257e560
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257e610
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCitySpyBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCitySpyBonus */
public:
    // XP2 declaration 0x2478560
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus> &&);
    // XP2 declaration 0x2478680
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24786a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24786b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24786c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24786d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24786e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2478790
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield */
public:
    // XP2 declaration 0x2478ac0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> &&);
    // XP2 declaration 0x2478be0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2478c00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2478c10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2478c20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2478c30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2478c40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2478cf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityStateTradeRouteFlatYield */
public:
    // XP2 declaration 0x2479020
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> &&);
    // XP2 declaration 0x2479140
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2479160
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2479170
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2479180
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2479190
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24791a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2479250
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier */
public:
    // XP2 declaration 0x25ed5d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> &&);
    // XP2 declaration 0x25ed6f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ed710
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ed720
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ed730
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ed740
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25ed750
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ed800
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityTourism> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityTourism */
public:
    // XP2 declaration 0x257e940
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism> &&);
    // XP2 declaration 0x257ea60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257ea80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257ea90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257eaa0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257eab0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257eac0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257eb70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityTourismLateEras */
public:
    // XP2 declaration 0x2479580
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras> &&);
    // XP2 declaration 0x24796a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24796c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24796d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24796e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24796f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2479700
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24797b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityTourismPerFeature */
public:
    // XP2 declaration 0x25edb30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature> &&);
    // XP2 declaration 0x25edc50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25edc70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25edc80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25edc90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25edca0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25edcb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25edd60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic */
public:
    // XP2 declaration 0x2479ae0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> &&);
    // XP2 declaration 0x2479c00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2479c20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2479c30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2479c40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2479c50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2479c60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2479d10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityTradeRouteYieldForInternational */
public:
    // XP2 declaration 0x247a040
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> &&);
    // XP2 declaration 0x247a160
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247a180
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247a190
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247a1a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247a1b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247a1c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247a270
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational */
public:
    // XP2 declaration 0x247a5a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> &&);
    // XP2 declaration 0x247a6c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247a6e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247a6f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247a700
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247a710
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247a720
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247a7d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic */
public:
    // XP2 declaration 0x247ab40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> &&);
    // XP2 declaration 0x247ac60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247ac80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247ac90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247aca0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247acb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247acc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247ad70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational */
public:
    // XP2 declaration 0x247b0a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational> &&);
    // XP2 declaration 0x247b1c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247b1e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247b1f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247b200
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247b210
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247b220
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247b2d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic */
public:
    // XP2 declaration 0x247b600
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic> &&);
    // XP2 declaration 0x247b720
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247b740
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247b750
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247b760
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247b770
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247b780
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247b830
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational */
public:
    // XP2 declaration 0x247bb60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational> &&);
    // XP2 declaration 0x247bc80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247bca0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247bcb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247bcc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247bcd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247bce0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247bd90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational */
public:
    // XP2 declaration 0x247c100
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational> &&);
    // XP2 declaration 0x247c220
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247c240
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247c250
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247c260
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247c270
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247c280
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247c330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational */
public:
    // XP2 declaration 0x247c6a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational> &&);
    // XP2 declaration 0x247c7c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247c7e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247c7f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247c800
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247c810
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247c820
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247c8d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityYieldChange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityYieldChange */
public:
    // XP2 declaration 0x247cc40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange> &&);
    // XP2 declaration 0x247cd60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247cd80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247cd90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247cda0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247cdb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247cdc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247ce70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough */
public:
    // XP2 declaration 0x247d240
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough> &&);
    // XP2 declaration 0x247d360
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247d380
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247d390
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247d3a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247d3b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247d3c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247d470
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityYieldFromPoweredBuilding */
public:
    // XP2 declaration 0x25ee090
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding> &&);
    // XP2 declaration 0x25ee1b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ee1d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ee1e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ee1f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ee200
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25ee210
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ee2c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityYieldModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityYieldModifier */
public:
    // XP2 declaration 0x247d7a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier> &&);
    // XP2 declaration 0x247d8c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247d8e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247d8f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247d900
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247d910
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247d920
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247d9d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityYieldModifierFromFaith */
public:
    // XP2 declaration 0x247dda0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith> &&);
    // XP2 declaration 0x247dec0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247dee0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247def0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247df00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247df10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247df20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247dfd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle */
public:
    // XP2 declaration 0x257eea0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle> &&);
    // XP2 declaration 0x257efc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257efe0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257eff0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257f000
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257f010
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257f020
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257f0d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityYieldPerDistrict */
public:
    // XP2 declaration 0x247e300
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict> &&);
    // XP2 declaration 0x247e420
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247e440
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247e450
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247e460
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247e470
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247e480
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247e530
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityYieldPerFlood */
public:
    // XP2 declaration 0x25ee5f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood> &&);
    // XP2 declaration 0x25ee710
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ee730
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ee740
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ee750
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ee760
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25ee770
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ee820
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityYieldPerMajorTradePartner */
public:
    // XP2 declaration 0x247e860
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner> &&);
    // XP2 declaration 0x247e980
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247e9a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247e9b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247e9c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247e9d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247e9e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247ea90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityYieldPerPopulation */
public:
    // XP2 declaration 0x257f440
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation> &&);
    // XP2 declaration 0x257f560
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257f580
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257f590
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257f5a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257f5b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257f5c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257f670
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityYieldPerTerrainClassCities */
public:
    // XP2 declaration 0x25eeb50
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities> &&);
    // XP2 declaration 0x25eec70
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25eec90
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25eeca0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25eecb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25eecc0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25eecd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25eed80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement */
public:
    // XP2 declaration 0x25ef0b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement> &&);
    // XP2 declaration 0x25ef1d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ef1f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ef200
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ef210
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ef220
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25ef230
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ef2e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCityYieldPerTerrainType */
public:
    // XP2 declaration 0x247ee00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType> &&);
    // XP2 declaration 0x247ef20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247ef40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247ef50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247ef60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247ef70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247ef80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247f030
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCivicBoost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCivicBoost */
public:
    // XP2 declaration 0x247f3b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost> &&);
    // XP2 declaration 0x247f4d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247f4f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247f500
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247f510
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247f520
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247f530
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247f5e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCondemnProhibited> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCondemnProhibited */
public:
    // XP2 declaration 0x25ef610
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited> &&);
    // XP2 declaration 0x25ef730
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ef750
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ef760
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ef770
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ef780
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25ef790
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ef840
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCorpsArmyModifiedStrength */
public:
    // XP2 declaration 0x257f9a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength> &&);
    // XP2 declaration 0x257fac0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x257fae0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x257faf0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x257fb00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x257fb10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x257fb20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x257fbd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCorpsArmyPrereq */
public:
    // XP2 declaration 0x247f910
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq> &&);
    // XP2 declaration 0x247fa30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247fa50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247fa60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247fa70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247fa80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247fa90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x247fb40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustCultureBombConvertsCity */
public:
    // XP2 declaration 0x247fe70
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity> &&);
    // XP2 declaration 0x247ff90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x247ffb0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x247ffc0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x247ffd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x247ffe0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x247fff0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24800a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDefenderStrengthModifier */
public:
    // XP2 declaration 0x257ff00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier> &&);
    // XP2 declaration 0x2580020
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2580040
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2580050
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2580060
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2580070
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2580080
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2580130
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDiplomaticActionPreference */
public:
    // XP2 declaration 0x24803d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference> &&);
    // XP2 declaration 0x24804f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2480510
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2480520
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2480530
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2480540
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2480550
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2480600
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDisableHealing> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDisableHealing */
public:
    // XP2 declaration 0x2580480
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing> &&);
    // XP2 declaration 0x25805a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25805c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25805d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25805e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25805f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2580600
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25806b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDisableInfluence> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDisableInfluence */
public:
    // XP2 declaration 0x25809e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence> &&);
    // XP2 declaration 0x2580b00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2580b20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2580b30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2580b40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2580b50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2580b60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2580c10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDisablePatronage> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDisablePatronage */
public:
    // XP2 declaration 0x2580f40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage> &&);
    // XP2 declaration 0x2581060
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2581080
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2581090
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25810a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25810b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25810c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2581170
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDisableSettling> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDisableSettling */
public:
    // XP2 declaration 0x25814a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling> &&);
    // XP2 declaration 0x25815c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25815e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25815f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2581600
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2581610
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2581620
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25816d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictAddNavalUnit */
public:
    // XP2 declaration 0x25efb70
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit> &&);
    // XP2 declaration 0x25efc90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25efcb0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25efcc0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25efcd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25efce0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25efcf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25efda0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction */
public:
    // XP2 declaration 0x25f00d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction> &&);
    // XP2 declaration 0x25f01f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f0210
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f0220
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f0230
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f0240
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f0250
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f0300
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictAirSlots */
public:
    // XP2 declaration 0x24809a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots> &&);
    // XP2 declaration 0x2480ac0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2480ae0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2480af0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2480b00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2480b10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2480b20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2480bd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictAmenity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictAmenity */
public:
    // XP2 declaration 0x2480f20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity> &&);
    // XP2 declaration 0x2481040
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2481060
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2481070
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2481080
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2481090
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24810a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2481150
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictAttackRange */
public:
    // XP2 declaration 0x25f0630
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange> &&);
    // XP2 declaration 0x25f0750
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f0770
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f0780
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f0790
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f07a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f07b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f0860
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictBaseYieldChange */
public:
    // XP2 declaration 0x2481480
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange> &&);
    // XP2 declaration 0x24815a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24815c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24815d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24815e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24815f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2481600
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24816b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictBuildingProduction */
public:
    // XP2 declaration 0x25f0b90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction> &&);
    // XP2 declaration 0x25f0cb0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f0cd0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f0ce0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f0cf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f0d00
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f0d10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f0dc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictExtraEntertainment */
public:
    // XP2 declaration 0x24819e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment> &&);
    // XP2 declaration 0x2481b00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2481b20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2481b30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2481b40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2481b50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2481b60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2481c10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment */
public:
    // XP2 declaration 0x2481f40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment> &&);
    // XP2 declaration 0x2482060
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2482080
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2482090
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24820a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24820b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24820c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2482170
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictExtraRegionalRange */
public:
    // XP2 declaration 0x24824a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange> &&);
    // XP2 declaration 0x24825c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24825e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24825f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2482600
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2482610
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2482620
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24826d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictExtraRegionalYield */
public:
    // XP2 declaration 0x2482a00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield> &&);
    // XP2 declaration 0x2482b20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2482b40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2482b50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2482b60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2482b70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2482b80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2482c30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictGreatPersonPoints */
public:
    // XP2 declaration 0x2581a00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints> &&);
    // XP2 declaration 0x2581b20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2581b40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2581b50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2581b60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2581b70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2581b80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2581c30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictHousing> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictHousing */
public:
    // XP2 declaration 0x2482f60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing> &&);
    // XP2 declaration 0x2483080
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24830a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24830b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24830c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24830d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24830e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2483190
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictPrereq> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictPrereq */
public:
    // XP2 declaration 0x25f10f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq> &&);
    // XP2 declaration 0x25f1210
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f1230
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f1240
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f1250
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f1260
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f1270
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f1320
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictProduction */
public:
    // XP2 declaration 0x24834c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction> &&);
    // XP2 declaration 0x24835e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2483600
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2483610
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2483620
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2483630
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2483640
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24836f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictProperty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictProperty */
public:
    // XP2 declaration 0x2483a20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty> &&);
    // XP2 declaration 0x2483b40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2483b60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2483b70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2483b80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2483b90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2483ba0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2483c50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier */
public:
    // XP2 declaration 0x2483f80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier> &&);
    // XP2 declaration 0x24840a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24840c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24840d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24840e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24840f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2484100
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24841b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictTourismChange */
public:
    // XP2 declaration 0x24844e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange> &&);
    // XP2 declaration 0x2484600
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2484620
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2484630
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2484640
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2484650
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2484660
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2484710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus */
public:
    // XP2 declaration 0x2484a40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus> &&);
    // XP2 declaration 0x2484b60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2484b80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2484b90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2484ba0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2484bb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2484bc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2484c70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus */
public:
    // XP2 declaration 0x2484fa0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus> &&);
    // XP2 declaration 0x24850c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24850e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24850f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2485100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2485110
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2485120
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24851d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal */
public:
    // XP2 declaration 0x2581fb0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal> &&);
    // XP2 declaration 0x25820d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25820f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2582100
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2582110
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2582120
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2582130
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25821e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictYieldChange */
public:
    // XP2 declaration 0x2485500
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange> &&);
    // XP2 declaration 0x2485620
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2485640
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2485650
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2485660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2485670
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2485680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2485730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDistrictYieldModifier */
public:
    // XP2 declaration 0x2485a60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier> &&);
    // XP2 declaration 0x2485b80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2485ba0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2485bb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2485bc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2485bd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2485be0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2485c90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDuplicateFirstInfluenceToken */
public:
    // XP2 declaration 0x2485fc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken> &&);
    // XP2 declaration 0x24860e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2486100
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2486110
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2486120
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2486130
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2486140
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24861f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment */
public:
    // XP2 declaration 0x2486520
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment> &&);
    // XP2 declaration 0x2486640
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2486660
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2486670
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2486680
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2486690
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24866a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2486750
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion */
public:
    // XP2 declaration 0x2582580
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion> &&);
    // XP2 declaration 0x25826a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25826c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25826d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25826e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25826f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2582700
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25827b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo */
public:
    // XP2 declaration 0x2486a80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo> &&);
    // XP2 declaration 0x2486ba0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2486bc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2486bd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2486be0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2486bf0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2486c00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2486cb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustEmbarkedUnitMovement */
public:
    // XP2 declaration 0x2486fe0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement> &&);
    // XP2 declaration 0x2487100
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2487120
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2487130
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2487140
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2487150
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2487160
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2487210
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustEscapeBoost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustEscapeBoost */
public:
    // XP2 declaration 0x2487540
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost> &&);
    // XP2 declaration 0x2487660
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2487680
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2487690
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24876a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24876b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24876c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2487770
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier */
public:
    // XP2 declaration 0x25f1650
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier> &&);
    // XP2 declaration 0x25f1770
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f1790
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f17a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f17b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f17c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f17d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f1880
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustExtraGreatWorkSlots */
public:
    // XP2 declaration 0x2487aa0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots> &&);
    // XP2 declaration 0x2487bc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2487be0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2487bf0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2487c00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2487c10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2487c20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2487cd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustExtraHealGovernor */
public:
    // XP2 declaration 0x25f1bb0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor> &&);
    // XP2 declaration 0x25f1cd0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f1cf0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f1d00
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f1d10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f1d20
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f1d30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f1de0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent */
public:
    // XP2 declaration 0x2582ae0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent> &&);
    // XP2 declaration 0x2582c00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2582c20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2582c30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2582c40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2582c50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2582c60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2582d10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustExtraUnitCopy */
public:
    // XP2 declaration 0x2488000
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy> &&);
    // XP2 declaration 0x2488120
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2488140
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2488150
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2488160
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2488170
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2488180
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2488230
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustExtraUnitCopyTag */
public:
    // XP2 declaration 0x2488560
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag> &&);
    // XP2 declaration 0x2488680
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24886a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24886b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24886c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24886d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24886e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2488790
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustFaithPeacefulReligionFounders */
public:
    // XP2 declaration 0x2488af0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders> &&);
    // XP2 declaration 0x2488c10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2488c30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2488c40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2488c50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2488c60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2488c70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2488d20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold
