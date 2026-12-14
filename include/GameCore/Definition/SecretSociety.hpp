#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class SecretSociety : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2295350
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226e370
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2118ee0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2304480
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x23049a0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_SecretSocietyTypeHash; }
    // Linux XP2 RVA 0x2dcec40
    [[nodiscard]] std::int32_t GetDiscoverAtBarbarianCampBaseChance() const { return m_DiscoverAtBarbarianCampBaseChance; }
    // Linux XP2 RVA 0x226e380
    void SetDiscoverAtBarbarianCampBaseChance(std::int32_t discoverAtBarbarianCampBaseChance) { m_DiscoverAtBarbarianCampBaseChance = discoverAtBarbarianCampBaseChance; }
    // Linux XP2 RVA 0x2dcec50
    [[nodiscard]] std::int32_t GetDiscoverAtCityStateBaseChance() const { return m_DiscoverAtCityStateBaseChance; }
    // Linux XP2 RVA 0x226e390
    void SetDiscoverAtCityStateBaseChance(std::int32_t discoverAtCityStateBaseChance) { m_DiscoverAtCityStateBaseChance = discoverAtCityStateBaseChance; }
    // Linux XP2 RVA 0x2dcec60
    [[nodiscard]] std::int32_t GetDiscoverAtGoodyHutBaseChance() const { return m_DiscoverAtGoodyHutBaseChance; }
    // Linux XP2 RVA 0x226e3a0
    void SetDiscoverAtGoodyHutBaseChance(std::int32_t discoverAtGoodyHutBaseChance) { m_DiscoverAtGoodyHutBaseChance = discoverAtGoodyHutBaseChance; }
    // Linux XP2 RVA 0x2dcec30
    [[nodiscard]] std::int32_t GetDiscoverAtNaturalWonderBaseChance() const { return m_DiscoverAtNaturalWonderBaseChance; }
    // Linux XP2 RVA 0x226e3b0
    void SetDiscoverAtNaturalWonderBaseChance(std::int32_t discoverAtNaturalWonderBaseChance) { m_DiscoverAtNaturalWonderBaseChance = discoverAtNaturalWonderBaseChance; }
    // Linux XP2 RVA 0x2dceba0
    [[nodiscard]] const Governor* GetGovernorReference() const { return m_GovernorReference; }
    // Linux XP2 RVA 0x2320f60
    void SetGovernorReference(const Governor* governorReference) { m_GovernorReference = governorReference; }

    // XP2 declaration 0x2217750
    void SetDescription(const char * description);
    // XP2 declaration 0x2217770
    void SetDiscoveryText(const char * discoveryText);
    // XP2 declaration 0x2217790
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x22177f0
    void SetIconString(const char * iconString);
    // XP2 declaration 0x2217810
    void SetMembershipText(const char * membershipText);
    // XP2 declaration 0x2217830
    void SetName(const char * name);
    // XP2 declaration 0x2217850
    void SetSecretSocietyType(const char * secretSocietyType);
    // XP2 declaration 0x2217890
    void SetSmallIcon(const char * smallIcon);
    SecretSociety();
    virtual ~SecretSociety();
    // XP2 declaration 0x231e370
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e3a0
    const char * GetTypeName() const;
    // XP2 declaration 0x295d800
    const char * GetName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_SecretSocietyTypeHash;  // 0x18
    std::int32_t m_DiscoverAtBarbarianCampBaseChance;  // 0x1c
    std::int32_t m_DiscoverAtCityStateBaseChance;  // 0x20
    std::int32_t m_DiscoverAtGoodyHutBaseChance;  // 0x24
    std::int32_t m_DiscoverAtNaturalWonderBaseChance;  // 0x28
    std::string m_IconString;  // 0x30
    std::string m_SecretSocietyType;  // 0x38
    std::string m_SmallIcon;  // 0x40
    std::optional<std::string> m_GovernorType;  // 0x48
    std::string m_Description;  // 0x58
    std::string m_DiscoveryText;  // 0x60
    std::string m_MembershipText;  // 0x68
    std::string m_Name;  // 0x70
    const Governor* m_GovernorReference;  // 0x78
};

} // namespace GameCore::Definition
