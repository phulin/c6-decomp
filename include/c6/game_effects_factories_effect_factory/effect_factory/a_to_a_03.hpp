#pragma once

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustFeatureAppealModifier */
public:
    // XP2 declaration 0x2489050
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier> &&);
    // XP2 declaration 0x2489170
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2489190
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24891a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24891b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24891c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24891d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2489280
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor */
public:
    // XP2 declaration 0x25f2110
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor> &&);
    // XP2 declaration 0x25f2230
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f2250
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f2260
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f2270
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f2280
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f2290
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f2340
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustFeaturePrereq> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustFeaturePrereq */
public:
    // XP2 declaration 0x24895b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq> &&);
    // XP2 declaration 0x24896d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24896f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2489700
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2489710
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2489720
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2489730
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24897e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustFlatBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustFlatBonus */
public:
    // XP2 declaration 0x2489b10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus> &&);
    // XP2 declaration 0x2489c30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2489c50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2489c60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2489c70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2489c80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2489c90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2489d40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustFollowerYieldModifier */
public:
    // XP2 declaration 0x248a070
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier> &&);
    // XP2 declaration 0x248a190
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248a1b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248a1c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248a1d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248a1e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248a1f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248a2a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustForbidLandRoute> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustForbidLandRoute */
public:
    // XP2 declaration 0x248a5d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute> &&);
    // XP2 declaration 0x248a6f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248a710
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248a720
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248a730
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248a740
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248a750
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248a800
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv */
public:
    // XP2 declaration 0x248ab30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv> &&);
    // XP2 declaration 0x248ac50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248ac70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248ac80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248ac90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248aca0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248acb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248ad60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustFreeCivicBoostWonderEra */
public:
    // XP2 declaration 0x248b090
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra> &&);
    // XP2 declaration 0x248b1b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248b1d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248b1e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248b1f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248b200
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248b210
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248b2c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv */
public:
    // XP2 declaration 0x248b5f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv> &&);
    // XP2 declaration 0x248b710
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248b730
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248b740
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248b750
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248b760
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248b770
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248b820
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustFreeTechBoostWonderEra */
public:
    // XP2 declaration 0x248bb50
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra> &&);
    // XP2 declaration 0x248bc70
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248bc90
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248bca0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248bcb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248bcc0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248bcd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248bd80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGainsAllFollowerBeliefs */
public:
    // XP2 declaration 0x248c0b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs> &&);
    // XP2 declaration 0x248c1d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248c1f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248c200
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248c210
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248c220
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248c230
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248c2e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion */
public:
    // XP2 declaration 0x248c610
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion> &&);
    // XP2 declaration 0x248c730
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248c750
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248c760
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248c770
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248c780
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248c790
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248c840
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGameProperty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGameProperty */
public:
    // XP2 declaration 0x248cb70
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty> &&);
    // XP2 declaration 0x248cc90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248ccb0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248ccc0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248ccd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248cce0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248ccf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248cda0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGameRealismSetting> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGameRealismSetting */
public:
    // XP2 declaration 0x25f2670
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting> &&);
    // XP2 declaration 0x25f2790
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f27b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f27c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f27d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f27e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f27f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f28a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGlobalWMDStockpile */
public:
    // XP2 declaration 0x25f2bf0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile> &&);
    // XP2 declaration 0x25f2d10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f2d30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f2d40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f2d50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f2d60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f2d70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f2e20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGoldDispersal> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGoldDispersal */
