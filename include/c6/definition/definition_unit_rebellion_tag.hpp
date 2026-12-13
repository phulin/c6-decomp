#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Unit_RebellionTag : public IProperties {
public:
    std::int32_t m_NumCreated{};
    std::int32_t m_RebellionLevel{};

    // Linux XP2 RVA 0x2879360
    [[nodiscard]] std::int32_t GetNumCreated() const { return m_NumCreated; }
    // Linux XP2 RVA 0x2879350
    [[nodiscard]] std::int32_t GetRebellionLevel() const { return m_RebellionLevel; }

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_RebellionTag
    // XP2 declaration 0x2277290
    Unit_RebellionTag();
    // XP2 declaration 0x2281b30
    // XP2 declaration 0x2281b60
    virtual ~Unit_RebellionTag();  // virtual slot 0
    // No separate body
    Unit_RebellionTag(const GameCore::Definition::Unit_RebellionTag &);
    // No separate body
    Unit_RebellionTag(GameCore::Definition::Unit_RebellionTag &&);
    // No separate body
    GameCore::Definition::Unit_RebellionTag & operator=(const GameCore::Definition::Unit_RebellionTag &);
    // No separate body
    GameCore::Definition::Unit_RebellionTag & operator=(GameCore::Definition::Unit_RebellionTag &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22772f0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23109f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2879380  stock definition
    const char * GetForbiddenTag() const;
    // XP2 declaration 0x221e590
    void SetForbiddenTag(const char * forbiddenTag);
    // XP2 declaration 0x2277300
    void SetNumCreated(int32 numCreated);
    // XP2 declaration 0x2277310
    void SetRebellionLevel(int32 rebellionLevel);
    // XP2 declaration 0x2879370  stock definition
    const char * GetTag() const;
    // XP2 declaration 0x221e5f0
    void SetTag(const char * tag);
    // XP2 declaration 0x231ed80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_Tag;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ForbiddenTag;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_RebellionTagCollectionBuilder
namespace GameCore::Definition {
class Unit_RebellionTagCollectionBuilder {
public:
    // XP2 declaration 0x221e610
    static GameCore::Definition::Unit_RebellionTag * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e710
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e720
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
