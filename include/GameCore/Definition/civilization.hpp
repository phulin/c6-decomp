#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Civilization : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    CityNameReferenceCollection m_CityNameCollection{};
    ReligionReferenceCollection m_ReligionCollection{};
    StartBiasFeatureReferenceCollection m_StartBiasFeatureCollection{};
    StartBiasResourceReferenceCollection m_StartBiasResourceCollection{};
    StartBiasRiverReferenceCollection m_StartBiasRiverCollection{};
    StartBiasTerrainReferenceCollection m_StartBiasTerrainCollection{};

    // Linux XP2 RVA 0x2289700
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2229a80
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b7500
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2229a90
    void SetRandomCityNameDepth(std::int32_t randomCityNameDepth) { m_RandomCityNameDepth = randomCityNameDepth; }
    // Linux XP2 RVA 0x22899e0
    void SetCitizenNameCollection(CivilizationCitizenNameReferenceCollection&& citizenNameCollection) { m_CitizenNameCollection = std::move(citizenNameCollection); }
    // Linux XP2 RVA 0x2289d60
    void SetCityNameCollection(CityNameReferenceCollection&& cityNameCollection) { m_CityNameCollection = std::move(cityNameCollection); }
    // Linux XP2 RVA 0x217a4a0
    [[nodiscard]] const ReligionReferenceCollection& GetReligionCollection() const { return m_ReligionCollection; }
    // Linux XP2 RVA 0x228a0e0
    void SetReligionCollection(ReligionReferenceCollection&& religionCollection) { m_ReligionCollection = std::move(religionCollection); }
    // Linux XP2 RVA 0x228a460
    void SetStartBiasFeatureCollection(StartBiasFeatureReferenceCollection&& startBiasFeatureCollection) { m_StartBiasFeatureCollection = std::move(startBiasFeatureCollection); }
    // Linux XP2 RVA 0x228a7e0
    void SetStartBiasResourceCollection(StartBiasResourceReferenceCollection&& startBiasResourceCollection) { m_StartBiasResourceCollection = std::move(startBiasResourceCollection); }
    // Linux XP2 RVA 0x228ab60
    void SetStartBiasRiverCollection(StartBiasRiverReferenceCollection&& startBiasRiverCollection) { m_StartBiasRiverCollection = std::move(startBiasRiverCollection); }
    // Linux XP2 RVA 0x228aee0
    void SetStartBiasTerrainCollection(StartBiasTerrainReferenceCollection&& startBiasTerrainCollection) { m_StartBiasTerrainCollection = std::move(startBiasTerrainCollection); }
    // Linux XP2 RVA 0x228afa0
    void SetTraitCollection(TraitReferenceCollection&& traitCollection) { m_TraitCollection = std::move(traitCollection); }

    std::string m_Adjective{};
    std::string m_CivilizationType{};
    std::string m_StartingCivilizationLevelType{};
    std::optional<std::string> m_Description{};
    std::string m_Name{};
    DefinitionReferenceCollection<CivilizationCitizenName> m_CitizenNameCollection{};
    DefinitionReferenceCollection<Trait> m_TraitCollection{};

    // Linux XP2 RVA 0x28e8a60
    [[nodiscard]] const char* GetAdjective() const { return m_Adjective.c_str(); }
    // Linux XP2 RVA 0x29b3640
    [[nodiscard]] const DefinitionReferenceCollection<CivilizationCitizenName>& GetCitizenNameCollection() const { return m_CitizenNameCollection; }
    // Linux XP2 RVA 0x1fce2b0
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x28e8a20
    [[nodiscard]] const char* GetDescription() const { return m_Description ? m_Description->c_str() : nullptr; }
    // Linux XP2 RVA 0x264cfe0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x28e8a50
    [[nodiscard]] const char* GetStartingCivilizationLevelType() const { return m_StartingCivilizationLevelType.c_str(); }
    // Linux XP2 RVA 0x2425a00
    [[nodiscard]] const DefinitionReferenceCollection<Trait>& GetTraitCollection() const { return m_TraitCollection; }
    // Linux XP2 RVA 0x231b360
    [[nodiscard]] const char* GetTypeName() const { return m_CivilizationType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CivilizationTypeHash{};
    std::int32_t m_RandomCityNameDepth{};

    // Linux XP2 RVA 0x263d690
    [[nodiscard]] std::uint32_t GetCivilizationTypeHash() const { return m_CivilizationTypeHash; }
    // Linux XP2 RVA 0x25e6f70
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2a02110
    [[nodiscard]] std::int32_t GetRandomCityNameDepth() const { return m_RandomCityNameDepth; }
    // Linux XP2 RVA 0x1fce710
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CivilizationTypeHash; }

    // XP2 declaration 0x21ef930
    void SetAdjective(const char * adjective);
    // XP2 declaration 0x21ef950
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x21ef990
    void SetDescription(const char * description);
    // XP2 declaration 0x21ef9f0
    void SetEthnicity(const char * ethnicity);
    // XP2 declaration 0x21efa50
    void SetName(const char * name);
    // XP2 declaration 0x21efa70
    void SetStartingCivilizationLevelType(const char * startingCivilizationLevelType);
    // XP2 declaration 0x2229950
    static void Construct();
    // XP2 declaration 0x2279d90
    // XP2 declaration 0x2279e40
    void Destruct();
    // XP2 declaration 0x231b330
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
