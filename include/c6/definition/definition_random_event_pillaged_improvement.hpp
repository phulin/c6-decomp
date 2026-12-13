#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_PillagedImprovement : public IProperties {
public:
    std::string m_ImprovementType{};

    // Linux XP2 RVA 0x29740b0
    [[nodiscard]] const char* GetImprovementType() const { return m_ImprovementType.c_str(); }

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_PillagedImprovement
    // XP2 declaration 0x22460b0
    RandomEvent_PillagedImprovement();
    // XP2 declaration 0x227f820
    // XP2 declaration 0x227f850
    virtual ~RandomEvent_PillagedImprovement();  // virtual slot 0
    // No separate body
    RandomEvent_PillagedImprovement(const GameCore::Definition::RandomEvent_PillagedImprovement &);
    // No separate body
    RandomEvent_PillagedImprovement(GameCore::Definition::RandomEvent_PillagedImprovement &&);
    // No separate body
    GameCore::Definition::RandomEvent_PillagedImprovement & operator=(const GameCore::Definition::RandomEvent_PillagedImprovement &);
    // No separate body
    GameCore::Definition::RandomEvent_PillagedImprovement & operator=(GameCore::Definition::RandomEvent_PillagedImprovement &&);
    // XP2 declaration 0x229cfc0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2246110
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fa840
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2209a40
    void SetImprovementType(const char * improvementType);
    // No separate body
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2209a60
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x231dba0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_RandomEventType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_PillagedImprovementCollectionBuilder
namespace GameCore::Definition {
class RandomEvent_PillagedImprovementCollectionBuilder {
public:
    // XP2 declaration 0x2209a80
    static GameCore::Definition::RandomEvent_PillagedImprovement * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209b20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209b30
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
