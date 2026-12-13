#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Improvement_Adjacency : public IProperties {
public:
    std::string m_YieldChangeId{};
    const Adjacency_YieldChange* m_YieldChangeReference{};

    // Linux XP2 RVA 0x2a41300
    [[nodiscard]] const char* GetYieldChangeId() const { return m_YieldChangeId.c_str(); }
    // Linux XP2 RVA 0x21d5df0
    [[nodiscard]] const Adjacency_YieldChange* GetYieldChangeReference() const { return m_YieldChangeReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_Adjacency
    // XP2 declaration 0x223b7b0
    Improvement_Adjacency();
    // XP2 declaration 0x227d620
    // XP2 declaration 0x227d650
    virtual ~Improvement_Adjacency();  // virtual slot 0
    // No separate body
    Improvement_Adjacency(const GameCore::Definition::Improvement_Adjacency &);
    // No separate body
    Improvement_Adjacency(GameCore::Definition::Improvement_Adjacency &&);
    // No separate body
    GameCore::Definition::Improvement_Adjacency & operator=(const GameCore::Definition::Improvement_Adjacency &);
    // No separate body
    GameCore::Definition::Improvement_Adjacency & operator=(GameCore::Definition::Improvement_Adjacency &&);
    // XP2 declaration 0x2296d30
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223b810
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22de090
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetImprovementType() const;
    // XP2 declaration 0x21ffc60
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x21ffc80
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x2298a20
    void SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
    // XP2 declaration 0x231ca60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ImprovementType;  // offset 0x18
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_AdjacencyCollectionBuilder
namespace GameCore::Definition {
class Improvement_AdjacencyCollectionBuilder {
public:
    // XP2 declaration 0x21ffca0
    static GameCore::Definition::Improvement_Adjacency * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ffd40
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ffd50
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_AdjacencyYieldChangeReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_AdjacencyYieldChangeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_AdjacencyYieldChangeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22989e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298a10
    static void AssignProperty(GameCore::Definition::Improvement_Adjacency * improvement_Adjacency, const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
};
}
#endif // XP2 scaffold