public:
    // XP2 declaration 0x248d0f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal> &&);
    // XP2 declaration 0x248d210
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248d230
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248d240
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248d250
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248d260
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248d270
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248d320
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGovernmentSlotType */
public:
    // XP2 declaration 0x248d650
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType> &&);
    // XP2 declaration 0x248d770
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248d790
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248d7a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248d7b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248d7c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248d7d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248d880
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor */
public:
    // XP2 declaration 0x25f3150
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor> &&);
    // XP2 declaration 0x25f3270
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f3290
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f32a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f32b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f32c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f32d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f3380
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGovernmentSlots> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGovernmentSlots */
public:
    // XP2 declaration 0x25f36b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots> &&);
    // XP2 declaration 0x25f37d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f37f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f3800
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f3810
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f3820
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f3830
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f38e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGovernorAlliancePoints */
public:
    // XP2 declaration 0x25f3e60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints> &&);
    // XP2 declaration 0x25f3f80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f3fa0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f3fb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f3fc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f3fd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f3fe0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f4090
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGovernorGrievenceScore */
public:
    // XP2 declaration 0x25f43c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore> &&);
    // XP2 declaration 0x25f44e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f4500
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f4510
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f4520
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f4530
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f4540
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f45f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGovernorIdentityPressure */
public:
    // XP2 declaration 0x2583040
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure> &&);
    // XP2 declaration 0x2583160
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2583180
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2583190
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25831a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25831b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25831c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2583270
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGovernorUseFavor */
public:
    // XP2 declaration 0x25f4920
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor> &&);
    // XP2 declaration 0x25f4a40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f4a60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f4a70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f4a80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f4a90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f4aa0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f4b50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGreatPersonGuarantee */
public:
    // XP2 declaration 0x248dbb0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee> &&);
    // XP2 declaration 0x248dcd0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248dcf0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248dd00
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248dd10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248dd20
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248dd30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248dde0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent */
public:
    // XP2 declaration 0x248e110
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent> &&);
    // XP2 declaration 0x248e230
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248e250
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248e260
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248e270
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248e280
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248e290
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248e340
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGreatPersonPointPercent */
public:
    // XP2 declaration 0x248e670
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent> &&);
    // XP2 declaration 0x248e790
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248e7b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248e7c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248e7d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248e7e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248e7f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248e8a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGreatPersonPoints */
public:
    // XP2 declaration 0x248ebd0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints> &&);
    // XP2 declaration 0x248ecf0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248ed10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248ed20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248ed30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248ed40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248ed50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248ee00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGreatPersonPointsRefundPercent */
public:
    // XP2 declaration 0x248f170
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent> &&);
    // XP2 declaration 0x248f290
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248f2b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248f2c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248f2d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248f2e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248f2f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248f3a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGreatWorkObjectNoTourism */
public:
    // XP2 declaration 0x25f4e80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism> &&);
    // XP2 declaration 0x25f4fa0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f4fc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f4fd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f4fe0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f4ff0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f5000
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f50b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGreatWorkObjectTourismModifier */
public:
    // XP2 declaration 0x25f53e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier> &&);
    // XP2 declaration 0x25f5500
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f5520
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f5530
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f5540
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f5550
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f5560
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f5610
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGrievanceDecay> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGrievanceDecay */
public:
    // XP2 declaration 0x25f5940
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay> &&);
    // XP2 declaration 0x25f5a60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f5a80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f5a90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f5aa0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f5ab0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f5ac0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f5b70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustGrievanceGeneration */
public:
    // XP2 declaration 0x25f5ea0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration> &&);
    // XP2 declaration 0x25f5fc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f5fe0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f5ff0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f6000
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f6010
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f6020
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f60d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustHealCharges> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustHealCharges */
public:
    // XP2 declaration 0x248f6d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges> &&);
    // XP2 declaration 0x248f7f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248f810
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248f820
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248f830
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248f840
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248f850
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248f900
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks */
public:
    // XP2 declaration 0x25f6400
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks> &&);
    // XP2 declaration 0x25f6520
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f6540
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f6550
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f6560
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f6570
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f6580
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f6630
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders */
public:
    // XP2 declaration 0x25f69a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders> &&);
    // XP2 declaration 0x25f6ac0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f6ae0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f6af0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f6b00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f6b10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f6b20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f6bd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustIgnoreIdentityPressure */
public:
    // XP2 declaration 0x25f6f40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure> &&);
    // XP2 declaration 0x25f7060
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f7080
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f7090
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f70a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f70b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f70c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f7170
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustImprovementAmenity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustImprovementAmenity */
public:
    // XP2 declaration 0x25835e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity> &&);
    // XP2 declaration 0x2583700
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2583720
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2583730
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2583740
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2583750
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2583760
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2583810
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustImprovementGoodyHut */
public:
    // XP2 declaration 0x248fc30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut> &&);
    // XP2 declaration 0x248fd50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x248fd70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x248fd80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x248fd90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x248fda0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x248fdb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x248fe60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustImprovementHousing> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustImprovementHousing */
