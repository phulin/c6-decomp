#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class SecretSociety : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::int32_t GetDiscoverAtBarbarianCampBaseChance() const;
    void SetDiscoverAtBarbarianCampBaseChance(std::int32_t discoverAtBarbarianCampBaseChance);
    [[nodiscard]] std::int32_t GetDiscoverAtCityStateBaseChance() const;
    void SetDiscoverAtCityStateBaseChance(std::int32_t discoverAtCityStateBaseChance);
    [[nodiscard]] std::int32_t GetDiscoverAtGoodyHutBaseChance() const;
    void SetDiscoverAtGoodyHutBaseChance(std::int32_t discoverAtGoodyHutBaseChance);
    [[nodiscard]] std::int32_t GetDiscoverAtNaturalWonderBaseChance() const;
    void SetDiscoverAtNaturalWonderBaseChance(std::int32_t discoverAtNaturalWonderBaseChance);
    [[nodiscard]] const Governor* GetGovernorReference() const;
    void SetGovernorReference(const Governor* governorReference);

    void SetDescription(const char * description);
    void SetDiscoveryText(const char * discoveryText);
    void SetGovernorType(const char * governorType);
    void SetIconString(const char * iconString);
    void SetMembershipText(const char * membershipText);
    void SetName(const char * name);
    void SetSecretSocietyType(const char * secretSocietyType);
    void SetSmallIcon(const char * smallIcon);
    SecretSociety();
    virtual ~SecretSociety();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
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
