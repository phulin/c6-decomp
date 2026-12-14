#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class HeroClass : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2296a70
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2239a40
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x20e32f0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22dca70
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22dcfa0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_HeroClassTypeHash; }
    // Linux XP2 RVA 0x265b000
    [[nodiscard]] std::uint32_t GetArtifactGreatWorkTypeHash() const { return m_ArtifactGreatWorkTypeHash; }
    // Linux XP2 RVA 0x265b140
    [[nodiscard]] std::uint32_t GetCreationProjectTypeHash() const { return m_CreationProjectTypeHash; }
    // Linux XP2 RVA 0x265b280
    [[nodiscard]] std::uint32_t GetEpicGreatWorkTypeHash() const { return m_EpicGreatWorkTypeHash; }
    // Linux XP2 RVA 0x2c2c140
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const { return m_UnitTypeHash; }
    // Linux XP2 RVA 0x269ed80
    [[nodiscard]] const Era* GetDiscoveryMinEraReference() const { return m_DiscoveryMinEraReference; }
    // Linux XP2 RVA 0x2296a90
    void SetDiscoveryMinEraReference(const Era* discoveryMinEraReference) { m_DiscoveryMinEraReference = discoveryMinEraReference; }
    // Linux XP2 RVA 0x265a6a0
    [[nodiscard]] const Unit* GetUnitReference() const { return m_UnitReference; }
    // Linux XP2 RVA 0x2296ac0
    void SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }

    // XP2 declaration 0x20e32e0
    const char * GetTypeName() const;
    // XP2 declaration 0x21fe780
    void SetArtifactGreatWorkType(const char * artifactGreatWorkType);
    // XP2 declaration 0x21fe800
    void SetCreationProjectType(const char * creationProjectType);
    // XP2 declaration 0x21fe840
    void SetDescription(const char * description);
    // XP2 declaration 0x21fe860
    void SetDiscoveryMinEraType(const char * discoveryMinEraType);
    // XP2 declaration 0x21fe8e0
    void SetEpicGreatWorkType(const char * epicGreatWorkType);
    // XP2 declaration 0x21fe960
    void SetHeroClassType(const char * heroClassType);
    // XP2 declaration 0x21fe9a0
    void SetName(const char * name);
    // XP2 declaration 0x21fe9c0
    void SetUnitType(const char * unitType);
    HeroClass();
    virtual ~HeroClass();
    // XP2 declaration 0x231c9e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x265a750
    const char * GetName() const;
    // XP2 declaration 0x265b1e0
    const char * GetEpicGreatWorkType() const;
    // XP2 declaration 0x265b290
    const char * GetArtifactGreatWorkType() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_CreationProjectTypeHash;  // 0x18
    std::uint32_t m_HeroClassTypeHash;  // 0x1c
    std::uint32_t m_UnitTypeHash;  // 0x20
    std::uint32_t m_ArtifactGreatWorkTypeHash;  // 0x24
    std::uint32_t m_DiscoveryMinEraTypeHash;  // 0x28
    std::uint32_t m_EpicGreatWorkTypeHash;  // 0x2c
    std::string m_CreationProjectType;  // 0x30
    std::string m_HeroClassType;  // 0x38
    std::string m_UnitType;  // 0x40
    std::optional<std::string> m_ArtifactGreatWorkType;  // 0x48
    std::optional<std::string> m_DiscoveryMinEraType;  // 0x58
    std::optional<std::string> m_EpicGreatWorkType;  // 0x68
    std::string m_Description;  // 0x78
    std::string m_Name;  // 0x80
    const Era* m_DiscoveryMinEraReference;  // 0x88
    const Unit* m_UnitReference;  // 0x90
};

} // namespace GameCore::Definition