public:
    // XP2 declaration 0x2490190
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing> &&);
    // XP2 declaration 0x24902b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24902d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24902e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24902f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2490300
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2490310
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24903c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustImprovementProperty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustImprovementProperty */
public:
    // XP2 declaration 0x24906f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty> &&);
    // XP2 declaration 0x2490810
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2490830
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2490840
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2490850
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2490860
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2490870
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2490920
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustImprovementValidTerrain */
public:
    // XP2 declaration 0x25f74a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain> &&);
    // XP2 declaration 0x25f75c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f75e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f75f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f7600
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f7610
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f7620
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f76d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustInfluencePointsPerTurn */
public:
    // XP2 declaration 0x2490c50
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn> &&);
    // XP2 declaration 0x2490d70
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2490d90
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2490da0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2490db0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2490dc0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2490dd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2490e80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustInquisitionStartCharges */
public:
    // XP2 declaration 0x2583b40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges> &&);
    // XP2 declaration 0x2583c60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2583c80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2583c90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2583ca0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2583cb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2583cc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2583d70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier */
public:
    // XP2 declaration 0x25f7a00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier> &&);
    // XP2 declaration 0x25f7b20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f7b40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f7b50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f7b60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f7b70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f7b80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f7c30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustModifiedFreePowerInCity */
public:
    // XP2 declaration 0x25f7f60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity> &&);
    // XP2 declaration 0x25f8080
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f80a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f80b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f80c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f80d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f80e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f8190
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount */
public:
    // XP2 declaration 0x25f84c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount> &&);
    // XP2 declaration 0x25f85e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f8600
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f8610
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f8620
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f8630
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f8640
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f86f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustMultiplyTreasury */
public:
    // XP2 declaration 0x24911b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury> &&);
    // XP2 declaration 0x24912d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24912f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2491300
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2491310
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2491320
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2491330
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24913e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustNaturalWonderAmenity */
public:
    // XP2 declaration 0x25f8a20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity> &&);
    // XP2 declaration 0x25f8b40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f8b60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f8b70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f8b80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f8b90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f8ba0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f8c50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustNeutralizeIndefinitely */
public:
    // XP2 declaration 0x25840a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely> &&);
    // XP2 declaration 0x25841c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25841e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25841f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2584200
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2584210
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2584220
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25842d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustNoFreshWaterHousing */
public:
    // XP2 declaration 0x2491750
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing> &&);
    // XP2 declaration 0x2491870
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2491890
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24918a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24918b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24918c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24918d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2491980
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustNoGreatPersonPoints */
public:
    // XP2 declaration 0x25f8f80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints> &&);
    // XP2 declaration 0x25f90a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f90c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f90d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f90e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f90f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f9100
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f91b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustNumUnitsSupported */
public:
    // XP2 declaration 0x2491cb0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported> &&);
    // XP2 declaration 0x2491dd0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2491df0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2491e00
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2491e10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2491e20
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2491e30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2491ee0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustNumberAlliesCombatBonus */
public:
    // XP2 declaration 0x25f94e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus> &&);
    // XP2 declaration 0x25f9600
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f9620
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f9630
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f9640
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f9650
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f9660
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f9710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerAddChopYield */
public:
    // XP2 declaration 0x25f9a40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield> &&);
    // XP2 declaration 0x25f9b60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25f9b80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25f9b90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25f9ba0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25f9bb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25f9bc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25f9c70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis */
public:
    // XP2 declaration 0x2585620
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis> &&);
    // XP2 declaration 0x2585740
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2585760
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2585770
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2585780
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2585790
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25857a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2585850
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier */
public:
    // XP2 declaration 0x25f9fa0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier> &&);
    // XP2 declaration 0x25fa0c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fa0e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fa0f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25fa100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fa110
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fa120
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fa1d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier */
public:
    // XP2 declaration 0x2584600
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier> &&);
    // XP2 declaration 0x2584720
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2584740
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2584750
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2584760
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2584770
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2584780
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2584830
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerAlliancePointsForModifier */
public:
    // XP2 declaration 0x2584b60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier> &&);
    // XP2 declaration 0x2584c80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2584ca0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2584cb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2584cc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2584cd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2584ce0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2584d90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier */
