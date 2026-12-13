#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class AiScoutUse : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ScoutUseTypeHash{};

    // Linux XP2 RVA 0x210f9b0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2151410
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ScoutUseTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::AiScoutUse
    // XP2 declaration 0x2221810
    AiScoutUse();
    // XP2 declaration 0x2278510
    // XP2 declaration 0x2278540
    virtual ~AiScoutUse();  // virtual slot 0
    // No separate body
    AiScoutUse(const GameCore::Definition::AiScoutUse &);
    // No separate body
    AiScoutUse(GameCore::Definition::AiScoutUse &&);
    // No separate body
    GameCore::Definition::AiScoutUse & operator=(const GameCore::Definition::AiScoutUse &);
    // No separate body
    GameCore::Definition::AiScoutUse & operator=(GameCore::Definition::AiScoutUse &&);
    // XP2 declaration 0x210f9c0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2221850
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22a9a90
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231ab80
    const char * GetTypeName() const;
    // No separate body
    const char * GetScoutUseType() const;
    // No separate body
    uint32 GetScoutUseTypeHash() const;
    // XP2 declaration 0x21e8cf0
    void SetScoutUseType(const char * scoutUseType);
    // XP2 declaration 0x231ab50
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_ScoutUseType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::AiScoutUseCollectionBuilder
namespace GameCore::Definition {
class AiScoutUseCollectionBuilder {
public:
    // XP2 declaration 0x21e8d30
    static GameCore::Definition::AiScoutUse * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8db0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8dc0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
