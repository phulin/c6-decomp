#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::SecretSociety
namespace GameCore::Definition {
class SecretSociety : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226e250
    SecretSociety();
    // XP2 declaration 0x2280370
    // XP2 declaration 0x22803e0
    virtual ~SecretSociety();  // virtual slot 0
    // No separate body
    SecretSociety(const GameCore::Definition::SecretSociety &);
    // No separate body
    SecretSociety(GameCore::Definition::SecretSociety &&);
    // No separate body
    GameCore::Definition::SecretSociety & operator=(const GameCore::Definition::SecretSociety &);
    // No separate body
    GameCore::Definition::SecretSociety & operator=(GameCore::Definition::SecretSociety &&);
    // XP2 declaration 0x2295350
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226e370
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2118ee0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2304480
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x23049a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e3a0
    const char * GetTypeName() const;
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x2217750
    void SetDescription(const char * description);
    // XP2 declaration 0x2dcec40
    int32 GetDiscoverAtBarbarianCampBaseChance() const;
    // XP2 declaration 0x226e380
    void SetDiscoverAtBarbarianCampBaseChance(int32 discoverAtBarbarianCampBaseChance);
    // XP2 declaration 0x2dcec50
    int32 GetDiscoverAtCityStateBaseChance() const;
    // XP2 declaration 0x226e390
    void SetDiscoverAtCityStateBaseChance(int32 discoverAtCityStateBaseChance);
    // XP2 declaration 0x2dcec60
    int32 GetDiscoverAtGoodyHutBaseChance() const;
    // XP2 declaration 0x226e3a0
    void SetDiscoverAtGoodyHutBaseChance(int32 discoverAtGoodyHutBaseChance);
    // XP2 declaration 0x2dcec30
    int32 GetDiscoverAtNaturalWonderBaseChance() const;
    // XP2 declaration 0x226e3b0
    void SetDiscoverAtNaturalWonderBaseChance(int32 discoverAtNaturalWonderBaseChance);
    // No separate body
    const char * GetDiscoveryText() const;
    // XP2 declaration 0x2217770
    void SetDiscoveryText(const char * discoveryText);
    // No separate body
    const char * GetGovernorType() const;
    // XP2 declaration 0x2217790
    void SetGovernorType(const char * governorType);
    // No separate body
    const char * GetIconString() const;
    // XP2 declaration 0x22177f0
    void SetIconString(const char * iconString);
    // No separate body
    const char * GetMembershipText() const;
    // XP2 declaration 0x2217810
    void SetMembershipText(const char * membershipText);
    // XP2 declaration 0x295d800
    const char * GetName() const;
    // XP2 declaration 0x2217830
    void SetName(const char * name);
    // No separate body
    const char * GetSecretSocietyType() const;
    // No separate body
    uint32 GetSecretSocietyTypeHash() const;
    // XP2 declaration 0x2217850
    void SetSecretSocietyType(const char * secretSocietyType);
    // No separate body
    const char * GetSmallIcon() const;
    // XP2 declaration 0x2217890
    void SetSmallIcon(const char * smallIcon);
    // XP2 declaration 0x2dceba0
    const GameCore::Definition::Governor * GetGovernorReference() const;
    // XP2 declaration 0x2320f60
    void SetGovernorReference(const GameCore::Definition::Governor * governorReference);
    // XP2 declaration 0x231e370
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_SecretSocietyTypeHash;  // offset 0x18
    int32 m_DiscoverAtBarbarianCampBaseChance;  // offset 0x1c
    int32 m_DiscoverAtCityStateBaseChance;  // offset 0x20
    int32 m_DiscoverAtGoodyHutBaseChance;  // offset 0x24
    int32 m_DiscoverAtNaturalWonderBaseChance;  // offset 0x28
    String::Basic m_IconString;  // offset 0x30
    String::Basic m_SecretSocietyType;  // offset 0x38
    String::Basic m_SmallIcon;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_GovernorType;  // offset 0x48
    String::Basic m_Description;  // offset 0x58
    String::Basic m_DiscoveryText;  // offset 0x60
    String::Basic m_MembershipText;  // offset 0x68
    String::Basic m_Name;  // offset 0x70
    const GameCore::Definition::Governor * m_GovernorReference;  // offset 0x78
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::SecretSocietyCollectionBuilder
namespace GameCore::Definition {
class SecretSocietyCollectionBuilder {
public:
    // XP2 declaration 0x22178b0
    static GameCore::Definition::SecretSociety * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217aa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217ab0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::SecretSocietyGovernorReferencePropertyBuilder
namespace GameCore::Definition {
class SecretSocietyGovernorReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::SecretSocietyGovernorReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320f40
    static const char * GetPropertySql();
    // XP2 declaration 0x2320f50
    static void AssignProperty(GameCore::Definition::SecretSociety * secretSociety, const GameCore::Definition::Governor * governorReference);
};
}
#endif // XP2 scaffold