public:
    // XP2 declaration 0x25850c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier> &&);
    // XP2 declaration 0x25851e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2585200
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2585210
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2585220
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2585230
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2585240
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25852f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount */
public:
    // XP2 declaration 0x2492210
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount> &&);
    // XP2 declaration 0x2492330
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2492350
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2492360
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2492370
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2492380
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2492390
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2492440
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount */
public:
    // XP2 declaration 0x2585b80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount> &&);
    // XP2 declaration 0x2585ca0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2585cc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2585cd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2585ce0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2585cf0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2585d00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2585db0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism */
public:
    // XP2 declaration 0x2492770
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism> &&);
    // XP2 declaration 0x2492890
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24928b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24928c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24928d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24928e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24928f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24929a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent */
public:
    // XP2 declaration 0x25fa500
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent> &&);
    // XP2 declaration 0x25fa620
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fa640
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fa650
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25fa660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fa670
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fa680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fa710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerAutoThemedBuilding */
public:
    // XP2 declaration 0x2492cd0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding> &&);
    // XP2 declaration 0x2492df0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2492e10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2492e20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2492e30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2492e40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2492e50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2492f00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerBanChop> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerBanChop */
public:
    // XP2 declaration 0x25faa40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop> &&);
    // XP2 declaration 0x25fab60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fab80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fab90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25faba0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fabb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fabc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fac70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerBanCityProduction */
public:
    // XP2 declaration 0x25fafa0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction> &&);
    // XP2 declaration 0x25fb0c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fb0e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fb0f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25fb100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fb110
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fb120
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fb1d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerBanPolicy */
public:
    // XP2 declaration 0x25fb500
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy> &&);
    // XP2 declaration 0x25fb620
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fb640
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fb650
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25fb660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fb670
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fb680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fb730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerBanResource> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerBanResource */
public:
    // XP2 declaration 0x25fba60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource> &&);
    // XP2 declaration 0x25fbb80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fbba0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fbbb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25fbbc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fbbd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fbbe0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fbc90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerBanUnitProductionYield */
public:
    // XP2 declaration 0x25fbfc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield> &&);
    // XP2 declaration 0x25fc0e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fc100
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fc110
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25fc120
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fc130
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fc140
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fc1f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerBidCostModifier */
public:
    // XP2 declaration 0x25fc520
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier> &&);
    // XP2 declaration 0x25fc640
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fc660
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fc670
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25fc680
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fc690
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fc6a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fc750
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerBuffUnitProductionYield */
public:
    // XP2 declaration 0x25fca80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield> &&);
    // XP2 declaration 0x25fcba0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fcbc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fcbd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25fcbe0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fcbf0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fcc00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fccb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerBuildingFavor */
public:
    // XP2 declaration 0x25fcfe0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor> &&);
    // XP2 declaration 0x25fd100
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fd120
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fd130
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25fd140
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fd150
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fd160
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fd210
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerCapital> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerCapital */
public:
    // XP2 declaration 0x25fd540
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital> &&);
    // XP2 declaration 0x25fd660
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fd680
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fd690
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25fd6a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fd6b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fd6c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fd770
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerCityTiles */
public:
    // XP2 declaration 0x2493230
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles> &&);
    // XP2 declaration 0x2493350
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2493370
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2493380
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2493390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24933a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24933b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2493460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel */
public:
    // XP2 declaration 0x2493790
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel> &&);
    // XP2 declaration 0x24938b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24938d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24938e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24938f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2493900
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2493910
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24939c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital */
public:
    // XP2 declaration 0x25860e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital> &&);
    // XP2 declaration 0x2586200
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2586220
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2586230
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2586240
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2586250
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2586260
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2586310
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerDiplomaticVP */
public:
    // XP2 declaration 0x25fdaa0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP> &&);
    // XP2 declaration 0x25fdbc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fdbe0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fdbf0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25fdc00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fdc10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fdc20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fdcd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEmbarkUnitPass */
public:
    // XP2 declaration 0x2493cf0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass> &&);
    // XP2 declaration 0x2493e10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2493e30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2493e40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2493e50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2493e60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2493e70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2493f20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEmergencyFavorModifier */
public:
    // XP2 declaration 0x25fe0c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier> &&);
    // XP2 declaration 0x25fe1e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fe200
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fe210
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25fe220
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fe230
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fe240
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fe2f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEnforceBorders */
public:
    // XP2 declaration 0x2494250
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders> &&);
    // XP2 declaration 0x2494370
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2494390
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24943a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24943b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24943c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24943d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2494480
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScore> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScore */
public:
    // XP2 declaration 0x2586640
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore> &&);
    // XP2 declaration 0x2586760
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2586780
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2586790
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25867a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25867b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25867c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2586870
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed */
public:
    // XP2 declaration 0x2586ba0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed> &&);
    // XP2 declaration 0x2586cc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2586ce0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2586cf0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2586d00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2586d10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2586d20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2586dd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled */
public:
    // XP2 declaration 0x2587100
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled> &&);
    // XP2 declaration 0x2587220
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2587240
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2587250
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2587260
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2587270
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2587280
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2587330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted */
public:
    // XP2 declaration 0x2587660
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted> &&);
    // XP2 declaration 0x2587780
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25877a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25877b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25877c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25877d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25877e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2587890
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion */
public:
    // XP2 declaration 0x2587bc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion> &&);
    // XP2 declaration 0x2587ce0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2587d00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2587d10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2587d20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2587d30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2587d40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2587df0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost */
public:
    // XP2 declaration 0x2588120
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost> &&);
    // XP2 declaration 0x2588240
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2588260
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2588270
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2588280
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2588290
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25882a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2588350
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered */
public:
    // XP2 declaration 0x2588680
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered> &&);
    // XP2 declaration 0x25887a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25887c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25887d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25887e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25887f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2588800
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25888b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled */
public:
    // XP2 declaration 0x2588be0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled> &&);
    // XP2 declaration 0x2588d00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2588d20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2588d30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2588d40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2588d50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2588d60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2588e10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed */
public:
    // XP2 declaration 0x2589140
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed> &&);
    // XP2 declaration 0x2589260
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2589280
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2589290
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25892a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25892b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25892c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2589370
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic */
public:
    // XP2 declaration 0x25896a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic> &&);
    // XP2 declaration 0x25897c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25897e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25897f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2589800
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2589810
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2589820
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25898d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech */
public:
    // XP2 declaration 0x2589c00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech> &&);
    // XP2 declaration 0x2589d20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2589d40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2589d50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2589d60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2589d70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2589d80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2589e30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed */
public:
    // XP2 declaration 0x258a160
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed> &&);
    // XP2 declaration 0x258a280
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258a2a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258a2b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258a2c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258a2d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258a2e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258a390
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned */
public:
    // XP2 declaration 0x258a6c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned> &&);
    // XP2 declaration 0x258a7e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258a800
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258a810
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258a820
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258a830
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258a840
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258a8f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed */
public:
    // XP2 declaration 0x258ac20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed> &&);
    // XP2 declaration 0x258ad40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258ad60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258ad70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258ad80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258ad90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258ada0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258ae50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered */
public:
    // XP2 declaration 0x258b180
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered> &&);
    // XP2 declaration 0x258b2a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258b2c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258b2d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258b2e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258b2f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258b300
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258b3b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR */
public:
    // XP2 declaration 0x25fe620
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR> &&);
    // XP2 declaration 0x25fe740
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25fe760
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25fe770
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25fe780
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25fe790
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25fe7a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25fe850
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled */
public:
    // XP2 declaration 0x258b6e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled> &&);
    // XP2 declaration 0x258b800
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258b820
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258b830
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258b840
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258b850
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258b860
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258b910
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed */
public:
    // XP2 declaration 0x258bc40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed> &&);
    // XP2 declaration 0x258bd60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258bd80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258bd90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258bda0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258bdb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258bdc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258be70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission */
public:
    // XP2 declaration 0x258c1a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission> &&);
    // XP2 declaration 0x258c2c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258c2e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258c2f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258c300
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258c310
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258c320
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258c3d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AdjustPlayerEraScorePerTechBoost */
public:
    // XP2 declaration 0x258c700
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost> &&);
    // XP2 declaration 0x258c820
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x258c840
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x258c850
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x258c860
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x258c870
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x258c880
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x258c930
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold
