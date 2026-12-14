#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class Visibility_XP2 : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2277810
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x23180e0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2318610
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_VisibilityTypeHash; }
    // Linux XP2 RVA 0x2277820
    void SetIsEspionageViewAll(bool espionageViewAll) { m_EspionageViewAll = espionageViewAll; }
    // Linux XP2 RVA 0x2277830
    void SetIsEspionageViewCapital(bool espionageViewCapital) { m_EspionageViewCapital = espionageViewCapital; }

    // XP2 declaration 0x221f0f0
    void SetVisibilityType(const char * visibilityType);
    Visibility_XP2();
    virtual ~Visibility_XP2();
    // XP2 declaration 0x231f320
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231f350
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_VisibilityTypeHash;  // 0x18
    std::string m_VisibilityType;  // 0x20
    bool m_EspionageViewAll;  // 0x28
    bool m_EspionageViewCapital;  // 0x28
};

} // namespace GameCore::Definition
