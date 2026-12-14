#pragma once

#include "xp2/types.hpp"

#include "c6/initialization/starting_grants.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Technology_XP2 : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x230a680
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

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

    // XP2 declaration 0x2280c80
    // XP2 declaration 0x2280cb0
    void Destruct();
    // XP2 declaration 0x231e8c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e8f0
    const char * GetTypeName() const;
};
}
