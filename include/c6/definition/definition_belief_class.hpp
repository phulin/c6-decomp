#pragma once

#include "c6/definition/definition_i_properties.hpp"

// GameCore::Definition::BeliefClass
namespace GameCore::Definition {
class BeliefClass : public GameCore::Definition::IProperties {
public:
#if 0 // XP2 scaffold
    // XP2 declaration 0x22230c0
    BeliefClass();
    // XP2 declaration 0x2278c20
    // XP2 declaration 0x2278c50
    virtual ~BeliefClass();  // virtual slot 0
    // No separate body
    BeliefClass(const GameCore::Definition::BeliefClass &);
    // No separate body
    BeliefClass(GameCore::Definition::BeliefClass &&);
    // No separate body
    GameCore::Definition::BeliefClass & operator=(const GameCore::Definition::BeliefClass &);
    // No separate body
    GameCore::Definition::BeliefClass & operator=(GameCore::Definition::BeliefClass &&);
    // XP2 declaration 0x22840f0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2223120
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2179680
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22af090
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22af5c0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231af00
    const char * GetTypeName() const;
    // No separate body
    int32 GetAdoptionOrder() const;
    // XP2 declaration 0x2223130
    void SetAdoptionOrder(int32 adoptionOrder);
    // No separate body
    const char * GetBeliefClassType() const;
    // No separate body
    uint32 GetBeliefClassTypeHash() const;
    // XP2 declaration 0x21eb1b0
    void SetBeliefClassType(const char * beliefClassType);
    // XP2 declaration 0x2a17d70
    int32 GetMaxInReligion() const;
    // XP2 declaration 0x2223140
    void SetMaxInReligion(int32 maxInReligion);
    // No separate body
    const char * GetName() const;
    // XP2 declaration 0x21eb1f0
    void SetName(const char * name);
    // XP2 declaration 0x231aed0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_BeliefClassTypeHash;  // offset 0x18
    int32 m_AdoptionOrder;  // offset 0x1c
    int32 m_MaxInReligion;  // offset 0x20
    String::Basic m_BeliefClassType;  // offset 0x28
    String::Basic m_Name;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::BeliefClassCollectionBuilder
namespace GameCore::Definition {
class BeliefClassCollectionBuilder {
public:
    // XP2 declaration 0x21eb210
    static GameCore::Definition::BeliefClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eb2f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eb300
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
