#pragma once

#include "c6/starting_grants.hpp"

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Civic_XP2 : public IProperties {
public:
    std::string m_CivicType{};

    // Linux XP2 RVA 0x21ef810
    void SetCivicType(const char* value) {
        m_CivicType = value ? value : "";
        m_CivicTypeHash = value ? c6::initialization::MakeHash(m_CivicType.c_str()) : 0;
    }
    // Linux XP2 RVA 0x22298e0
    Civic_XP2() = default;
    // Linux XP2 RVA 0x2229930
    void SetIsHiddenUntilPrereqComplete(bool value) { m_HiddenUntilPrereqComplete = value; }
    // Linux XP2 RVA 0x2229940
    void SetIsRandomPrereqs(bool value) { m_RandomPrereqs = value; }

    bool m_RandomPrereqs{};
    bool m_HiddenUntilPrereqComplete{};

    // Linux XP2 RVA 0x2a81130
    [[nodiscard]] bool IsHiddenUntilPrereqComplete() const { return m_HiddenUntilPrereqComplete; }
    // Linux XP2 RVA 0x297af70
    [[nodiscard]] bool IsRandomPrereqs() const { return m_RandomPrereqs; }

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CivicTypeHash{};

    // Linux XP2 RVA 0x22b6c00
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CivicTypeHash; }
    // Linux XP2 RVA 0x2229920
    void SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

#if 0 // XP2 scaffold
// GameCore::Definition::Civic_XP2
    // XP2 declaration 0x2279cd0
    // XP2 declaration 0x2279d00
    virtual ~Civic_XP2();  // virtual slot 0
    // No separate body
    Civic_XP2(const GameCore::Definition::Civic_XP2 &);
    // No separate body
    Civic_XP2(GameCore::Definition::Civic_XP2 &&);
    // No separate body
    GameCore::Definition::Civic_XP2 & operator=(const GameCore::Definition::Civic_XP2 &);
    // No separate body
    GameCore::Definition::Civic_XP2 & operator=(GameCore::Definition::Civic_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b66d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231b300
    const char * GetTypeName() const;
    // No separate body
    const char * GetCivicType() const;
    // No separate body
    uint32 GetCivicTypeHash() const;
    // XP2 declaration 0x231b2d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    uint32 m_CollectionIndex;  // offset 0x14
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Civic_XP2CollectionBuilder
namespace GameCore::Definition {
class Civic_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21ef910
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef920
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
