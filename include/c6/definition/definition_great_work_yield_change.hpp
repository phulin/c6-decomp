#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GreatWork_YieldChange : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2059300
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x20592f0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_YieldChange
    // XP2 declaration 0x2239640
    GreatWork_YieldChange();
    // XP2 declaration 0x227d090
    // XP2 declaration 0x227d0c0
    virtual ~GreatWork_YieldChange();  // virtual slot 0
    // No separate body
    GreatWork_YieldChange(const GameCore::Definition::GreatWork_YieldChange &);
    // No separate body
    GreatWork_YieldChange(GameCore::Definition::GreatWork_YieldChange &&);
    // No separate body
    GameCore::Definition::GreatWork_YieldChange & operator=(const GameCore::Definition::GreatWork_YieldChange &);
    // No separate body
    GameCore::Definition::GreatWork_YieldChange & operator=(GameCore::Definition::GreatWork_YieldChange &&);
    // XP2 declaration 0x22965a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22396a0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22da3b0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetGreatWorkType() const;
    // XP2 declaration 0x21fe280
    void SetGreatWorkType(const char * greatWorkType);
    // XP2 declaration 0x22396b0
    void SetYieldChange(int32 yieldChange);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21fe2a0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2296a30
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231c850
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GreatWorkType;  // offset 0x20
    String::Basic m_YieldType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_YieldChangeCollectionBuilder
namespace GameCore::Definition {
class GreatWork_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21fe2c0
    static GameCore::Definition::GreatWork_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe380
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe390
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_YieldChangeYieldReferencePropertyBuilder
namespace GameCore::Definition {
class GreatWork_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWork_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22969f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296a20
    static void AssignProperty(GameCore::Definition::GreatWork_YieldChange * greatWork_YieldChange, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold
