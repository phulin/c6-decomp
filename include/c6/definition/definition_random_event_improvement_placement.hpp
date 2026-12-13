#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_ImprovementPlacement : public IProperties {
public:
    std::uint32_t m_ImprovementTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};

    // Linux XP2 RVA 0x2974e50
    [[nodiscard]] std::uint32_t GetImprovementTypeHash() const { return m_ImprovementTypeHash; }
    // Linux XP2 RVA 0x2974e40
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_ImprovementPlacement
    // XP2 declaration 0x2245e70
    RandomEvent_ImprovementPlacement();
    // XP2 declaration 0x227f6d0
    // XP2 declaration 0x227f700
    virtual ~RandomEvent_ImprovementPlacement();  // virtual slot 0
    // No separate body
    RandomEvent_ImprovementPlacement(const GameCore::Definition::RandomEvent_ImprovementPlacement &);
    // No separate body
    RandomEvent_ImprovementPlacement(GameCore::Definition::RandomEvent_ImprovementPlacement &&);
    // No separate body
    GameCore::Definition::RandomEvent_ImprovementPlacement & operator=(const GameCore::Definition::RandomEvent_ImprovementPlacement &);
    // No separate body
    GameCore::Definition::RandomEvent_ImprovementPlacement & operator=(GameCore::Definition::RandomEvent_ImprovementPlacement &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2245ed0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f9c40
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetImprovementType() const;
    // XP2 declaration 0x2209390
    void SetImprovementType(const char * improvementType);
    // No separate body
    const char * GetRandomEventType() const;
    // XP2 declaration 0x22093d0
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x231dae0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ImprovementType;  // offset 0x20
    String::Basic m_RandomEventType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_ImprovementPlacementCollectionBuilder
namespace GameCore::Definition {
class RandomEvent_ImprovementPlacementCollectionBuilder {
public:
    // XP2 declaration 0x2209410
    static GameCore::Definition::RandomEvent_ImprovementPlacement * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22094b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22094c0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
