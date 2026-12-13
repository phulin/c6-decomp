#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class TargetType : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TargetTypeHash{};

    // Linux XP2 RVA 0x2169a20
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2169c40
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TargetTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::TargetType
    // XP2 declaration 0x2270970
    TargetType();
    // XP2 declaration 0x2280a10
    // XP2 declaration 0x2280a40
    virtual ~TargetType();  // virtual slot 0
    // No separate body
    TargetType(const GameCore::Definition::TargetType &);
    // No separate body
    TargetType(GameCore::Definition::TargetType &&);
    // No separate body
    GameCore::Definition::TargetType & operator=(const GameCore::Definition::TargetType &);
    // No separate body
    GameCore::Definition::TargetType & operator=(GameCore::Definition::TargetType &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22709b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2309660
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231e830
    const char * GetTypeName() const;
    // XP2 declaration 0x213d7a0
    const char * GetTargetType() const;
    // No separate body
    uint32 GetTargetTypeHash() const;
    // XP2 declaration 0x22193e0
    void SetTargetType(const char * targetType);
    // XP2 declaration 0x231e800
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_TargetType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::TargetTypeCollectionBuilder
namespace GameCore::Definition {
class TargetTypeCollectionBuilder {
public:
    // XP2 declaration 0x2219420
    static GameCore::Definition::TargetType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22194a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22194b0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
