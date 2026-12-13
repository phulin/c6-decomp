#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Governor_XP2 : public IProperties {
public:
    bool m_AssignToMajor{};

    // Linux XP2 RVA 0x2b0d840
    [[nodiscard]] bool IsAssignToMajor() const { return m_AssignToMajor; }

    std::uint32_t m_GovernorTypeHash{};

    // Linux XP2 RVA 0x22d4db0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernorTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Governor_XP2
    // XP2 declaration 0x2237640
    Governor_XP2();
    // XP2 declaration 0x227cb30
    // XP2 declaration 0x227cb60
    virtual ~Governor_XP2();  // virtual slot 0
    // No separate body
    Governor_XP2(const GameCore::Definition::Governor_XP2 &);
    // No separate body
    Governor_XP2(GameCore::Definition::Governor_XP2 &&);
    // No separate body
    GameCore::Definition::Governor_XP2 & operator=(const GameCore::Definition::Governor_XP2 &);
    // No separate body
    GameCore::Definition::Governor_XP2 & operator=(GameCore::Definition::Governor_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2237680
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d4880
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231c530
    const char * GetTypeName() const;
    // XP2 declaration 0x2237690
    void SetIsAssignToMajor(bool assignToMajor);
    // No separate body
    const char * GetGovernorType() const;
    // No separate body
    uint32 GetGovernorTypeHash() const;
    // XP2 declaration 0x21fc100
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x231c500
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GovernorType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Governor_XP2CollectionBuilder
namespace GameCore::Definition {
class Governor_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21fc140
    static GameCore::Definition::Governor_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fc1e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fc1f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
