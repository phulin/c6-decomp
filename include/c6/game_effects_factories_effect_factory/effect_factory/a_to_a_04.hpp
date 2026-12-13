#pragma once

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted */
public:
    // XP2 declaration 0x258cc60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted> &&);
    // XP2 declaration 0x258cd80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258cda0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258cdb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258cdc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258cdd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258cde0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258ce90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned */
public:
    // XP2 declaration 0x258d1c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned> &&);
    // XP2 declaration 0x258d2e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258d300
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258d310
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258d320
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258d330
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258d340
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258d3f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerExtraFavorPerTurn */
public:
    // XP2 declaration 0x25feb80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn> &&);
    // XP2 declaration 0x25feca0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fecc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fecd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25fece0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fecf0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fed00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fedb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerFaithFromDispersal */
public:
    // XP2 declaration 0x24947b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal> &&);
    // XP2 declaration 0x24948d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24948f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2494900
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2494910
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2494920
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2494930
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24949e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution */
public:
    // XP2 declaration 0x25ff0e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution> &&);
    // XP2 declaration 0x25ff200
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ff220
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ff230
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ff240
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ff250
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25ff260
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ff310
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints */
public:
    // XP2 declaration 0x2494d10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints> &&);
    // XP2 declaration 0x2494e30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2494e50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2494e60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2494e70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2494e80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2494e90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2494f40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerFreeResourceImport */
public:
    // XP2 declaration 0x2495270
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport> &&);
    // XP2 declaration 0x2495390
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24953b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24953c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24953d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24953e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24953f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24954a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction */
public:
    // XP2 declaration 0x25ff640
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction> &&);
    // XP2 declaration 0x25ff760
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ff780
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ff790
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ff7a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ff7b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25ff7c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ff870
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerFullAccessOneStrategic */
public:
    // XP2 declaration 0x24957d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic> &&);
    // XP2 declaration 0x24958f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2495910
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2495920
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2495930
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2495940
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2495950
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2495a00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerGainTilesEnRoute */
public:
    // XP2 declaration 0x258d720
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute> &&);
    // XP2 declaration 0x258d840
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258d860
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258d870
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258d880
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258d890
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258d8a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258d950
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerGoldInterestPercent */
public:
    // XP2 declaration 0x2495d30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent> &&);
    // XP2 declaration 0x2495e50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2495e70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2495e80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2495e90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2495ea0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2495eb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2495f60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerGovernorPoints */
public:
    // XP2 declaration 0x258dc80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints> &&);
    // XP2 declaration 0x258dda0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258ddc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258ddd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258dde0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258ddf0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258de00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258deb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier */
public:
    // XP2 declaration 0x25ffba0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier> &&);
    // XP2 declaration 0x25ffcc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25ffce0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25ffcf0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25ffd00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25ffd10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25ffd20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25ffdd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerHealingFromDispersal */
public:
    // XP2 declaration 0x2600100
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal> &&);
    // XP2 declaration 0x2600220
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2600240
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2600250
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2600260
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2600270
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2600280
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2600330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin */
public:
    // XP2 declaration 0x258e1e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin> &&);
    // XP2 declaration 0x258e300
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258e320
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258e330
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258e340
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258e350
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258e360
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258e410
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerImmediateTradingPost */
public:
    // XP2 declaration 0x258e780
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost> &&);
    // XP2 declaration 0x258e8a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258e8c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258e8d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258e8e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258e8f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258e900
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258e9b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerImprovedRouteLevel */
public:
    // XP2 declaration 0x24962d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel> &&);
    // XP2 declaration 0x24963f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2496410
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2496420
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2496430
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2496440
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2496450
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2496500
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier */
public:
    // XP2 declaration 0x2496830
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier> &&);
    // XP2 declaration 0x2496950
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2496970
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2496980
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2496990
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24969a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24969b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2496a60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity */
public:
    // XP2 declaration 0x2496e30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity> &&);
    // XP2 declaration 0x2496f50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2496f70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2496f80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2496f90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2496fa0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2496fb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2497060
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerJointWarExperience */
public:
    // XP2 declaration 0x2497390
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience> &&);
    // XP2 declaration 0x24974b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24974d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24974e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24974f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2497500
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2497510
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24975c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerJointWarPlunder */
public:
    // XP2 declaration 0x24978f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder> &&);
    // XP2 declaration 0x2497a10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2497a30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2497a40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2497a50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2497a60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2497a70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2497b20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent */
