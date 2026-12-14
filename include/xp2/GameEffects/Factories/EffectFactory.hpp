#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IModifierEffectFactory.hpp"

namespace xp2::GameEffects::Factories {

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::ActivateVolcanoes">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e0f10
    EffectFactory();
    // XP2 declaration 0x25e1030
    virtual ~EffectFactory();
    // XP2 declaration 0x25e1050
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e1060
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e1070
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e1080
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e1090
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e1140
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddBelief">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24685e0
    EffectFactory();
    // XP2 declaration 0x2468700
    virtual ~EffectFactory();
    // XP2 declaration 0x2468720
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2468730
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2468740
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2468750
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2468760
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2468810
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddCultureBombTrigger">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2468b60
    EffectFactory();
    // XP2 declaration 0x2468c80
    virtual ~EffectFactory();
    // XP2 declaration 0x2468ca0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2468cb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2468cc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2468cd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2468ce0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2468d90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddDiploActionOverride">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2571770
    EffectFactory();
    // XP2 declaration 0x2571890
    virtual ~EffectFactory();
    // XP2 declaration 0x25718b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25718c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25718d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25718e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25718f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25719a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddDiploCombatModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2571cd0
    EffectFactory();
    // XP2 declaration 0x2571df0
    virtual ~EffectFactory();
    // XP2 declaration 0x2571e10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2571e20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2571e30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2571e40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2571e50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2571f00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddDiploMovementModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2572230
    EffectFactory();
    // XP2 declaration 0x2572350
    virtual ~EffectFactory();
    // XP2 declaration 0x2572370
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2572380
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2572390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25723a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25723b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2572460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddDiploVisibility">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24690c0
    EffectFactory();
    // XP2 declaration 0x24691e0
    virtual ~EffectFactory();
    // XP2 declaration 0x2469200
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2469210
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2469220
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2469230
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2469240
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24692f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddDiploYieldModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2572790
    EffectFactory();
    // XP2 declaration 0x25728b0
    virtual ~EffectFactory();
    // XP2 declaration 0x25728d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25728e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25728f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2572900
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2572910
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25729c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddExpendedGreatPersonTiles">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2469620
    EffectFactory();
    // XP2 declaration 0x2469740
    virtual ~EffectFactory();
    // XP2 declaration 0x2469760
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2469770
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2469780
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2469790
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24697a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2469850
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddFavor">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e1470
    EffectFactory();
    // XP2 declaration 0x25e1590
    virtual ~EffectFactory();
    // XP2 declaration 0x25e15b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e15c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e15d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e15e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e15f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e16a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddMountainPortal">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e19d0
    EffectFactory();
    // XP2 declaration 0x25e1af0
    virtual ~EffectFactory();
    // XP2 declaration 0x25e1b10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e1b20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e1b30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e1b40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e1b50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e1be0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddPlayerBeliefYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2469b80
    EffectFactory();
    // XP2 declaration 0x2469ca0
    virtual ~EffectFactory();
    // XP2 declaration 0x2469cc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2469cd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2469ce0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2469cf0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2469d00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2469db0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddPlayerProjectAvailability">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246a0d0
    EffectFactory();
    // XP2 declaration 0x246a1f0
    virtual ~EffectFactory();
    // XP2 declaration 0x246a210
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246a220
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246a230
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246a240
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246a250
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246a300
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddReligiousBeliefYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246a630
    EffectFactory();
    // XP2 declaration 0x246a750
    virtual ~EffectFactory();
    // XP2 declaration 0x246a770
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246a780
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246a790
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246a7a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246a7b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246a860
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddReligiousBuilding">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246ab80
    EffectFactory();
    // XP2 declaration 0x246aca0
    virtual ~EffectFactory();
    // XP2 declaration 0x246acc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246acd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246ace0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246acf0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246ad00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246adb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddReligiousBuildingMultiplier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246b100
    EffectFactory();
    // XP2 declaration 0x246b220
    virtual ~EffectFactory();
    // XP2 declaration 0x246b240
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246b250
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246b260
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246b270
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246b280
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246b330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddReligiousUnit">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246b660
    EffectFactory();
    // XP2 declaration 0x246b780
    virtual ~EffectFactory();
    // XP2 declaration 0x246b7a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246b7b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246b7c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246b7d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246b7e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246b890
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddSequesteredCarbon">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e1f10
    EffectFactory();
    // XP2 declaration 0x25e2030
    virtual ~EffectFactory();
    // XP2 declaration 0x25e2050
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e2060
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e2070
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e2080
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e2090
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e2140
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2572ce0
    EffectFactory();
    // XP2 declaration 0x2572e00
    virtual ~EffectFactory();
    // XP2 declaration 0x2572e20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2572e30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2572e40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2572e50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2572e60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2572ef0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAccumulatingBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2573220
    EffectFactory();
    // XP2 declaration 0x2573340
    virtual ~EffectFactory();
    // XP2 declaration 0x2573360
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2573370
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2573380
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2573390
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25733a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2573450
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustActiveBuildingProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246bbc0
    EffectFactory();
    // XP2 declaration 0x246bce0
    virtual ~EffectFactory();
    // XP2 declaration 0x246bd00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246bd10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246bd20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246bd30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246bd40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246bdf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246c120
    EffectFactory();
    // XP2 declaration 0x246c240
    virtual ~EffectFactory();
    // XP2 declaration 0x246c260
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246c270
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246c280
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246c290
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246c2a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246c350
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAdditionalPillaging">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e2470
    EffectFactory();
    // XP2 declaration 0x25e2590
    virtual ~EffectFactory();
    // XP2 declaration 0x25e25b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e25c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e25d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e25e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e25f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e26a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e29d0
    EffectFactory();
    // XP2 declaration 0x25e2af0
    virtual ~EffectFactory();
    // XP2 declaration 0x25e2b10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e2b20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e2b30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e2b40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e2b50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e2c00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e2f30
    EffectFactory();
    // XP2 declaration 0x25e3050
    virtual ~EffectFactory();
    // XP2 declaration 0x25e3070
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e3080
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e3090
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e30a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e30b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e3160
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAdjacentLevyCombatBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e3490
    EffectFactory();
    // XP2 declaration 0x25e35b0
    virtual ~EffectFactory();
    // XP2 declaration 0x25e35d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e35e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e35f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e3600
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e3610
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e36c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAllBuildingProductionModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2573780
    EffectFactory();
    // XP2 declaration 0x25738a0
    virtual ~EffectFactory();
    // XP2 declaration 0x25738c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25738d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25738e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25738f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2573900
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25739b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAllBuildingsPurchaseCost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2573ce0
    EffectFactory();
    // XP2 declaration 0x2573e00
    virtual ~EffectFactory();
    // XP2 declaration 0x2573e20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2573e30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2573e40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2573e50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2573e60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2573f10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAllDistrictProductionModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246c680
    EffectFactory();
    // XP2 declaration 0x246c7a0
    virtual ~EffectFactory();
    // XP2 declaration 0x246c7c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246c7d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246c7e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246c7f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246c800
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246c8b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAllDistrictsProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246cbe0
    EffectFactory();
    // XP2 declaration 0x246cd00
    virtual ~EffectFactory();
    // XP2 declaration 0x246cd20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246cd30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246cd40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246cd50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246cd60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246ce10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAllDistrictsPurchaseCost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e39f0
    EffectFactory();
    // XP2 declaration 0x25e3b10
    virtual ~EffectFactory();
    // XP2 declaration 0x25e3b30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e3b40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e3b50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e3b60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e3b70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e3c20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAllGreatWorksTourismModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e3f50
    EffectFactory();
    // XP2 declaration 0x25e4070
    virtual ~EffectFactory();
    // XP2 declaration 0x25e4090
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e40a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e40b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e40c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e40d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e4180
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAllGreatWorksYieldsModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e44b0
    EffectFactory();
    // XP2 declaration 0x25e45d0
    virtual ~EffectFactory();
    // XP2 declaration 0x25e45f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e4600
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e4610
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e4620
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e4630
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e46e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAllProjectsProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246d140
    EffectFactory();
    // XP2 declaration 0x246d260
    virtual ~EffectFactory();
    // XP2 declaration 0x246d280
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246d290
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246d2a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246d2b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246d2c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246d370
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAllUnitProductionModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2574240
    EffectFactory();
    // XP2 declaration 0x2574360
    virtual ~EffectFactory();
    // XP2 declaration 0x2574380
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2574390
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25743a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25743b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25743c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2574470
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAllUnitsPurchaseCost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e4a10
    EffectFactory();
    // XP2 declaration 0x25e4b30
    virtual ~EffectFactory();
    // XP2 declaration 0x25e4b50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e4b60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e4b70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e4b80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e4b90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e4c40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAlliancePlayerStrengthModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25747a0
    EffectFactory();
    // XP2 declaration 0x25748c0
    virtual ~EffectFactory();
    // XP2 declaration 0x25748e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25748f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2574900
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2574910
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2574920
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25749d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAnyoneCondemnsFavor">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e4fa0
    EffectFactory();
    // XP2 declaration 0x25e50c0
    virtual ~EffectFactory();
    // XP2 declaration 0x25e50e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e50f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e5100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e5110
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e5120
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e51d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAnyonePlunderFavor">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e5500
    EffectFactory();
    // XP2 declaration 0x25e5620
    virtual ~EffectFactory();
    // XP2 declaration 0x25e5640
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e5650
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e5660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e5670
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e5680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e5730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAnyoneTradeToFavor">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e5a60
    EffectFactory();
    // XP2 declaration 0x25e5b80
    virtual ~EffectFactory();
    // XP2 declaration 0x25e5ba0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e5bb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e5bc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e5bd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e5be0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e5c90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAttackerStrengthModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2574d00
    EffectFactory();
    // XP2 declaration 0x2574e20
    virtual ~EffectFactory();
    // XP2 declaration 0x2574e40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2574e50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2574e60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2574e70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2574e80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2574f30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e5fc0
    EffectFactory();
    // XP2 declaration 0x25e60e0
    virtual ~EffectFactory();
    // XP2 declaration 0x25e6100
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e6110
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e6120
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e6130
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e6140
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e61f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustBannedDiplomaticActions">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e6520
    EffectFactory();
    // XP2 declaration 0x25e6640
    virtual ~EffectFactory();
    // XP2 declaration 0x25e6660
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e6670
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e6680
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e6690
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e66a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e6750
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e6a80
    EffectFactory();
    // XP2 declaration 0x25e6ba0
    virtual ~EffectFactory();
    // XP2 declaration 0x25e6bc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e6bd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e6be0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e6bf0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e6c00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e6cb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustBlockEntryUnitType">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e6ff0
    EffectFactory();
    // XP2 declaration 0x25e7110
    virtual ~EffectFactory();
    // XP2 declaration 0x25e7130
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e7140
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e7150
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e7160
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e7170
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e7220
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustBonusRate">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2575280
    EffectFactory();
    // XP2 declaration 0x25753a0
    virtual ~EffectFactory();
    // XP2 declaration 0x25753c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25753d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25753e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25753f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2575400
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25754b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustBoostAllSpies">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e7550
    EffectFactory();
    // XP2 declaration 0x25e7670
    virtual ~EffectFactory();
    // XP2 declaration 0x25e7690
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e76a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e76b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e76c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e76d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e7780
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustBorderExpansion">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246d6a0
    EffectFactory();
    // XP2 declaration 0x246d7c0
    virtual ~EffectFactory();
    // XP2 declaration 0x246d7e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246d7f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246d800
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246d810
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246d820
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246d8d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustBuildingHousing">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246dc00
    EffectFactory();
    // XP2 declaration 0x246dd20
    virtual ~EffectFactory();
    // XP2 declaration 0x246dd40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246dd50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246dd60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246dd70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246dd80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246de30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustBuildingProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246e160
    EffectFactory();
    // XP2 declaration 0x246e280
    virtual ~EffectFactory();
    // XP2 declaration 0x246e2a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246e2b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246e2c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246e2d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246e2e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246e390
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustBuildingPurchaseCost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246e790
    EffectFactory();
    // XP2 declaration 0x246e8b0
    virtual ~EffectFactory();
    // XP2 declaration 0x246e8d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246e8e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246e8f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246e900
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246e910
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246e9c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustBuildingSpreadCharges">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246ecf0
    EffectFactory();
    // XP2 declaration 0x246ee10
    virtual ~EffectFactory();
    // XP2 declaration 0x246ee30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246ee40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246ee50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246ee60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246ee70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246ef20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustBuildingYieldChange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25757e0
    EffectFactory();
    // XP2 declaration 0x2575900
    virtual ~EffectFactory();
    // XP2 declaration 0x2575920
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2575930
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2575940
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2575950
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2575960
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2575a10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustBuildingYieldModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246f250
    EffectFactory();
    // XP2 declaration 0x246f370
    virtual ~EffectFactory();
    // XP2 declaration 0x246f390
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246f3a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246f3b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246f3c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246f3d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246f480
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2575d40
    EffectFactory();
    // XP2 declaration 0x2575e60
    virtual ~EffectFactory();
    // XP2 declaration 0x2575e80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2575e90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2575ea0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2575eb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2575ec0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2575f70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCO2GenerationReduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e7ab0
    EffectFactory();
    // XP2 declaration 0x25e7bd0
    virtual ~EffectFactory();
    // XP2 declaration 0x25e7bf0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e7c00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e7c10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e7c20
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e7c30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e7ce0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCanFaithPurchaseDistricts">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e8010
    EffectFactory();
    // XP2 declaration 0x25e8130
    virtual ~EffectFactory();
    // XP2 declaration 0x25e8150
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e8160
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e8170
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e8180
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e8190
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e8240
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e8570
    EffectFactory();
    // XP2 declaration 0x25e8690
    virtual ~EffectFactory();
    // XP2 declaration 0x25e86b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e86c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e86d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e86e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e86f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e87a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCitiesFreshWaterBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246f7b0
    EffectFactory();
    // XP2 declaration 0x246f8d0
    virtual ~EffectFactory();
    // XP2 declaration 0x246f8f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246f900
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246f910
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246f920
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246f930
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246f9e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCitiesUrbanDefenses">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x246fd10
    EffectFactory();
    // XP2 declaration 0x246fe30
    virtual ~EffectFactory();
    // XP2 declaration 0x246fe50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x246fe60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x246fe70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x246fe80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x246fe90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x246ff40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityAirDefenseBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25762a0
    EffectFactory();
    // XP2 declaration 0x25763c0
    virtual ~EffectFactory();
    // XP2 declaration 0x25763e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25763f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2576400
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2576410
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2576420
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25764d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2470270
    EffectFactory();
    // XP2 declaration 0x2470390
    virtual ~EffectFactory();
    // XP2 declaration 0x24703b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24703c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24703d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24703e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24703f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24704a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityAllYieldsChange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2576800
    EffectFactory();
    // XP2 declaration 0x2576920
    virtual ~EffectFactory();
    // XP2 declaration 0x2576940
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2576950
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2576960
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2576970
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2576980
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2576a30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityAllowedImprovement">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2576d60
    EffectFactory();
    // XP2 declaration 0x2576e80
    virtual ~EffectFactory();
    // XP2 declaration 0x2576ea0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2576eb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2576ec0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2576ed0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2576ee0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2576f90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25772c0
    EffectFactory();
    // XP2 declaration 0x25773e0
    virtual ~EffectFactory();
    // XP2 declaration 0x2577400
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2577410
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2577420
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2577430
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2577440
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25774f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityAlwaysLoyal">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2577820
    EffectFactory();
    // XP2 declaration 0x2577940
    virtual ~EffectFactory();
    // XP2 declaration 0x2577960
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2577970
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2577980
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2577990
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25779a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2577a50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityAmenitiesFromCityStates">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24707f0
    EffectFactory();
    // XP2 declaration 0x2470910
    virtual ~EffectFactory();
    // XP2 declaration 0x2470930
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2470940
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2470950
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2470960
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2470970
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2470a20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityAmenitiesFromGovernors">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2577d80
    EffectFactory();
    // XP2 declaration 0x2577ea0
    virtual ~EffectFactory();
    // XP2 declaration 0x2577ec0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2577ed0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2577ee0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2577ef0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2577f00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2577fb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2470d50
    EffectFactory();
    // XP2 declaration 0x2470e70
    virtual ~EffectFactory();
    // XP2 declaration 0x2470e90
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2470ea0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2470eb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2470ec0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2470ed0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2470f80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityAmenitiesFromReligion">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24712b0
    EffectFactory();
    // XP2 declaration 0x24713d0
    virtual ~EffectFactory();
    // XP2 declaration 0x24713f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2471400
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2471410
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2471420
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2471430
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24714e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityAppeal">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2471810
    EffectFactory();
    // XP2 declaration 0x2471930
    virtual ~EffectFactory();
    // XP2 declaration 0x2471950
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2471960
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2471970
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2471980
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2471990
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2471a40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityAttacksPerTurn">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25782e0
    EffectFactory();
    // XP2 declaration 0x2578400
    virtual ~EffectFactory();
    // XP2 declaration 0x2578420
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2578430
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2578440
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2578450
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2578460
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2578510
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityCanPurchaseDistricts">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2578840
    EffectFactory();
    // XP2 declaration 0x2578960
    virtual ~EffectFactory();
    // XP2 declaration 0x2578980
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2578990
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25789a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25789b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25789c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2578a70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityCombatBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2578da0
    EffectFactory();
    // XP2 declaration 0x2578ec0
    virtual ~EffectFactory();
    // XP2 declaration 0x2578ee0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2578ef0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2578f00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2578f10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2578f20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2578fd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityCorpsArmyProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2471d70
    EffectFactory();
    // XP2 declaration 0x2471e90
    virtual ~EffectFactory();
    // XP2 declaration 0x2471eb0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2471ec0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2471ed0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2471ee0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2471ef0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2471fa0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityEntertainment">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e8ad0
    EffectFactory();
    // XP2 declaration 0x25e8bf0
    virtual ~EffectFactory();
    // XP2 declaration 0x25e8c10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e8c20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e8c30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e8c40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e8c50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e8d00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2472300
    EffectFactory();
    // XP2 declaration 0x2472420
    virtual ~EffectFactory();
    // XP2 declaration 0x2472440
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2472450
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2472460
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2472470
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2472480
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2472530
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityExtraAccumulate">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e9030
    EffectFactory();
    // XP2 declaration 0x25e9150
    virtual ~EffectFactory();
    // XP2 declaration 0x25e9170
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e9180
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e9190
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e91a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e91b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e9260
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e9590
    EffectFactory();
    // XP2 declaration 0x25e96b0
    virtual ~EffectFactory();
    // XP2 declaration 0x25e96d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e96e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e96f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e9700
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e9710
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e97c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25e9af0
    EffectFactory();
    // XP2 declaration 0x25e9c10
    virtual ~EffectFactory();
    // XP2 declaration 0x25e9c30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25e9c40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25e9c50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25e9c60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25e9c70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25e9d20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ea050
    EffectFactory();
    // XP2 declaration 0x25ea170
    virtual ~EffectFactory();
    // XP2 declaration 0x25ea190
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ea1a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ea1b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ea1c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25ea1d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ea280
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityExtraDistricts">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2472860
    EffectFactory();
    // XP2 declaration 0x2472980
    virtual ~EffectFactory();
    // XP2 declaration 0x24729a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24729b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24729c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24729d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24729e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2472a90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityFreePower">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ea5b0
    EffectFactory();
    // XP2 declaration 0x25ea6d0
    virtual ~EffectFactory();
    // XP2 declaration 0x25ea6f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ea700
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ea710
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ea720
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25ea730
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ea7e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityFriendlyCombatBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25eab10
    EffectFactory();
    // XP2 declaration 0x25eac30
    virtual ~EffectFactory();
    // XP2 declaration 0x25eac50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25eac60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25eac70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25eac80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25eac90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ead40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityGoldFromCitizens">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2579300
    EffectFactory();
    // XP2 declaration 0x2579420
    virtual ~EffectFactory();
    // XP2 declaration 0x2579440
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2579450
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2579460
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2579470
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2579480
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2579530
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityGreatPersonPointsModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2579860
    EffectFactory();
    // XP2 declaration 0x2579980
    virtual ~EffectFactory();
    // XP2 declaration 0x25799a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25799b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25799c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25799d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25799e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2579a90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityGreatWorkYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2472dc0
    EffectFactory();
    // XP2 declaration 0x2472ee0
    virtual ~EffectFactory();
    // XP2 declaration 0x2472f00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2472f10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2472f20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2472f30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2472f40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2472ff0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityGreenEnergyTourism">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25eb070
    EffectFactory();
    // XP2 declaration 0x25eb190
    virtual ~EffectFactory();
    // XP2 declaration 0x25eb1b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25eb1c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25eb1d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25eb1e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25eb1f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25eb2a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityGrowth">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2473320
    EffectFactory();
    // XP2 declaration 0x2473440
    virtual ~EffectFactory();
    // XP2 declaration 0x2473460
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2473470
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2473480
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2473490
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24734a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2473550
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityHappinessGreatPerson">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2473880
    EffectFactory();
    // XP2 declaration 0x24739a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24739c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24739d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24739e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24739f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2473a00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2473ab0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityHappinessYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2473e10
    EffectFactory();
    // XP2 declaration 0x2473f30
    virtual ~EffectFactory();
    // XP2 declaration 0x2473f50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2473f60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2473f70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2473f80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2473f90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2474040
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityHitPoints">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2468060
    EffectFactory();
    // XP2 declaration 0x2468180
    virtual ~EffectFactory();
    // XP2 declaration 0x24681a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24681b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24681c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24681d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24681e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2468290
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityHousingFromGreatPeople">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2474370
    EffectFactory();
    // XP2 declaration 0x2474490
    virtual ~EffectFactory();
    // XP2 declaration 0x24744b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24744c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24744d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24744e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24744f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24745a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityHousingFromGreatWorks">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24748d0
    EffectFactory();
    // XP2 declaration 0x24749f0
    virtual ~EffectFactory();
    // XP2 declaration 0x2474a10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2474a20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2474a30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2474a40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2474a50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2474b00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityHousingPerDistrict">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2579dc0
    EffectFactory();
    // XP2 declaration 0x2579ee0
    virtual ~EffectFactory();
    // XP2 declaration 0x2579f00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2579f10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2579f20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2579f30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2579f40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2579ff0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityIdentityPerCitizen">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257a320
    EffectFactory();
    // XP2 declaration 0x257a440
    virtual ~EffectFactory();
    // XP2 declaration 0x257a460
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257a470
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257a480
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257a490
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257a4a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257a550
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityIdentityPerTurn">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257a8c0
    EffectFactory();
    // XP2 declaration 0x257a9e0
    virtual ~EffectFactory();
    // XP2 declaration 0x257aa00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257aa10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257aa20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257aa30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257aa40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257aaf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityIdentityPressure">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257ae20
    EffectFactory();
    // XP2 declaration 0x257af40
    virtual ~EffectFactory();
    // XP2 declaration 0x257af60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257af70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257af80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257af90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257afa0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257b050
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityIdentityPressureFromAges">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257b380
    EffectFactory();
    // XP2 declaration 0x257b4a0
    virtual ~EffectFactory();
    // XP2 declaration 0x257b4c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257b4d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257b4e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257b4f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257b500
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257b5b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257b8e0
    EffectFactory();
    // XP2 declaration 0x257ba00
    virtual ~EffectFactory();
    // XP2 declaration 0x257ba20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257ba30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257ba40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257ba50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257ba60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257bb10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityImprovementTourism">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25eb5d0
    EffectFactory();
    // XP2 declaration 0x25eb6f0
    virtual ~EffectFactory();
    // XP2 declaration 0x25eb710
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25eb720
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25eb730
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25eb740
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25eb750
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25eb800
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityInnerDefense">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2474e30
    EffectFactory();
    // XP2 declaration 0x2474f50
    virtual ~EffectFactory();
    // XP2 declaration 0x2474f70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2474f80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2474f90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2474fa0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2474fb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2475060
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityNationalParkTourism">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ebb30
    EffectFactory();
    // XP2 declaration 0x25ebc50
    virtual ~EffectFactory();
    // XP2 declaration 0x25ebc70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ebc80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ebc90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ebca0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25ebcb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ebd60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityOuterDefense">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2475390
    EffectFactory();
    // XP2 declaration 0x24754b0
    virtual ~EffectFactory();
    // XP2 declaration 0x24754d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24754e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24754f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2475500
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2475510
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24755c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityPopulation">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24758f0
    EffectFactory();
    // XP2 declaration 0x2475a10
    virtual ~EffectFactory();
    // XP2 declaration 0x2475a30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2475a40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2475a50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2475a60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2475a70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2475b20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityPopulationCreateUnit">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ec090
    EffectFactory();
    // XP2 declaration 0x25ec1b0
    virtual ~EffectFactory();
    // XP2 declaration 0x25ec1d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ec1e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ec1f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ec200
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25ec210
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ec2c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityPreventBypassOuterDefenses">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ec5f0
    EffectFactory();
    // XP2 declaration 0x25ec710
    virtual ~EffectFactory();
    // XP2 declaration 0x25ec730
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ec740
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ec750
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ec760
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25ec770
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ec800
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ecb30
    EffectFactory();
    // XP2 declaration 0x25ecc50
    virtual ~EffectFactory();
    // XP2 declaration 0x25ecc70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ecc80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ecc90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ecca0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25eccb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ecd40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityProductionBuilding">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2475e50
    EffectFactory();
    // XP2 declaration 0x2475f70
    virtual ~EffectFactory();
    // XP2 declaration 0x2475f90
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2475fa0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2475fb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2475fc0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2475fd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2476080
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityProductionDistrict">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24763b0
    EffectFactory();
    // XP2 declaration 0x24764d0
    virtual ~EffectFactory();
    // XP2 declaration 0x24764f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2476500
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2476510
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2476520
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2476530
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24765e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityProductionUnit">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2476910
    EffectFactory();
    // XP2 declaration 0x2476a30
    virtual ~EffectFactory();
    // XP2 declaration 0x2476a50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2476a60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2476a70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2476a80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2476a90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2476b40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityProperty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2476e70
    EffectFactory();
    // XP2 declaration 0x2476f90
    virtual ~EffectFactory();
    // XP2 declaration 0x2476fb0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2476fc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2476fd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2476fe0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2476ff0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24770a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityRangedStrike">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2477540
    EffectFactory();
    // XP2 declaration 0x2477660
    virtual ~EffectFactory();
    // XP2 declaration 0x2477680
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2477690
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24776a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24776b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24776c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2477770
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityReligionExtraPromotions">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2477aa0
    EffectFactory();
    // XP2 declaration 0x2477bc0
    virtual ~EffectFactory();
    // XP2 declaration 0x2477be0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2477bf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2477c00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2477c10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2477c20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2477cd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityReligionIgnoreCombat">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257be40
    EffectFactory();
    // XP2 declaration 0x257bf60
    virtual ~EffectFactory();
    // XP2 declaration 0x257bf80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257bf90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257bfa0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257bfb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257bfc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257c070
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityReligionIgnorePressure">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257c3a0
    EffectFactory();
    // XP2 declaration 0x257c4c0
    virtual ~EffectFactory();
    // XP2 declaration 0x257c4e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257c4f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257c500
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257c510
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257c520
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257c5d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityReligionOnCapture">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2478000
    EffectFactory();
    // XP2 declaration 0x2478120
    virtual ~EffectFactory();
    // XP2 declaration 0x2478140
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2478150
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2478160
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2478170
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2478180
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2478230
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityReligionPressure">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257c900
    EffectFactory();
    // XP2 declaration 0x257ca20
    virtual ~EffectFactory();
    // XP2 declaration 0x257ca40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257ca50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257ca60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257ca70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257ca80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257cb30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityReligiousCombatBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257ce60
    EffectFactory();
    // XP2 declaration 0x257cf80
    virtual ~EffectFactory();
    // XP2 declaration 0x257cfa0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257cfb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257cfc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257cfd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257cfe0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257d090
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityReligiousHeal">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257d3c0
    EffectFactory();
    // XP2 declaration 0x257d4e0
    virtual ~EffectFactory();
    // XP2 declaration 0x257d500
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257d510
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257d520
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257d530
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257d540
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257d5f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityRequiredPower">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ed070
    EffectFactory();
    // XP2 declaration 0x25ed190
    virtual ~EffectFactory();
    // XP2 declaration 0x25ed1b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ed1c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ed1d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ed1e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25ed1f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ed2a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityResourceHarvestBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257d920
    EffectFactory();
    // XP2 declaration 0x257da40
    virtual ~EffectFactory();
    // XP2 declaration 0x257da60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257da70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257da80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257da90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257daa0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257db50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCitySettlerConsumePop">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257de80
    EffectFactory();
    // XP2 declaration 0x257dfa0
    virtual ~EffectFactory();
    // XP2 declaration 0x257dfc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257dfd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257dfe0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257dff0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257e000
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257e0b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCitySiegeProtection">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257e3e0
    EffectFactory();
    // XP2 declaration 0x257e500
    virtual ~EffectFactory();
    // XP2 declaration 0x257e520
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257e530
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257e540
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257e550
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257e560
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257e610
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCitySpyBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2478560
    EffectFactory();
    // XP2 declaration 0x2478680
    virtual ~EffectFactory();
    // XP2 declaration 0x24786a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24786b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24786c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24786d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24786e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2478790
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2478ac0
    EffectFactory();
    // XP2 declaration 0x2478be0
    virtual ~EffectFactory();
    // XP2 declaration 0x2478c00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2478c10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2478c20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2478c30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2478c40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2478cf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityStateTradeRouteFlatYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2479020
    EffectFactory();
    // XP2 declaration 0x2479140
    virtual ~EffectFactory();
    // XP2 declaration 0x2479160
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2479170
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2479180
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2479190
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24791a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2479250
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ed5d0
    EffectFactory();
    // XP2 declaration 0x25ed6f0
    virtual ~EffectFactory();
    // XP2 declaration 0x25ed710
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ed720
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ed730
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ed740
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25ed750
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ed800
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityTourism">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257e940
    EffectFactory();
    // XP2 declaration 0x257ea60
    virtual ~EffectFactory();
    // XP2 declaration 0x257ea80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257ea90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257eaa0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257eab0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257eac0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257eb70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityTourismLateEras">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2479580
    EffectFactory();
    // XP2 declaration 0x24796a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24796c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24796d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24796e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24796f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2479700
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24797b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityTourismPerFeature">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25edb30
    EffectFactory();
    // XP2 declaration 0x25edc50
    virtual ~EffectFactory();
    // XP2 declaration 0x25edc70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25edc80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25edc90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25edca0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25edcb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25edd60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2479ae0
    EffectFactory();
    // XP2 declaration 0x2479c00
    virtual ~EffectFactory();
    // XP2 declaration 0x2479c20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2479c30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2479c40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2479c50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2479c60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2479d10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityTradeRouteYieldForInternational">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247a040
    EffectFactory();
    // XP2 declaration 0x247a160
    virtual ~EffectFactory();
    // XP2 declaration 0x247a180
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247a190
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247a1a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247a1b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247a1c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247a270
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247a5a0
    EffectFactory();
    // XP2 declaration 0x247a6c0
    virtual ~EffectFactory();
    // XP2 declaration 0x247a6e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247a6f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247a700
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247a710
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247a720
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247a7d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247ab40
    EffectFactory();
    // XP2 declaration 0x247ac60
    virtual ~EffectFactory();
    // XP2 declaration 0x247ac80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247ac90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247aca0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247acb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247acc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247ad70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247b0a0
    EffectFactory();
    // XP2 declaration 0x247b1c0
    virtual ~EffectFactory();
    // XP2 declaration 0x247b1e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247b1f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247b200
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247b210
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247b220
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247b2d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247b600
    EffectFactory();
    // XP2 declaration 0x247b720
    virtual ~EffectFactory();
    // XP2 declaration 0x247b740
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247b750
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247b760
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247b770
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247b780
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247b830
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247bb60
    EffectFactory();
    // XP2 declaration 0x247bc80
    virtual ~EffectFactory();
    // XP2 declaration 0x247bca0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247bcb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247bcc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247bcd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247bce0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247bd90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247c100
    EffectFactory();
    // XP2 declaration 0x247c220
    virtual ~EffectFactory();
    // XP2 declaration 0x247c240
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247c250
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247c260
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247c270
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247c280
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247c330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247c6a0
    EffectFactory();
    // XP2 declaration 0x247c7c0
    virtual ~EffectFactory();
    // XP2 declaration 0x247c7e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247c7f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247c800
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247c810
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247c820
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247c8d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityYieldChange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247cc40
    EffectFactory();
    // XP2 declaration 0x247cd60
    virtual ~EffectFactory();
    // XP2 declaration 0x247cd80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247cd90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247cda0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247cdb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247cdc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247ce70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247d240
    EffectFactory();
    // XP2 declaration 0x247d360
    virtual ~EffectFactory();
    // XP2 declaration 0x247d380
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247d390
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247d3a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247d3b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247d3c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247d470
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityYieldFromPoweredBuilding">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ee090
    EffectFactory();
    // XP2 declaration 0x25ee1b0
    virtual ~EffectFactory();
    // XP2 declaration 0x25ee1d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ee1e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ee1f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ee200
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25ee210
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ee2c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityYieldModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247d7a0
    EffectFactory();
    // XP2 declaration 0x247d8c0
    virtual ~EffectFactory();
    // XP2 declaration 0x247d8e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247d8f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247d900
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247d910
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247d920
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247d9d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityYieldModifierFromFaith">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247dda0
    EffectFactory();
    // XP2 declaration 0x247dec0
    virtual ~EffectFactory();
    // XP2 declaration 0x247dee0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247def0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247df00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247df10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247df20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247dfd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257eea0
    EffectFactory();
    // XP2 declaration 0x257efc0
    virtual ~EffectFactory();
    // XP2 declaration 0x257efe0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257eff0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257f000
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257f010
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257f020
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257f0d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityYieldPerDistrict">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247e300
    EffectFactory();
    // XP2 declaration 0x247e420
    virtual ~EffectFactory();
    // XP2 declaration 0x247e440
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247e450
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247e460
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247e470
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247e480
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247e530
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityYieldPerFlood">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ee5f0
    EffectFactory();
    // XP2 declaration 0x25ee710
    virtual ~EffectFactory();
    // XP2 declaration 0x25ee730
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ee740
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ee750
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ee760
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25ee770
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ee820
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityYieldPerMajorTradePartner">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247e860
    EffectFactory();
    // XP2 declaration 0x247e980
    virtual ~EffectFactory();
    // XP2 declaration 0x247e9a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247e9b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247e9c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247e9d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247e9e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247ea90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityYieldPerPopulation">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257f440
    EffectFactory();
    // XP2 declaration 0x257f560
    virtual ~EffectFactory();
    // XP2 declaration 0x257f580
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257f590
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257f5a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257f5b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257f5c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257f670
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityYieldPerTerrainClassCities">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25eeb50
    EffectFactory();
    // XP2 declaration 0x25eec70
    virtual ~EffectFactory();
    // XP2 declaration 0x25eec90
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25eeca0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25eecb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25eecc0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25eecd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25eed80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ef0b0
    EffectFactory();
    // XP2 declaration 0x25ef1d0
    virtual ~EffectFactory();
    // XP2 declaration 0x25ef1f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ef200
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ef210
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ef220
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25ef230
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ef2e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCityYieldPerTerrainType">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247ee00
    EffectFactory();
    // XP2 declaration 0x247ef20
    virtual ~EffectFactory();
    // XP2 declaration 0x247ef40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247ef50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247ef60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247ef70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247ef80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247f030
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCivicBoost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247f3b0
    EffectFactory();
    // XP2 declaration 0x247f4d0
    virtual ~EffectFactory();
    // XP2 declaration 0x247f4f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247f500
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247f510
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247f520
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247f530
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247f5e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCondemnProhibited">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ef610
    EffectFactory();
    // XP2 declaration 0x25ef730
    virtual ~EffectFactory();
    // XP2 declaration 0x25ef750
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ef760
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ef770
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ef780
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25ef790
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ef840
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCorpsArmyModifiedStrength">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257f9a0
    EffectFactory();
    // XP2 declaration 0x257fac0
    virtual ~EffectFactory();
    // XP2 declaration 0x257fae0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x257faf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x257fb00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x257fb10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x257fb20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x257fbd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCorpsArmyPrereq">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247f910
    EffectFactory();
    // XP2 declaration 0x247fa30
    virtual ~EffectFactory();
    // XP2 declaration 0x247fa50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247fa60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247fa70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247fa80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247fa90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x247fb40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustCultureBombConvertsCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x247fe70
    EffectFactory();
    // XP2 declaration 0x247ff90
    virtual ~EffectFactory();
    // XP2 declaration 0x247ffb0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x247ffc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x247ffd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x247ffe0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x247fff0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24800a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDefenderStrengthModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x257ff00
    EffectFactory();
    // XP2 declaration 0x2580020
    virtual ~EffectFactory();
    // XP2 declaration 0x2580040
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2580050
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2580060
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2580070
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2580080
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2580130
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDiplomaticActionPreference">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24803d0
    EffectFactory();
    // XP2 declaration 0x24804f0
    virtual ~EffectFactory();
    // XP2 declaration 0x2480510
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2480520
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2480530
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2480540
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2480550
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2480600
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDisableHealing">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2580480
    EffectFactory();
    // XP2 declaration 0x25805a0
    virtual ~EffectFactory();
    // XP2 declaration 0x25805c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25805d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25805e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25805f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2580600
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25806b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDisableInfluence">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25809e0
    EffectFactory();
    // XP2 declaration 0x2580b00
    virtual ~EffectFactory();
    // XP2 declaration 0x2580b20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2580b30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2580b40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2580b50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2580b60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2580c10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDisablePatronage">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2580f40
    EffectFactory();
    // XP2 declaration 0x2581060
    virtual ~EffectFactory();
    // XP2 declaration 0x2581080
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2581090
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25810a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25810b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25810c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2581170
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDisableSettling">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25814a0
    EffectFactory();
    // XP2 declaration 0x25815c0
    virtual ~EffectFactory();
    // XP2 declaration 0x25815e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25815f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2581600
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2581610
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2581620
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25816d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictAddNavalUnit">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25efb70
    EffectFactory();
    // XP2 declaration 0x25efc90
    virtual ~EffectFactory();
    // XP2 declaration 0x25efcb0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25efcc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25efcd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25efce0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25efcf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25efda0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f00d0
    EffectFactory();
    // XP2 declaration 0x25f01f0
    virtual ~EffectFactory();
    // XP2 declaration 0x25f0210
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f0220
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f0230
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f0240
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f0250
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f0300
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictAirSlots">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24809a0
    EffectFactory();
    // XP2 declaration 0x2480ac0
    virtual ~EffectFactory();
    // XP2 declaration 0x2480ae0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2480af0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2480b00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2480b10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2480b20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2480bd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictAmenity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2480f20
    EffectFactory();
    // XP2 declaration 0x2481040
    virtual ~EffectFactory();
    // XP2 declaration 0x2481060
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2481070
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2481080
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2481090
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24810a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2481150
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictAttackRange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f0630
    EffectFactory();
    // XP2 declaration 0x25f0750
    virtual ~EffectFactory();
    // XP2 declaration 0x25f0770
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f0780
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f0790
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f07a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f07b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f0860
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictBaseYieldChange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2481480
    EffectFactory();
    // XP2 declaration 0x24815a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24815c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24815d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24815e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24815f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2481600
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24816b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictBuildingProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f0b90
    EffectFactory();
    // XP2 declaration 0x25f0cb0
    virtual ~EffectFactory();
    // XP2 declaration 0x25f0cd0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f0ce0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f0cf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f0d00
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f0d10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f0dc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictExtraEntertainment">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24819e0
    EffectFactory();
    // XP2 declaration 0x2481b00
    virtual ~EffectFactory();
    // XP2 declaration 0x2481b20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2481b30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2481b40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2481b50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2481b60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2481c10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2481f40
    EffectFactory();
    // XP2 declaration 0x2482060
    virtual ~EffectFactory();
    // XP2 declaration 0x2482080
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2482090
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24820a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24820b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24820c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2482170
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictExtraRegionalRange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24824a0
    EffectFactory();
    // XP2 declaration 0x24825c0
    virtual ~EffectFactory();
    // XP2 declaration 0x24825e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24825f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2482600
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2482610
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2482620
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24826d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictExtraRegionalYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2482a00
    EffectFactory();
    // XP2 declaration 0x2482b20
    virtual ~EffectFactory();
    // XP2 declaration 0x2482b40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2482b50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2482b60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2482b70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2482b80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2482c30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictGreatPersonPoints">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2581a00
    EffectFactory();
    // XP2 declaration 0x2581b20
    virtual ~EffectFactory();
    // XP2 declaration 0x2581b40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2581b50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2581b60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2581b70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2581b80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2581c30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictHousing">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2482f60
    EffectFactory();
    // XP2 declaration 0x2483080
    virtual ~EffectFactory();
    // XP2 declaration 0x24830a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24830b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24830c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24830d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24830e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2483190
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictPrereq">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f10f0
    EffectFactory();
    // XP2 declaration 0x25f1210
    virtual ~EffectFactory();
    // XP2 declaration 0x25f1230
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f1240
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f1250
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f1260
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f1270
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f1320
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24834c0
    EffectFactory();
    // XP2 declaration 0x24835e0
    virtual ~EffectFactory();
    // XP2 declaration 0x2483600
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2483610
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2483620
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2483630
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2483640
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24836f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictProperty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2483a20
    EffectFactory();
    // XP2 declaration 0x2483b40
    virtual ~EffectFactory();
    // XP2 declaration 0x2483b60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2483b70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2483b80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2483b90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2483ba0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2483c50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2483f80
    EffectFactory();
    // XP2 declaration 0x24840a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24840c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24840d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24840e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24840f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2484100
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24841b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictTourismChange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24844e0
    EffectFactory();
    // XP2 declaration 0x2484600
    virtual ~EffectFactory();
    // XP2 declaration 0x2484620
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2484630
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2484640
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2484650
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2484660
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2484710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2484a40
    EffectFactory();
    // XP2 declaration 0x2484b60
    virtual ~EffectFactory();
    // XP2 declaration 0x2484b80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2484b90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2484ba0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2484bb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2484bc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2484c70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2484fa0
    EffectFactory();
    // XP2 declaration 0x24850c0
    virtual ~EffectFactory();
    // XP2 declaration 0x24850e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24850f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2485100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2485110
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2485120
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24851d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2581fb0
    EffectFactory();
    // XP2 declaration 0x25820d0
    virtual ~EffectFactory();
    // XP2 declaration 0x25820f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2582100
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2582110
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2582120
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2582130
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25821e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictYieldChange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2485500
    EffectFactory();
    // XP2 declaration 0x2485620
    virtual ~EffectFactory();
    // XP2 declaration 0x2485640
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2485650
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2485660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2485670
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2485680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2485730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDistrictYieldModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2485a60
    EffectFactory();
    // XP2 declaration 0x2485b80
    virtual ~EffectFactory();
    // XP2 declaration 0x2485ba0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2485bb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2485bc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2485bd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2485be0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2485c90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDuplicateFirstInfluenceToken">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2485fc0
    EffectFactory();
    // XP2 declaration 0x24860e0
    virtual ~EffectFactory();
    // XP2 declaration 0x2486100
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2486110
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2486120
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2486130
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2486140
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24861f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2486520
    EffectFactory();
    // XP2 declaration 0x2486640
    virtual ~EffectFactory();
    // XP2 declaration 0x2486660
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2486670
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2486680
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2486690
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24866a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2486750
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2582580
    EffectFactory();
    // XP2 declaration 0x25826a0
    virtual ~EffectFactory();
    // XP2 declaration 0x25826c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25826d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25826e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25826f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2582700
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25827b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2486a80
    EffectFactory();
    // XP2 declaration 0x2486ba0
    virtual ~EffectFactory();
    // XP2 declaration 0x2486bc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2486bd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2486be0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2486bf0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2486c00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2486cb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustEmbarkedUnitMovement">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2486fe0
    EffectFactory();
    // XP2 declaration 0x2487100
    virtual ~EffectFactory();
    // XP2 declaration 0x2487120
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2487130
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2487140
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2487150
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2487160
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2487210
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustEscapeBoost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2487540
    EffectFactory();
    // XP2 declaration 0x2487660
    virtual ~EffectFactory();
    // XP2 declaration 0x2487680
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2487690
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24876a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24876b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24876c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2487770
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f1650
    EffectFactory();
    // XP2 declaration 0x25f1770
    virtual ~EffectFactory();
    // XP2 declaration 0x25f1790
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f17a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f17b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f17c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f17d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f1880
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustExtraGreatWorkSlots">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2487aa0
    EffectFactory();
    // XP2 declaration 0x2487bc0
    virtual ~EffectFactory();
    // XP2 declaration 0x2487be0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2487bf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2487c00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2487c10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2487c20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2487cd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustExtraHealGovernor">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f1bb0
    EffectFactory();
    // XP2 declaration 0x25f1cd0
    virtual ~EffectFactory();
    // XP2 declaration 0x25f1cf0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f1d00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f1d10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f1d20
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f1d30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f1de0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2582ae0
    EffectFactory();
    // XP2 declaration 0x2582c00
    virtual ~EffectFactory();
    // XP2 declaration 0x2582c20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2582c30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2582c40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2582c50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2582c60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2582d10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustExtraUnitCopy">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2488000
    EffectFactory();
    // XP2 declaration 0x2488120
    virtual ~EffectFactory();
    // XP2 declaration 0x2488140
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2488150
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2488160
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2488170
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2488180
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2488230
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustExtraUnitCopyTag">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2488560
    EffectFactory();
    // XP2 declaration 0x2488680
    virtual ~EffectFactory();
    // XP2 declaration 0x24886a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24886b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24886c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24886d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24886e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2488790
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustFaithPeacefulReligionFounders">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2488af0
    EffectFactory();
    // XP2 declaration 0x2488c10
    virtual ~EffectFactory();
    // XP2 declaration 0x2488c30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2488c40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2488c50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2488c60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2488c70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2488d20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustFeatureAppealModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2489050
    EffectFactory();
    // XP2 declaration 0x2489170
    virtual ~EffectFactory();
    // XP2 declaration 0x2489190
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24891a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24891b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24891c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24891d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2489280
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f2110
    EffectFactory();
    // XP2 declaration 0x25f2230
    virtual ~EffectFactory();
    // XP2 declaration 0x25f2250
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f2260
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f2270
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f2280
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f2290
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f2340
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustFeaturePrereq">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24895b0
    EffectFactory();
    // XP2 declaration 0x24896d0
    virtual ~EffectFactory();
    // XP2 declaration 0x24896f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2489700
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2489710
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2489720
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2489730
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24897e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustFlatBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2489b10
    EffectFactory();
    // XP2 declaration 0x2489c30
    virtual ~EffectFactory();
    // XP2 declaration 0x2489c50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2489c60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2489c70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2489c80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2489c90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2489d40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustFollowerYieldModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248a070
    EffectFactory();
    // XP2 declaration 0x248a190
    virtual ~EffectFactory();
    // XP2 declaration 0x248a1b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248a1c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248a1d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248a1e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248a1f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248a2a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustForbidLandRoute">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248a5d0
    EffectFactory();
    // XP2 declaration 0x248a6f0
    virtual ~EffectFactory();
    // XP2 declaration 0x248a710
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248a720
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248a730
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248a740
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248a750
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248a800
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248ab30
    EffectFactory();
    // XP2 declaration 0x248ac50
    virtual ~EffectFactory();
    // XP2 declaration 0x248ac70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248ac80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248ac90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248aca0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248acb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248ad60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustFreeCivicBoostWonderEra">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248b090
    EffectFactory();
    // XP2 declaration 0x248b1b0
    virtual ~EffectFactory();
    // XP2 declaration 0x248b1d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248b1e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248b1f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248b200
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248b210
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248b2c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248b5f0
    EffectFactory();
    // XP2 declaration 0x248b710
    virtual ~EffectFactory();
    // XP2 declaration 0x248b730
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248b740
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248b750
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248b760
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248b770
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248b820
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustFreeTechBoostWonderEra">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248bb50
    EffectFactory();
    // XP2 declaration 0x248bc70
    virtual ~EffectFactory();
    // XP2 declaration 0x248bc90
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248bca0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248bcb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248bcc0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248bcd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248bd80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGainsAllFollowerBeliefs">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248c0b0
    EffectFactory();
    // XP2 declaration 0x248c1d0
    virtual ~EffectFactory();
    // XP2 declaration 0x248c1f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248c200
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248c210
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248c220
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248c230
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248c2e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248c610
    EffectFactory();
    // XP2 declaration 0x248c730
    virtual ~EffectFactory();
    // XP2 declaration 0x248c750
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248c760
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248c770
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248c780
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248c790
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248c840
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGameProperty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248cb70
    EffectFactory();
    // XP2 declaration 0x248cc90
    virtual ~EffectFactory();
    // XP2 declaration 0x248ccb0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248ccc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248ccd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248cce0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248ccf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248cda0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGameRealismSetting">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f2670
    EffectFactory();
    // XP2 declaration 0x25f2790
    virtual ~EffectFactory();
    // XP2 declaration 0x25f27b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f27c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f27d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f27e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f27f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f28a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGlobalWMDStockpile">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f2bf0
    EffectFactory();
    // XP2 declaration 0x25f2d10
    virtual ~EffectFactory();
    // XP2 declaration 0x25f2d30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f2d40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f2d50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f2d60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f2d70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f2e20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGoldDispersal">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248d0f0
    EffectFactory();
    // XP2 declaration 0x248d210
    virtual ~EffectFactory();
    // XP2 declaration 0x248d230
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248d240
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248d250
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248d260
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248d270
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248d320
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGovernmentSlotType">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248d650
    EffectFactory();
    // XP2 declaration 0x248d770
    virtual ~EffectFactory();
    // XP2 declaration 0x248d790
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248d7a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248d7b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248d7c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248d7d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248d880
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f3150
    EffectFactory();
    // XP2 declaration 0x25f3270
    virtual ~EffectFactory();
    // XP2 declaration 0x25f3290
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f32a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f32b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f32c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f32d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f3380
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGovernmentSlots">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f36b0
    EffectFactory();
    // XP2 declaration 0x25f37d0
    virtual ~EffectFactory();
    // XP2 declaration 0x25f37f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f3800
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f3810
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f3820
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f3830
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f38e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGovernorAlliancePoints">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f3e60
    EffectFactory();
    // XP2 declaration 0x25f3f80
    virtual ~EffectFactory();
    // XP2 declaration 0x25f3fa0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f3fb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f3fc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f3fd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f3fe0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f4090
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGovernorGrievenceScore">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f43c0
    EffectFactory();
    // XP2 declaration 0x25f44e0
    virtual ~EffectFactory();
    // XP2 declaration 0x25f4500
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f4510
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f4520
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f4530
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f4540
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f45f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGovernorIdentityPressure">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2583040
    EffectFactory();
    // XP2 declaration 0x2583160
    virtual ~EffectFactory();
    // XP2 declaration 0x2583180
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2583190
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25831a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25831b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25831c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2583270
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGovernorUseFavor">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f4920
    EffectFactory();
    // XP2 declaration 0x25f4a40
    virtual ~EffectFactory();
    // XP2 declaration 0x25f4a60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f4a70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f4a80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f4a90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f4aa0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f4b50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGreatPersonGuarantee">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248dbb0
    EffectFactory();
    // XP2 declaration 0x248dcd0
    virtual ~EffectFactory();
    // XP2 declaration 0x248dcf0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248dd00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248dd10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248dd20
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248dd30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248dde0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248e110
    EffectFactory();
    // XP2 declaration 0x248e230
    virtual ~EffectFactory();
    // XP2 declaration 0x248e250
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248e260
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248e270
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248e280
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248e290
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248e340
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGreatPersonPointPercent">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248e670
    EffectFactory();
    // XP2 declaration 0x248e790
    virtual ~EffectFactory();
    // XP2 declaration 0x248e7b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248e7c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248e7d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248e7e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248e7f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248e8a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGreatPersonPoints">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248ebd0
    EffectFactory();
    // XP2 declaration 0x248ecf0
    virtual ~EffectFactory();
    // XP2 declaration 0x248ed10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248ed20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248ed30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248ed40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248ed50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248ee00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGreatPersonPointsRefundPercent">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248f170
    EffectFactory();
    // XP2 declaration 0x248f290
    virtual ~EffectFactory();
    // XP2 declaration 0x248f2b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248f2c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248f2d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248f2e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248f2f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248f3a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGreatWorkObjectNoTourism">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f4e80
    EffectFactory();
    // XP2 declaration 0x25f4fa0
    virtual ~EffectFactory();
    // XP2 declaration 0x25f4fc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f4fd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f4fe0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f4ff0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f5000
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f50b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGreatWorkObjectTourismModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f53e0
    EffectFactory();
    // XP2 declaration 0x25f5500
    virtual ~EffectFactory();
    // XP2 declaration 0x25f5520
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f5530
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f5540
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f5550
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f5560
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f5610
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGrievanceDecay">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f5940
    EffectFactory();
    // XP2 declaration 0x25f5a60
    virtual ~EffectFactory();
    // XP2 declaration 0x25f5a80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f5a90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f5aa0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f5ab0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f5ac0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f5b70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustGrievanceGeneration">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f5ea0
    EffectFactory();
    // XP2 declaration 0x25f5fc0
    virtual ~EffectFactory();
    // XP2 declaration 0x25f5fe0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f5ff0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f6000
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f6010
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f6020
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f60d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustHealCharges">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248f6d0
    EffectFactory();
    // XP2 declaration 0x248f7f0
    virtual ~EffectFactory();
    // XP2 declaration 0x248f810
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248f820
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248f830
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248f840
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248f850
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248f900
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f6400
    EffectFactory();
    // XP2 declaration 0x25f6520
    virtual ~EffectFactory();
    // XP2 declaration 0x25f6540
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f6550
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f6560
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f6570
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f6580
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f6630
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f69a0
    EffectFactory();
    // XP2 declaration 0x25f6ac0
    virtual ~EffectFactory();
    // XP2 declaration 0x25f6ae0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f6af0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f6b00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f6b10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f6b20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f6bd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustIgnoreIdentityPressure">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f6f40
    EffectFactory();
    // XP2 declaration 0x25f7060
    virtual ~EffectFactory();
    // XP2 declaration 0x25f7080
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f7090
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f70a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f70b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f70c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f7170
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustImprovementAmenity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25835e0
    EffectFactory();
    // XP2 declaration 0x2583700
    virtual ~EffectFactory();
    // XP2 declaration 0x2583720
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2583730
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2583740
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2583750
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2583760
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2583810
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustImprovementGoodyHut">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x248fc30
    EffectFactory();
    // XP2 declaration 0x248fd50
    virtual ~EffectFactory();
    // XP2 declaration 0x248fd70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x248fd80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x248fd90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x248fda0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x248fdb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x248fe60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustImprovementHousing">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2490190
    EffectFactory();
    // XP2 declaration 0x24902b0
    virtual ~EffectFactory();
    // XP2 declaration 0x24902d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24902e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24902f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2490300
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2490310
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24903c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustImprovementProperty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24906f0
    EffectFactory();
    // XP2 declaration 0x2490810
    virtual ~EffectFactory();
    // XP2 declaration 0x2490830
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2490840
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2490850
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2490860
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2490870
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2490920
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustImprovementValidTerrain">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f74a0
    EffectFactory();
    // XP2 declaration 0x25f75c0
    virtual ~EffectFactory();
    // XP2 declaration 0x25f75e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f75f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f7600
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f7610
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f7620
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f76d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustInfluencePointsPerTurn">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2490c50
    EffectFactory();
    // XP2 declaration 0x2490d70
    virtual ~EffectFactory();
    // XP2 declaration 0x2490d90
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2490da0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2490db0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2490dc0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2490dd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2490e80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustInquisitionStartCharges">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2583b40
    EffectFactory();
    // XP2 declaration 0x2583c60
    virtual ~EffectFactory();
    // XP2 declaration 0x2583c80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2583c90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2583ca0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2583cb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2583cc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2583d70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f7a00
    EffectFactory();
    // XP2 declaration 0x25f7b20
    virtual ~EffectFactory();
    // XP2 declaration 0x25f7b40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f7b50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f7b60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f7b70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f7b80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f7c30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustModifiedFreePowerInCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f7f60
    EffectFactory();
    // XP2 declaration 0x25f8080
    virtual ~EffectFactory();
    // XP2 declaration 0x25f80a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f80b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f80c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f80d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f80e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f8190
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f84c0
    EffectFactory();
    // XP2 declaration 0x25f85e0
    virtual ~EffectFactory();
    // XP2 declaration 0x25f8600
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f8610
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f8620
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f8630
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f8640
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f86f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustMultiplyTreasury">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24911b0
    EffectFactory();
    // XP2 declaration 0x24912d0
    virtual ~EffectFactory();
    // XP2 declaration 0x24912f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2491300
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2491310
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2491320
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2491330
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24913e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustNaturalWonderAmenity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f8a20
    EffectFactory();
    // XP2 declaration 0x25f8b40
    virtual ~EffectFactory();
    // XP2 declaration 0x25f8b60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f8b70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f8b80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f8b90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f8ba0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f8c50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustNeutralizeIndefinitely">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25840a0
    EffectFactory();
    // XP2 declaration 0x25841c0
    virtual ~EffectFactory();
    // XP2 declaration 0x25841e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25841f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2584200
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2584210
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2584220
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25842d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustNoFreshWaterHousing">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2491750
    EffectFactory();
    // XP2 declaration 0x2491870
    virtual ~EffectFactory();
    // XP2 declaration 0x2491890
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24918a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24918b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24918c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24918d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2491980
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustNoGreatPersonPoints">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f8f80
    EffectFactory();
    // XP2 declaration 0x25f90a0
    virtual ~EffectFactory();
    // XP2 declaration 0x25f90c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f90d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f90e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f90f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f9100
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f91b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustNumUnitsSupported">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2491cb0
    EffectFactory();
    // XP2 declaration 0x2491dd0
    virtual ~EffectFactory();
    // XP2 declaration 0x2491df0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2491e00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2491e10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2491e20
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2491e30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2491ee0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustNumberAlliesCombatBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f94e0
    EffectFactory();
    // XP2 declaration 0x25f9600
    virtual ~EffectFactory();
    // XP2 declaration 0x25f9620
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f9630
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f9640
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f9650
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f9660
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f9710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerAddChopYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f9a40
    EffectFactory();
    // XP2 declaration 0x25f9b60
    virtual ~EffectFactory();
    // XP2 declaration 0x25f9b80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25f9b90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25f9ba0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25f9bb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25f9bc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25f9c70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2585620
    EffectFactory();
    // XP2 declaration 0x2585740
    virtual ~EffectFactory();
    // XP2 declaration 0x2585760
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2585770
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2585780
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2585790
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25857a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2585850
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25f9fa0
    EffectFactory();
    // XP2 declaration 0x25fa0c0
    virtual ~EffectFactory();
    // XP2 declaration 0x25fa0e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fa0f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25fa100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fa110
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fa120
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fa1d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2584600
    EffectFactory();
    // XP2 declaration 0x2584720
    virtual ~EffectFactory();
    // XP2 declaration 0x2584740
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2584750
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2584760
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2584770
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2584780
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2584830
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerAlliancePointsForModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2584b60
    EffectFactory();
    // XP2 declaration 0x2584c80
    virtual ~EffectFactory();
    // XP2 declaration 0x2584ca0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2584cb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2584cc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2584cd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2584ce0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2584d90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25850c0
    EffectFactory();
    // XP2 declaration 0x25851e0
    virtual ~EffectFactory();
    // XP2 declaration 0x2585200
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2585210
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2585220
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2585230
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2585240
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25852f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2492210
    EffectFactory();
    // XP2 declaration 0x2492330
    virtual ~EffectFactory();
    // XP2 declaration 0x2492350
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2492360
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2492370
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2492380
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2492390
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2492440
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2585b80
    EffectFactory();
    // XP2 declaration 0x2585ca0
    virtual ~EffectFactory();
    // XP2 declaration 0x2585cc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2585cd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2585ce0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2585cf0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2585d00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2585db0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2492770
    EffectFactory();
    // XP2 declaration 0x2492890
    virtual ~EffectFactory();
    // XP2 declaration 0x24928b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24928c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24928d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24928e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24928f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24929a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25fa500
    EffectFactory();
    // XP2 declaration 0x25fa620
    virtual ~EffectFactory();
    // XP2 declaration 0x25fa640
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fa650
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25fa660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fa670
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fa680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fa710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerAutoThemedBuilding">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2492cd0
    EffectFactory();
    // XP2 declaration 0x2492df0
    virtual ~EffectFactory();
    // XP2 declaration 0x2492e10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2492e20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2492e30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2492e40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2492e50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2492f00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerBanChop">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25faa40
    EffectFactory();
    // XP2 declaration 0x25fab60
    virtual ~EffectFactory();
    // XP2 declaration 0x25fab80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fab90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25faba0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fabb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fabc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fac70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerBanCityProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25fafa0
    EffectFactory();
    // XP2 declaration 0x25fb0c0
    virtual ~EffectFactory();
    // XP2 declaration 0x25fb0e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fb0f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25fb100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fb110
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fb120
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fb1d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerBanPolicy">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25fb500
    EffectFactory();
    // XP2 declaration 0x25fb620
    virtual ~EffectFactory();
    // XP2 declaration 0x25fb640
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fb650
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25fb660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fb670
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fb680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fb730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerBanResource">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25fba60
    EffectFactory();
    // XP2 declaration 0x25fbb80
    virtual ~EffectFactory();
    // XP2 declaration 0x25fbba0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fbbb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25fbbc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fbbd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fbbe0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fbc90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerBanUnitProductionYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25fbfc0
    EffectFactory();
    // XP2 declaration 0x25fc0e0
    virtual ~EffectFactory();
    // XP2 declaration 0x25fc100
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fc110
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25fc120
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fc130
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fc140
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fc1f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerBidCostModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25fc520
    EffectFactory();
    // XP2 declaration 0x25fc640
    virtual ~EffectFactory();
    // XP2 declaration 0x25fc660
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fc670
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25fc680
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fc690
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fc6a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fc750
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerBuffUnitProductionYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25fca80
    EffectFactory();
    // XP2 declaration 0x25fcba0
    virtual ~EffectFactory();
    // XP2 declaration 0x25fcbc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fcbd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25fcbe0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fcbf0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fcc00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fccb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerBuildingFavor">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25fcfe0
    EffectFactory();
    // XP2 declaration 0x25fd100
    virtual ~EffectFactory();
    // XP2 declaration 0x25fd120
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fd130
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25fd140
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fd150
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fd160
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fd210
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerCapital">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25fd540
    EffectFactory();
    // XP2 declaration 0x25fd660
    virtual ~EffectFactory();
    // XP2 declaration 0x25fd680
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fd690
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25fd6a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fd6b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fd6c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fd770
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerCityTiles">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2493230
    EffectFactory();
    // XP2 declaration 0x2493350
    virtual ~EffectFactory();
    // XP2 declaration 0x2493370
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2493380
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2493390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24933a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24933b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2493460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2493790
    EffectFactory();
    // XP2 declaration 0x24938b0
    virtual ~EffectFactory();
    // XP2 declaration 0x24938d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24938e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24938f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2493900
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2493910
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24939c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25860e0
    EffectFactory();
    // XP2 declaration 0x2586200
    virtual ~EffectFactory();
    // XP2 declaration 0x2586220
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2586230
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2586240
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2586250
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2586260
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2586310
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerDiplomaticVP">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25fdaa0
    EffectFactory();
    // XP2 declaration 0x25fdbc0
    virtual ~EffectFactory();
    // XP2 declaration 0x25fdbe0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fdbf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25fdc00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fdc10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fdc20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fdcd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEmbarkUnitPass">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2493cf0
    EffectFactory();
    // XP2 declaration 0x2493e10
    virtual ~EffectFactory();
    // XP2 declaration 0x2493e30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2493e40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2493e50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2493e60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2493e70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2493f20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEmergencyFavorModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25fe0c0
    EffectFactory();
    // XP2 declaration 0x25fe1e0
    virtual ~EffectFactory();
    // XP2 declaration 0x25fe200
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fe210
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25fe220
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fe230
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fe240
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fe2f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEnforceBorders">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2494250
    EffectFactory();
    // XP2 declaration 0x2494370
    virtual ~EffectFactory();
    // XP2 declaration 0x2494390
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24943a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24943b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24943c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24943d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2494480
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScore">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2586640
    EffectFactory();
    // XP2 declaration 0x2586760
    virtual ~EffectFactory();
    // XP2 declaration 0x2586780
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2586790
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25867a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25867b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25867c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2586870
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2586ba0
    EffectFactory();
    // XP2 declaration 0x2586cc0
    virtual ~EffectFactory();
    // XP2 declaration 0x2586ce0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2586cf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2586d00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2586d10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2586d20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2586dd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2587100
    EffectFactory();
    // XP2 declaration 0x2587220
    virtual ~EffectFactory();
    // XP2 declaration 0x2587240
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2587250
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2587260
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2587270
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2587280
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2587330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2587660
    EffectFactory();
    // XP2 declaration 0x2587780
    virtual ~EffectFactory();
    // XP2 declaration 0x25877a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25877b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25877c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25877d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25877e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2587890
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2587bc0
    EffectFactory();
    // XP2 declaration 0x2587ce0
    virtual ~EffectFactory();
    // XP2 declaration 0x2587d00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2587d10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2587d20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2587d30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2587d40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2587df0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2588120
    EffectFactory();
    // XP2 declaration 0x2588240
    virtual ~EffectFactory();
    // XP2 declaration 0x2588260
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2588270
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2588280
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2588290
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25882a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2588350
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2588680
    EffectFactory();
    // XP2 declaration 0x25887a0
    virtual ~EffectFactory();
    // XP2 declaration 0x25887c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25887d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25887e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25887f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2588800
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25888b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2588be0
    EffectFactory();
    // XP2 declaration 0x2588d00
    virtual ~EffectFactory();
    // XP2 declaration 0x2588d20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2588d30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2588d40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2588d50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2588d60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2588e10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2589140
    EffectFactory();
    // XP2 declaration 0x2589260
    virtual ~EffectFactory();
    // XP2 declaration 0x2589280
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2589290
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25892a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25892b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25892c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2589370
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25896a0
    EffectFactory();
    // XP2 declaration 0x25897c0
    virtual ~EffectFactory();
    // XP2 declaration 0x25897e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25897f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2589800
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2589810
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2589820
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25898d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2589c00
    EffectFactory();
    // XP2 declaration 0x2589d20
    virtual ~EffectFactory();
    // XP2 declaration 0x2589d40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2589d50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2589d60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2589d70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2589d80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2589e30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258a160
    EffectFactory();
    // XP2 declaration 0x258a280
    virtual ~EffectFactory();
    // XP2 declaration 0x258a2a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258a2b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258a2c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258a2d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258a2e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258a390
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258a6c0
    EffectFactory();
    // XP2 declaration 0x258a7e0
    virtual ~EffectFactory();
    // XP2 declaration 0x258a800
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258a810
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258a820
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258a830
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258a840
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258a8f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258ac20
    EffectFactory();
    // XP2 declaration 0x258ad40
    virtual ~EffectFactory();
    // XP2 declaration 0x258ad60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258ad70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258ad80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258ad90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258ada0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258ae50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258b180
    EffectFactory();
    // XP2 declaration 0x258b2a0
    virtual ~EffectFactory();
    // XP2 declaration 0x258b2c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258b2d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258b2e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258b2f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258b300
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258b3b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25fe620
    EffectFactory();
    // XP2 declaration 0x25fe740
    virtual ~EffectFactory();
    // XP2 declaration 0x25fe760
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fe770
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25fe780
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fe790
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fe7a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fe850
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258b6e0
    EffectFactory();
    // XP2 declaration 0x258b800
    virtual ~EffectFactory();
    // XP2 declaration 0x258b820
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258b830
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258b840
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258b850
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258b860
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258b910
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258bc40
    EffectFactory();
    // XP2 declaration 0x258bd60
    virtual ~EffectFactory();
    // XP2 declaration 0x258bd80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258bd90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258bda0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258bdb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258bdc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258be70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258c1a0
    EffectFactory();
    // XP2 declaration 0x258c2c0
    virtual ~EffectFactory();
    // XP2 declaration 0x258c2e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258c2f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258c300
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258c310
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258c320
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258c3d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerTechBoost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258c700
    EffectFactory();
    // XP2 declaration 0x258c820
    virtual ~EffectFactory();
    // XP2 declaration 0x258c840
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258c850
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258c860
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258c870
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258c880
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258c930
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258cc60
    EffectFactory();
    // XP2 declaration 0x258cd80
    virtual ~EffectFactory();
    // XP2 declaration 0x258cda0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258cdb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258cdc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258cdd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258cde0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258ce90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258d1c0
    EffectFactory();
    // XP2 declaration 0x258d2e0
    virtual ~EffectFactory();
    // XP2 declaration 0x258d300
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258d310
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258d320
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258d330
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258d340
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258d3f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerExtraFavorPerTurn">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25feb80
    EffectFactory();
    // XP2 declaration 0x25feca0
    virtual ~EffectFactory();
    // XP2 declaration 0x25fecc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25fecd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25fece0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25fecf0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25fed00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25fedb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerFaithFromDispersal">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24947b0
    EffectFactory();
    // XP2 declaration 0x24948d0
    virtual ~EffectFactory();
    // XP2 declaration 0x24948f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2494900
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2494910
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2494920
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2494930
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24949e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ff0e0
    EffectFactory();
    // XP2 declaration 0x25ff200
    virtual ~EffectFactory();
    // XP2 declaration 0x25ff220
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ff230
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ff240
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ff250
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25ff260
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ff310
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2494d10
    EffectFactory();
    // XP2 declaration 0x2494e30
    virtual ~EffectFactory();
    // XP2 declaration 0x2494e50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2494e60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2494e70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2494e80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2494e90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2494f40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerFreeResourceImport">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2495270
    EffectFactory();
    // XP2 declaration 0x2495390
    virtual ~EffectFactory();
    // XP2 declaration 0x24953b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24953c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24953d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24953e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24953f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24954a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ff640
    EffectFactory();
    // XP2 declaration 0x25ff760
    virtual ~EffectFactory();
    // XP2 declaration 0x25ff780
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ff790
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ff7a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ff7b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25ff7c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ff870
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerFullAccessOneStrategic">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24957d0
    EffectFactory();
    // XP2 declaration 0x24958f0
    virtual ~EffectFactory();
    // XP2 declaration 0x2495910
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2495920
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2495930
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2495940
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2495950
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2495a00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerGainTilesEnRoute">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258d720
    EffectFactory();
    // XP2 declaration 0x258d840
    virtual ~EffectFactory();
    // XP2 declaration 0x258d860
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258d870
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258d880
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258d890
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258d8a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258d950
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerGoldInterestPercent">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2495d30
    EffectFactory();
    // XP2 declaration 0x2495e50
    virtual ~EffectFactory();
    // XP2 declaration 0x2495e70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2495e80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2495e90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2495ea0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2495eb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2495f60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerGovernorPoints">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258dc80
    EffectFactory();
    // XP2 declaration 0x258dda0
    virtual ~EffectFactory();
    // XP2 declaration 0x258ddc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258ddd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258dde0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258ddf0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258de00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258deb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25ffba0
    EffectFactory();
    // XP2 declaration 0x25ffcc0
    virtual ~EffectFactory();
    // XP2 declaration 0x25ffce0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25ffcf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ffd00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ffd10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25ffd20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25ffdd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerHealingFromDispersal">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2600100
    EffectFactory();
    // XP2 declaration 0x2600220
    virtual ~EffectFactory();
    // XP2 declaration 0x2600240
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2600250
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2600260
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2600270
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2600280
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2600330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258e1e0
    EffectFactory();
    // XP2 declaration 0x258e300
    virtual ~EffectFactory();
    // XP2 declaration 0x258e320
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258e330
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258e340
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258e350
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258e360
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258e410
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerImmediateTradingPost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258e780
    EffectFactory();
    // XP2 declaration 0x258e8a0
    virtual ~EffectFactory();
    // XP2 declaration 0x258e8c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258e8d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258e8e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258e8f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258e900
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258e9b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerImprovedRouteLevel">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24962d0
    EffectFactory();
    // XP2 declaration 0x24963f0
    virtual ~EffectFactory();
    // XP2 declaration 0x2496410
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2496420
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2496430
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2496440
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2496450
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2496500
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2496830
    EffectFactory();
    // XP2 declaration 0x2496950
    virtual ~EffectFactory();
    // XP2 declaration 0x2496970
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2496980
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2496990
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24969a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24969b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2496a60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2496e30
    EffectFactory();
    // XP2 declaration 0x2496f50
    virtual ~EffectFactory();
    // XP2 declaration 0x2496f70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2496f80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2496f90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2496fa0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2496fb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2497060
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerJointWarExperience">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2497390
    EffectFactory();
    // XP2 declaration 0x24974b0
    virtual ~EffectFactory();
    // XP2 declaration 0x24974d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24974e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24974f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2497500
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2497510
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24975c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerJointWarPlunder">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24978f0
    EffectFactory();
    // XP2 declaration 0x2497a10
    virtual ~EffectFactory();
    // XP2 declaration 0x2497a30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2497a40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2497a50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2497a60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2497a70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2497b20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2600660
    EffectFactory();
    // XP2 declaration 0x2600780
    virtual ~EffectFactory();
    // XP2 declaration 0x26007a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x26007b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x26007c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x26007d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x26007e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2600890
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerLevyDiscount">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2497e50
    EffectFactory();
    // XP2 declaration 0x2497f70
    virtual ~EffectFactory();
    // XP2 declaration 0x2497f90
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2497fa0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2497fb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2497fc0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2497fd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2498080
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258ece0
    EffectFactory();
    // XP2 declaration 0x258ee00
    virtual ~EffectFactory();
    // XP2 declaration 0x258ee20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258ee30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258ee40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258ee50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258ee60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258ef10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerMaxWarmongerPercent">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24983b0
    EffectFactory();
    // XP2 declaration 0x24984d0
    virtual ~EffectFactory();
    // XP2 declaration 0x24984f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2498500
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2498510
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2498520
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2498530
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24985e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerNoCapResource">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2600bc0
    EffectFactory();
    // XP2 declaration 0x2600ce0
    virtual ~EffectFactory();
    // XP2 declaration 0x2600d00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2600d10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2600d20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2600d30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2600d40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2600df0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerNoOccupationPenalties">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2498910
    EffectFactory();
    // XP2 declaration 0x2498a30
    virtual ~EffectFactory();
    // XP2 declaration 0x2498a50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2498a60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2498a70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2498a80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2498a90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2498b40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2498e70
    EffectFactory();
    // XP2 declaration 0x2498f90
    virtual ~EffectFactory();
    // XP2 declaration 0x2498fb0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2498fc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2498fd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2498fe0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2498ff0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24990a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24993d0
    EffectFactory();
    // XP2 declaration 0x24994f0
    virtual ~EffectFactory();
    // XP2 declaration 0x2499510
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2499520
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2499530
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2499540
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2499550
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2499600
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerOverallTourismReduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2601120
    EffectFactory();
    // XP2 declaration 0x2601240
    virtual ~EffectFactory();
    // XP2 declaration 0x2601260
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2601270
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2601280
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2601290
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x26012a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2601350
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2499930
    EffectFactory();
    // XP2 declaration 0x2499a50
    virtual ~EffectFactory();
    // XP2 declaration 0x2499a70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2499a80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2499a90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2499aa0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2499ab0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2499b60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2499e90
    EffectFactory();
    // XP2 declaration 0x2499fb0
    virtual ~EffectFactory();
    // XP2 declaration 0x2499fd0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2499fe0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2499ff0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249a000
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249a010
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249a0c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerPolicyFavor">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2601680
    EffectFactory();
    // XP2 declaration 0x26017a0
    virtual ~EffectFactory();
    // XP2 declaration 0x26017c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x26017d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x26017e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x26017f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2601800
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26018b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerPostCombatLoyalty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258f240
    EffectFactory();
    // XP2 declaration 0x258f360
    virtual ~EffectFactory();
    // XP2 declaration 0x258f380
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258f390
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258f3a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258f3b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258f3c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258f470
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerPostPillageLoyalty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258f7a0
    EffectFactory();
    // XP2 declaration 0x258f8c0
    virtual ~EffectFactory();
    // XP2 declaration 0x258f8e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258f8f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258f900
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258f910
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258f920
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258f9d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerPreventHarvestResource">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2601be0
    EffectFactory();
    // XP2 declaration 0x2601d00
    virtual ~EffectFactory();
    // XP2 declaration 0x2601d20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2601d30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2601d40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2601d50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2601d60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2601e10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249a3f0
    EffectFactory();
    // XP2 declaration 0x249a510
    virtual ~EffectFactory();
    // XP2 declaration 0x249a530
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249a540
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249a550
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249a560
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249a570
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249a620
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerProperty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249a950
    EffectFactory();
    // XP2 declaration 0x249aa70
    virtual ~EffectFactory();
    // XP2 declaration 0x249aa90
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249aaa0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249aab0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249aac0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249aad0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249ab80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249b020
    EffectFactory();
    // XP2 declaration 0x249b140
    virtual ~EffectFactory();
    // XP2 declaration 0x249b160
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249b170
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249b180
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249b190
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249b1a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249b250
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerRandomEventsAvoided">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2602140
    EffectFactory();
    // XP2 declaration 0x2602260
    virtual ~EffectFactory();
    // XP2 declaration 0x2602280
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2602290
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x26022a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x26022b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x26022c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2602370
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249b580
    EffectFactory();
    // XP2 declaration 0x249b6a0
    virtual ~EffectFactory();
    // XP2 declaration 0x249b6c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249b6d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249b6e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249b6f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249b700
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249b7b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerReligiousTourismReduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249bae0
    EffectFactory();
    // XP2 declaration 0x249bc00
    virtual ~EffectFactory();
    // XP2 declaration 0x249bc20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249bc30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249bc40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249bc50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249bc60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249bd10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerResourceAccumulationModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26026d0
    EffectFactory();
    // XP2 declaration 0x26027f0
    virtual ~EffectFactory();
    // XP2 declaration 0x2602810
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2602820
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2602830
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2602840
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2602850
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2602900
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerResourceStockpileCap">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2602c30
    EffectFactory();
    // XP2 declaration 0x2602d50
    virtual ~EffectFactory();
    // XP2 declaration 0x2602d70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2602d80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2602d90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2602da0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2602db0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2602e60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2603190
    EffectFactory();
    // XP2 declaration 0x26032b0
    virtual ~EffectFactory();
    // XP2 declaration 0x26032d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x26032e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x26032f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2603300
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2603310
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26033c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerScienceVP">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26036f0
    EffectFactory();
    // XP2 declaration 0x2603810
    virtual ~EffectFactory();
    // XP2 declaration 0x2603830
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2603840
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2603850
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2603860
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2603870
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2603920
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerScienceVPPerTurn">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2603c90
    EffectFactory();
    // XP2 declaration 0x2603db0
    virtual ~EffectFactory();
    // XP2 declaration 0x2603dd0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2603de0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2603df0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2603e00
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2603e10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2603ec0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2604230
    EffectFactory();
    // XP2 declaration 0x2604350
    virtual ~EffectFactory();
    // XP2 declaration 0x2604370
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2604380
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2604390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x26043a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x26043b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2604460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26047b0
    EffectFactory();
    // XP2 declaration 0x26048d0
    virtual ~EffectFactory();
    // XP2 declaration 0x26048f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2604900
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2604910
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2604920
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2604930
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26049e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2604d10
    EffectFactory();
    // XP2 declaration 0x2604e30
    virtual ~EffectFactory();
    // XP2 declaration 0x2604e50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2604e60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2604e70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2604e80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2604e90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2604f40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerSpyBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249c040
    EffectFactory();
    // XP2 declaration 0x249c160
    virtual ~EffectFactory();
    // XP2 declaration 0x249c180
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249c190
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249c1a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249c1b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249c1c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249c270
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerStealTechBoosts">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249c5a0
    EffectFactory();
    // XP2 declaration 0x249c6c0
    virtual ~EffectFactory();
    // XP2 declaration 0x249c6e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249c6f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249c700
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249c710
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249c720
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249c7d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerStrengthModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249cb00
    EffectFactory();
    // XP2 declaration 0x249cc20
    virtual ~EffectFactory();
    // XP2 declaration 0x249cc40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249cc50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249cc60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249cc70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249cc80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249cd30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2605270
    EffectFactory();
    // XP2 declaration 0x2605390
    virtual ~EffectFactory();
    // XP2 declaration 0x26053b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x26053c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x26053d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x26053e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x26053f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2605480
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26057b0
    EffectFactory();
    // XP2 declaration 0x26058d0
    virtual ~EffectFactory();
    // XP2 declaration 0x26058f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2605900
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2605910
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2605920
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2605930
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26059e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2605d10
    EffectFactory();
    // XP2 declaration 0x2605e30
    virtual ~EffectFactory();
    // XP2 declaration 0x2605e50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2605e60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2605e70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2605e80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2605e90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2605f40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249d0d0
    EffectFactory();
    // XP2 declaration 0x249d1f0
    virtual ~EffectFactory();
    // XP2 declaration 0x249d210
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249d220
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249d230
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249d240
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249d250
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249d300
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2606270
    EffectFactory();
    // XP2 declaration 0x2606390
    virtual ~EffectFactory();
    // XP2 declaration 0x26063b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x26063c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x26063d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x26063e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x26063f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26064a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249d630
    EffectFactory();
    // XP2 declaration 0x249d750
    virtual ~EffectFactory();
    // XP2 declaration 0x249d770
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249d780
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249d790
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249d7a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249d7b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249d860
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249db90
    EffectFactory();
    // XP2 declaration 0x249dcb0
    virtual ~EffectFactory();
    // XP2 declaration 0x249dcd0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249dce0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249dcf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249dd00
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249dd10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249ddc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTourism">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249e0f0
    EffectFactory();
    // XP2 declaration 0x249e210
    virtual ~EffectFactory();
    // XP2 declaration 0x249e230
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249e240
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249e250
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249e260
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249e270
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249e320
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTourismFavor">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26067d0
    EffectFactory();
    // XP2 declaration 0x26068f0
    virtual ~EffectFactory();
    // XP2 declaration 0x2606910
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2606920
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2606930
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2606940
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2606950
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2606a00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTourismFromNationalParks">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x258fd00
    EffectFactory();
    // XP2 declaration 0x258fe20
    virtual ~EffectFactory();
    // XP2 declaration 0x258fe40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x258fe50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x258fe60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x258fe70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x258fe80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x258ff30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2606d30
    EffectFactory();
    // XP2 declaration 0x2606e50
    virtual ~EffectFactory();
    // XP2 declaration 0x2606e70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2606e80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2606e90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2606ea0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2606eb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2606f60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249e650
    EffectFactory();
    // XP2 declaration 0x249e770
    virtual ~EffectFactory();
    // XP2 declaration 0x249e790
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249e7a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249e7b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249e7c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249e7d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249e880
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249ebf0
    EffectFactory();
    // XP2 declaration 0x249ed10
    virtual ~EffectFactory();
    // XP2 declaration 0x249ed30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249ed40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249ed50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249ed60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249ed70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249ee20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249f190
    EffectFactory();
    // XP2 declaration 0x249f2b0
    virtual ~EffectFactory();
    // XP2 declaration 0x249f2d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249f2e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249f2f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249f300
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249f310
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249f3c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249f730
    EffectFactory();
    // XP2 declaration 0x249f850
    virtual ~EffectFactory();
    // XP2 declaration 0x249f870
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249f880
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249f890
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249f8a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249f8b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249f960
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2607290
    EffectFactory();
    // XP2 declaration 0x26073b0
    virtual ~EffectFactory();
    // XP2 declaration 0x26073d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x26073e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x26073f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2607400
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2607410
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26074c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x249fcd0
    EffectFactory();
    // XP2 declaration 0x249fdf0
    virtual ~EffectFactory();
    // XP2 declaration 0x249fe10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x249fe20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x249fe30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x249fe40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x249fe50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x249ff00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2590260
    EffectFactory();
    // XP2 declaration 0x2590380
    virtual ~EffectFactory();
    // XP2 declaration 0x25903a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25903b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25903c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25903d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25903e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2590490
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a0230
    EffectFactory();
    // XP2 declaration 0x24a0350
    virtual ~EffectFactory();
    // XP2 declaration 0x24a0370
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a0380
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a0390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a03a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a03b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a0460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a07d0
    EffectFactory();
    // XP2 declaration 0x24a08f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24a0910
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a0920
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a0930
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a0940
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a0950
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a0a00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a0d30
    EffectFactory();
    // XP2 declaration 0x24a0e50
    virtual ~EffectFactory();
    // XP2 declaration 0x24a0e70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a0e80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a0e90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a0ea0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a0eb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a0f60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a12d0
    EffectFactory();
    // XP2 declaration 0x24a13f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24a1410
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a1420
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a1430
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a1440
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a1450
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a1500
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a1830
    EffectFactory();
    // XP2 declaration 0x24a1950
    virtual ~EffectFactory();
    // XP2 declaration 0x24a1970
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a1980
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a1990
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a19a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a19b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a1a60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26077f0
    EffectFactory();
    // XP2 declaration 0x2607910
    virtual ~EffectFactory();
    // XP2 declaration 0x2607930
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2607940
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2607950
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2607960
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2607970
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2607a20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2607d50
    EffectFactory();
    // XP2 declaration 0x2607e70
    virtual ~EffectFactory();
    // XP2 declaration 0x2607e90
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2607ea0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2607eb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2607ec0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2607ed0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2607f80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerUnitDistrictPercent">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a1d90
    EffectFactory();
    // XP2 declaration 0x24a1eb0
    virtual ~EffectFactory();
    // XP2 declaration 0x24a1ed0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a1ee0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a1ef0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a1f00
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a1f10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a1fc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerUnitProjectPercent">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25907c0
    EffectFactory();
    // XP2 declaration 0x25908e0
    virtual ~EffectFactory();
    // XP2 declaration 0x2590900
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2590910
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2590920
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2590930
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2590940
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25909f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a22f0
    EffectFactory();
    // XP2 declaration 0x24a2410
    virtual ~EffectFactory();
    // XP2 declaration 0x24a2430
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a2440
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a2450
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a2460
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a2470
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a2520
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26082b0
    EffectFactory();
    // XP2 declaration 0x26083d0
    virtual ~EffectFactory();
    // XP2 declaration 0x26083f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2608400
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2608410
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2608420
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2608430
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26084e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerUnitWonderPercent">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a2850
    EffectFactory();
    // XP2 declaration 0x24a2970
    virtual ~EffectFactory();
    // XP2 declaration 0x24a2990
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a29a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a29b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a29c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a29d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a2a80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerValidBuilding">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a2db0
    EffectFactory();
    // XP2 declaration 0x24a2ed0
    virtual ~EffectFactory();
    // XP2 declaration 0x24a2ef0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a2f00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a2f10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a2f20
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a2f30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a2fe0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerValidImprovement">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a3310
    EffectFactory();
    // XP2 declaration 0x24a3430
    virtual ~EffectFactory();
    // XP2 declaration 0x24a3450
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a3460
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a3470
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a3480
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a3490
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a3540
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerValidUnitBuild">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a3aa0
    EffectFactory();
    // XP2 declaration 0x24a3bc0
    virtual ~EffectFactory();
    // XP2 declaration 0x24a3be0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a3bf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a3c00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a3c10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a3c20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a3cd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerWMDCount">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a4000
    EffectFactory();
    // XP2 declaration 0x24a4120
    virtual ~EffectFactory();
    // XP2 declaration 0x24a4140
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a4150
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a4160
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a4170
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a4180
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a4230
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerWarmongerMultiplier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2590d20
    EffectFactory();
    // XP2 declaration 0x2590e40
    virtual ~EffectFactory();
    // XP2 declaration 0x2590e60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2590e70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2590e80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2590e90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2590ea0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2590f50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerYieldChange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a46c0
    EffectFactory();
    // XP2 declaration 0x24a47e0
    virtual ~EffectFactory();
    // XP2 declaration 0x24a4800
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a4810
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a4820
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a4830
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a4840
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a48f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a4c20
    EffectFactory();
    // XP2 declaration 0x24a4d40
    virtual ~EffectFactory();
    // XP2 declaration 0x24a4d60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a4d70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a4d80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a4d90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a4da0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a4e50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerYieldChangePerTributary">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a5180
    EffectFactory();
    // XP2 declaration 0x24a52a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24a52c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a52d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a52e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a52f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a5300
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a53b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a56e0
    EffectFactory();
    // XP2 declaration 0x24a5800
    virtual ~EffectFactory();
    // XP2 declaration 0x24a5820
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a5830
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a5840
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a5850
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a5860
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a5910
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a5c40
    EffectFactory();
    // XP2 declaration 0x24a5d60
    virtual ~EffectFactory();
    // XP2 declaration 0x24a5d80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a5d90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a5da0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a5db0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a5dc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a5e70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlayerYieldModifierPerTributary">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a61a0
    EffectFactory();
    // XP2 declaration 0x24a62c0
    virtual ~EffectFactory();
    // XP2 declaration 0x24a62e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a62f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a6300
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a6310
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a6320
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a63d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlotPurchaseCost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a6700
    EffectFactory();
    // XP2 declaration 0x24a6820
    virtual ~EffectFactory();
    // XP2 declaration 0x24a6840
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a6850
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a6860
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a6870
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a6880
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a6930
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlotPurchaseCostTerrain">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2608810
    EffectFactory();
    // XP2 declaration 0x2608930
    virtual ~EffectFactory();
    // XP2 declaration 0x2608950
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2608960
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2608970
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2608980
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2608990
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2608a40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPlotYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a6c60
    EffectFactory();
    // XP2 declaration 0x24a6d80
    virtual ~EffectFactory();
    // XP2 declaration 0x24a6da0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a6db0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a6dc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a6dd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a6de0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a6e90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPolicyAmenity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a74d0
    EffectFactory();
    // XP2 declaration 0x24a75f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24a7610
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a7620
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a7630
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a7640
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a7650
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a7700
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPolicyHousing">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a7a30
    EffectFactory();
    // XP2 declaration 0x24a7b50
    virtual ~EffectFactory();
    // XP2 declaration 0x24a7b70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a7b80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a7b90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a7ba0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a7bb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a7c60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPopulationAfterConquest">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2608d70
    EffectFactory();
    // XP2 declaration 0x2608e90
    virtual ~EffectFactory();
    // XP2 declaration 0x2608eb0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2608ec0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2608ed0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2608ee0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2608ef0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2608fa0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPopulationFromPlot">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a7f90
    EffectFactory();
    // XP2 declaration 0x24a80b0
    virtual ~EffectFactory();
    // XP2 declaration 0x24a80d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a80e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a80f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a8100
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a8110
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a81c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustPreventStructuralDamage">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26092d0
    EffectFactory();
    // XP2 declaration 0x26093f0
    virtual ~EffectFactory();
    // XP2 declaration 0x2609410
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2609420
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2609430
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2609440
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2609450
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2609500
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustProjectProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25912c0
    EffectFactory();
    // XP2 declaration 0x25913e0
    virtual ~EffectFactory();
    // XP2 declaration 0x2591400
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2591410
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2591420
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2591430
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2591440
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25914f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2609830
    EffectFactory();
    // XP2 declaration 0x2609950
    virtual ~EffectFactory();
    // XP2 declaration 0x2609970
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2609980
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2609990
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x26099a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x26099b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2609a60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustRandomEventNoUnitDamage">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2609d90
    EffectFactory();
    // XP2 declaration 0x2609eb0
    virtual ~EffectFactory();
    // XP2 declaration 0x2609ed0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2609ee0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2609ef0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2609f00
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2609f10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2609fc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260a2f0
    EffectFactory();
    // XP2 declaration 0x260a410
    virtual ~EffectFactory();
    // XP2 declaration 0x260a430
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260a440
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260a450
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260a460
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260a470
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260a520
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustReligionAwardsEnvoy">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a84f0
    EffectFactory();
    // XP2 declaration 0x24a8610
    virtual ~EffectFactory();
    // XP2 declaration 0x24a8630
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a8640
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a8650
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a8660
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a8670
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a8720
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2591820
    EffectFactory();
    // XP2 declaration 0x2591940
    virtual ~EffectFactory();
    // XP2 declaration 0x2591960
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2591970
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2591980
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2591990
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25919a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2591a50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustReligionBuildingDiscount">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a8a50
    EffectFactory();
    // XP2 declaration 0x24a8b70
    virtual ~EffectFactory();
    // XP2 declaration 0x24a8b90
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a8ba0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a8bb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a8bc0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a8bd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a8c80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustReligionEnableAutoSpread">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a8fb0
    EffectFactory();
    // XP2 declaration 0x24a90d0
    virtual ~EffectFactory();
    // XP2 declaration 0x24a90f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a9100
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a9110
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a9120
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a9130
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a91e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustReligiousCombatLoss">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a9510
    EffectFactory();
    // XP2 declaration 0x24a9630
    virtual ~EffectFactory();
    // XP2 declaration 0x24a9650
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a9660
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a9670
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a9680
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a9690
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a9740
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustReligiousSpreadDistance">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a9a70
    EffectFactory();
    // XP2 declaration 0x24a9b90
    virtual ~EffectFactory();
    // XP2 declaration 0x24a9bb0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24a9bc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24a9bd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24a9be0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24a9bf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24a9ca0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustReligiousSpreadStrength">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24a9fd0
    EffectFactory();
    // XP2 declaration 0x24aa0f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24aa110
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24aa120
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24aa130
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24aa140
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24aa150
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24aa200
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustResourceYieldByCount">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24aa530
    EffectFactory();
    // XP2 declaration 0x24aa650
    virtual ~EffectFactory();
    // XP2 declaration 0x24aa670
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24aa680
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24aa690
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24aa6a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24aa6b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24aa760
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustRiverDistrictProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24aaa90
    EffectFactory();
    // XP2 declaration 0x24aabb0
    virtual ~EffectFactory();
    // XP2 declaration 0x24aabd0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24aabe0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24aabf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24aac00
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24aac10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24aacc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustRiverWonderProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24aaff0
    EffectFactory();
    // XP2 declaration 0x24ab110
    virtual ~EffectFactory();
    // XP2 declaration 0x24ab130
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ab140
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ab150
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ab160
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ab170
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ab220
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustRockBandLevelDistrict">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260a850
    EffectFactory();
    // XP2 declaration 0x260a970
    virtual ~EffectFactory();
    // XP2 declaration 0x260a990
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260a9a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260a9b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260a9c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260a9d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260aa80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustRockBandLevelImprovement">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260adb0
    EffectFactory();
    // XP2 declaration 0x260aed0
    virtual ~EffectFactory();
    // XP2 declaration 0x260aef0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260af00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260af10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260af20
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260af30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260afe0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustRockBandLevelNationalPark">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260b310
    EffectFactory();
    // XP2 declaration 0x260b430
    virtual ~EffectFactory();
    // XP2 declaration 0x260b450
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260b460
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260b470
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260b480
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260b490
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260b540
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustRockBandLevelNaturalWonder">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260b870
    EffectFactory();
    // XP2 declaration 0x260b990
    virtual ~EffectFactory();
    // XP2 declaration 0x260b9b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260b9c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260b9d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260b9e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260b9f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260baa0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260bdd0
    EffectFactory();
    // XP2 declaration 0x260bef0
    virtual ~EffectFactory();
    // XP2 declaration 0x260bf10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260bf20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260bf30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260bf40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260bf50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260c000
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustSettledForeignContinentUnitClass">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260c330
    EffectFactory();
    // XP2 declaration 0x260c450
    virtual ~EffectFactory();
    // XP2 declaration 0x260c470
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260c480
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260c490
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260c4a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260c4b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260c560
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustSpaceRaceProjectsProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ab550
    EffectFactory();
    // XP2 declaration 0x24ab670
    virtual ~EffectFactory();
    // XP2 declaration 0x24ab690
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ab6a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ab6b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ab6c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ab6d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ab780
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260c890
    EffectFactory();
    // XP2 declaration 0x260c9b0
    virtual ~EffectFactory();
    // XP2 declaration 0x260c9d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260c9e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260c9f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260ca00
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260ca10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260cac0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustSpyCounterspyEntireCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260cdf0
    EffectFactory();
    // XP2 declaration 0x260cf10
    virtual ~EffectFactory();
    // XP2 declaration 0x260cf30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260cf40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260cf50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260cf60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260cf70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260d020
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustSpyEstablishTime">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24abab0
    EffectFactory();
    // XP2 declaration 0x24abbd0
    virtual ~EffectFactory();
    // XP2 declaration 0x24abbf0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24abc00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24abc10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24abc20
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24abc30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24abce0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustSpyOffensiveOperationTime">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2591d80
    EffectFactory();
    // XP2 declaration 0x2591ea0
    virtual ~EffectFactory();
    // XP2 declaration 0x2591ec0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2591ed0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2591ee0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2591ef0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2591f00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2591fb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustSpyOperationChance">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ac010
    EffectFactory();
    // XP2 declaration 0x24ac130
    virtual ~EffectFactory();
    // XP2 declaration 0x24ac150
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ac160
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ac170
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ac180
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ac190
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ac240
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustSpyOperationTime">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ac570
    EffectFactory();
    // XP2 declaration 0x24ac690
    virtual ~EffectFactory();
    // XP2 declaration 0x24ac6b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ac6c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ac6d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ac6e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ac6f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ac7a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTechnologyBoost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24acad0
    EffectFactory();
    // XP2 declaration 0x24acbf0
    virtual ~EffectFactory();
    // XP2 declaration 0x24acc10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24acc20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24acc30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24acc40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24acc50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24acd00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260d350
    EffectFactory();
    // XP2 declaration 0x260d470
    virtual ~EffectFactory();
    // XP2 declaration 0x260d490
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260d4a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260d4b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260d4c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260d4d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260d580
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTourismBombConvertCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260d8b0
    EffectFactory();
    // XP2 declaration 0x260d9d0
    virtual ~EffectFactory();
    // XP2 declaration 0x260d9f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260da00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260da10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260da20
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260da30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260dae0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTourismBombDistrict">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260de10
    EffectFactory();
    // XP2 declaration 0x260df30
    virtual ~EffectFactory();
    // XP2 declaration 0x260df50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260df60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260df70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260df80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260df90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260e040
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTourismBombNationalPark">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260e370
    EffectFactory();
    // XP2 declaration 0x260e490
    virtual ~EffectFactory();
    // XP2 declaration 0x260e4b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260e4c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260e4d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260e4e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260e4f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260e5a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTourismBombNaturalWonder">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260e8d0
    EffectFactory();
    // XP2 declaration 0x260e9f0
    virtual ~EffectFactory();
    // XP2 declaration 0x260ea10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260ea20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260ea30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260ea40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260ea50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260eb00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTourismBombRange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260ee30
    EffectFactory();
    // XP2 declaration 0x260ef50
    virtual ~EffectFactory();
    // XP2 declaration 0x260ef70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260ef80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260ef90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260efa0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260efb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260f060
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTourismBombValueImprovement">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260f390
    EffectFactory();
    // XP2 declaration 0x260f4b0
    virtual ~EffectFactory();
    // XP2 declaration 0x260f4d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260f4e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260f4f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260f500
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260f510
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260f5c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTradeRouteCapacity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ad030
    EffectFactory();
    // XP2 declaration 0x24ad150
    virtual ~EffectFactory();
    // XP2 declaration 0x24ad170
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ad180
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ad190
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ad1a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ad1b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ad260
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ad590
    EffectFactory();
    // XP2 declaration 0x24ad6b0
    virtual ~EffectFactory();
    // XP2 declaration 0x24ad6d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ad6e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ad6f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ad700
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ad710
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ad7c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTradeRouteWaterRange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24adaf0
    EffectFactory();
    // XP2 declaration 0x24adc10
    virtual ~EffectFactory();
    // XP2 declaration 0x24adc30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24adc40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24adc50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24adc60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24adc70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24add20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTradeRouteYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ae050
    EffectFactory();
    // XP2 declaration 0x24ae170
    virtual ~EffectFactory();
    // XP2 declaration 0x24ae190
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ae1a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ae1b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ae1c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ae1d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ae280
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTradeRouteYieldChange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25922e0
    EffectFactory();
    // XP2 declaration 0x2592400
    virtual ~EffectFactory();
    // XP2 declaration 0x2592420
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2592430
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2592440
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2592450
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2592460
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2592510
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTradeRouteYieldForDomestic">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ae5f0
    EffectFactory();
    // XP2 declaration 0x24ae710
    virtual ~EffectFactory();
    // XP2 declaration 0x24ae730
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ae740
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ae750
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ae760
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ae770
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ae820
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTradeRouteYieldForInternational">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24aeba0
    EffectFactory();
    // XP2 declaration 0x24aecc0
    virtual ~EffectFactory();
    // XP2 declaration 0x24aece0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24aecf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24aed00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24aed10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24aed20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24aedd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTradeRouteYieldFromOthers">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24af150
    EffectFactory();
    // XP2 declaration 0x24af270
    virtual ~EffectFactory();
    // XP2 declaration 0x24af290
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24af2a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24af2b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24af2c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24af2d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24af380
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24af6f0
    EffectFactory();
    // XP2 declaration 0x24af810
    virtual ~EffectFactory();
    // XP2 declaration 0x24af830
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24af840
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24af850
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24af860
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24af870
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24af920
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2592860
    EffectFactory();
    // XP2 declaration 0x2592980
    virtual ~EffectFactory();
    // XP2 declaration 0x25929a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25929b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25929c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25929d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25929e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2592a90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTradeRouteYieldToOthers">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2592e00
    EffectFactory();
    // XP2 declaration 0x2592f20
    virtual ~EffectFactory();
    // XP2 declaration 0x2592f40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2592f50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2592f60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2592f70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2592f80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2593030
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustTraitAmenity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25933b0
    EffectFactory();
    // XP2 declaration 0x25934d0
    virtual ~EffectFactory();
    // XP2 declaration 0x25934f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2593500
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2593510
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2593520
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2593530
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25935e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitAdvancedCoastalRaid">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260f8f0
    EffectFactory();
    // XP2 declaration 0x260fa10
    virtual ~EffectFactory();
    // XP2 declaration 0x260fa30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260fa40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260fa50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260fa60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260fa70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x260fb20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitAdvancedPillaging">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24afc90
    EffectFactory();
    // XP2 declaration 0x24afdb0
    virtual ~EffectFactory();
    // XP2 declaration 0x24afdd0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24afde0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24afdf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24afe00
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24afe10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24afec0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x260fe50
    EffectFactory();
    // XP2 declaration 0x260ff70
    virtual ~EffectFactory();
    // XP2 declaration 0x260ff90
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x260ffa0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x260ffb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x260ffc0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x260ffd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2610080
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitAntiAirStrength">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26103b0
    EffectFactory();
    // XP2 declaration 0x26104d0
    virtual ~EffectFactory();
    // XP2 declaration 0x26104f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2610500
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2610510
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2610520
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2610530
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26105e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitAttackAndMove">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b01f0
    EffectFactory();
    // XP2 declaration 0x24b0310
    virtual ~EffectFactory();
    // XP2 declaration 0x24b0330
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b0340
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b0350
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b0360
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b0370
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b0420
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitAttackExperienceModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b0750
    EffectFactory();
    // XP2 declaration 0x24b0870
    virtual ~EffectFactory();
    // XP2 declaration 0x24b0890
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b08a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b08b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b08c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b08d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b0980
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitAttackRange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b0cb0
    EffectFactory();
    // XP2 declaration 0x24b0dd0
    virtual ~EffectFactory();
    // XP2 declaration 0x24b0df0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b0e00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b0e10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b0e20
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b0e30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b0ee0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitBarbarianCombat">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b1210
    EffectFactory();
    // XP2 declaration 0x24b1330
    virtual ~EffectFactory();
    // XP2 declaration 0x24b1350
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b1360
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b1370
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b1380
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b1390
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b1440
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitBuildCharges">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b1770
    EffectFactory();
    // XP2 declaration 0x24b1890
    virtual ~EffectFactory();
    // XP2 declaration 0x24b18b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b18c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b18d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b18e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b18f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b19a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitBypassCombatUnit">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b1cd0
    EffectFactory();
    // XP2 declaration 0x24b1df0
    virtual ~EffectFactory();
    // XP2 declaration 0x24b1e10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b1e20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b1e30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b1e40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b1e50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b1f00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitBypassWalls">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b2230
    EffectFactory();
    // XP2 declaration 0x24b2350
    virtual ~EffectFactory();
    // XP2 declaration 0x24b2370
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b2380
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b2390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b23a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b23b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b2460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitBypassWallsPromotionClass">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2610910
    EffectFactory();
    // XP2 declaration 0x2610a30
    virtual ~EffectFactory();
    // XP2 declaration 0x2610a50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2610a60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2610a70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2610a80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2610a90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2610b40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitCannotAttack">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b2790
    EffectFactory();
    // XP2 declaration 0x24b28b0
    virtual ~EffectFactory();
    // XP2 declaration 0x24b28d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b28e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b28f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b2900
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b2910
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b29c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitClearTerrainStartMovement">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b2cf0
    EffectFactory();
    // XP2 declaration 0x24b2e10
    virtual ~EffectFactory();
    // XP2 declaration 0x24b2e30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b2e40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b2e50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b2e60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b2e70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b2f20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitCombatCapture">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b3250
    EffectFactory();
    // XP2 declaration 0x24b3370
    virtual ~EffectFactory();
    // XP2 declaration 0x24b3390
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b33a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b33b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b33c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b33d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b3480
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitCombatStrength">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b37b0
    EffectFactory();
    // XP2 declaration 0x24b38d0
    virtual ~EffectFactory();
    // XP2 declaration 0x24b38f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b3900
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b3910
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b3920
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b3930
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b39e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitCombatStrengthForEra">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b3d10
    EffectFactory();
    // XP2 declaration 0x24b3e30
    virtual ~EffectFactory();
    // XP2 declaration 0x24b3e50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b3e60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b3e70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b3e80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b3e90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b3f40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitCombatUnitCapture">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2593910
    EffectFactory();
    // XP2 declaration 0x2593a30
    virtual ~EffectFactory();
    // XP2 declaration 0x2593a50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2593a60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2593a70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2593a80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2593a90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2593b40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitConvertsBarbarians">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b4270
    EffectFactory();
    // XP2 declaration 0x24b43a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24b43c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b43d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b43e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b43f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b4400
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b44b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitDamage">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b47e0
    EffectFactory();
    // XP2 declaration 0x24b4900
    virtual ~EffectFactory();
    // XP2 declaration 0x24b4920
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b4930
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b4940
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b4950
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b4960
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b4a10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitDiploVizCombatModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2593e90
    EffectFactory();
    // XP2 declaration 0x2593fb0
    virtual ~EffectFactory();
    // XP2 declaration 0x2593fd0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2593fe0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2593ff0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2594000
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2594010
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25940c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitDirectLoyaltyDamage">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25943f0
    EffectFactory();
    // XP2 declaration 0x2594510
    virtual ~EffectFactory();
    // XP2 declaration 0x2594530
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2594540
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2594550
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2594560
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2594570
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2594620
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitDisasterCharges">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2610e70
    EffectFactory();
    // XP2 declaration 0x2610f90
    virtual ~EffectFactory();
    // XP2 declaration 0x2610fb0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2610fc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2610fd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2610fe0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2610ff0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26110a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitDomainProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b4d40
    EffectFactory();
    // XP2 declaration 0x24b4e60
    virtual ~EffectFactory();
    // XP2 declaration 0x24b4e80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b4e90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b4ea0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b4eb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b4ec0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b4f70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitEnableWallAttack">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b52d0
    EffectFactory();
    // XP2 declaration 0x24b53f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24b5410
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b5420
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b5430
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b5440
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b5450
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b5500
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26113d0
    EffectFactory();
    // XP2 declaration 0x26114f0
    virtual ~EffectFactory();
    // XP2 declaration 0x2611510
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2611520
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2611530
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2611540
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2611550
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2611600
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2611930
    EffectFactory();
    // XP2 declaration 0x2611a50
    virtual ~EffectFactory();
    // XP2 declaration 0x2611a70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2611a80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2611a90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2611aa0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2611ab0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2611b60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2611e90
    EffectFactory();
    // XP2 declaration 0x2611fb0
    virtual ~EffectFactory();
    // XP2 declaration 0x2611fd0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2611fe0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2611ff0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2612000
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2612010
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26120c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b5830
    EffectFactory();
    // XP2 declaration 0x24b5950
    virtual ~EffectFactory();
    // XP2 declaration 0x24b5970
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b5980
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b5990
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b59a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b59b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b5a50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b5d80
    EffectFactory();
    // XP2 declaration 0x24b5ea0
    virtual ~EffectFactory();
    // XP2 declaration 0x24b5ec0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b5ed0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b5ee0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b5ef0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b5f00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b5fb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26123f0
    EffectFactory();
    // XP2 declaration 0x2612510
    virtual ~EffectFactory();
    // XP2 declaration 0x2612530
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2612540
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2612550
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2612560
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2612570
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2612620
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitEnterForeignLands">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b62e0
    EffectFactory();
    // XP2 declaration 0x24b6400
    virtual ~EffectFactory();
    // XP2 declaration 0x24b6420
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b6430
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b6440
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b6450
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b6460
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b6510
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitEraStrengthModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b6840
    EffectFactory();
    // XP2 declaration 0x24b6960
    virtual ~EffectFactory();
    // XP2 declaration 0x24b6980
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b6990
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b69a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b69b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b69c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b6a70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitEscortMobility">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b6da0
    EffectFactory();
    // XP2 declaration 0x24b6ec0
    virtual ~EffectFactory();
    // XP2 declaration 0x24b6ee0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b6ef0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b6f00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b6f10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b6f20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b6fd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitEvictPercent">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b7300
    EffectFactory();
    // XP2 declaration 0x24b7420
    virtual ~EffectFactory();
    // XP2 declaration 0x24b7440
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b7450
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b7460
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b7470
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b7480
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b7530
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitExertZoc">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b7860
    EffectFactory();
    // XP2 declaration 0x24b7980
    virtual ~EffectFactory();
    // XP2 declaration 0x24b79a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b79b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b79c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b79d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b79e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b7a90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitExperienceLevel">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b7dc0
    EffectFactory();
    // XP2 declaration 0x24b7ee0
    virtual ~EffectFactory();
    // XP2 declaration 0x24b7f00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b7f10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b7f20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b7f30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b7f40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b7ff0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitExperienceModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b8320
    EffectFactory();
    // XP2 declaration 0x24b8440
    virtual ~EffectFactory();
    // XP2 declaration 0x24b8460
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b8470
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b8480
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b8490
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b84a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b8550
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitExtractSeaArtifacts">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b8880
    EffectFactory();
    // XP2 declaration 0x24b89a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24b89c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b89d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b89e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b89f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b8a00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b8ab0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2594950
    EffectFactory();
    // XP2 declaration 0x2594a70
    virtual ~EffectFactory();
    // XP2 declaration 0x2594a90
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2594aa0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2594ab0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2594ac0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2594ad0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2594b80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2594eb0
    EffectFactory();
    // XP2 declaration 0x2594fd0
    virtual ~EffectFactory();
    // XP2 declaration 0x2594ff0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2595000
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2595010
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2595020
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2595030
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25950e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitFightWhileEmbarked">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2612950
    EffectFactory();
    // XP2 declaration 0x2612a70
    virtual ~EffectFactory();
    // XP2 declaration 0x2612a90
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2612aa0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2612ab0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2612ac0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2612ad0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2612b80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitFlankingBonusModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b8de0
    EffectFactory();
    // XP2 declaration 0x24b8f00
    virtual ~EffectFactory();
    // XP2 declaration 0x24b8f20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b8f30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b8f40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b8f50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b8f60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b9010
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitForceRetreat">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b9340
    EffectFactory();
    // XP2 declaration 0x24b9460
    virtual ~EffectFactory();
    // XP2 declaration 0x24b9480
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b9490
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b94a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b94b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b94c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b9570
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitForeignSpread">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b98a0
    EffectFactory();
    // XP2 declaration 0x24b99c0
    virtual ~EffectFactory();
    // XP2 declaration 0x24b99e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b99f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b9a00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b9a10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b9a20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24b9ad0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24b9e00
    EffectFactory();
    // XP2 declaration 0x24b9f20
    virtual ~EffectFactory();
    // XP2 declaration 0x24b9f40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24b9f50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24b9f60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24b9f70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24b9f80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ba030
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ba360
    EffectFactory();
    // XP2 declaration 0x24ba480
    virtual ~EffectFactory();
    // XP2 declaration 0x24ba4a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ba4b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ba4c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ba4d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ba4e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ba590
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitGrantExperience">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ba8c0
    EffectFactory();
    // XP2 declaration 0x24ba9e0
    virtual ~EffectFactory();
    // XP2 declaration 0x24baa00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24baa10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24baa20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24baa30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24baa40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24baaf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24bae20
    EffectFactory();
    // XP2 declaration 0x24baf40
    virtual ~EffectFactory();
    // XP2 declaration 0x24baf60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24baf70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24baf80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24baf90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24bafa0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24bb050
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24bb380
    EffectFactory();
    // XP2 declaration 0x24bb4a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24bb4c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24bb4d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24bb4e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24bb4f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24bb500
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24bb5b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitGreatPersonCharges">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24bb8e0
    EffectFactory();
    // XP2 declaration 0x24bba00
    virtual ~EffectFactory();
    // XP2 declaration 0x24bba20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24bba30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24bba40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24bba50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24bba60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24bbb10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitHeal">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24bbe40
    EffectFactory();
    // XP2 declaration 0x24bbf60
    virtual ~EffectFactory();
    // XP2 declaration 0x24bbf80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24bbf90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24bbfa0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24bbfb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24bbfc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24bc070
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitHealingModifiers">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24bc3a0
    EffectFactory();
    // XP2 declaration 0x24bc4c0
    virtual ~EffectFactory();
    // XP2 declaration 0x24bc4e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24bc4f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24bc500
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24bc510
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24bc520
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24bc5d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitHealingReligionModifiers">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24bc900
    EffectFactory();
    // XP2 declaration 0x24bca20
    virtual ~EffectFactory();
    // XP2 declaration 0x24bca40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24bca50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24bca60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24bca70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24bca80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24bcb30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitHiddenVisibility">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24bce60
    EffectFactory();
    // XP2 declaration 0x24bcf80
    virtual ~EffectFactory();
    // XP2 declaration 0x24bcfa0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24bcfb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24bcfc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24bcfd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24bcfe0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24bd090
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24bd3c0
    EffectFactory();
    // XP2 declaration 0x24bd4e0
    virtual ~EffectFactory();
    // XP2 declaration 0x24bd500
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24bd510
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24bd520
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24bd530
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24bd540
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24bd5f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitIgnoreCliffWalls">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24bd920
    EffectFactory();
    // XP2 declaration 0x24bda40
    virtual ~EffectFactory();
    // XP2 declaration 0x24bda60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24bda70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24bda80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24bda90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24bdaa0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24bdb50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2612eb0
    EffectFactory();
    // XP2 declaration 0x2612fd0
    virtual ~EffectFactory();
    // XP2 declaration 0x2612ff0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2613000
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2613010
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2613020
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2613030
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26130e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24bde80
    EffectFactory();
    // XP2 declaration 0x24bdfa0
    virtual ~EffectFactory();
    // XP2 declaration 0x24bdfc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24bdfd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24bdfe0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24bdff0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24be000
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24be0b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitIgnoreRivers">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24be3e0
    EffectFactory();
    // XP2 declaration 0x24be500
    virtual ~EffectFactory();
    // XP2 declaration 0x24be520
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24be530
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24be540
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24be550
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24be560
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24be610
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitIgnoreShores">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24be940
    EffectFactory();
    // XP2 declaration 0x24bea60
    virtual ~EffectFactory();
    // XP2 declaration 0x24bea80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24bea90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24beaa0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24beab0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24beac0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24beb70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2613410
    EffectFactory();
    // XP2 declaration 0x2613530
    virtual ~EffectFactory();
    // XP2 declaration 0x2613550
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2613560
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2613570
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2613580
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2613590
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2613640
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitIgnoreTerrainCost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24beea0
    EffectFactory();
    // XP2 declaration 0x24befc0
    virtual ~EffectFactory();
    // XP2 declaration 0x24befe0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24beff0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24bf000
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24bf010
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24bf020
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24bf0d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitIgnoreZoc">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24bf410
    EffectFactory();
    // XP2 declaration 0x24bf530
    virtual ~EffectFactory();
    // XP2 declaration 0x24bf550
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24bf560
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24bf570
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24bf580
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24bf590
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24bf640
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitInitiationYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24bf970
    EffectFactory();
    // XP2 declaration 0x24bfa90
    virtual ~EffectFactory();
    // XP2 declaration 0x24bfab0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24bfac0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24bfad0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24bfae0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24bfaf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24bfba0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitInitiationYieldPopulation">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2613970
    EffectFactory();
    // XP2 declaration 0x2613a90
    virtual ~EffectFactory();
    // XP2 declaration 0x2613ab0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2613ac0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2613ad0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2613ae0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2613af0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2613ba0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitJumpAbility">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2613ed0
    EffectFactory();
    // XP2 declaration 0x2613ff0
    virtual ~EffectFactory();
    // XP2 declaration 0x2614010
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2614020
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2614030
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2614040
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2614050
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2614100
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitLandVictorySpread">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24bfed0
    EffectFactory();
    // XP2 declaration 0x24bfff0
    virtual ~EffectFactory();
    // XP2 declaration 0x24c0010
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c0020
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c0030
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c0040
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c0050
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c0100
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitMaintenanceDiscount">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c0430
    EffectFactory();
    // XP2 declaration 0x24c0550
    virtual ~EffectFactory();
    // XP2 declaration 0x24c0570
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c0580
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c0590
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c05a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c05b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c0660
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitMaxLevel">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c0990
    EffectFactory();
    // XP2 declaration 0x24c0ab0
    virtual ~EffectFactory();
    // XP2 declaration 0x24c0ad0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c0ae0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c0af0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c0b00
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c0b10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c0bc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitMilitaryFormation">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c0ef0
    EffectFactory();
    // XP2 declaration 0x24c1010
    virtual ~EffectFactory();
    // XP2 declaration 0x24c1030
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c1040
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c1050
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c1060
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c1070
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c1120
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c1450
    EffectFactory();
    // XP2 declaration 0x24c1570
    virtual ~EffectFactory();
    // XP2 declaration 0x24c1590
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c15a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c15b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c15c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c15d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c1680
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitMoveAndAttack">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c19b0
    EffectFactory();
    // XP2 declaration 0x24c1ad0
    virtual ~EffectFactory();
    // XP2 declaration 0x24c1af0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c1b00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c1b10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c1b20
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c1b30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c1be0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitMovement">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c1f10
    EffectFactory();
    // XP2 declaration 0x24c2030
    virtual ~EffectFactory();
    // XP2 declaration 0x24c2050
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c2060
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c2070
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c2080
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c2090
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c2140
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitNWDeferredCharges">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c2470
    EffectFactory();
    // XP2 declaration 0x24c2590
    virtual ~EffectFactory();
    // XP2 declaration 0x24c25b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c25c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c25d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c25e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c25f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c26a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitNeighborCombatModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c29d0
    EffectFactory();
    // XP2 declaration 0x24c2af0
    virtual ~EffectFactory();
    // XP2 declaration 0x24c2b10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c2b20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c2b30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c2b40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c2b50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c2c00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitNoForeignSpread">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c2f30
    EffectFactory();
    // XP2 declaration 0x24c3050
    virtual ~EffectFactory();
    // XP2 declaration 0x24c3070
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c3080
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c3090
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c30a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c30b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c3160
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitNoReductionForDamage">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c3490
    EffectFactory();
    // XP2 declaration 0x24c35b0
    virtual ~EffectFactory();
    // XP2 declaration 0x24c35d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c35e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c35f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c3600
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c3610
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c36c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitNumAttacks">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c39f0
    EffectFactory();
    // XP2 declaration 0x24c3b10
    virtual ~EffectFactory();
    // XP2 declaration 0x24c3b30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c3b40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c3b50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c3b60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c3b70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c3c20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitOwner">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c3f50
    EffectFactory();
    // XP2 declaration 0x24c4070
    virtual ~EffectFactory();
    // XP2 declaration 0x24c4090
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c40a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c40b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c40c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c40d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c4180
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitParadropAbility">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2595410
    EffectFactory();
    // XP2 declaration 0x2595530
    virtual ~EffectFactory();
    // XP2 declaration 0x2595550
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2595560
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2595570
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2595580
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2595590
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2595640
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c44b0
    EffectFactory();
    // XP2 declaration 0x24c45d0
    virtual ~EffectFactory();
    // XP2 declaration 0x24c45f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c4600
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c4610
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c4620
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c4630
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c46e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2614430
    EffectFactory();
    // XP2 declaration 0x2614550
    virtual ~EffectFactory();
    // XP2 declaration 0x2614570
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2614580
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2614590
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x26145a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x26145b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2614660
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitPillageDistrictModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2595970
    EffectFactory();
    // XP2 declaration 0x2595a90
    virtual ~EffectFactory();
    // XP2 declaration 0x2595ab0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2595ac0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2595ad0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2595ae0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2595af0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2595ba0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitPillageImprovementModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2595ed0
    EffectFactory();
    // XP2 declaration 0x2595ff0
    virtual ~EffectFactory();
    // XP2 declaration 0x2596010
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2596020
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2596030
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2596040
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2596050
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2596100
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitPlunderYields">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c4a10
    EffectFactory();
    // XP2 declaration 0x24c4b30
    virtual ~EffectFactory();
    // XP2 declaration 0x24c4b50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c4b60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c4b70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c4b80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c4b90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c4c40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitPostCombatHeal">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c4f70
    EffectFactory();
    // XP2 declaration 0x24c5090
    virtual ~EffectFactory();
    // XP2 declaration 0x24c50b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c50c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c50d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c50e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c50f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c51a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitPostCombatYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2614990
    EffectFactory();
    // XP2 declaration 0x2614ab0
    virtual ~EffectFactory();
    // XP2 declaration 0x2614ad0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2614ae0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2614af0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2614b00
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2614b10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2614bc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitPostTourismBombLoyalty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2614f10
    EffectFactory();
    // XP2 declaration 0x2615030
    virtual ~EffectFactory();
    // XP2 declaration 0x2615050
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2615060
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2615070
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2615080
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2615090
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2615140
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c54d0
    EffectFactory();
    // XP2 declaration 0x24c55f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24c5610
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c5620
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c5630
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c5640
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c5650
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c5700
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitPromoteNoFinishMoves">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c5ac0
    EffectFactory();
    // XP2 declaration 0x24c5be0
    virtual ~EffectFactory();
    // XP2 declaration 0x24c5c00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c5c10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c5c20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c5c30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c5c40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c5cf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitProperty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c6020
    EffectFactory();
    // XP2 declaration 0x24c6140
    virtual ~EffectFactory();
    // XP2 declaration 0x24c6160
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c6170
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c6180
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c6190
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c61a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c6250
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitPurchaseCost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c6580
    EffectFactory();
    // XP2 declaration 0x24c66a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24c66c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c66d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c66e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c66f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c6700
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c67b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitRaiding">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c6b80
    EffectFactory();
    // XP2 declaration 0x24c6ca0
    virtual ~EffectFactory();
    // XP2 declaration 0x24c6cc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c6cd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c6ce0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c6cf0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c6d00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c6db0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitRelicUponDeath">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c70e0
    EffectFactory();
    // XP2 declaration 0x24c7200
    virtual ~EffectFactory();
    // XP2 declaration 0x24c7220
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c7230
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c7240
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c7250
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c7260
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c7310
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitSeaMovement">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c7640
    EffectFactory();
    // XP2 declaration 0x24c7760
    virtual ~EffectFactory();
    // XP2 declaration 0x24c7780
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c7790
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c77a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c77b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c77c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c7870
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitSeeHidden">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c7ba0
    EffectFactory();
    // XP2 declaration 0x24c7cc0
    virtual ~EffectFactory();
    // XP2 declaration 0x24c7ce0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c7cf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c7d00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c7d10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c7d20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c7dd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitSeeThroughFeatures">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c8100
    EffectFactory();
    // XP2 declaration 0x24c8220
    virtual ~EffectFactory();
    // XP2 declaration 0x24c8240
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c8250
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c8260
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c8270
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c8280
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c8330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitSeeThroughTerrain">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c8660
    EffectFactory();
    // XP2 declaration 0x24c8780
    virtual ~EffectFactory();
    // XP2 declaration 0x24c87a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c87b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c87c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c87d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c87e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c8890
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitSight">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c8bc0
    EffectFactory();
    // XP2 declaration 0x24c8ce0
    virtual ~EffectFactory();
    // XP2 declaration 0x24c8d00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c8d10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c8d20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c8d30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c8d40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c8df0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitSpreadCharges">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c9120
    EffectFactory();
    // XP2 declaration 0x24c9240
    virtual ~EffectFactory();
    // XP2 declaration 0x24c9260
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c9270
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c9280
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c9290
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c92a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c9350
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2596430
    EffectFactory();
    // XP2 declaration 0x2596550
    virtual ~EffectFactory();
    // XP2 declaration 0x2596570
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2596580
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2596590
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25965a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25965b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2596660
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c9680
    EffectFactory();
    // XP2 declaration 0x24c97a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24c97c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c97d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c97e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c97f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c9800
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c98b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitSupportBonusModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24c9be0
    EffectFactory();
    // XP2 declaration 0x24c9d00
    virtual ~EffectFactory();
    // XP2 declaration 0x24c9d20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24c9d30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24c9d40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24c9d50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24c9d60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24c9e10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitTagEraProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ca140
    EffectFactory();
    // XP2 declaration 0x24ca260
    virtual ~EffectFactory();
    // XP2 declaration 0x24ca280
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ca290
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ca2a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ca2b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ca2c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ca370
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ca6d0
    EffectFactory();
    // XP2 declaration 0x24ca7f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24ca810
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ca820
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ca830
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ca840
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ca850
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ca900
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitUpgradeGoodyHut">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24cac30
    EffectFactory();
    // XP2 declaration 0x24cad50
    virtual ~EffectFactory();
    // XP2 declaration 0x24cad70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24cad80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24cad90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24cada0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24cadb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24cae60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitValidTerrain">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25969c0
    EffectFactory();
    // XP2 declaration 0x2596ae0
    virtual ~EffectFactory();
    // XP2 declaration 0x2596b00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2596b10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2596b20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2596b30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2596b40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2596bf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitWMDProtection">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24cb190
    EffectFactory();
    // XP2 declaration 0x24cb2b0
    virtual ~EffectFactory();
    // XP2 declaration 0x24cb2d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24cb2e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24cb2f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24cb300
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24cb310
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24cb3c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitWaterProtection">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24cb6f0
    EffectFactory();
    // XP2 declaration 0x24cb810
    virtual ~EffectFactory();
    // XP2 declaration 0x24cb830
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24cb840
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24cb850
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24cb860
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24cb870
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24cb920
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2615470
    EffectFactory();
    // XP2 declaration 0x2615590
    virtual ~EffectFactory();
    // XP2 declaration 0x26155b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x26155c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x26155d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x26155e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x26155f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26156a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustValidFeaturesDistricts">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24cbc50
    EffectFactory();
    // XP2 declaration 0x24cbd70
    virtual ~EffectFactory();
    // XP2 declaration 0x24cbd90
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24cbda0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24cbdb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24cbdc0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24cbdd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24cbe80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustValidFeaturesWonders">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24cc1b0
    EffectFactory();
    // XP2 declaration 0x24cc2d0
    virtual ~EffectFactory();
    // XP2 declaration 0x24cc2f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24cc300
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24cc310
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24cc320
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24cc330
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24cc3e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustWMDMaintenanceModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2596f20
    EffectFactory();
    // XP2 declaration 0x2597040
    virtual ~EffectFactory();
    // XP2 declaration 0x2597060
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2597070
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2597080
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2597090
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25970a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2597150
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustWarWeariness">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24cc710
    EffectFactory();
    // XP2 declaration 0x24cc830
    virtual ~EffectFactory();
    // XP2 declaration 0x24cc850
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24cc860
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24cc870
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24cc880
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24cc890
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24cc940
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustWaterHousing">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ccc70
    EffectFactory();
    // XP2 declaration 0x24ccd90
    virtual ~EffectFactory();
    // XP2 declaration 0x24ccdb0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ccdc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ccdd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ccde0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ccdf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ccea0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26159d0
    EffectFactory();
    // XP2 declaration 0x2615af0
    virtual ~EffectFactory();
    // XP2 declaration 0x2615b10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2615b20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2615b30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2615b40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2615b50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2615c00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustWonderEraProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24cd1d0
    EffectFactory();
    // XP2 declaration 0x24cd2f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24cd310
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24cd320
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24cd330
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24cd340
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24cd350
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24cd400
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustWonderProduction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24cd730
    EffectFactory();
    // XP2 declaration 0x24cd850
    virtual ~EffectFactory();
    // XP2 declaration 0x24cd870
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24cd880
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24cd890
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24cd8a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24cd8b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24cd960
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustWonderYieldChange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24cdc90
    EffectFactory();
    // XP2 declaration 0x24cddb0
    virtual ~EffectFactory();
    // XP2 declaration 0x24cddd0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24cdde0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24cddf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24cde00
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24cde10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24cdec0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustYieldByNumberOfResources">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ce1f0
    EffectFactory();
    // XP2 declaration 0x24ce310
    virtual ~EffectFactory();
    // XP2 declaration 0x24ce330
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ce340
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ce350
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ce360
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ce370
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ce420
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdjustYieldPerTourismBomb">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2615f30
    EffectFactory();
    // XP2 declaration 0x2616050
    virtual ~EffectFactory();
    // XP2 declaration 0x2616070
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2616080
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2616090
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x26160a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x26160b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2616160
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AdoptAllyFoundedReligions">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ce750
    EffectFactory();
    // XP2 declaration 0x24ce870
    virtual ~EffectFactory();
    // XP2 declaration 0x24ce890
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ce8a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ce8b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ce8c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ce8d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ce980
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AllDistrictsCultureBomb">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2616490
    EffectFactory();
    // XP2 declaration 0x26165b0
    virtual ~EffectFactory();
    // XP2 declaration 0x26165d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x26165e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x26165f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2616600
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2616610
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26166b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AllianceGrantSharedVis">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2597480
    EffectFactory();
    // XP2 declaration 0x25975a0
    virtual ~EffectFactory();
    // XP2 declaration 0x25975c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25975d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25975e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25975f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2597600
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25976a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AlliancePlayerCultureSharingWithAlly">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2597a00
    EffectFactory();
    // XP2 declaration 0x2597b20
    virtual ~EffectFactory();
    // XP2 declaration 0x2597b40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2597b50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2597b60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2597b70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2597b80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2597c30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2597f60
    EffectFactory();
    // XP2 declaration 0x2598080
    virtual ~EffectFactory();
    // XP2 declaration 0x25980a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25980b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25980c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25980d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25980e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2598190
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2599a40
    EffectFactory();
    // XP2 declaration 0x2599b60
    virtual ~EffectFactory();
    // XP2 declaration 0x2599b80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2599b90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2599ba0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2599bb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2599bc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2599c70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AlliancePlayerReligiousPressure">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25984c0
    EffectFactory();
    // XP2 declaration 0x25985e0
    virtual ~EffectFactory();
    // XP2 declaration 0x2598600
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2598610
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2598620
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2598630
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2598640
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25986f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AlliancePlayerResearchAgreement">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2598a20
    EffectFactory();
    // XP2 declaration 0x2598b40
    virtual ~EffectFactory();
    // XP2 declaration 0x2598b60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2598b70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2598b80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2598b90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2598ba0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2598c50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AlliancePlayerScienceForAllyTechs">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2598f80
    EffectFactory();
    // XP2 declaration 0x25990a0
    virtual ~EffectFactory();
    // XP2 declaration 0x25990c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25990d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25990e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25990f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2599100
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25991b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AlliancePlayerTourismSharingWithAlly">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25994e0
    EffectFactory();
    // XP2 declaration 0x2599600
    virtual ~EffectFactory();
    // XP2 declaration 0x2599620
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2599630
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2599640
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2599650
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2599660
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2599710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AlliancePlayersShareSuzerain">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2599fa0
    EffectFactory();
    // XP2 declaration 0x259a0c0
    virtual ~EffectFactory();
    // XP2 declaration 0x259a0e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259a0f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259a100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259a110
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259a120
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259a1c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AssignCityProperty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24cecb0
    EffectFactory();
    // XP2 declaration 0x24cedd0
    virtual ~EffectFactory();
    // XP2 declaration 0x24cedf0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24cee00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24cee10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24cee20
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24cee30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ceee0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AssignDistrictProperty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24cf230
    EffectFactory();
    // XP2 declaration 0x24cf350
    virtual ~EffectFactory();
    // XP2 declaration 0x24cf370
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24cf380
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24cf390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24cf3a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24cf3b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24cf460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AssignGameProperty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24cf7b0
    EffectFactory();
    // XP2 declaration 0x24cf8d0
    virtual ~EffectFactory();
    // XP2 declaration 0x24cf8f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24cf900
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24cf910
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24cf920
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24cf930
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24cf9e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AssignPlayerProperty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24cfd30
    EffectFactory();
    // XP2 declaration 0x24cfe50
    virtual ~EffectFactory();
    // XP2 declaration 0x24cfe70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24cfe80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24cfe90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24cfea0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24cfeb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24cff60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AssignUnitProperty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d02b0
    EffectFactory();
    // XP2 declaration 0x24d03d0
    virtual ~EffectFactory();
    // XP2 declaration 0x24d03f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d0400
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d0410
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d0420
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d0430
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d04e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AttachModifierEffect">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d0830
    EffectFactory();
    // XP2 declaration 0x24d0950
    virtual ~EffectFactory();
    // XP2 declaration 0x24d0970
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d0980
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d0990
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d09a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d09b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d0a60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AttachModifierIfPromotionClassMatches">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26169e0
    EffectFactory();
    // XP2 declaration 0x2616b00
    virtual ~EffectFactory();
    // XP2 declaration 0x2616b20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2616b30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2616b40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2616b50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2616b60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2616c10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AttachModifierPlotUnitsEffect">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259aab0
    EffectFactory();
    // XP2 declaration 0x259abd0
    virtual ~EffectFactory();
    // XP2 declaration 0x259abf0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259ac00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259ac10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259ac20
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259ac30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259ace0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AttachModifierToAdjacentPlotUnits">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259a500
    EffectFactory();
    // XP2 declaration 0x259a620
    virtual ~EffectFactory();
    // XP2 declaration 0x259a640
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259a650
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259a660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259a670
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259a680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259a730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AttachModifierToMinorCivBonusType">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2616f60
    EffectFactory();
    // XP2 declaration 0x2617080
    virtual ~EffectFactory();
    // XP2 declaration 0x26170a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x26170b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x26170c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x26170d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x26170e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2617190
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AttachModifierToPlayerType">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26174e0
    EffectFactory();
    // XP2 declaration 0x2617600
    virtual ~EffectFactory();
    // XP2 declaration 0x2617620
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2617630
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2617640
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2617650
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2617660
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2617710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::AttachUnitModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259b060
    EffectFactory();
    // XP2 declaration 0x259b180
    virtual ~EffectFactory();
    // XP2 declaration 0x259b1a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259b1b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259b1c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259b1d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259b1e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259b290
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::BecomeCitySuzerain">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d1040
    EffectFactory();
    // XP2 declaration 0x24d1160
    virtual ~EffectFactory();
    // XP2 declaration 0x24d1180
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d1190
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d11a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d11b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d11c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d1270
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::ChangeUnitOperationAvailable">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2617a60
    EffectFactory();
    // XP2 declaration 0x2617b80
    virtual ~EffectFactory();
    // XP2 declaration 0x2617ba0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2617bb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2617bc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2617bd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2617be0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2617c90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::CityAdjustBuildingFeatureYieldChange">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d15c0
    EffectFactory();
    // XP2 declaration 0x24d16e0
    virtual ~EffectFactory();
    // XP2 declaration 0x24d1700
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d1710
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d1720
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d1730
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d1740
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d17f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::CityGrantHero">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d1b20
    EffectFactory();
    // XP2 declaration 0x24d1c40
    virtual ~EffectFactory();
    // XP2 declaration 0x24d1c60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d1c70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d1c80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d1c90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d1ca0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d1d50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::CityGrantRandomResourceProduct">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d2080
    EffectFactory();
    // XP2 declaration 0x24d21a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24d21c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d21d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d21e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d21f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d2200
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d22b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::CityLevyUnitsInTerritory">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d25e0
    EffectFactory();
    // XP2 declaration 0x24d2700
    virtual ~EffectFactory();
    // XP2 declaration 0x24d2720
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d2730
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d2740
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d2750
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d2760
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d2810
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::CityRecommissionReactor">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2617fc0
    EffectFactory();
    // XP2 declaration 0x26180e0
    virtual ~EffectFactory();
    // XP2 declaration 0x2618100
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2618110
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2618120
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2618130
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2618140
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26181d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::CityRemoveOtherReligions">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d2f10
    EffectFactory();
    // XP2 declaration 0x24d3030
    virtual ~EffectFactory();
    // XP2 declaration 0x24d3050
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d3060
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d3070
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d3080
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d3090
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d3140
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaAmbiorixArmy">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d4010
    EffectFactory();
    // XP2 declaration 0x24d4130
    virtual ~EffectFactory();
    // XP2 declaration 0x24d4150
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d4160
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d4170
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d4180
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d4190
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d4240
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaAngevinEmpire">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2618ae0
    EffectFactory();
    // XP2 declaration 0x2618c00
    virtual ~EffectFactory();
    // XP2 declaration 0x2618c20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2618c30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2618c40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2618c50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2618c60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2618d10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaArchipelagicState">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d45e0
    EffectFactory();
    // XP2 declaration 0x24d4700
    virtual ~EffectFactory();
    // XP2 declaration 0x24d4720
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d4730
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d4740
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d4750
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d4760
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d4810
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaAyyubidDynasty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d4bc0
    EffectFactory();
    // XP2 declaration 0x24d4ce0
    virtual ~EffectFactory();
    // XP2 declaration 0x24d4d00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d4d10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d4d20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d4d30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d4d40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d4df0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaBlackQueen">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d5190
    EffectFactory();
    // XP2 declaration 0x24d52b0
    virtual ~EffectFactory();
    // XP2 declaration 0x24d52d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d52e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d52f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d5300
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d5310
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d53c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaBullMoose">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d3470
    EffectFactory();
    // XP2 declaration 0x24d3590
    virtual ~EffectFactory();
    // XP2 declaration 0x24d35b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d35c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d35d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d35e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d35f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d36a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaBushido">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d5760
    EffectFactory();
    // XP2 declaration 0x24d5880
    virtual ~EffectFactory();
    // XP2 declaration 0x24d58a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d58b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d58c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d58d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d58e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d5990
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26190b0
    EffectFactory();
    // XP2 declaration 0x26191d0
    virtual ~EffectFactory();
    // XP2 declaration 0x26191f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2619200
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2619210
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2619220
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2619230
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26192e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaEndToSuffering">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d5d30
    EffectFactory();
    // XP2 declaration 0x24d5e50
    virtual ~EffectFactory();
    // XP2 declaration 0x24d5e70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d5e80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d5e90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d5ea0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d5eb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d5f60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaEnvironment">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d6300
    EffectFactory();
    // XP2 declaration 0x24d6420
    virtual ~EffectFactory();
    // XP2 declaration 0x24d6440
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d6450
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d6460
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d6470
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d6480
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d6530
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaEthiopianHighlands">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d3a40
    EffectFactory();
    // XP2 declaration 0x24d3b60
    virtual ~EffectFactory();
    // XP2 declaration 0x24d3b80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d3b90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d3ba0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d3bb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d3bc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d3c70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaExploitative">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d68d0
    EffectFactory();
    // XP2 declaration 0x24d69f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24d6a10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d6a20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d6a30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d6a40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d6a50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d6b00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaFlatEarther">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2619680
    EffectFactory();
    // XP2 declaration 0x26197a0
    virtual ~EffectFactory();
    // XP2 declaration 0x26197c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x26197d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x26197e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x26197f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2619800
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26198b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaHammurabiDistricts">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d6ea0
    EffectFactory();
    // XP2 declaration 0x24d6fc0
    virtual ~EffectFactory();
    // XP2 declaration 0x24d6fe0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d6ff0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d7000
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d7010
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d7020
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d70d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaHornChestLoins">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259bbc0
    EffectFactory();
    // XP2 declaration 0x259bce0
    virtual ~EffectFactory();
    // XP2 declaration 0x259bd00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259bd10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259bd20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259bd30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259bd40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259bdf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaHorseLord">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2619c50
    EffectFactory();
    // XP2 declaration 0x2619d70
    virtual ~EffectFactory();
    // XP2 declaration 0x2619d90
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2619da0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2619db0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2619dc0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2619dd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2619e80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaKaitiakitanga">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261a220
    EffectFactory();
    // XP2 declaration 0x261a340
    virtual ~EffectFactory();
    // XP2 declaration 0x261a360
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261a370
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261a380
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261a390
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261a3a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261a450
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaKublaiPax">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d7470
    EffectFactory();
    // XP2 declaration 0x24d7590
    virtual ~EffectFactory();
    // XP2 declaration 0x24d75b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d75c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d75d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d75e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d75f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d76a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaLastVikingKing">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d7a40
    EffectFactory();
    // XP2 declaration 0x24d7b60
    virtual ~EffectFactory();
    // XP2 declaration 0x24d7b80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d7b90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d7ba0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d7bb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d7bc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d7c70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaLawgiver">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261a7f0
    EffectFactory();
    // XP2 declaration 0x261a910
    virtual ~EffectFactory();
    // XP2 declaration 0x261a930
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261a940
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261a950
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261a960
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261a970
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261aa20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaLordMines">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d8010
    EffectFactory();
    // XP2 declaration 0x24d8130
    virtual ~EffectFactory();
    // XP2 declaration 0x24d8150
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d8160
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d8170
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d8180
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d8190
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d8240
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaMagnificences">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d85e0
    EffectFactory();
    // XP2 declaration 0x24d8700
    virtual ~EffectFactory();
    // XP2 declaration 0x24d8720
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d8730
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d8740
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d8750
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d8760
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d8810
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaOpportunist">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d8ba0
    EffectFactory();
    // XP2 declaration 0x24d8cc0
    virtual ~EffectFactory();
    // XP2 declaration 0x24d8ce0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d8cf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d8d00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d8d10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d8d20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d8dd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaOptimusPrinceps">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d9170
    EffectFactory();
    // XP2 declaration 0x24d9290
    virtual ~EffectFactory();
    // XP2 declaration 0x24d92b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d92c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d92d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d92e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d92f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d93a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaParanoid">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d9740
    EffectFactory();
    // XP2 declaration 0x24d9860
    virtual ~EffectFactory();
    // XP2 declaration 0x24d9880
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d9890
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d98a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d98b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d98c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d9970
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaPatronArts">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261adc0
    EffectFactory();
    // XP2 declaration 0x261aee0
    virtual ~EffectFactory();
    // XP2 declaration 0x261af00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261af10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261af20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261af30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261af40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261aff0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24d9d10
    EffectFactory();
    // XP2 declaration 0x24d9e30
    virtual ~EffectFactory();
    // XP2 declaration 0x24d9e50
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24d9e60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24d9e70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24d9e80
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24d9e90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24d9f40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaQueenNile">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24da2d0
    EffectFactory();
    // XP2 declaration 0x24da3f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24da410
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24da420
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24da430
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24da440
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24da450
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24da500
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaRavenBanner">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261b390
    EffectFactory();
    // XP2 declaration 0x261b4b0
    virtual ~EffectFactory();
    // XP2 declaration 0x261b4d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261b4e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261b4f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261b500
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261b510
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261b5c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaShortLifeGlory">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259c190
    EffectFactory();
    // XP2 declaration 0x259c2b0
    virtual ~EffectFactory();
    // XP2 declaration 0x259c2d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259c2e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259c2f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259c300
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259c310
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259c3c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaSimonBolivar">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2618500
    EffectFactory();
    // XP2 declaration 0x2618620
    virtual ~EffectFactory();
    // XP2 declaration 0x2618640
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2618650
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2618660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2618670
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2618680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2618730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaTrieuDefender">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24da8a0
    EffectFactory();
    // XP2 declaration 0x24da9c0
    virtual ~EffectFactory();
    // XP2 declaration 0x24da9e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24da9f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24daa00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24daa10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24daa20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24daad0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaTurtler">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261b960
    EffectFactory();
    // XP2 declaration 0x261ba80
    virtual ~EffectFactory();
    // XP2 declaration 0x261baa0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261bab0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261bac0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261bad0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261bae0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261bb90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24dae70
    EffectFactory();
    // XP2 declaration 0x24daf90
    virtual ~EffectFactory();
    // XP2 declaration 0x24dafb0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24dafc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24dafd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24dafe0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24daff0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24db0a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyAgendaZealot">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24db4e0
    EffectFactory();
    // XP2 declaration 0x24db600
    virtual ~EffectFactory();
    // XP2 declaration 0x24db620
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24db630
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24db640
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24db650
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24db660
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24db710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyArchaeology">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24dbaa0
    EffectFactory();
    // XP2 declaration 0x24dbbc0
    virtual ~EffectFactory();
    // XP2 declaration 0x24dbbe0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24dbbf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24dbc00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24dbc10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24dbc20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24dbcd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyBrokenPledge">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259c760
    EffectFactory();
    // XP2 declaration 0x259c880
    virtual ~EffectFactory();
    // XP2 declaration 0x259c8a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259c8b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259c8c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259c8d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259c8e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259c990
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyBrokenPromise">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24dc060
    EffectFactory();
    // XP2 declaration 0x24dc180
    virtual ~EffectFactory();
    // XP2 declaration 0x24dc1a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24dc1b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24dc1c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24dc1d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24dc1e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24dc290
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyConvertCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24dc620
    EffectFactory();
    // XP2 declaration 0x24dc740
    virtual ~EffectFactory();
    // XP2 declaration 0x24dc760
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24dc770
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24dc780
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24dc790
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24dc7a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24dc850
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyCulturalId">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259b5f0
    EffectFactory();
    // XP2 declaration 0x259b710
    virtual ~EffectFactory();
    // XP2 declaration 0x259b730
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259b740
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259b750
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259b760
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259b770
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259b820
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyEspionage">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24dcbe0
    EffectFactory();
    // XP2 declaration 0x24dcd00
    virtual ~EffectFactory();
    // XP2 declaration 0x24dcd20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24dcd30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24dcd40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24dcd50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24dcd60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24dce10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyForceIncursion">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24dd1a0
    EffectFactory();
    // XP2 declaration 0x24dd2c0
    virtual ~EffectFactory();
    // XP2 declaration 0x24dd2e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24dd2f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24dd300
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24dd310
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24dd320
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24dd3d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyGovernments">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24dd770
    EffectFactory();
    // XP2 declaration 0x24dd890
    virtual ~EffectFactory();
    // XP2 declaration 0x24dd8b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24dd8c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24dd8d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24dd8e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24dd8f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24dd9a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyKeptPledge">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259cd20
    EffectFactory();
    // XP2 declaration 0x259ce40
    virtual ~EffectFactory();
    // XP2 declaration 0x259ce60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259ce70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259ce80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259ce90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259cea0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259cf50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyKeptPromise">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ddd40
    EffectFactory();
    // XP2 declaration 0x24dde60
    virtual ~EffectFactory();
    // XP2 declaration 0x24dde80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24dde90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ddea0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ddeb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ddec0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ddf70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyNewWarmonger">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261bf20
    EffectFactory();
    // XP2 declaration 0x261c040
    virtual ~EffectFactory();
    // XP2 declaration 0x261c060
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261c070
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261c080
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261c090
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261c0a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261c150
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyNoPledge">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259d2e0
    EffectFactory();
    // XP2 declaration 0x259d400
    virtual ~EffectFactory();
    // XP2 declaration 0x259d420
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259d430
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259d440
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259d450
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259d460
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259d510
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyNoPromise">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24de300
    EffectFactory();
    // XP2 declaration 0x24de420
    virtual ~EffectFactory();
    // XP2 declaration 0x24de440
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24de450
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24de460
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24de470
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24de480
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24de530
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyOneSidedTrades">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24de8c0
    EffectFactory();
    // XP2 declaration 0x24de9e0
    virtual ~EffectFactory();
    // XP2 declaration 0x24dea00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24dea10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24dea20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24dea30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24dea40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24deaf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyRandomEffect">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259d8a0
    EffectFactory();
    // XP2 declaration 0x259d9c0
    virtual ~EffectFactory();
    // XP2 declaration 0x259d9e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259d9f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259da00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259da10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259da20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259dad0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacySettledCities">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24dee80
    EffectFactory();
    // XP2 declaration 0x24defa0
    virtual ~EffectFactory();
    // XP2 declaration 0x24defc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24defd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24defe0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24deff0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24df000
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24df0b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacySimpleEffect">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24df450
    EffectFactory();
    // XP2 declaration 0x24df570
    virtual ~EffectFactory();
    // XP2 declaration 0x24df590
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24df5a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24df5b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24df5c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24df5d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24df680
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyTension">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261c4e0
    EffectFactory();
    // XP2 declaration 0x261c600
    virtual ~EffectFactory();
    // XP2 declaration 0x261c620
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261c630
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261c640
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261c650
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261c660
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261c710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyThirdPartyEffects">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24df9d0
    EffectFactory();
    // XP2 declaration 0x24dfaf0
    virtual ~EffectFactory();
    // XP2 declaration 0x24dfb10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24dfb20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24dfb30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24dfb40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24dfb50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24dfc00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyThirdPartyWarmonger">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261cab0
    EffectFactory();
    // XP2 declaration 0x261cbd0
    virtual ~EffectFactory();
    // XP2 declaration 0x261cbf0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261cc00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261cc10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261cc20
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261cc30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261cce0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DiplomacyTradeRelations">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259de60
    EffectFactory();
    // XP2 declaration 0x259df80
    virtual ~EffectFactory();
    // XP2 declaration 0x259dfa0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259dfb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259dfc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259dfd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259dfe0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259e090
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DisableGrievanceDecay">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261d070
    EffectFactory();
    // XP2 declaration 0x261d190
    virtual ~EffectFactory();
    // XP2 declaration 0x261d1b0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261d1c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261d1d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261d1e0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261d1f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261d2a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DistrictAdjacency">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259e430
    EffectFactory();
    // XP2 declaration 0x259e550
    virtual ~EffectFactory();
    // XP2 declaration 0x259e570
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259e580
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259e590
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259e5a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259e5b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259e660
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::DoNothing">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x243f7d0
    EffectFactory();
    // XP2 declaration 0x243fa90
    virtual ~EffectFactory();
    // XP2 declaration 0x243fab0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x243fac0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x243fad0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x243fae0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x243faf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x243fb80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::EnableBuildingFaithPurchase">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24dffa0
    EffectFactory();
    // XP2 declaration 0x24e00c0
    virtual ~EffectFactory();
    // XP2 declaration 0x24e00e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e00f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e0100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e0110
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e0120
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e01d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::EnableSpecificBuildingFaithPurchase">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e0500
    EffectFactory();
    // XP2 declaration 0x24e0620
    virtual ~EffectFactory();
    // XP2 declaration 0x24e0640
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e0650
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e0660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e0670
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e0680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e0730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::EnableUnitFaithPurchase">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e0a60
    EffectFactory();
    // XP2 declaration 0x24e0b80
    virtual ~EffectFactory();
    // XP2 declaration 0x24e0ba0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e0bb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e0bc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e0bd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e0be0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e0c90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::ExploreEntireMap">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e0fd0
    EffectFactory();
    // XP2 declaration 0x24e10f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24e1110
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e1120
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e1130
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e1140
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e1150
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e11e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::FeatureAdjacency">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259e9f0
    EffectFactory();
    // XP2 declaration 0x259eb10
    virtual ~EffectFactory();
    // XP2 declaration 0x259eb30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259eb40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259eb50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259eb60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259eb70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259ec20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261d5d0
    EffectFactory();
    // XP2 declaration 0x261d6f0
    virtual ~EffectFactory();
    // XP2 declaration 0x261d710
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261d720
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261d730
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261d740
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261d750
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261d800
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GoldenAgeTradeRouteCapacity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261db30
    EffectFactory();
    // XP2 declaration 0x261dc50
    virtual ~EffectFactory();
    // XP2 declaration 0x261dc70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261dc80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261dc90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261dca0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261dcb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261dd60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259efc0
    EffectFactory();
    // XP2 declaration 0x259f0e0
    virtual ~EffectFactory();
    // XP2 declaration 0x259f100
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259f110
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259f120
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259f130
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259f140
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259f1d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261e090
    EffectFactory();
    // XP2 declaration 0x261e1b0
    virtual ~EffectFactory();
    // XP2 declaration 0x261e1d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261e1e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261e1f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261e200
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261e210
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261e2a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GovernorAdjustCityTokensGranted">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259f500
    EffectFactory();
    // XP2 declaration 0x259f620
    virtual ~EffectFactory();
    // XP2 declaration 0x259f640
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259f650
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259f660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259f670
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259f680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259f730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259fa60
    EffectFactory();
    // XP2 declaration 0x259fb80
    virtual ~EffectFactory();
    // XP2 declaration 0x259fba0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x259fbb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x259fbc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x259fbd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x259fbe0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x259fc90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GovernorAdjustIdentityPerTitle">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x259ffc0
    EffectFactory();
    // XP2 declaration 0x25a00e0
    virtual ~EffectFactory();
    // XP2 declaration 0x25a0100
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25a0110
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a0120
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a0130
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25a0140
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25a01f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantAbility">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e1510
    EffectFactory();
    // XP2 declaration 0x24e1630
    virtual ~EffectFactory();
    // XP2 declaration 0x24e1650
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e1660
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e1670
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e1680
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e1690
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e1740
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantAirSlots">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e1a70
    EffectFactory();
    // XP2 declaration 0x24e1b90
    virtual ~EffectFactory();
    // XP2 declaration 0x24e1bb0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e1bc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e1bd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e1be0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e1bf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e1ca0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantAllTechnologyBoostByEra">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e1fd0
    EffectFactory();
    // XP2 declaration 0x24e20f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24e2110
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e2120
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e2130
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e2140
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e2150
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e2200
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantBoostWithGreatPerson">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25a0520
    EffectFactory();
    // XP2 declaration 0x25a0640
    virtual ~EffectFactory();
    // XP2 declaration 0x25a0660
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25a0670
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a0680
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a0690
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25a06a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25a0750
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantCityLoyalty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25a0a80
    EffectFactory();
    // XP2 declaration 0x25a0ba0
    virtual ~EffectFactory();
    // XP2 declaration 0x25a0bc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25a0bd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a0be0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a0bf0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25a0c00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25a0cb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e2530
    EffectFactory();
    // XP2 declaration 0x24e2650
    virtual ~EffectFactory();
    // XP2 declaration 0x24e2670
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e2680
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e2690
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e26a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e26b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e2760
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantCityRoadToCapital">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e2a90
    EffectFactory();
    // XP2 declaration 0x24e2bb0
    virtual ~EffectFactory();
    // XP2 declaration 0x24e2bd0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e2be0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e2bf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e2c00
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e2c10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e2ca0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantCityTradingPost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e2fd0
    EffectFactory();
    // XP2 declaration 0x24e30f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24e3110
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e3120
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e3130
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e3140
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e3150
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e31e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantCityYieldBuildingCreated">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e3510
    EffectFactory();
    // XP2 declaration 0x24e3630
    virtual ~EffectFactory();
    // XP2 declaration 0x24e3650
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e3660
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e3670
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e3680
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e3690
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e3740
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantCityYieldUnitCreated">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e3a70
    EffectFactory();
    // XP2 declaration 0x24e3b90
    virtual ~EffectFactory();
    // XP2 declaration 0x24e3bb0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e3bc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e3bd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e3be0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e3bf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e3ca0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantCombatAdjacency">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e3fd0
    EffectFactory();
    // XP2 declaration 0x24e40f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24e4110
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e4120
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e4130
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e4140
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e4150
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e4200
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantFreeBuilding">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e4530
    EffectFactory();
    // XP2 declaration 0x24e4650
    virtual ~EffectFactory();
    // XP2 declaration 0x24e4670
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e4680
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e4690
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e46a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e46b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e4760
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantFreeBuildingIgnore">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e4a90
    EffectFactory();
    // XP2 declaration 0x24e4bb0
    virtual ~EffectFactory();
    // XP2 declaration 0x24e4bd0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e4be0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e4bf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e4c00
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e4c10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e4cc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantFreeCheapestBuilding">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e4ff0
    EffectFactory();
    // XP2 declaration 0x24e5110
    virtual ~EffectFactory();
    // XP2 declaration 0x24e5130
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e5140
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e5150
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e5160
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e5170
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e5220
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantFreeEnvoysHere">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e5640
    EffectFactory();
    // XP2 declaration 0x24e5760
    virtual ~EffectFactory();
    // XP2 declaration 0x24e5780
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e5790
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e57a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e57b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e57c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e5870
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantFreeGreatPersonClassInCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e5ba0
    EffectFactory();
    // XP2 declaration 0x24e5cc0
    virtual ~EffectFactory();
    // XP2 declaration 0x24e5ce0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e5cf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e5d00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e5d10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e5d20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e5dd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantFreeResourceExtracted">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261e5d0
    EffectFactory();
    // XP2 declaration 0x261e6f0
    virtual ~EffectFactory();
    // XP2 declaration 0x261e710
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261e720
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261e730
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261e740
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261e750
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261e800
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantFreeResourceFromUnitPlot">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e6100
    EffectFactory();
    // XP2 declaration 0x24e6220
    virtual ~EffectFactory();
    // XP2 declaration 0x24e6240
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e6250
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e6260
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e6270
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e6280
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e6330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantFreeResourceInCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e6660
    EffectFactory();
    // XP2 declaration 0x24e6780
    virtual ~EffectFactory();
    // XP2 declaration 0x24e67a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e67b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e67c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e67d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e67e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e6890
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantFreeResourceVisibility">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e6bc0
    EffectFactory();
    // XP2 declaration 0x24e6ce0
    virtual ~EffectFactory();
    // XP2 declaration 0x24e6d00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e6d10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e6d20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e6d30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e6d40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e6df0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantFreeUnitByClass">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e7120
    EffectFactory();
    // XP2 declaration 0x24e7240
    virtual ~EffectFactory();
    // XP2 declaration 0x24e7260
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e7270
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e7280
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e7290
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e72a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e7350
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantFreeUnitByDomain">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e7680
    EffectFactory();
    // XP2 declaration 0x24e77a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24e77c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e77d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e77e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e77f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e7800
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e78b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantFreeUnitInCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e7d20
    EffectFactory();
    // XP2 declaration 0x24e7e40
    virtual ~EffectFactory();
    // XP2 declaration 0x24e7e60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e7e70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e7e80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e7e90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e7ea0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e7f50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantFreeUnitOnPlot">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e8280
    EffectFactory();
    // XP2 declaration 0x24e83a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24e83c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e83d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e83e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e83f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e8400
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e84b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantHealAfterAction">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e87e0
    EffectFactory();
    // XP2 declaration 0x24e8900
    virtual ~EffectFactory();
    // XP2 declaration 0x24e8920
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e8930
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e8940
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e8950
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e8960
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e89f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantImprovementAdjacentYields">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25a1020
    EffectFactory();
    // XP2 declaration 0x25a1140
    virtual ~EffectFactory();
    // XP2 declaration 0x25a1160
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25a1170
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a1180
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a1190
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25a11a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25a1250
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantInfluenceToken">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e8d20
    EffectFactory();
    // XP2 declaration 0x24e8e40
    virtual ~EffectFactory();
    // XP2 declaration 0x24e8e60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e8e70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e8e80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e8e90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e8ea0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e8f50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantInfluenceTokenLevyMilitary">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261eb30
    EffectFactory();
    // XP2 declaration 0x261ec50
    virtual ~EffectFactory();
    // XP2 declaration 0x261ec70
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261ec80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261ec90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261eca0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261ecb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261ed60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantPlayerFaithFromHarvest">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e9280
    EffectFactory();
    // XP2 declaration 0x24e93a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24e93c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e93d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e93e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e93f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e9400
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e94b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantPlayerFaithFromRemoveFeature">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e97e0
    EffectFactory();
    // XP2 declaration 0x24e9900
    virtual ~EffectFactory();
    // XP2 declaration 0x24e9920
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e9930
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e9940
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e9950
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e9960
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e9a10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantPlayerFreeResourceExtracted">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261f090
    EffectFactory();
    // XP2 declaration 0x261f1b0
    virtual ~EffectFactory();
    // XP2 declaration 0x261f1d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261f1e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261f1f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261f200
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261f210
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261f2c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantPlayerRandomCivic">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24e9d40
    EffectFactory();
    // XP2 declaration 0x24e9e60
    virtual ~EffectFactory();
    // XP2 declaration 0x24e9e80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24e9e90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24e9ea0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24e9eb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24e9ec0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24e9f70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantPlayerRandomTechnology">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ea2a0
    EffectFactory();
    // XP2 declaration 0x24ea3c0
    virtual ~EffectFactory();
    // XP2 declaration 0x24ea3e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ea3f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ea400
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ea410
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ea420
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ea4d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ea800
    EffectFactory();
    // XP2 declaration 0x24ea920
    virtual ~EffectFactory();
    // XP2 declaration 0x24ea940
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ea950
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ea960
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ea970
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ea980
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24eaa30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ead60
    EffectFactory();
    // XP2 declaration 0x24eae80
    virtual ~EffectFactory();
    // XP2 declaration 0x24eaea0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24eaeb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24eaec0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24eaed0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24eaee0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24eaf90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantPlayerSpecificTechnology">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24eb2e0
    EffectFactory();
    // XP2 declaration 0x24eb400
    virtual ~EffectFactory();
    // XP2 declaration 0x24eb420
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24eb430
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24eb440
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24eb450
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24eb460
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24eb510
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantPlayerYieldUnitCost">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24eb840
    EffectFactory();
    // XP2 declaration 0x24eb960
    virtual ~EffectFactory();
    // XP2 declaration 0x24eb980
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24eb990
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24eb9a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24eb9b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24eb9c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24eba70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantPlot">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ebda0
    EffectFactory();
    // XP2 declaration 0x24ebec0
    virtual ~EffectFactory();
    // XP2 declaration 0x24ebee0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ebef0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ebf00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ebf10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ebf20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ebfb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantProductionInCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ec2e0
    EffectFactory();
    // XP2 declaration 0x24ec400
    virtual ~EffectFactory();
    // XP2 declaration 0x24ec420
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ec430
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ec440
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ec450
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ec460
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ec510
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantPromotion">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ec840
    EffectFactory();
    // XP2 declaration 0x24ec960
    virtual ~EffectFactory();
    // XP2 declaration 0x24ec980
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ec990
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ec9a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ec9b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ec9c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24eca70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantRandomCivicBoostByEra">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ecfd0
    EffectFactory();
    // XP2 declaration 0x24ed0f0
    virtual ~EffectFactory();
    // XP2 declaration 0x24ed110
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ed120
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ed130
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ed140
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ed150
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ed200
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantRandomCivicBoostsOnNewEra">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ed530
    EffectFactory();
    // XP2 declaration 0x24ed650
    virtual ~EffectFactory();
    // XP2 declaration 0x24ed670
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ed680
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ed690
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ed6a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ed6b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ed760
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantRandomTechnologyBoostByEra">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24eda90
    EffectFactory();
    // XP2 declaration 0x24edbb0
    virtual ~EffectFactory();
    // XP2 declaration 0x24edbd0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24edbe0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24edbf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24edc00
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24edc10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24edcc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24edff0
    EffectFactory();
    // XP2 declaration 0x24ee110
    virtual ~EffectFactory();
    // XP2 declaration 0x24ee130
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ee140
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ee150
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ee160
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ee170
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ee220
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantRelic">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ee550
    EffectFactory();
    // XP2 declaration 0x24ee670
    virtual ~EffectFactory();
    // XP2 declaration 0x24ee690
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ee6a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ee6b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ee6c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ee6d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ee780
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25a1580
    EffectFactory();
    // XP2 declaration 0x25a16a0
    virtual ~EffectFactory();
    // XP2 declaration 0x25a16c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25a16d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a16e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a16f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25a1700
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25a17b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantRouteInRadius">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261f5f0
    EffectFactory();
    // XP2 declaration 0x261f710
    virtual ~EffectFactory();
    // XP2 declaration 0x261f730
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261f740
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261f750
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261f760
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261f770
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261f820
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantSpy">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24eeab0
    EffectFactory();
    // XP2 declaration 0x24eebd0
    virtual ~EffectFactory();
    // XP2 declaration 0x24eebf0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24eec00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24eec10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24eec20
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24eec30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24eece0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantStrengthPerAdjacentUnitType">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ef010
    EffectFactory();
    // XP2 declaration 0x24ef130
    virtual ~EffectFactory();
    // XP2 declaration 0x24ef150
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ef160
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ef170
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ef180
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ef190
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ef240
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantTourismPerExcessLuxuries">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24ef5a0
    EffectFactory();
    // XP2 declaration 0x24ef6c0
    virtual ~EffectFactory();
    // XP2 declaration 0x24ef6e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24ef6f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ef700
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ef710
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24ef720
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24ef7d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantUnitByClassAndApplyAbility">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24efb00
    EffectFactory();
    // XP2 declaration 0x24efc20
    virtual ~EffectFactory();
    // XP2 declaration 0x24efc40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24efc50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24efc60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24efc70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24efc80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24efd30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantUnitFeatureYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f0080
    EffectFactory();
    // XP2 declaration 0x24f01a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24f01c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f01d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f01e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f01f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f0200
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f02b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantUnitInEachDistrict">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f05e0
    EffectFactory();
    // XP2 declaration 0x24f0700
    virtual ~EffectFactory();
    // XP2 declaration 0x24f0720
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f0730
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f0740
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f0750
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f0760
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f0810
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantUnitNaturalWonderYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f0b40
    EffectFactory();
    // XP2 declaration 0x24f0c60
    virtual ~EffectFactory();
    // XP2 declaration 0x24f0c80
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f0c90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f0ca0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f0cb0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f0cc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f0d70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantUnitTerrainYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f10a0
    EffectFactory();
    // XP2 declaration 0x24f11c0
    virtual ~EffectFactory();
    // XP2 declaration 0x24f11e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f11f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f1200
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f1210
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f1220
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f12d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f1600
    EffectFactory();
    // XP2 declaration 0x24f1720
    virtual ~EffectFactory();
    // XP2 declaration 0x24f1740
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f1750
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f1760
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f1770
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f1780
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f1830
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantUnitWithExperience">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f1b60
    EffectFactory();
    // XP2 declaration 0x24f1c80
    virtual ~EffectFactory();
    // XP2 declaration 0x24f1ca0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f1cb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f1cc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f1cd0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f1ce0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f1d90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f20c0
    EffectFactory();
    // XP2 declaration 0x24f21e0
    virtual ~EffectFactory();
    // XP2 declaration 0x24f2200
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f2210
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f2220
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f2230
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f2240
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f22f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f2620
    EffectFactory();
    // XP2 declaration 0x24f2740
    virtual ~EffectFactory();
    // XP2 declaration 0x24f2760
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f2770
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f2780
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f2790
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f27a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f2850
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantYieldPerExcessLuxuries">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f2bd0
    EffectFactory();
    // XP2 declaration 0x24f2cf0
    virtual ~EffectFactory();
    // XP2 declaration 0x24f2d10
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f2d20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f2d30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f2d40
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f2d50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f2e00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantYieldPerFeatureTypeInCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f3130
    EffectFactory();
    // XP2 declaration 0x24f3250
    virtual ~EffectFactory();
    // XP2 declaration 0x24f3270
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f3280
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f3290
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f32a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f32b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f3360
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantYieldPerGreatWorkInCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f3690
    EffectFactory();
    // XP2 declaration 0x24f37b0
    virtual ~EffectFactory();
    // XP2 declaration 0x24f37d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f37e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f37f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f3800
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f3810
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f38c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::GrantYieldPerResourceTypeInCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f3bf0
    EffectFactory();
    // XP2 declaration 0x24f3d10
    virtual ~EffectFactory();
    // XP2 declaration 0x24f3d30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f3d40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f3d50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f3d60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f3d70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f3e20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::ImprovementAdjacency">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f4150
    EffectFactory();
    // XP2 declaration 0x24f4270
    virtual ~EffectFactory();
    // XP2 declaration 0x24f4290
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f42a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f42b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f42c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f42d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f4380
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::KillEmergencyTargetSpyInCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25a1ae0
    EffectFactory();
    // XP2 declaration 0x25a1c00
    virtual ~EffectFactory();
    // XP2 declaration 0x25a1c20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25a1c30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a1c40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a1c50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25a1c60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25a1d00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::MapRemoveCliffsInDirection">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f4720
    EffectFactory();
    // XP2 declaration 0x24f4840
    virtual ~EffectFactory();
    // XP2 declaration 0x24f4860
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f4870
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f4880
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f4890
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f48a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f4950
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::NaturalWonderRelic">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f4c80
    EffectFactory();
    // XP2 declaration 0x24f4da0
    virtual ~EffectFactory();
    // XP2 declaration 0x24f4dc0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f4dd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f4de0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f4df0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f4e00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f4eb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::NoCultureBorderExpansion">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x261fce0
    EffectFactory();
    // XP2 declaration 0x261fe00
    virtual ~EffectFactory();
    // XP2 declaration 0x261fe20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x261fe30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x261fe40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x261fe50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x261fe60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x261ff00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f51e0
    EffectFactory();
    // XP2 declaration 0x24f5300
    virtual ~EffectFactory();
    // XP2 declaration 0x24f5320
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f5330
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f5340
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f5350
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f5360
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f5410
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerAdjustFavorFromDelegations">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2620230
    EffectFactory();
    // XP2 declaration 0x2620350
    virtual ~EffectFactory();
    // XP2 declaration 0x2620370
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2620380
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2620390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x26203a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x26203b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2620460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerAdjustFavorFromEmbassies">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2620790
    EffectFactory();
    // XP2 declaration 0x26208b0
    virtual ~EffectFactory();
    // XP2 declaration 0x26208d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x26208e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x26208f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2620900
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2620910
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26209c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f5740
    EffectFactory();
    // XP2 declaration 0x24f5860
    virtual ~EffectFactory();
    // XP2 declaration 0x24f5880
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f5890
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f58a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f58b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f58c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f5970
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f5ca0
    EffectFactory();
    // XP2 declaration 0x24f5dc0
    virtual ~EffectFactory();
    // XP2 declaration 0x24f5de0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f5df0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f5e00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f5e10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f5e20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f5ec0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f61f0
    EffectFactory();
    // XP2 declaration 0x24f6310
    virtual ~EffectFactory();
    // XP2 declaration 0x24f6330
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f6340
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f6350
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f6360
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f6370
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f6420
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f6750
    EffectFactory();
    // XP2 declaration 0x24f6870
    virtual ~EffectFactory();
    // XP2 declaration 0x24f6890
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f68a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f68b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f68c0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f68d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f6970
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f6ca0
    EffectFactory();
    // XP2 declaration 0x24f6dc0
    virtual ~EffectFactory();
    // XP2 declaration 0x24f6de0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f6df0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f6e00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f6e10
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f6e20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f6ed0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerAdjustYieldFromDelegations">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f7200
    EffectFactory();
    // XP2 declaration 0x24f7320
    virtual ~EffectFactory();
    // XP2 declaration 0x24f7340
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f7350
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f7360
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f7370
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f7380
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f7430
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerAdjustYieldFromEmbassies">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f7760
    EffectFactory();
    // XP2 declaration 0x24f7880
    virtual ~EffectFactory();
    // XP2 declaration 0x24f78a0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f78b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f78c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f78d0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f78e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f7990
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerDiscoverHero">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f7cc0
    EffectFactory();
    // XP2 declaration 0x24f7de0
    virtual ~EffectFactory();
    // XP2 declaration 0x24f7e00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f7e10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f7e20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f7e30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f7e40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f7ef0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f8220
    EffectFactory();
    // XP2 declaration 0x24f8340
    virtual ~EffectFactory();
    // XP2 declaration 0x24f8360
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f8370
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f8380
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f8390
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f83a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f8450
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerDistrictCreateUnit">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f8780
    EffectFactory();
    // XP2 declaration 0x24f88a0
    virtual ~EffectFactory();
    // XP2 declaration 0x24f88c0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f88d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f88e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f88f0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f8900
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f89b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerDistrictCreateYield">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f8ce0
    EffectFactory();
    // XP2 declaration 0x24f8e00
    virtual ~EffectFactory();
    // XP2 declaration 0x24f8e20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f8e30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f8e40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f8e50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f8e60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f8f10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x2620cf0
    EffectFactory();
    // XP2 declaration 0x2620e10
    virtual ~EffectFactory();
    // XP2 declaration 0x2620e30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2620e40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2620e50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2620e60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2620e70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2620f20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerUnitBuildDisabled">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25a2040
    EffectFactory();
    // XP2 declaration 0x25a2160
    virtual ~EffectFactory();
    // XP2 declaration 0x25a2180
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25a2190
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a21a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a21b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25a21c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25a2270
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f9230
    EffectFactory();
    // XP2 declaration 0x24f9350
    virtual ~EffectFactory();
    // XP2 declaration 0x24f9370
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f9380
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f9390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f93a0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f93b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f9460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::PurchaseProductionInCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f9790
    EffectFactory();
    // XP2 declaration 0x24f98b0
    virtual ~EffectFactory();
    // XP2 declaration 0x24f98d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f98e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f98f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f9900
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f9910
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f99b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::ReplaceGovernmentSlotType">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25a25a0
    EffectFactory();
    // XP2 declaration 0x25a26c0
    virtual ~EffectFactory();
    // XP2 declaration 0x25a26e0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25a26f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a2700
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a2710
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25a2720
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25a27d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::RestoreUnitMovement">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24f9ce0
    EffectFactory();
    // XP2 declaration 0x24f9e00
    virtual ~EffectFactory();
    // XP2 declaration 0x24f9e20
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24f9e30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24f9e40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24f9e50
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24f9e60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24f9f10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::RiverAdjacency">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25a2b00
    EffectFactory();
    // XP2 declaration 0x25a2c20
    virtual ~EffectFactory();
    // XP2 declaration 0x25a2c40
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25a2c50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a2c60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a2c70
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25a2c80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25a2d30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::StealPopOnPlotToCreateUnit">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24fa240
    EffectFactory();
    // XP2 declaration 0x24fa360
    virtual ~EffectFactory();
    // XP2 declaration 0x24fa380
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24fa390
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24fa3a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24fa3b0
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24fa3c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24fa470
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::TerrainAdjacency">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25a30c0
    EffectFactory();
    // XP2 declaration 0x25a31e0
    virtual ~EffectFactory();
    // XP2 declaration 0x25a3200
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25a3210
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a3220
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a3230
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25a3240
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25a32f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::TradeRouteCancel">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25a3690
    EffectFactory();
    // XP2 declaration 0x25a37b0
    virtual ~EffectFactory();
    // XP2 declaration 0x25a37d0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25a37e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a37f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a3800
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25a3810
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25a38a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::TradeRouteDisable">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x26212b0
    EffectFactory();
    // XP2 declaration 0x26213d0
    virtual ~EffectFactory();
    // XP2 declaration 0x26213f0
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x2621400
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2621410
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2621420
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x2621430
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x26214e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::TreatCapitalAsHolyCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24fa8c0
    EffectFactory();
    // XP2 declaration 0x24fa9e0
    virtual ~EffectFactory();
    // XP2 declaration 0x24faa00
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24faa10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24faa20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24faa30
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24faa40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24faaf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::TreatHolySiteAsHolyCity">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x25a3bf0
    EffectFactory();
    // XP2 declaration 0x25a3d10
    virtual ~EffectFactory();
    // XP2 declaration 0x25a3d30
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x25a3d40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a3d50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a3d60
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x25a3d70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x25a3e20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::TriggerGameMechanic">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24fae20
    EffectFactory();
    // XP2 declaration 0x24faf40
    virtual ~EffectFactory();
    // XP2 declaration 0x24faf60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24faf70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24faf80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24faf90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24fafa0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24fb050
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::UnitTeleport">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24fb3e0
    EffectFactory();
    // XP2 declaration 0x24fb500
    virtual ~EffectFactory();
    // XP2 declaration 0x24fb520
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24fb530
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24fb540
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24fb550
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24fb560
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24fb610
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

template<> class EffectFactory<xp2::Type<"GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier">> : public GameEffects::IModifierEffectFactory {
public:
    // XP2 declaration 0x24fbb20
    EffectFactory();
    // XP2 declaration 0x24fbc40
    virtual ~EffectFactory();
    // XP2 declaration 0x24fbc60
    virtual GameEffects::EffectTypeId GetTypeId() const;
    // XP2 declaration 0x24fbc70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24fbc80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24fbc90
    virtual bool GetSupportsRemove() const;
    // XP2 declaration 0x24fbca0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24fbd50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);
private:
    GameEffects::EffectTypeId m_TypeId;  // 0x8
};

} // namespace xp2::GameEffects::Factories
