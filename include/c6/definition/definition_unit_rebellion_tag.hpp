#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Unit_RebellionTag : public IProperties {
public:
    std::string m_Tag{};
    std::optional<std::string> m_ForbiddenTag{};

    // Linux XP2 RVA 0x2879380
    [[nodiscard]] const char* GetForbiddenTag() const { return m_ForbiddenTag ? m_ForbiddenTag->c_str() : nullptr; }
    // Linux XP2 RVA 0x2879370
    [[nodiscard]] const char* GetTag() const { return m_Tag.c_str(); }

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
    // XP2 declaration 0x221e590
    void SetForbiddenTag(const char * forbiddenTag);
    // XP2 declaration 0x2277300
    void SetNumCreated(int32 numCreated);
    // XP2 declaration 0x2277310
    void SetRebellionLevel(int32 rebellionLevel);
    // XP2 declaration 0x221e5f0
    void SetTag(const char * tag);
    // XP2 declaration 0x231ed80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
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
