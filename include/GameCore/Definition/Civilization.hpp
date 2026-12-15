#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Civilization : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CivilizationTypeHash{};
    std::int32_t m_RandomCityNameDepth{};
    std::string m_Adjective{};
    std::string m_CivilizationType{};
    std::string m_StartingCivilizationLevelType{};
    std::optional<std::string> m_Description{};
    std::optional<std::string> m_Ethnicity{};
    std::string m_Name{};
    DefinitionReferenceCollection<CivilizationCitizenName> m_CitizenNameCollection{};
    CityNameReferenceCollection m_CityNameCollection{};
    ReligionReferenceCollection m_ReligionCollection{};
    StartBiasFeatureReferenceCollection m_StartBiasFeatureCollection{};
    StartBiasResourceReferenceCollection m_StartBiasResourceCollection{};
    StartBiasRiverReferenceCollection m_StartBiasRiverCollection{};
    StartBiasTerrainReferenceCollection m_StartBiasTerrainCollection{};
    DefinitionReferenceCollection<Trait> m_TraitCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetRandomCityNameDepth(std::int32_t randomCityNameDepth);
    void SetCitizenNameCollection(CivilizationCitizenNameReferenceCollection&& citizenNameCollection);
    void SetCityNameCollection(CityNameReferenceCollection&& cityNameCollection);
    [[nodiscard]] const ReligionReferenceCollection& GetReligionCollection() const;
    void SetReligionCollection(ReligionReferenceCollection&& religionCollection);
    void SetStartBiasFeatureCollection(StartBiasFeatureReferenceCollection&& startBiasFeatureCollection);
    void SetStartBiasResourceCollection(StartBiasResourceReferenceCollection&& startBiasResourceCollection);
    void SetStartBiasRiverCollection(StartBiasRiverReferenceCollection&& startBiasRiverCollection);
    void SetStartBiasTerrainCollection(StartBiasTerrainReferenceCollection&& startBiasTerrainCollection);
    void SetTraitCollection(TraitReferenceCollection&& traitCollection);

    [[nodiscard]] const char* GetAdjective() const;
    [[nodiscard]] const DefinitionReferenceCollection<CivilizationCitizenName>& GetCitizenNameCollection() const;
    [[nodiscard]] const char* GetCivilizationType() const;
    [[nodiscard]] const char* GetDescription() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const char* GetStartingCivilizationLevelType() const;
    [[nodiscard]] const DefinitionReferenceCollection<Trait>& GetTraitCollection() const;
    [[nodiscard]] const char* GetTypeName() const;

    [[nodiscard]] std::uint32_t GetCivilizationTypeHash() const;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetRandomCityNameDepth() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetAdjective(const char * adjective);
    void SetCivilizationType(const char * civilizationType);
    void SetDescription(const char * description);
    void SetEthnicity(const char * ethnicity);
    void SetName(const char * name);
    void SetStartingCivilizationLevelType(const char * startingCivilizationLevelType);
    Civilization();
    ~Civilization() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