public:
    // XP2 declaration 0x2600660
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent> &&);
    // XP2 declaration 0x2600780
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26007a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x26007b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x26007c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x26007d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x26007e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2600890
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerLevyDiscount */
public:
    // XP2 declaration 0x2497e50
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount> &&);
    // XP2 declaration 0x2497f70
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2497f90
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2497fa0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2497fb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2497fc0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2497fd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2498080
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier */
public:
    // XP2 declaration 0x258ece0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier> &&);
    // XP2 declaration 0x258ee00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258ee20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258ee30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258ee40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258ee50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258ee60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258ef10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerMaxWarmongerPercent */
public:
    // XP2 declaration 0x24983b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent> &&);
    // XP2 declaration 0x24984d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24984f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2498500
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2498510
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2498520
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2498530
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24985e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerNoCapResource */
public:
    // XP2 declaration 0x2600bc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource> &&);
    // XP2 declaration 0x2600ce0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2600d00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2600d10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2600d20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2600d30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2600d40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2600df0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerNoOccupationPenalties */
public:
    // XP2 declaration 0x2498910
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties> &&);
    // XP2 declaration 0x2498a30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2498a50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2498a60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2498a70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2498a80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2498a90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2498b40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence */
public:
    // XP2 declaration 0x2498e70
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence> &&);
    // XP2 declaration 0x2498f90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2498fb0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2498fc0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2498fd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2498fe0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2498ff0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24990a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance */
public:
    // XP2 declaration 0x24993d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance> &&);
    // XP2 declaration 0x24994f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2499510
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2499520
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2499530
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2499540
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2499550
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2499600
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerOverallTourismReduction */
public:
    // XP2 declaration 0x2601120
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction> &&);
    // XP2 declaration 0x2601240
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2601260
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2601270
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2601280
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2601290
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x26012a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2601350
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities */
public:
    // XP2 declaration 0x2499930
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities> &&);
    // XP2 declaration 0x2499a50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2499a70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2499a80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2499a90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2499aa0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2499ab0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2499b60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities */
public:
    // XP2 declaration 0x2499e90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities> &&);
    // XP2 declaration 0x2499fb0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2499fd0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2499fe0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2499ff0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249a000
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249a010
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249a0c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerPolicyFavor */
public:
    // XP2 declaration 0x2601680
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor> &&);
    // XP2 declaration 0x26017a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26017c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x26017d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x26017e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x26017f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2601800
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26018b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerPostCombatLoyalty */
public:
    // XP2 declaration 0x258f240
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty> &&);
    // XP2 declaration 0x258f360
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258f380
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258f390
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258f3a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258f3b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258f3c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258f470
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerPostPillageLoyalty */
public:
    // XP2 declaration 0x258f7a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty> &&);
    // XP2 declaration 0x258f8c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258f8e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258f8f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258f900
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258f910
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258f920
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258f9d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerPreventHarvestResource */
public:
    // XP2 declaration 0x2601be0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource> &&);
    // XP2 declaration 0x2601d00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2601d20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2601d30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2601d40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2601d50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2601d60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2601e10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus */
public:
    // XP2 declaration 0x249a3f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus> &&);
    // XP2 declaration 0x249a510
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249a530
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249a540
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249a550
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249a560
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249a570
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249a620
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerProperty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerProperty */
public:
    // XP2 declaration 0x249a950
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty> &&);
    // XP2 declaration 0x249aa70
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249aa90
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249aaa0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249aab0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249aac0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249aad0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249ab80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut */
public:
    // XP2 declaration 0x249b020
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut> &&);
    // XP2 declaration 0x249b140
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249b160
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249b170
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249b180
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249b190
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249b1a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249b250
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerRandomEventsAvoided */
public:
    // XP2 declaration 0x2602140
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided> &&);
    // XP2 declaration 0x2602260
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2602280
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2602290
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x26022a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x26022b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x26022c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2602370
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut */
public:
    // XP2 declaration 0x249b580
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut> &&);
    // XP2 declaration 0x249b6a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249b6c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249b6d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249b6e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249b6f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249b700
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249b7b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerReligiousTourismReduction */
public:
    // XP2 declaration 0x249bae0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction> &&);
    // XP2 declaration 0x249bc00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249bc20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249bc30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249bc40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249bc50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249bc60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249bd10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerResourceAccumulationModifier */
