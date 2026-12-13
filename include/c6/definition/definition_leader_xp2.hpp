#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Leader_XP2 : public IProperties {
public:
    std::optional<std::string> m_MinorCivBonusType{};

    // Linux XP2 RVA 0x2b35350
    [[nodiscard]] const char* GetMinorCivBonusType() const { return m_MinorCivBonusType ? m_MinorCivBonusType->c_str() : nullptr; }

    std::uint32_t m_LeaderTypeHash{};

    // Linux XP2 RVA 0x22e2fc0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_LeaderTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Leader_XP2
    // XP2 declaration 0x223e0b0
    Leader_XP2();
    // XP2 declaration 0x227dc80
    // XP2 declaration 0x227dcb0
    virtual ~Leader_XP2();  // virtual slot 0
    // No separate body
    Leader_XP2(const GameCore::Definition::Leader_XP2 &);
    // No separate body
    Leader_XP2(GameCore::Definition::Leader_XP2 &&);
    // No separate body
    GameCore::Definition::Leader_XP2 & operator=(const GameCore::Definition::Leader_XP2 &);
    // No separate body
    GameCore::Definition::Leader_XP2 & operator=(GameCore::Definition::Leader_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223e110
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e2a90
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231cd20
    const char * GetTypeName() const;
    // No separate body
    const char * GetLeaderType() const;
    // No separate body
    uint32 GetLeaderTypeHash() const;
    // XP2 declaration 0x22017b0
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x22017f0
    void SetMinorCivBonusType(const char * minorCivBonusType);
    // No separate body
    bool IsOceanStart() const;
    // XP2 declaration 0x223e120
    void SetIsOceanStart(bool oceanStart);
    // XP2 declaration 0x231ccf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_LeaderType;  // offset 0x20
    bool m_OceanStart : 1;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Leader_XP2CollectionBuilder
namespace GameCore::Definition {
class Leader_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2201850
    static GameCore::Definition::Leader_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201930
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201940
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
