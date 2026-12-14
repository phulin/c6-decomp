#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Governor_XP2 : public IProperties {
public:
    std::string m_GovernorType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2237680
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d4880
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2237690
    void SetIsAssignToMajor(bool assignToMajor) { m_AssignToMajor = assignToMajor; }

    bool m_AssignToMajor{};

    // Linux XP2 RVA 0x2b0d840
    [[nodiscard]] bool IsAssignToMajor() const { return m_AssignToMajor; }

    std::uint32_t m_GovernorTypeHash{};

    // Linux XP2 RVA 0x22d4db0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernorTypeHash; }

    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x2237640
    static void Construct();
    // XP2 declaration 0x227cb30
    // XP2 declaration 0x227cb60
    void Destruct();
    // XP2 declaration 0x231c500
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
