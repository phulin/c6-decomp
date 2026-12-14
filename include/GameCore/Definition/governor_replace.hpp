#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GovernorReplace : public IProperties {
public:
    std::string m_ReplacesGovernorType{};
    std::string m_UniqueGovernorType{};

    std::int32_t m_DatabaseRowId{};
    const Governor* m_ReplacementGovernorReference{};

    // Linux XP2 RVA 0x2295ae0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2237430
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d74f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2295b00
    void SetBaseGovernorReference(const Governor* baseGovernorReference) { m_BaseGovernorReference = baseGovernorReference; }
    // Linux XP2 RVA 0x2295b30
    void SetReplacementGovernorReference(const Governor* replacementGovernorReference) { m_ReplacementGovernorReference = replacementGovernorReference; }

    const Governor* m_BaseGovernorReference{};

    // Linux XP2 RVA 0x2b0d5b0
    [[nodiscard]] const Governor* GetBaseGovernorReference() const { return m_BaseGovernorReference; }

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2b0d5c0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

    void SetReplacesGovernorType(const char * replacesGovernorType);
    void SetUniqueGovernorType(const char * uniqueGovernorType);
    // XP2 declaration 0x22373d0
    static void Construct();
    // XP2 declaration 0x227cae0
    // XP2 declaration 0x227cb10
    void Destruct();
    // XP2 declaration 0x231c6c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
