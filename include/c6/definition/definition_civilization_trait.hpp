#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationTrait
namespace GameCore::Definition {
class CivilizationTrait : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x222a7f0
    CivilizationTrait();
    // XP2 declaration 0x227a0f0
    // XP2 declaration 0x227a120
    virtual ~CivilizationTrait();  // virtual slot 0
    // No separate body
    CivilizationTrait(const GameCore::Definition::CivilizationTrait &);
    // No separate body
    CivilizationTrait(GameCore::Definition::CivilizationTrait &&);
    // No separate body
    GameCore::Definition::CivilizationTrait & operator=(const GameCore::Definition::CivilizationTrait &);
    // No separate body
    GameCore::Definition::CivilizationTrait & operator=(GameCore::Definition::CivilizationTrait &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222a850
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b8b20
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x263d600
    const char * GetCivilizationType() const;
    // XP2 declaration 0x263d6a0
    uint32 GetCivilizationTypeHash() const;
    // XP2 declaration 0x21f0130
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x263d5b0
    const char * GetTraitType() const;
    // XP2 declaration 0x263d680
    uint32 GetTraitTypeHash() const;
    // XP2 declaration 0x21f0170
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x231b430
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_CivilizationTypeHash;  // offset 0x18
    uint32 m_TraitTypeHash;  // offset 0x1c
    String::Basic m_CivilizationType;  // offset 0x20
    String::Basic m_TraitType;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationTraitCollectionBuilder
namespace GameCore::Definition {
class CivilizationTraitCollectionBuilder {
public:
    // XP2 declaration 0x21f01b0
    static GameCore::Definition::CivilizationTrait * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0250
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0260
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