public:
    // XP2 declaration 0x26026d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier> &&);
    // XP2 declaration 0x26027f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2602810
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2602820
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2602830
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2602840
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2602850
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2602900
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerResourceStockpileCap */
public:
    // XP2 declaration 0x2602c30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap> &&);
    // XP2 declaration 0x2602d50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2602d70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2602d80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2602d90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2602da0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2602db0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2602e60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales */
public:
    // XP2 declaration 0x2603190
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales> &&);
    // XP2 declaration 0x26032b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26032d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x26032e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x26032f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2603300
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2603310
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26033c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerScienceVP */
public:
    // XP2 declaration 0x26036f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP> &&);
    // XP2 declaration 0x2603810
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2603830
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2603840
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2603850
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2603860
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2603870
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2603920
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerScienceVPPerTurn */
public:
    // XP2 declaration 0x2603c90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn> &&);
    // XP2 declaration 0x2603db0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2603dd0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2603de0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2603df0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2603e00
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2603e10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2603ec0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType */
public:
    // XP2 declaration 0x2604230
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType> &&);
    // XP2 declaration 0x2604350
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2604370
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2604380
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2604390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x26043a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x26043b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2604460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType */
public:
    // XP2 declaration 0x26047b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType> &&);
    // XP2 declaration 0x26048d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26048f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2604900
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2604910
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2604920
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2604930
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26049e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier */
public:
    // XP2 declaration 0x2604d10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier> &&);
    // XP2 declaration 0x2604e30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2604e50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2604e60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2604e70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2604e80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2604e90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2604f40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerSpyBonus */
public:
    // XP2 declaration 0x249c040
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus> &&);
    // XP2 declaration 0x249c160
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249c180
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249c190
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249c1a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249c1b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249c1c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249c270
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerStealTechBoosts */
public:
    // XP2 declaration 0x249c5a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts> &&);
    // XP2 declaration 0x249c6c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249c6e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249c6f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249c700
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249c710
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249c720
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249c7d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerStrengthModifier */
public:
    // XP2 declaration 0x249cb00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier> &&);
    // XP2 declaration 0x249cc20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249cc40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249cc50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249cc60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249cc70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249cc80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249cd30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled */
public:
    // XP2 declaration 0x2605270
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled> &&);
    // XP2 declaration 0x2605390
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26053b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x26053c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x26053d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x26053e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x26053f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2605480
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType */
public:
    // XP2 declaration 0x26057b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType> &&);
    // XP2 declaration 0x26058d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26058f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2605900
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2605910
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2605920
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2605930
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26059e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier */
public:
    // XP2 declaration 0x2605d10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier> &&);
    // XP2 declaration 0x2605e30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2605e50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2605e60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2605e70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2605e80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2605e90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2605f40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent */
public:
    // XP2 declaration 0x249d0d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent> &&);
    // XP2 declaration 0x249d1f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249d210
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249d220
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249d230
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249d240
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249d250
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249d300
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier */
public:
    // XP2 declaration 0x2606270
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier> &&);
    // XP2 declaration 0x2606390
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26063b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x26063c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x26063d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x26063e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x26063f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26064a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting */
public:
    // XP2 declaration 0x249d630
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting> &&);
    // XP2 declaration 0x249d750
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249d770
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249d780
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249d790
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249d7a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249d7b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249d860
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted */
public:
    // XP2 declaration 0x249db90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted> &&);
    // XP2 declaration 0x249dcb0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249dcd0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249dce0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249dcf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249dd00
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249dd10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249ddc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTourism> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTourism */
public:
    // XP2 declaration 0x249e0f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism> &&);
    // XP2 declaration 0x249e210
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249e230
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249e240
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249e250
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249e260
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249e270
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249e320
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTourismFavor */
public:
    // XP2 declaration 0x26067d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor> &&);
    // XP2 declaration 0x26068f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2606910
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2606920
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2606930
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2606940
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2606950
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2606a00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTourismFromNationalParks */
public:
    // XP2 declaration 0x258fd00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks> &&);
    // XP2 declaration 0x258fe20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258fe40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258fe50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258fe60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258fe70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258fe80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258ff30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier */
