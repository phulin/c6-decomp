#pragma once

#include "xp2/types.hpp"

#include "c6/initialization/starting_grants.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Civic_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CivicTypeHash{};
    std::string m_CivicType{};
    bool m_HiddenUntilPrereqComplete{};
    bool m_RandomPrereqs{};

    // Linux XP2 RVA 0x22b66d0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x21ef810
    void SetCivicType(const char* value) {
        m_CivicType = value ? value : "";
        m_CivicTypeHash = value ? c6::initialization::MakeHash(m_CivicType.c_str()) : 0;
    }
    Civic_XP2();
    // Linux XP2 RVA 0x2229930
    void SetIsHiddenUntilPrereqComplete(bool value) { m_HiddenUntilPrereqComplete = value; }
    // Linux XP2 RVA 0x2229940
    void SetIsRandomPrereqs(bool value) { m_RandomPrereqs = value; }

    // Linux XP2 RVA 0x2a81130
    [[nodiscard]] bool IsHiddenUntilPrereqComplete() const { return m_HiddenUntilPrereqComplete; }
    // Linux XP2 RVA 0x297af70
    [[nodiscard]] bool IsRandomPrereqs() const { return m_RandomPrereqs; }

    // Linux XP2 RVA 0x22b6c00
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CivicTypeHash; }
    // Linux XP2 RVA 0x2229920
    void SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

    ~Civic_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
