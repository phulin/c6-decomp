#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassUnitCommand
namespace GameCore::Definition {
class HeroClassUnitCommand : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2239e10
    HeroClassUnitCommand();
    // XP2 declaration 0x227d280
    // XP2 declaration 0x227d2b0
    virtual ~HeroClassUnitCommand();  // virtual slot 0
    // No separate body
    HeroClassUnitCommand(const GameCore::Definition::HeroClassUnitCommand &);
    // No separate body
    HeroClassUnitCommand(GameCore::Definition::HeroClassUnitCommand &&);
    // No separate body
    GameCore::Definition::HeroClassUnitCommand & operator=(const GameCore::Definition::HeroClassUnitCommand &);
    // No separate body
    GameCore::Definition::HeroClassUnitCommand & operator=(GameCore::Definition::HeroClassUnitCommand &&);
    // XP2 declaration 0x2296bb0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2239e80
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dd580
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetHeroClassType() const;
    // No separate body
    uint32 GetHeroClassTypeHash() const;
    // XP2 declaration 0x21fee90
    void SetHeroClassType(const char * heroClassType);
    // XP2 declaration 0x265b350
    GameCore::Optional<bool> IsPassive() const;
    // XP2 declaration 0x2239e90
    void SetIsPassive(const GameCore::Optional<bool> & passive);
    // No separate body
    const char * GetUnitCommandType() const;
    // XP2 declaration 0x265b330
    uint32 GetUnitCommandTypeHash() const;
    // XP2 declaration 0x21feed0
    void SetUnitCommandType(const char * unitCommandType);
    // XP2 declaration 0x265b340
    const GameCore::Definition::HeroClass * GetHeroClassReference() const;
    // XP2 declaration 0x2296bd0
    void SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference);
    // No separate body
    const GameCore::Definition::UnitCommand * GetUnitCommandReference() const;
    // XP2 declaration 0x2296c60
    void SetUnitCommandReference(const GameCore::Definition::UnitCommand * unitCommandReference);
    // XP2 declaration 0x231ca20
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_HeroClassTypeHash;  // offset 0x18
    uint32 m_UnitCommandTypeHash;  // offset 0x1c
    String::Basic m_HeroClassType;  // offset 0x20
    String::Basic m_UnitCommandType;  // offset 0x28
    GameCore::Optional<bool> m_Passive;  // offset 0x30
    const GameCore::Definition::HeroClass * m_HeroClassReference;  // offset 0x38
    const GameCore::Definition::UnitCommand * m_UnitCommandReference;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassUnitCommandCollectionBuilder
namespace GameCore::Definition {
class HeroClassUnitCommandCollectionBuilder {
public:
    // XP2 declaration 0x21fef10
    static GameCore::Definition::HeroClassUnitCommand * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ff020
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ff030
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassUnitCommandHeroClassReferencePropertyBuilder
namespace GameCore::Definition {
class HeroClassUnitCommandHeroClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitCommandHeroClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296b80
    static const char * GetPropertySql();
    // XP2 declaration 0x2296bc0
    static void AssignProperty(GameCore::Definition::HeroClassUnitCommand * heroClassUnitCommand, const GameCore::Definition::HeroClass * heroClassReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassUnitCommandUnitCommandReferencePropertyBuilder
namespace GameCore::Definition {
class HeroClassUnitCommandUnitCommandReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitCommandUnitCommandReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296be0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296c40
    static void AssignProperty(GameCore::Definition::HeroClassUnitCommand * heroClassUnitCommand, const GameCore::Definition::UnitCommand * unitCommandReference);
};
}
#endif // XP2 scaffold
