#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Government_XP2 : public IProperties {
public:
    std::uint32_t m_GovernmentTypeHash{};
    std::int32_t m_Favor{};

    // Linux XP2 RVA 0x21d5bf0
    [[nodiscard]] std::int32_t GetFavor() const { return m_Favor; }
    // Linux XP2 RVA 0x21d6fc0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernmentTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Government_XP2
    // XP2 declaration 0x22367f0
    Government_XP2();
    // XP2 declaration 0x227c6f0
    // XP2 declaration 0x227c720
    virtual ~Government_XP2();  // virtual slot 0
    // No separate body
    Government_XP2(const GameCore::Definition::Government_XP2 &);
    // No separate body
    Government_XP2(GameCore::Definition::Government_XP2 &&);
    // No separate body
    GameCore::Definition::Government_XP2 & operator=(const GameCore::Definition::Government_XP2 &);
    // No separate body
    GameCore::Definition::Government_XP2 & operator=(GameCore::Definition::Government_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236830
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d1fe0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231c3a0
    const char * GetTypeName() const;
    // XP2 declaration 0x2236840
    void SetFavor(int32 favor);
    // No separate body
    const char * GetGovernmentType() const;
    // No separate body
    uint32 GetGovernmentTypeHash() const;
    // XP2 declaration 0x21fb2e0
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x231c370
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GovernmentType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Government_XP2CollectionBuilder
namespace GameCore::Definition {
class Government_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21fb320
    static GameCore::Definition::Government_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb3c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb3d0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
