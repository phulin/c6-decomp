#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassProgression
namespace GameCore::Definition {
class HeroClassProgression : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2239c50
    HeroClassProgression();
    // XP2 declaration 0x227d230
    // XP2 declaration 0x227d260
    virtual ~HeroClassProgression();  // virtual slot 0
    // No separate body
    HeroClassProgression(const GameCore::Definition::HeroClassProgression &);
    // No separate body
    HeroClassProgression(GameCore::Definition::HeroClassProgression &&);
    // No separate body
    GameCore::Definition::HeroClassProgression & operator=(const GameCore::Definition::HeroClassProgression &);
    // No separate body
    GameCore::Definition::HeroClassProgression & operator=(GameCore::Definition::HeroClassProgression &&);
    // XP2 declaration 0x2296b00
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2239cd0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dd280
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x265b1a0
    GameCore::Optional<int> GetAbilityCharges() const;
    // XP2 declaration 0x2239ce0
    void SetAbilityCharges(const GameCore::Optional<int> & abilityCharges);
    // XP2 declaration 0x265b160
    GameCore::Optional<int> GetCombatStrength() const;
    // XP2 declaration 0x2239cf0
    void SetCombatStrength(const GameCore::Optional<int> & combatStrength);
    // No separate body
    const char * GetEraType() const;
    // XP2 declaration 0x265ae90
    uint32 GetEraTypeHash() const;
    // XP2 declaration 0x21fec10
    void SetEraType(const char * eraType);
    // No separate body
    const char * GetHeroClassType() const;
    // XP2 declaration 0x265ae80
    uint32 GetHeroClassTypeHash() const;
    // XP2 declaration 0x21fec50
    void SetHeroClassType(const char * heroClassType);
    // XP2 declaration 0x265b180
    GameCore::Optional<int> GetRangedCombatStrength() const;
    // XP2 declaration 0x2239d00
    void SetRangedCombatStrength(const GameCore::Optional<int> & rangedCombatStrength);
    // No separate body
    const GameCore::Definition::HeroClass * GetHeroClassReference() const;
    // XP2 declaration 0x2296b70
    void SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference);
    // XP2 declaration 0x231ca10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_EraTypeHash;  // offset 0x18
    uint32 m_HeroClassTypeHash;  // offset 0x1c
    GameCore::Optional<int> m_AbilityCharges;  // offset 0x20
    GameCore::Optional<int> m_CombatStrength;  // offset 0x28
    GameCore::Optional<int> m_RangedCombatStrength;  // offset 0x30
    String::Basic m_EraType;  // offset 0x38
    String::Basic m_HeroClassType;  // offset 0x40
    const GameCore::Definition::HeroClass * m_HeroClassReference;  // offset 0x48
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassProgressionCollectionBuilder
namespace GameCore::Definition {
class HeroClassProgressionCollectionBuilder {
public:
    // XP2 declaration 0x21fec90
    static GameCore::Definition::HeroClassProgression * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fee60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fee70
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassProgressionHeroClassReferencePropertyBuilder
namespace GameCore::Definition {
class HeroClassProgressionHeroClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassProgressionHeroClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296ad0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296b60
    static void AssignProperty(GameCore::Definition::HeroClassProgression * heroClassProgression, const GameCore::Definition::HeroClass * heroClassReference);
};
}
#endif // XP2 scaffold
