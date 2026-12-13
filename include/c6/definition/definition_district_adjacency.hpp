#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class District_Adjacency : public IProperties {
public:
    const Adjacency_YieldChange* m_YieldChangeReference{};

    // Linux XP2 RVA 0x21d5820
    [[nodiscard]] const Adjacency_YieldChange* GetYieldChangeReference() const { return m_YieldChangeReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::District_Adjacency
    // XP2 declaration 0x2230220
    District_Adjacency();
    // XP2 declaration 0x227b0f0
    // XP2 declaration 0x227b120
    virtual ~District_Adjacency();  // virtual slot 0
    // No separate body
    District_Adjacency(const GameCore::Definition::District_Adjacency &);
    // No separate body
    District_Adjacency(GameCore::Definition::District_Adjacency &&);
    // No separate body
    GameCore::Definition::District_Adjacency & operator=(const GameCore::Definition::District_Adjacency &);
    // No separate body
    GameCore::Definition::District_Adjacency & operator=(GameCore::Definition::District_Adjacency &&);
    // XP2 declaration 0x228d610
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2230280
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c3350
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f5460
    void SetDistrictType(const char * districtType);
    // No separate body
    const char * GetYieldChangeId() const;
    // XP2 declaration 0x21f5480
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x228faa0
    void SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
    // XP2 declaration 0x231ba60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_DistrictType;  // offset 0x18
    String::Basic m_YieldChangeId;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::District_AdjacencyCollectionBuilder
namespace GameCore::Definition {
class District_AdjacencyCollectionBuilder {
public:
    // XP2 declaration 0x21f54a0
    static GameCore::Definition::District_Adjacency * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5540
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5550
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_AdjacencyYieldChangeReferencePropertyBuilder
namespace GameCore::Definition {
class District_AdjacencyYieldChangeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_AdjacencyYieldChangeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fa10
    static const char * GetPropertySql();
    // XP2 declaration 0x228fa90
    static void AssignProperty(GameCore::Definition::District_Adjacency * district_Adjacency, const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
};
}
#endif // XP2 scaffold
