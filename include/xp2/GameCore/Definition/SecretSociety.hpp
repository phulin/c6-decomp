#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class SecretSociety : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2118ee0
    uint32_t GetCollectionIndex() const;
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
    // XP2 declaration 0x226e250
    SecretSociety();
    // XP2 declaration 0x226e370
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226e380
    void SetDiscoverAtBarbarianCampBaseChance(int32_t discoverAtBarbarianCampBaseChance);
    // XP2 declaration 0x226e390
    void SetDiscoverAtCityStateBaseChance(int32_t discoverAtCityStateBaseChance);
    // XP2 declaration 0x226e3a0
    void SetDiscoverAtGoodyHutBaseChance(int32_t discoverAtGoodyHutBaseChance);
    // XP2 declaration 0x226e3b0
    void SetDiscoverAtNaturalWonderBaseChance(int32_t discoverAtNaturalWonderBaseChance);
    // XP2 declaration 0x2280370
    // XP2 declaration 0x22803e0
    virtual ~SecretSociety();
    // XP2 declaration 0x2295350
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2304480
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x23049a0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231e370
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e3a0
    const char * GetTypeName() const;
    // XP2 declaration 0x2320f60
    void SetGovernorReference(const GameCore::Definition::Governor * governorReference);
    // XP2 declaration 0x295d800
    const char * GetName() const;
    // XP2 declaration 0x2dceba0
    const GameCore::Definition::Governor * GetGovernorReference() const;
    // XP2 declaration 0x2dcec30
    int32_t GetDiscoverAtNaturalWonderBaseChance() const;
    // XP2 declaration 0x2dcec40
    int32_t GetDiscoverAtBarbarianCampBaseChance() const;
    // XP2 declaration 0x2dcec50
    int32_t GetDiscoverAtCityStateBaseChance() const;
    // XP2 declaration 0x2dcec60
    int32_t GetDiscoverAtGoodyHutBaseChance() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_SecretSocietyTypeHash;  // 0x18
    int32_t m_DiscoverAtBarbarianCampBaseChance;  // 0x1c
    int32_t m_DiscoverAtCityStateBaseChance;  // 0x20
    int32_t m_DiscoverAtGoodyHutBaseChance;  // 0x24
    int32_t m_DiscoverAtNaturalWonderBaseChance;  // 0x28
    String::Basic m_IconString;  // 0x30
    String::Basic m_SecretSocietyType;  // 0x38
    String::Basic m_SmallIcon;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_GovernorType;  // 0x48
    String::Basic m_Description;  // 0x58
    String::Basic m_DiscoveryText;  // 0x60
    String::Basic m_MembershipText;  // 0x68
    String::Basic m_Name;  // 0x70
    const GameCore::Definition::Governor * m_GovernorReference;  // 0x78
};

} // namespace xp2::GameCore::Definition
