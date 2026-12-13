#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class DeforestationLevel : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_DeforestationPointsPerTurn{};
    std::int32_t m_MaxDeforestationPercent{};

    // Linux XP2 RVA 0x295e420
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2974510
    [[nodiscard]] std::int32_t GetDeforestationPointsPerTurn() const { return m_DeforestationPointsPerTurn; }
    // Linux XP2 RVA 0x2974500
    [[nodiscard]] std::int32_t GetMaxDeforestationPercent() const { return m_MaxDeforestationPercent; }

#if 0 // XP2 scaffold
// GameCore::Definition::DeforestationLevel
    // XP2 declaration 0x222b730
    DeforestationLevel();
    // XP2 declaration 0x227a580
    // XP2 declaration 0x227a5c0
    virtual ~DeforestationLevel();  // virtual slot 0
    // No separate body
    DeforestationLevel(const GameCore::Definition::DeforestationLevel &);
    // No separate body
    DeforestationLevel(GameCore::Definition::DeforestationLevel &&);
    // No separate body
    GameCore::Definition::DeforestationLevel & operator=(const GameCore::Definition::DeforestationLevel &);
    // No separate body
    GameCore::Definition::DeforestationLevel & operator=(GameCore::Definition::DeforestationLevel &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b7b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22bcb50
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22bd080
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b750
    const char * GetTypeName() const;
    // XP2 declaration 0x222b7c0
    void SetDeforestationPointsPerTurn(int32 deforestationPointsPerTurn);
    // No separate body
    const char * GetDeforestationType() const;
    // No separate body
    uint32 GetDeforestationTypeHash() const;
    // XP2 declaration 0x21f20e0
    void SetDeforestationType(const char * deforestationType);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21f2120
    void SetDescription(const char * description);
    // XP2 declaration 0x222b7d0
    void SetMaxDeforestationPercent(int32 maxDeforestationPercent);
    // XP2 declaration 0x295e590
    const char * GetName() const;
    // XP2 declaration 0x21f2140
    void SetName(const char * name);
    // XP2 declaration 0x231b720
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_DeforestationTypeHash;  // offset 0x18
    String::Basic m_DeforestationType;  // offset 0x28
    String::Basic m_Description;  // offset 0x30
    String::Basic m_Name;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::DeforestationLevelCollectionBuilder
namespace GameCore::Definition {
class DeforestationLevelCollectionBuilder {
public:
    // XP2 declaration 0x21f2160
    static GameCore::Definition::DeforestationLevel * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f2260
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f2270
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
