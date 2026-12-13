#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Era_XP1 : public IProperties {
public:
    std::optional<std::int32_t> m_GameEraMaximumTurns{};
    std::optional<std::int32_t> m_GameEraMinimumTurns{};

    // Linux XP2 RVA 0x299de10
    [[nodiscard]] std::optional<std::int32_t> GetGameEraMaximumTurns() const { return m_GameEraMaximumTurns; }
    // Linux XP2 RVA 0x299ddf0
    [[nodiscard]] std::optional<std::int32_t> GetGameEraMinimumTurns() const { return m_GameEraMinimumTurns; }

    std::uint32_t m_EraTypeHash{};
    std::int32_t m_LiberatedEnvoys{};

    // Linux XP2 RVA 0x2b25ae0
    [[nodiscard]] std::int32_t GetLiberatedEnvoys() const { return m_LiberatedEnvoys; }
    // Linux XP2 RVA 0x22c91d0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EraTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Era_XP1
    // XP2 declaration 0x2232e80
    Era_XP1();
    // XP2 declaration 0x227ba60
    // XP2 declaration 0x227ba90
    virtual ~Era_XP1();  // virtual slot 0
    // No separate body
    Era_XP1(const GameCore::Definition::Era_XP1 &);
    // No separate body
    Era_XP1(GameCore::Definition::Era_XP1 &&);
    // No separate body
    GameCore::Definition::Era_XP1 & operator=(const GameCore::Definition::Era_XP1 &);
    // No separate body
    GameCore::Definition::Era_XP1 & operator=(GameCore::Definition::Era_XP1 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2232ed0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c8ca0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231be20
    const char * GetTypeName() const;
    // No separate body
    const char * GetEraType() const;
    // No separate body
    uint32 GetEraTypeHash() const;
    // XP2 declaration 0x21f7f40
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2232ee0
    void SetGameEraMaximumTurns(const GameCore::Optional<int> & gameEraMaximumTurns);
    // XP2 declaration 0x2232ef0
    void SetGameEraMinimumTurns(const GameCore::Optional<int> & gameEraMinimumTurns);
    // XP2 declaration 0x2232f00
    void SetLiberatedEnvoys(int32 liberatedEnvoys);
    // XP2 declaration 0x231bdf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_EraType;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Era_XP1CollectionBuilder
namespace GameCore::Definition {
class Era_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21f7f80
    static GameCore::Definition::Era_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f80f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f8100
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