public:
    // XP2 declaration 0x2606d30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier> &&);
    // XP2 declaration 0x2606e50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2606e70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2606e80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2606e90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2606ea0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2606eb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2606f60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute */
public:
    // XP2 declaration 0x249e650
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute> &&);
    // XP2 declaration 0x249e770
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249e790
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249e7a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249e7b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249e7c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249e7d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249e880
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute */
public:
    // XP2 declaration 0x249ebf0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute> &&);
    // XP2 declaration 0x249ed10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249ed30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249ed40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249ed50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249ed60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249ed70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249ee20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute */
public:
    // XP2 declaration 0x249f190
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute> &&);
    // XP2 declaration 0x249f2b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249f2d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249f2e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249f2f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249f300
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249f310
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249f3c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute */
public:
    // XP2 declaration 0x249f730
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute> &&);
    // XP2 declaration 0x249f850
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249f870
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249f880
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249f890
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249f8a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249f8b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249f960
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure */
public:
    // XP2 declaration 0x2607290
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure> &&);
    // XP2 declaration 0x26073b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26073d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x26073e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x26073f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2607400
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2607410
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26074c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier */
public:
    // XP2 declaration 0x249fcd0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier> &&);
    // XP2 declaration 0x249fdf0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x249fe10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x249fe20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x249fe30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x249fe40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x249fe50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x249ff00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier */
public:
    // XP2 declaration 0x2590260
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier> &&);
    // XP2 declaration 0x2590380
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25903a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25903b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25903c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25903d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25903e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2590490
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower */
public:
    // XP2 declaration 0x24a0230
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower> &&);
    // XP2 declaration 0x24a0350
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a0370
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a0380
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a0390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a03a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a03b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a0460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity */
public:
    // XP2 declaration 0x24a07d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity> &&);
    // XP2 declaration 0x24a08f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a0910
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a0920
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a0930
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a0940
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a0950
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a0a00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile */
public:
    // XP2 declaration 0x24a0d30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile> &&);
    // XP2 declaration 0x24a0e50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a0e70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a0e80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a0e90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a0ea0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a0eb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a0f60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity */
public:
    // XP2 declaration 0x24a12d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity> &&);
    // XP2 declaration 0x24a13f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a1410
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a1420
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a1430
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a1440
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a1450
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a1500
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity */
public:
    // XP2 declaration 0x24a1830
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity> &&);
    // XP2 declaration 0x24a1950
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a1970
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a1980
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a1990
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a19a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a19b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a1a60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic */
public:
    // XP2 declaration 0x26077f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic> &&);
    // XP2 declaration 0x2607910
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2607930
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2607940
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2607950
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2607960
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2607970
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2607a20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational */
public:
    // XP2 declaration 0x2607d50
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational> &&);
    // XP2 declaration 0x2607e70
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2607e90
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2607ea0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2607eb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2607ec0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2607ed0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2607f80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerUnitDistrictPercent */
public:
    // XP2 declaration 0x24a1d90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent> &&);
    // XP2 declaration 0x24a1eb0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a1ed0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a1ee0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a1ef0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a1f00
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a1f10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a1fc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerUnitProjectPercent */
public:
    // XP2 declaration 0x25907c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent> &&);
    // XP2 declaration 0x25908e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2590900
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2590910
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2590920
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2590930
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2590940
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25909f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent */
public:
    // XP2 declaration 0x24a22f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent> &&);
    // XP2 declaration 0x24a2410
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a2430
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a2440
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a2450
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a2460
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a2470
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a2520
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount */
public:
    // XP2 declaration 0x26082b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount> &&);
    // XP2 declaration 0x26083d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26083f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2608400
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2608410
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2608420
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2608430
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26084e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerUnitWonderPercent */
public:
    // XP2 declaration 0x24a2850
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent> &&);
    // XP2 declaration 0x24a2970
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a2990
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a29a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a29b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a29c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a29d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a2a80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerValidBuilding */
public:
    // XP2 declaration 0x24a2db0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding> &&);
    // XP2 declaration 0x24a2ed0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a2ef0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a2f00
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a2f10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a2f20
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a2f30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a2fe0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerValidImprovement */
public:
    // XP2 declaration 0x24a3310
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement> &&);
    // XP2 declaration 0x24a3430
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a3450
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a3460
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a3470
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a3480
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a3490
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a3540
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerValidUnitBuild */
public:
    // XP2 declaration 0x24a3aa0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild> &&);
    // XP2 declaration 0x24a3bc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a3be0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a3bf0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a3c00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a3c10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a3c20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a3cd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerWMDCount */
