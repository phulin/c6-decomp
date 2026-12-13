#pragma once

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AllianceGrantSharedVis> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AllianceGrantSharedVis */
public:
    // XP2 declaration 0x2597480
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis> &&);
    // XP2 declaration 0x25975a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25975c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25975d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25975e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25975f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2597600
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25976a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AlliancePlayerCultureSharingWithAlly */
public:
    // XP2 declaration 0x2597a00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> &&);
    // XP2 declaration 0x2597b20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2597b40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2597b50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2597b60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2597b70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2597b80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2597c30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary */
public:
    // XP2 declaration 0x2597f60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> &&);
    // XP2 declaration 0x2598080
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25980a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25980b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25980c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25980d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25980e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2598190
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion */
public:
    // XP2 declaration 0x2599a40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> &&);
    // XP2 declaration 0x2599b60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2599b80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2599b90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2599ba0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2599bb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2599bc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2599c70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AlliancePlayerReligiousPressure */
public:
    // XP2 declaration 0x25984c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure> &&);
    // XP2 declaration 0x25985e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2598600
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2598610
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2598620
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2598630
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2598640
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25986f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AlliancePlayerResearchAgreement */
public:
    // XP2 declaration 0x2598a20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement> &&);
    // XP2 declaration 0x2598b40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2598b60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2598b70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2598b80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2598b90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2598ba0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2598c50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AlliancePlayerScienceForAllyTechs */
public:
    // XP2 declaration 0x2598f80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> &&);
    // XP2 declaration 0x25990a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25990c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25990d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25990e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25990f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2599100
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25991b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AlliancePlayerTourismSharingWithAlly */
public:
    // XP2 declaration 0x25994e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> &&);
    // XP2 declaration 0x2599600
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2599620
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2599630
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2599640
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2599650
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2599660
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2599710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AlliancePlayersShareSuzerain */
public:
    // XP2 declaration 0x2599fa0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain> &&);
    // XP2 declaration 0x259a0c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259a0e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259a0f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259a100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259a110
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259a120
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259a1c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantPlayerYieldUnitCost */
public:
    // XP2 declaration 0x24eb840
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost> &&);
    // XP2 declaration 0x24eb960
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24eb980
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24eb990
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24eb9a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24eb9b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24eb9c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24eba70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantPlot> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantPlot */
public:
    // XP2 declaration 0x24ebda0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot> &&);
    // XP2 declaration 0x24ebec0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ebee0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ebef0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ebf00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ebf10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ebf20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ebfb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantProductionInCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantProductionInCity */
public:
    // XP2 declaration 0x24ec2e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity> &&);
    // XP2 declaration 0x24ec400
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ec420
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ec430
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ec440
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ec450
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ec460
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ec510
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantPromotion> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantPromotion */
public:
    // XP2 declaration 0x24ec840
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion> &&);
    // XP2 declaration 0x24ec960
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ec980
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ec990
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ec9a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ec9b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ec9c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24eca70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantRandomCivicBoostByEra */
public:
    // XP2 declaration 0x24ecfd0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra> &&);
    // XP2 declaration 0x24ed0f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ed110
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ed120
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ed130
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ed140
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ed150
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ed200
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantRandomCivicBoostsOnNewEra */
public:
    // XP2 declaration 0x24ed530
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> &&);
    // XP2 declaration 0x24ed650
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ed670
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ed680
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ed690
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ed6a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ed6b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ed760
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantRandomTechnologyBoostByEra */
public:
    // XP2 declaration 0x24eda90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra> &&);
    // XP2 declaration 0x24edbb0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24edbd0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24edbe0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24edbf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24edc00
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24edc10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24edcc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra */
public:
    // XP2 declaration 0x24edff0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> &&);
    // XP2 declaration 0x24ee110
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ee130
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ee140
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ee150
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ee160
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ee170
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ee220
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantRelic> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantRelic */
public:
    // XP2 declaration 0x24ee550
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic> &&);
    // XP2 declaration 0x24ee670
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ee690
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ee6a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ee6b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ee6c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ee6d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ee780
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers */
public:
    // XP2 declaration 0x25a1580
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> &&);
    // XP2 declaration 0x25a16a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25a16c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25a16d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25a16e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25a16f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25a1700
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25a17b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantRouteInRadius> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantRouteInRadius */
public:
    // XP2 declaration 0x261f5f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius> &&);
    // XP2 declaration 0x261f710
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261f730
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261f740
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261f750
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261f760
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261f770
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261f820
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantSpy> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantSpy */
public:
    // XP2 declaration 0x24eeab0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy> &&);
    // XP2 declaration 0x24eebd0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24eebf0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24eec00
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24eec10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24eec20
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24eec30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24eece0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantStrengthPerAdjacentUnitType */
public:
    // XP2 declaration 0x24ef010
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> &&);
    // XP2 declaration 0x24ef130
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ef150
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ef160
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ef170
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ef180
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ef190
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ef240
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantTourismPerExcessLuxuries */
public:
    // XP2 declaration 0x24ef5a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries> &&);
    // XP2 declaration 0x24ef6c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ef6e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ef6f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ef700
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ef710
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ef720
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ef7d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantUnitByClassAndApplyAbility */
public:
    // XP2 declaration 0x24efb00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility> &&);
    // XP2 declaration 0x24efc20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24efc40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24efc50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24efc60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24efc70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24efc80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24efd30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantUnitFeatureYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantUnitFeatureYield */
public:
    // XP2 declaration 0x24f0080
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield> &&);
    // XP2 declaration 0x24f01a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f01c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f01d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f01e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f01f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f0200
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f02b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantUnitInEachDistrict */
public:
    // XP2 declaration 0x24f05e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict> &&);
    // XP2 declaration 0x24f0700
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f0720
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f0730
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f0740
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f0750
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f0760
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f0810
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantUnitNaturalWonderYield */
public:
    // XP2 declaration 0x24f0b40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield> &&);
    // XP2 declaration 0x24f0c60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f0c80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f0c90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f0ca0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f0cb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f0cc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f0d70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantUnitTerrainYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantUnitTerrainYield */
public:
    // XP2 declaration 0x24f10a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield> &&);
    // XP2 declaration 0x24f11c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f11e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f11f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f1200
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f1210
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f1220
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f12d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices */
public:
    // XP2 declaration 0x24f1600
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> &&);
    // XP2 declaration 0x24f1720
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f1740
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f1750
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f1760
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f1770
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f1780
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f1830
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantUnitWithExperience> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantUnitWithExperience */
public:
    // XP2 declaration 0x24f1b60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience> &&);
    // XP2 declaration 0x24f1c80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f1ca0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f1cb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f1cc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f1cd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f1ce0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f1d90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantYield */
public:
    // XP2 declaration 0x24f20c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield> &&);
    // XP2 declaration 0x24f21e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f2200
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f2210
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f2220
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f2230
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f2240
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f22f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate */
public:
    // XP2 declaration 0x24f2620
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> &&);
    // XP2 declaration 0x24f2740
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f2760
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f2770
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f2780
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f2790
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f27a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f2850
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantYieldPerExcessLuxuries */
public:
    // XP2 declaration 0x24f2bd0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries> &&);
    // XP2 declaration 0x24f2cf0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f2d10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f2d20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f2d30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f2d40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f2d50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f2e00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantYieldPerFeatureTypeInCity */
public:
    // XP2 declaration 0x24f3130
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> &&);
    // XP2 declaration 0x24f3250
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f3270
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f3280
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f3290
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f32a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f32b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f3360
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantYieldPerGreatWorkInCity */
public:
    // XP2 declaration 0x24f3690
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity> &&);
    // XP2 declaration 0x24f37b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f37d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f37e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f37f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f3800
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f3810
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f38c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantYieldPerResourceTypeInCity */
public:
    // XP2 declaration 0x24f3bf0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity> &&);
    // XP2 declaration 0x24f3d10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f3d30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f3d40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f3d50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f3d60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f3d70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f3e20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::ImprovementAdjacency> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::ImprovementAdjacency */
public:
    // XP2 declaration 0x24f4150
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency> &&);
    // XP2 declaration 0x24f4270
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f4290
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f42a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f42b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f42c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f42d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f4380
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::KillEmergencyTargetSpyInCity */
public:
    // XP2 declaration 0x25a1ae0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity> &&);
    // XP2 declaration 0x25a1c00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25a1c20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25a1c30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25a1c40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25a1c50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25a1c60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25a1d00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::MapRemoveCliffsInDirection */
public:
    // XP2 declaration 0x24f4720
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection> &&);
    // XP2 declaration 0x24f4840
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f4860
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f4870
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f4880
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f4890
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f48a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f4950
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::NaturalWonderRelic> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::NaturalWonderRelic */
public:
    // XP2 declaration 0x24f4c80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic> &&);
    // XP2 declaration 0x24f4da0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f4dc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f4dd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f4de0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f4df0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f4e00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f4eb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::NoCultureBorderExpansion> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::NoCultureBorderExpansion */
public:
    // XP2 declaration 0x261fce0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion> &&);
    // XP2 declaration 0x261fe00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261fe20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261fe30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261fe40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261fe50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261fe60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261ff00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty */
public:
    // XP2 declaration 0x24f51e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> &&);
    // XP2 declaration 0x24f5300
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f5320
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f5330
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f5340
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f5350
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f5360
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f5410
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerAdjustFavorFromDelegations */
public:
    // XP2 declaration 0x2620230
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations> &&);
    // XP2 declaration 0x2620350
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2620370
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2620380
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2620390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x26203a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x26203b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2620460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerAdjustFavorFromEmbassies */
public:
    // XP2 declaration 0x2620790
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> &&);
    // XP2 declaration 0x26208b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26208d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x26208e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x26208f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2620900
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2620910
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26209c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts */
public:
    // XP2 declaration 0x24f5740
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> &&);
    // XP2 declaration 0x24f5860
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f5880
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f5890
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f58a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f58b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f58c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f5970
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed */
public:
    // XP2 declaration 0x24f5ca0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> &&);
    // XP2 declaration 0x24f5dc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f5de0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f5df0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f5e00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f5e10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f5e20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f5ec0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept */
public:
    // XP2 declaration 0x24f61f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> &&);
    // XP2 declaration 0x24f6310
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f6330
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f6340
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f6350
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f6360
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f6370
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f6420
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity */
public:
    // XP2 declaration 0x24f6750
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> &&);
    // XP2 declaration 0x24f6870
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f6890
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f68a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f68b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f68c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f68d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f6970
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys */
public:
    // XP2 declaration 0x24f6ca0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> &&);
    // XP2 declaration 0x24f6dc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f6de0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f6df0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f6e00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f6e10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f6e20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f6ed0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerAdjustYieldFromDelegations */
public:
    // XP2 declaration 0x24f7200
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations> &&);
    // XP2 declaration 0x24f7320
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f7340
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f7350
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f7360
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f7370
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f7380
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f7430
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerAdjustYieldFromEmbassies */
public:
    // XP2 declaration 0x24f7760
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> &&);
    // XP2 declaration 0x24f7880
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f78a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f78b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f78c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f78d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f78e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f7990
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerDiscoverHero> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerDiscoverHero */
public:
    // XP2 declaration 0x24f7cc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero> &&);
    // XP2 declaration 0x24f7de0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f7e00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f7e10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f7e20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f7e30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f7e40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f7ef0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass */
public:
    // XP2 declaration 0x24f8220
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> &&);
    // XP2 declaration 0x24f8340
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f8360
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f8370
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f8380
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f8390
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f83a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f8450
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerDistrictCreateUnit */
public:
    // XP2 declaration 0x24f8780
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit> &&);
    // XP2 declaration 0x24f88a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f88c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f88d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f88e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f88f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f8900
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f89b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerDistrictCreateYield */
public:
    // XP2 declaration 0x24f8ce0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield> &&);
    // XP2 declaration 0x24f8e00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f8e20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f8e30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f8e40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f8e50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f8e60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f8f10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType */
public:
    // XP2 declaration 0x2620cf0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> &&);
    // XP2 declaration 0x2620e10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2620e30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2620e40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2620e50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2620e60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2620e70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2620f20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerUnitBuildDisabled */
public:
    // XP2 declaration 0x25a2040
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled> &&);
    // XP2 declaration 0x25a2160
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25a2180
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25a2190
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25a21a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25a21b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25a21c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25a2270
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion */
public:
    // XP2 declaration 0x24f9230
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> &&);
    // XP2 declaration 0x24f9350
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f9370
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f9380
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f9390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f93a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f93b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f9460
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::PurchaseProductionInCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::PurchaseProductionInCity */
public:
    // XP2 declaration 0x24f9790
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity> &&);
    // XP2 declaration 0x24f98b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f98d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f98e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f98f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f9900
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f9910
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f99b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::ReplaceGovernmentSlotType */
public:
    // XP2 declaration 0x25a25a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType> &&);
    // XP2 declaration 0x25a26c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25a26e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25a26f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25a2700
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25a2710
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25a2720
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25a27d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::RestoreUnitMovement> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::RestoreUnitMovement */
public:
    // XP2 declaration 0x24f9ce0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement> &&);
    // XP2 declaration 0x24f9e00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24f9e20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24f9e30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24f9e40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24f9e50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24f9e60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24f9f10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::RiverAdjacency> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::RiverAdjacency */
public:
    // XP2 declaration 0x25a2b00
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency> &&);
    // XP2 declaration 0x25a2c20
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25a2c40
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25a2c50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25a2c60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25a2c70
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25a2c80
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25a2d30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::StealPopOnPlotToCreateUnit */
public:
    // XP2 declaration 0x24fa240
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit> &&);
    // XP2 declaration 0x24fa360
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24fa380
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24fa390
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24fa3a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24fa3b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24fa3c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24fa470
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::TerrainAdjacency> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::TerrainAdjacency */
public:
    // XP2 declaration 0x25a30c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency> &&);
    // XP2 declaration 0x25a31e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25a3200
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25a3210
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25a3220
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25a3230
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25a3240
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25a32f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::TradeRouteCancel> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::TradeRouteCancel */
public:
    // XP2 declaration 0x25a3690
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel> &&);
    // XP2 declaration 0x25a37b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25a37d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25a37e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25a37f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25a3800
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25a3810
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25a38a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::TradeRouteDisable> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::TradeRouteDisable */
public:
    // XP2 declaration 0x26212b0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable> &&);
    // XP2 declaration 0x26213d0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26213f0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2621400
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2621410
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2621420
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2621430
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26214e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::TreatCapitalAsHolyCity */
public:
    // XP2 declaration 0x24fa8c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity> &&);
    // XP2 declaration 0x24fa9e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24faa00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24faa10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24faa20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24faa30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24faa40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24faaf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::TreatHolySiteAsHolyCity */
public:
    // XP2 declaration 0x25a3bf0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity> &&);
    // XP2 declaration 0x25a3d10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25a3d30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25a3d40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25a3d50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25a3d60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25a3d70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25a3e20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::TriggerGameMechanic> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::TriggerGameMechanic */
public:
    // XP2 declaration 0x24fae20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic> &&);
    // XP2 declaration 0x24faf40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24faf60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24faf70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24faf80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24faf90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24fafa0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24fb050
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::UnitTeleport> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::UnitTeleport */
public:
    // XP2 declaration 0x24fb3e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport> &&);
    // XP2 declaration 0x24fb500
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24fb520
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24fb530
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24fb540
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24fb550
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24fb560
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24fb610
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier */
public:
    // XP2 declaration 0x24fbb20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> &&);
    // XP2 declaration 0x24fbc40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24fbc60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24fbc70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24fbc80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24fbc90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24fbca0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24fbd50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold
