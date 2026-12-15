#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class HeroClass : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::uint32_t GetArtifactGreatWorkTypeHash() const;
    [[nodiscard]] std::uint32_t GetCreationProjectTypeHash() const;
    [[nodiscard]] std::uint32_t GetEpicGreatWorkTypeHash() const;
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const;
    [[nodiscard]] const Era* GetDiscoveryMinEraReference() const;
    void SetDiscoveryMinEraReference(const Era* discoveryMinEraReference);
    [[nodiscard]] const Unit* GetUnitReference() const;
    void SetUnitReference(const Unit* unitReference);

    const char * GetTypeName() const;
    void SetArtifactGreatWorkType(const char * artifactGreatWorkType);
    void SetCreationProjectType(const char * creationProjectType);
    void SetDescription(const char * description);
    void SetDiscoveryMinEraType(const char * discoveryMinEraType);
    void SetEpicGreatWorkType(const char * epicGreatWorkType);
    void SetHeroClassType(const char * heroClassType);
    void SetName(const char * name);
    void SetUnitType(const char * unitType);
    HeroClass();
    virtual ~HeroClass();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetName() const;
    const char * GetEpicGreatWorkType() const;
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
