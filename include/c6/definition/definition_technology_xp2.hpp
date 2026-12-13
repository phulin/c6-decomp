#pragma once

#include "c6/starting_grants.hpp"

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Technology_XP2 : public IProperties {
public:
    std::string m_TechnologyType{};

    // Linux XP2 RVA 0x2219ac0
    void SetTechnologyType(const char* value) {
        m_TechnologyType = value ? value : "";
        m_TechnologyTypeHash = value ? c6::initialization::MakeHash(m_TechnologyType.c_str()) : 0;
    }
    // Linux XP2 RVA 0x2271e70
    Technology_XP2() = default;
    // Linux XP2 RVA 0x2271ec0
    void SetIsHiddenUntilPrereqComplete(bool value) { m_HiddenUntilPrereqComplete = value; }
    // Linux XP2 RVA 0x2271ed0
    void SetIsRandomPrereqs(bool value) { m_RandomPrereqs = value; }

    bool m_RandomPrereqs{};
    bool m_HiddenUntilPrereqComplete{};

    // Linux XP2 RVA 0x2b8e690
    [[nodiscard]] bool IsHiddenUntilPrereqComplete() const { return m_HiddenUntilPrereqComplete; }
    // Linux XP2 RVA 0x2a2e730
    [[nodiscard]] bool IsRandomPrereqs() const { return m_RandomPrereqs; }

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_TechnologyTypeHash{};

    // Linux XP2 RVA 0x230abb0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TechnologyTypeHash; }
    // Linux XP2 RVA 0x2271eb0
    void SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

#if 0 // XP2 scaffold
// GameCore::Definition::Technology_XP2
    // XP2 declaration 0x2280c80
    // XP2 declaration 0x2280cb0
    virtual ~Technology_XP2();  // virtual slot 0
    // No separate body
    Technology_XP2(const GameCore::Definition::Technology_XP2 &);
    // No separate body
    Technology_XP2(GameCore::Definition::Technology_XP2 &&);
    // No separate body
    GameCore::Definition::Technology_XP2 & operator=(const GameCore::Definition::Technology_XP2 &);
    // No separate body
    GameCore::Definition::Technology_XP2 & operator=(GameCore::Definition::Technology_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230a680
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231e8f0
    const char * GetTypeName() const;
    // No separate body
    const char * GetTechnologyType() const;
    // No separate body
    uint32 GetTechnologyTypeHash() const;
    // XP2 declaration 0x231e8c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    uint32 m_CollectionIndex;  // offset 0x14
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Technology_XP2CollectionBuilder
namespace GameCore::Definition {
class Technology_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2219bc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219bd0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