public:
    // XP2 declaration 0x24a4000
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount> &&);
    // XP2 declaration 0x24a4120
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a4140
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a4150
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a4160
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a4170
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a4180
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a4230
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerWarmongerMultiplier */
public:
    // XP2 declaration 0x2590d20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier> &&);
    // XP2 declaration 0x2590e40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2590e60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2590e70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2590e80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2590e90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2590ea0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2590f50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerYieldChange */
public:
    // XP2 declaration 0x24a46c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange> &&);
    // XP2 declaration 0x24a47e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a4800
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a4810
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a4820
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a4830
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a4840
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a48f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource */
public:
    // XP2 declaration 0x24a4c20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource> &&);
    // XP2 declaration 0x24a4d40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a4d60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a4d70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a4d80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a4d90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a4da0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a4e50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerYieldChangePerTributary */
public:
    // XP2 declaration 0x24a5180
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary> &&);
    // XP2 declaration 0x24a52a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a52c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a52d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a52e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a52f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a5300
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a53b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken */
public:
    // XP2 declaration 0x24a56e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken> &&);
    // XP2 declaration 0x24a5800
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a5820
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a5830
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a5840
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a5850
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a5860
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a5910
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson */
public:
    // XP2 declaration 0x24a5c40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson> &&);
    // XP2 declaration 0x24a5d60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a5d80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a5d90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a5da0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a5db0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a5dc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a5e70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerYieldModifierPerTributary */
public:
    // XP2 declaration 0x24a61a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary> &&);
    // XP2 declaration 0x24a62c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a62e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a62f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a6300
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a6310
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a6320
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a63d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlotPurchaseCost */
public:
    // XP2 declaration 0x24a6700
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost> &&);
    // XP2 declaration 0x24a6820
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a6840
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a6850
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a6860
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a6870
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a6880
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a6930
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlotPurchaseCostTerrain */
public:
    // XP2 declaration 0x2608810
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain> &&);
    // XP2 declaration 0x2608930
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2608950
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2608960
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2608970
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2608980
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2608990
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2608a40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlotYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlotYield */
public:
    // XP2 declaration 0x24a6c60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield> &&);
    // XP2 declaration 0x24a6d80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a6da0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a6db0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a6dc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a6dd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a6de0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a6e90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPolicyAmenity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPolicyAmenity */
public:
    // XP2 declaration 0x24a74d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity> &&);
    // XP2 declaration 0x24a75f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a7610
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a7620
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a7630
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a7640
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a7650
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a7700
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPolicyHousing> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPolicyHousing */
public:
    // XP2 declaration 0x24a7a30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing> &&);
    // XP2 declaration 0x24a7b50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24a7b70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24a7b80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24a7b90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24a7ba0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24a7bb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24a7c60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPopulationAfterConquest */
public:
    // XP2 declaration 0x2608d70
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest> &&);
    // XP2 declaration 0x2608e90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2608eb0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2608ec0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2608ed0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2608ee0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2608ef0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2608fa0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold
