#pragma once

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::AllDistrictsCultureBomb */
public:
    // XP2 declaration 0x2616490
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb> &&);
    // XP2 declaration 0x26165b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26165d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x26165e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x26165f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2616600
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2616610
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26166b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaEndToSuffering */
public:
    // XP2 declaration 0x24d5d30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering> &&);
    // XP2 declaration 0x24d5e50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d5e70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d5e80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d5e90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d5ea0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d5eb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d5f60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaEnvironment */
public:
    // XP2 declaration 0x24d6300
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment> &&);
    // XP2 declaration 0x24d6420
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d6440
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d6450
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d6460
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d6470
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d6480
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d6530
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaEthiopianHighlands */
public:
    // XP2 declaration 0x24d3a40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands> &&);
    // XP2 declaration 0x24d3b60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d3b80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d3b90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d3ba0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d3bb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d3bc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d3c70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaExploitative */
public:
    // XP2 declaration 0x24d68d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative> &&);
    // XP2 declaration 0x24d69f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d6a10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d6a20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d6a30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d6a40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d6a50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d6b00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaFlatEarther */
public:
    // XP2 declaration 0x2619680
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther> &&);
    // XP2 declaration 0x26197a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x26197c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x26197d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x26197e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x26197f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2619800
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x26198b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaHammurabiDistricts */
public:
    // XP2 declaration 0x24d6ea0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts> &&);
    // XP2 declaration 0x24d6fc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d6fe0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d6ff0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d7000
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d7010
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d7020
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d70d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaHornChestLoins */
public:
    // XP2 declaration 0x259bbc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins> &&);
    // XP2 declaration 0x259bce0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259bd00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259bd10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259bd20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259bd30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259bd40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259bdf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaHorseLord */
public:
    // XP2 declaration 0x2619c50
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord> &&);
    // XP2 declaration 0x2619d70
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2619d90
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2619da0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2619db0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2619dc0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2619dd0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2619e80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaKaitiakitanga */
public:
    // XP2 declaration 0x261a220
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga> &&);
    // XP2 declaration 0x261a340
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261a360
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261a370
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261a380
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261a390
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261a3a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261a450
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaKublaiPax */
public:
    // XP2 declaration 0x24d7470
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax> &&);
    // XP2 declaration 0x24d7590
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d75b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d75c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d75d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d75e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d75f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d76a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaLastVikingKing */
public:
    // XP2 declaration 0x24d7a40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing> &&);
    // XP2 declaration 0x24d7b60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d7b80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d7b90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d7ba0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d7bb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d7bc0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d7c70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaLawgiver */
public:
    // XP2 declaration 0x261a7f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver> &&);
    // XP2 declaration 0x261a910
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261a930
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261a940
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261a950
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261a960
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261a970
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261aa20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaLordMines */
public:
    // XP2 declaration 0x24d8010
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines> &&);
    // XP2 declaration 0x24d8130
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d8150
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d8160
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d8170
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d8180
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d8190
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d8240
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaMagnificences */
public:
    // XP2 declaration 0x24d85e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences> &&);
    // XP2 declaration 0x24d8700
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d8720
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d8730
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d8740
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d8750
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d8760
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d8810
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaOpportunist */
public:
    // XP2 declaration 0x24d8ba0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist> &&);
    // XP2 declaration 0x24d8cc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d8ce0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d8cf0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d8d00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d8d10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d8d20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d8dd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaOptimusPrinceps */
public:
    // XP2 declaration 0x24d9170
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps> &&);
    // XP2 declaration 0x24d9290
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d92b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d92c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d92d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d92e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d92f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d93a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaParanoid */
public:
    // XP2 declaration 0x24d9740
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid> &&);
    // XP2 declaration 0x24d9860
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d9880
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d9890
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d98a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d98b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d98c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d9970
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaPatronArts */
public:
    // XP2 declaration 0x261adc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts> &&);
    // XP2 declaration 0x261aee0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261af00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261af10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261af20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261af30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261af40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261aff0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard */
public:
    // XP2 declaration 0x24d9d10
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard> &&);
    // XP2 declaration 0x24d9e30
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24d9e50
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24d9e60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24d9e70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24d9e80
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24d9e90
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24d9f40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaQueenNile */
public:
    // XP2 declaration 0x24da2d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile> &&);
    // XP2 declaration 0x24da3f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24da410
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24da420
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24da430
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24da440
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24da450
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24da500
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaRavenBanner */
public:
    // XP2 declaration 0x261b390
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner> &&);
    // XP2 declaration 0x261b4b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261b4d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261b4e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261b4f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261b500
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261b510
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261b5c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaShortLifeGlory */
public:
    // XP2 declaration 0x259c190
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory> &&);
    // XP2 declaration 0x259c2b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259c2d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259c2e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259c2f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259c300
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259c310
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259c3c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaSimonBolivar */
public:
    // XP2 declaration 0x2618500
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar> &&);
    // XP2 declaration 0x2618620
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x2618640
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2618650
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2618660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2618670
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x2618680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x2618730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaTrieuDefender */
public:
    // XP2 declaration 0x24da8a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender> &&);
    // XP2 declaration 0x24da9c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24da9e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24da9f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24daa00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24daa10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24daa20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24daad0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaTurtler */
public:
    // XP2 declaration 0x261b960
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler> &&);
    // XP2 declaration 0x261ba80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261baa0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261bab0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261bac0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261bad0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261bae0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261bb90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt */
public:
    // XP2 declaration 0x24dae70
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt> &&);
    // XP2 declaration 0x24daf90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24dafb0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24dafc0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24dafd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24dafe0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24daff0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24db0a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyAgendaZealot */
public:
    // XP2 declaration 0x24db4e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot> &&);
    // XP2 declaration 0x24db600
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24db620
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24db630
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24db640
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24db650
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24db660
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24db710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyArchaeology> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyArchaeology */
public:
    // XP2 declaration 0x24dbaa0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology> &&);
    // XP2 declaration 0x24dbbc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24dbbe0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24dbbf0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24dbc00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24dbc10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24dbc20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24dbcd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyBrokenPledge */
public:
    // XP2 declaration 0x259c760
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge> &&);
    // XP2 declaration 0x259c880
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259c8a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259c8b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259c8c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259c8d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259c8e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259c990
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyBrokenPromise */
public:
    // XP2 declaration 0x24dc060
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise> &&);
    // XP2 declaration 0x24dc180
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24dc1a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24dc1b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24dc1c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24dc1d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24dc1e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24dc290
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyConvertCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyConvertCity */
public:
    // XP2 declaration 0x24dc620
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity> &&);
    // XP2 declaration 0x24dc740
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24dc760
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24dc770
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24dc780
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24dc790
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24dc7a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24dc850
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyCulturalId> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyCulturalId */
public:
    // XP2 declaration 0x259b5f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId> &&);
    // XP2 declaration 0x259b710
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259b730
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259b740
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259b750
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259b760
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259b770
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259b820
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyEspionage> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyEspionage */
public:
    // XP2 declaration 0x24dcbe0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage> &&);
    // XP2 declaration 0x24dcd00
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24dcd20
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24dcd30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24dcd40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24dcd50
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24dcd60
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24dce10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyForceIncursion> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyForceIncursion */
public:
    // XP2 declaration 0x24dd1a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion> &&);
    // XP2 declaration 0x24dd2c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24dd2e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24dd2f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24dd300
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24dd310
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24dd320
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24dd3d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyGovernments> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyGovernments */
public:
    // XP2 declaration 0x24dd770
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments> &&);
    // XP2 declaration 0x24dd890
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24dd8b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24dd8c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24dd8d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24dd8e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24dd8f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24dd9a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyKeptPledge> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyKeptPledge */
public:
    // XP2 declaration 0x259cd20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge> &&);
    // XP2 declaration 0x259ce40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259ce60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259ce70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259ce80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259ce90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259cea0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259cf50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyKeptPromise> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyKeptPromise */
public:
    // XP2 declaration 0x24ddd40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise> &&);
    // XP2 declaration 0x24dde60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24dde80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24dde90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ddea0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ddeb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ddec0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ddf70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyNewWarmonger */
public:
    // XP2 declaration 0x261bf20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger> &&);
    // XP2 declaration 0x261c040
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261c060
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261c070
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261c080
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261c090
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261c0a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261c150
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyNoPledge> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyNoPledge */
public:
    // XP2 declaration 0x259d2e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge> &&);
    // XP2 declaration 0x259d400
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259d420
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259d430
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259d440
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259d450
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259d460
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259d510
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyNoPromise> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyNoPromise */
public:
    // XP2 declaration 0x24de300
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise> &&);
    // XP2 declaration 0x24de420
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24de440
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24de450
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24de460
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24de470
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24de480
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24de530
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyOneSidedTrades */
public:
    // XP2 declaration 0x24de8c0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades> &&);
    // XP2 declaration 0x24de9e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24dea00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24dea10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24dea20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24dea30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24dea40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24deaf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyRandomEffect> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyRandomEffect */
public:
    // XP2 declaration 0x259d8a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect> &&);
    // XP2 declaration 0x259d9c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259d9e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259d9f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259da00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259da10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259da20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259dad0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacySettledCities> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacySettledCities */
public:
    // XP2 declaration 0x24dee80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities> &&);
    // XP2 declaration 0x24defa0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24defc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24defd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24defe0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24deff0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24df000
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24df0b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacySimpleEffect> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacySimpleEffect */
public:
    // XP2 declaration 0x24df450
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect> &&);
    // XP2 declaration 0x24df570
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24df590
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24df5a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24df5b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24df5c0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24df5d0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24df680
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyTension> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyTension */
public:
    // XP2 declaration 0x261c4e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension> &&);
    // XP2 declaration 0x261c600
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261c620
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261c630
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261c640
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261c650
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261c660
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261c710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyThirdPartyEffects */
public:
    // XP2 declaration 0x24df9d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects> &&);
    // XP2 declaration 0x24dfaf0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24dfb10
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24dfb20
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24dfb30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24dfb40
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24dfb50
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24dfc00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyThirdPartyWarmonger */
public:
    // XP2 declaration 0x261cab0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger> &&);
    // XP2 declaration 0x261cbd0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261cbf0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261cc00
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261cc10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261cc20
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261cc30
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261cce0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DiplomacyTradeRelations> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DiplomacyTradeRelations */
public:
    // XP2 declaration 0x259de60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations> &&);
    // XP2 declaration 0x259df80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259dfa0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259dfb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259dfc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259dfd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259dfe0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259e090
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DisableGrievanceDecay> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DisableGrievanceDecay */
public:
    // XP2 declaration 0x261d070
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay> &&);
    // XP2 declaration 0x261d190
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261d1b0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261d1c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261d1d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261d1e0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261d1f0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261d2a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DistrictAdjacency> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DistrictAdjacency */
public:
    // XP2 declaration 0x259e430
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency> &&);
    // XP2 declaration 0x259e550
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259e570
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259e580
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259e590
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259e5a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259e5b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259e660
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::DoNothing> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::DoNothing */
public:
    // XP2 declaration 0x243f7d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing> &&);
    // XP2 declaration 0x243fa90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x243fab0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x243fac0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x243fad0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x243fae0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x243faf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x243fb80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::EnableBuildingFaithPurchase */
public:
    // XP2 declaration 0x24dffa0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase> &&);
    // XP2 declaration 0x24e00c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e00e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e00f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e0100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e0110
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e0120
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e01d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::EnableSpecificBuildingFaithPurchase */
public:
    // XP2 declaration 0x24e0500
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> &&);
    // XP2 declaration 0x24e0620
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e0640
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e0650
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e0660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e0670
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e0680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e0730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::EnableUnitFaithPurchase */
public:
    // XP2 declaration 0x24e0a60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase> &&);
    // XP2 declaration 0x24e0b80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e0ba0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e0bb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e0bc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e0bd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e0be0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e0c90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::ExploreEntireMap> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::ExploreEntireMap */
public:
    // XP2 declaration 0x24e0fd0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap> &&);
    // XP2 declaration 0x24e10f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e1110
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e1120
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e1130
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e1140
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e1150
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e11e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::FeatureAdjacency> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::FeatureAdjacency */
public:
    // XP2 declaration 0x259e9f0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency> &&);
    // XP2 declaration 0x259eb10
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259eb30
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259eb40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259eb50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259eb60
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259eb70
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259ec20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity */
public:
    // XP2 declaration 0x261d5d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> &&);
    // XP2 declaration 0x261d6f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261d710
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261d720
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261d730
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261d740
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261d750
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261d800
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GoldenAgeTradeRouteCapacity */
public:
    // XP2 declaration 0x261db30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity> &&);
    // XP2 declaration 0x261dc50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261dc70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261dc80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261dc90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261dca0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261dcb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261dd60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport */
public:
    // XP2 declaration 0x259efc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> &&);
    // XP2 declaration 0x259f0e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259f100
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259f110
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259f120
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259f130
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259f140
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259f1d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport */
public:
    // XP2 declaration 0x261e090
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> &&);
    // XP2 declaration 0x261e1b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261e1d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261e1e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261e1f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261e200
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261e210
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261e2a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GovernorAdjustCityTokensGranted */
public:
    // XP2 declaration 0x259f500
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted> &&);
    // XP2 declaration 0x259f620
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259f640
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259f650
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259f660
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259f670
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259f680
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259f730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier */
public:
    // XP2 declaration 0x259fa60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> &&);
    // XP2 declaration 0x259fb80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x259fba0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x259fbb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x259fbc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x259fbd0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x259fbe0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x259fc90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GovernorAdjustIdentityPerTitle */
public:
    // XP2 declaration 0x259ffc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle> &&);
    // XP2 declaration 0x25a00e0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25a0100
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25a0110
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25a0120
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25a0130
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25a0140
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25a01f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantAbility> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantAbility */
public:
    // XP2 declaration 0x24e1510
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility> &&);
    // XP2 declaration 0x24e1630
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e1650
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e1660
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e1670
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e1680
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e1690
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e1740
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantAirSlots> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantAirSlots */
public:
    // XP2 declaration 0x24e1a70
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots> &&);
    // XP2 declaration 0x24e1b90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e1bb0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e1bc0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e1bd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e1be0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e1bf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e1ca0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantAllTechnologyBoostByEra */
public:
    // XP2 declaration 0x24e1fd0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra> &&);
    // XP2 declaration 0x24e20f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e2110
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e2120
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e2130
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e2140
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e2150
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e2200
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantBoostWithGreatPerson */
public:
    // XP2 declaration 0x25a0520
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson> &&);
    // XP2 declaration 0x25a0640
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25a0660
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25a0670
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25a0680
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25a0690
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25a06a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25a0750
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantCityLoyalty> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantCityLoyalty */
public:
    // XP2 declaration 0x25a0a80
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty> &&);
    // XP2 declaration 0x25a0ba0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25a0bc0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25a0bd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25a0be0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25a0bf0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25a0c00
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25a0cb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder */
public:
    // XP2 declaration 0x24e2530
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder> &&);
    // XP2 declaration 0x24e2650
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e2670
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e2680
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e2690
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e26a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e26b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e2760
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantCityRoadToCapital> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantCityRoadToCapital */
public:
    // XP2 declaration 0x24e2a90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital> &&);
    // XP2 declaration 0x24e2bb0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e2bd0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e2be0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e2bf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e2c00
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e2c10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e2ca0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantCityTradingPost> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantCityTradingPost */
public:
    // XP2 declaration 0x24e2fd0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost> &&);
    // XP2 declaration 0x24e30f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e3110
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e3120
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e3130
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e3140
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e3150
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e31e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantCityYieldBuildingCreated */
public:
    // XP2 declaration 0x24e3510
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated> &&);
    // XP2 declaration 0x24e3630
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e3650
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e3660
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e3670
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e3680
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e3690
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e3740
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantCityYieldUnitCreated */
public:
    // XP2 declaration 0x24e3a70
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated> &&);
    // XP2 declaration 0x24e3b90
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e3bb0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e3bc0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e3bd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e3be0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e3bf0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e3ca0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantCombatAdjacency> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantCombatAdjacency */
public:
    // XP2 declaration 0x24e3fd0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency> &&);
    // XP2 declaration 0x24e40f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e4110
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e4120
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e4130
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e4140
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e4150
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e4200
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantFreeBuilding> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantFreeBuilding */
public:
    // XP2 declaration 0x24e4530
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding> &&);
    // XP2 declaration 0x24e4650
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e4670
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e4680
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e4690
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e46a0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e46b0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e4760
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantFreeBuildingIgnore */
public:
    // XP2 declaration 0x24e4a90
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore> &&);
    // XP2 declaration 0x24e4bb0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e4bd0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e4be0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e4bf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e4c00
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e4c10
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e4cc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantFreeCheapestBuilding */
public:
    // XP2 declaration 0x24e4ff0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding> &&);
    // XP2 declaration 0x24e5110
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e5130
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e5140
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e5150
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e5160
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e5170
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e5220
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantFreeEnvoysHere */
public:
    // XP2 declaration 0x24e5640
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere> &&);
    // XP2 declaration 0x24e5760
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e5780
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e5790
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e57a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e57b0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e57c0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e5870
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantFreeGreatPersonClassInCity */
public:
    // XP2 declaration 0x24e5ba0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity> &&);
    // XP2 declaration 0x24e5cc0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e5ce0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e5cf0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e5d00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e5d10
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e5d20
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e5dd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantFreeResourceExtracted */
public:
    // XP2 declaration 0x261e5d0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted> &&);
    // XP2 declaration 0x261e6f0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261e710
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261e720
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261e730
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261e740
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261e750
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261e800
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantFreeResourceFromUnitPlot */
public:
    // XP2 declaration 0x24e6100
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot> &&);
    // XP2 declaration 0x24e6220
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e6240
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e6250
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e6260
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e6270
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e6280
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e6330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantFreeResourceInCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantFreeResourceInCity */
public:
    // XP2 declaration 0x24e6660
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity> &&);
    // XP2 declaration 0x24e6780
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e67a0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e67b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e67c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e67d0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e67e0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e6890
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantFreeResourceVisibility */
public:
    // XP2 declaration 0x24e6bc0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility> &&);
    // XP2 declaration 0x24e6ce0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e6d00
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e6d10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e6d20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e6d30
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e6d40
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e6df0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantFreeUnitByClass> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantFreeUnitByClass */
public:
    // XP2 declaration 0x24e7120
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass> &&);
    // XP2 declaration 0x24e7240
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e7260
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e7270
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e7280
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e7290
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e72a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e7350
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantFreeUnitByDomain */
public:
    // XP2 declaration 0x24e7680
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain> &&);
    // XP2 declaration 0x24e77a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e77c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e77d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e77e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e77f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e7800
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e78b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantFreeUnitInCity> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantFreeUnitInCity */
public:
    // XP2 declaration 0x24e7d20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity> &&);
    // XP2 declaration 0x24e7e40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e7e60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e7e70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e7e80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e7e90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e7ea0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e7f50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantFreeUnitOnPlot */
public:
    // XP2 declaration 0x24e8280
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot> &&);
    // XP2 declaration 0x24e83a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e83c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e83d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e83e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e83f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e8400
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e84b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantHealAfterAction> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantHealAfterAction */
public:
    // XP2 declaration 0x24e87e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction> &&);
    // XP2 declaration 0x24e8900
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e8920
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e8930
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e8940
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e8950
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e8960
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e89f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantImprovementAdjacentYields */
public:
    // XP2 declaration 0x25a1020
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields> &&);
    // XP2 declaration 0x25a1140
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x25a1160
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25a1170
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25a1180
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25a1190
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x25a11a0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x25a1250
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantInfluenceToken> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantInfluenceToken */
public:
    // XP2 declaration 0x24e8d20
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken> &&);
    // XP2 declaration 0x24e8e40
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e8e60
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e8e70
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e8e80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e8e90
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e8ea0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e8f50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantInfluenceTokenLevyMilitary */
public:
    // XP2 declaration 0x261eb30
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary> &&);
    // XP2 declaration 0x261ec50
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261ec70
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261ec80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261ec90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261eca0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261ecb0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261ed60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantPlayerFaithFromHarvest */
public:
    // XP2 declaration 0x24e9280
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest> &&);
    // XP2 declaration 0x24e93a0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e93c0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e93d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e93e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e93f0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e9400
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e94b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantPlayerFaithFromRemoveFeature */
public:
    // XP2 declaration 0x24e97e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature> &&);
    // XP2 declaration 0x24e9900
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e9920
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e9930
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e9940
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e9950
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e9960
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e9a10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantPlayerFreeResourceExtracted */
public:
    // XP2 declaration 0x261f090
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted> &&);
    // XP2 declaration 0x261f1b0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x261f1d0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x261f1e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x261f1f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x261f200
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x261f210
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x261f2c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantPlayerRandomCivic */
public:
    // XP2 declaration 0x24e9d40
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic> &&);
    // XP2 declaration 0x24e9e60
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24e9e80
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24e9e90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24e9ea0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24e9eb0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24e9ec0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24e9f70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantPlayerRandomTechnology */
public:
    // XP2 declaration 0x24ea2a0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology> &&);
    // XP2 declaration 0x24ea3c0
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ea3e0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ea3f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ea400
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ea410
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ea420
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24ea4d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated */
public:
    // XP2 declaration 0x24ea800
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated> &&);
    // XP2 declaration 0x24ea920
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24ea940
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24ea950
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24ea960
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24ea970
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24ea980
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24eaa30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson */
public:
    // XP2 declaration 0x24ead60
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> &&);
    // XP2 declaration 0x24eae80
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24eaea0
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24eaeb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24eaec0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24eaed0
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24eaee0
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24eaf90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology>
namespace GameEffects::Factories {
class EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology> : public GameEffects::IModifierEffectFactory {
private:
    /* template argument EffectType = GameEffects::Effects::GrantPlayerSpecificTechnology */
public:
    // XP2 declaration 0x24eb2e0
    EffectFactory();
    // No separate body
    EffectFactory(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology> &);
    // No separate body
    EffectFactory(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology> &&);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology> & operator=(const GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology> &);
    // No separate body
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology> & operator=(GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology> &&);
    // XP2 declaration 0x24eb400
    virtual ~EffectFactory();  // virtual slot 0
    // XP2 declaration 0x24eb420
    virtual GameEffects::EffectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24eb430
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24eb440
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24eb450
    virtual bool GetSupportsRemove() const;  // virtual slot 5
    // XP2 declaration 0x24eb460
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters & parameters);  // virtual slot 6
    // XP2 declaration 0x24eb510
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition);  // virtual slot 7
private:
    GameEffects::EffectTypeId m_TypeId;  // offset 0x8
};
}
#endif // XP2 scaffold
