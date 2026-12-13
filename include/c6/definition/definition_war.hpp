#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class War : public IProperties {
public:
    std::uint32_t m_WarTypeHash{};

    // Linux XP2 RVA 0x2319660
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_WarTypeHash; }
    // Linux XP2 RVA 0x2c6db10
    [[nodiscard]] std::uint32_t GetWarTypeHash() const { return m_WarTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::War
    // XP2 declaration 0x22779e0
    War();
    // XP2 declaration 0x2281df0
    // XP2 declaration 0x2281e30
    virtual ~War();  // virtual slot 0
    // No separate body
    War(const GameCore::Definition::War &);
    // No separate body
    War(GameCore::Definition::War &&);
    // No separate body
    GameCore::Definition::War & operator=(const GameCore::Definition::War &);
    // No separate body
    GameCore::Definition::War & operator=(GameCore::Definition::War &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2277a60
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295d020
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2319130
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231f410
    const char * GetTypeName() const;
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x221f5b0
    void SetDescription(const char * description);
    // No separate body
    const char * GetName() const;
    // XP2 declaration 0x221f610
    void SetName(const char * name);
    // No separate body
    const char * GetWarType() const;
    // XP2 declaration 0x221f670
    void SetWarType(const char * warType);
    // XP2 declaration 0x231f3e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_WarType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Name;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::WarCollectionBuilder
namespace GameCore::Definition {
class WarCollectionBuilder {
public:
    // XP2 declaration 0x221f6b0
    static GameCore::Definition::War * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f7b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f7c0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
