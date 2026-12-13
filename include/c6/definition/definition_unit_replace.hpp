#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class UnitReplace : public IProperties {
public:
    const Unit* m_BaseUnitReference{};
    const Unit* m_ReplacementUnitReference{};

    // Linux XP2 RVA 0x294d1f0
    [[nodiscard]] const Unit* GetBaseUnitReference() const { return m_BaseUnitReference; }
    // Linux XP2 RVA 0x26aeb80
    [[nodiscard]] const Unit* GetReplacementUnitReference() const { return m_ReplacementUnitReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::UnitReplace
    // XP2 declaration 0x2276a30
    UnitReplace();
    // XP2 declaration 0x2281990
    // XP2 declaration 0x22819c0
    virtual ~UnitReplace();  // virtual slot 0
    // No separate body
    UnitReplace(const GameCore::Definition::UnitReplace &);
    // No separate body
    UnitReplace(GameCore::Definition::UnitReplace &&);
    // No separate body
    GameCore::Definition::UnitReplace & operator=(const GameCore::Definition::UnitReplace &);
    // No separate body
    GameCore::Definition::UnitReplace & operator=(GameCore::Definition::UnitReplace &&);
    // XP2 declaration 0x23245c0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2276a90
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2316250
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2316780
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f1d0
    const char * GetTypeName() const;
    // No separate body
    const char * GetCivUniqueUnitType() const;
    // No separate body
    uint32 GetCivUniqueUnitTypeHash() const;
    // XP2 declaration 0x221de70
    void SetCivUniqueUnitType(const char * civUniqueUnitType);
    // No separate body
    const char * GetReplacesUnitType() const;
    // XP2 declaration 0x221deb0
    void SetReplacesUnitType(const char * replacesUnitType);
    // XP2 declaration 0x23256c0
    void SetBaseUnitReference(const GameCore::Definition::Unit * baseUnitReference);
    // XP2 declaration 0x23256f0
    void SetReplacementUnitReference(const GameCore::Definition::Unit * replacementUnitReference);
    // XP2 declaration 0x231f1a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_CivUniqueUnitTypeHash;  // offset 0x18
    String::Basic m_CivUniqueUnitType;  // offset 0x20
    String::Basic m_ReplacesUnitType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::UnitReplaceBaseUnitReferencePropertyBuilder
namespace GameCore::Definition {
class UnitReplaceBaseUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitReplaceBaseUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23256a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23256b0
    static void AssignProperty(GameCore::Definition::UnitReplace * unitReplace, const GameCore::Definition::Unit * baseUnitReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitReplaceCollectionBuilder
namespace GameCore::Definition {
class UnitReplaceCollectionBuilder {
public:
    // XP2 declaration 0x221ded0
    static GameCore::Definition::UnitReplace * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221df70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221df80
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitReplaceReplacementUnitReferencePropertyBuilder
namespace GameCore::Definition {
class UnitReplaceReplacementUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitReplaceReplacementUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23256d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23256e0
    static void AssignProperty(GameCore::Definition::UnitReplace * unitReplace, const GameCore::Definition::Unit * replacementUnitReference);
};
}
#endif // XP2 scaffold
