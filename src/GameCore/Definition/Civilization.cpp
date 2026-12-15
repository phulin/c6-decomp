#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef930
void Civilization::SetAdjective(const char* adjective) {
    m_Adjective = adjective ? adjective : "";
}

// Linux XP2 RVA 0x21ef950
void Civilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
    m_CivilizationTypeHash = civilizationType ? GameCore::Utilities::MakeHash(civilizationType) : 0;
}

// Linux XP2 RVA 0x21ef990
void Civilization::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21ef9f0
void Civilization::SetEthnicity(const char* ethnicity) {
    if (ethnicity) m_Ethnicity = ethnicity;
    else m_Ethnicity.reset();
}

// Linux XP2 RVA 0x21efa50
void Civilization::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21efa70
void Civilization::SetStartingCivilizationLevelType(const char* startingCivilizationLevelType) {
    m_StartingCivilizationLevelType = startingCivilizationLevelType ? startingCivilizationLevelType : "";
}

// Linux XP2 RVA 0x2229950
Civilization::Civilization() = default;

// Linux XP2 RVA 0x2279d90
// Linux XP2 RVA 0x2279e40
Civilization::~Civilization() = default;

// Linux XP2 RVA 0x231b330
void Civilization::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2289700
    [[nodiscard]] std::int32_t Civilization::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2229a80
    void Civilization::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b7500
    void Civilization::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2229a90
    void Civilization::SetRandomCityNameDepth(std::int32_t randomCityNameDepth) { m_RandomCityNameDepth = randomCityNameDepth; }

    // Linux XP2 RVA 0x22899e0
    void Civilization::SetCitizenNameCollection(CivilizationCitizenNameReferenceCollection&& citizenNameCollection) { m_CitizenNameCollection = std::move(citizenNameCollection); }

    // Linux XP2 RVA 0x2289d60
    void Civilization::SetCityNameCollection(CityNameReferenceCollection&& cityNameCollection) { m_CityNameCollection = std::move(cityNameCollection); }

    // Linux XP2 RVA 0x217a4a0
    [[nodiscard]] const ReligionReferenceCollection& Civilization::GetReligionCollection() const { return m_ReligionCollection; }

    // Linux XP2 RVA 0x228a0e0
    void Civilization::SetReligionCollection(ReligionReferenceCollection&& religionCollection) { m_ReligionCollection = std::move(religionCollection); }

    // Linux XP2 RVA 0x228a460
    void Civilization::SetStartBiasFeatureCollection(StartBiasFeatureReferenceCollection&& startBiasFeatureCollection) { m_StartBiasFeatureCollection = std::move(startBiasFeatureCollection); }

    // Linux XP2 RVA 0x228a7e0
    void Civilization::SetStartBiasResourceCollection(StartBiasResourceReferenceCollection&& startBiasResourceCollection) { m_StartBiasResourceCollection = std::move(startBiasResourceCollection); }

    // Linux XP2 RVA 0x228ab60
    void Civilization::SetStartBiasRiverCollection(StartBiasRiverReferenceCollection&& startBiasRiverCollection) { m_StartBiasRiverCollection = std::move(startBiasRiverCollection); }

    // Linux XP2 RVA 0x228aee0
    void Civilization::SetStartBiasTerrainCollection(StartBiasTerrainReferenceCollection&& startBiasTerrainCollection) { m_StartBiasTerrainCollection = std::move(startBiasTerrainCollection); }

    // Linux XP2 RVA 0x228afa0
    void Civilization::SetTraitCollection(TraitReferenceCollection&& traitCollection) { m_TraitCollection = std::move(traitCollection); }

    // Linux XP2 RVA 0x28e8a60
    [[nodiscard]] const char* Civilization::GetAdjective() const { return m_Adjective.c_str(); }

    // Linux XP2 RVA 0x29b3640
    [[nodiscard]] const DefinitionReferenceCollection<CivilizationCitizenName>& Civilization::GetCitizenNameCollection() const { return m_CitizenNameCollection; }

    // Linux XP2 RVA 0x1fce2b0
    [[nodiscard]] const char* Civilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

    // Linux XP2 RVA 0x28e8a20
    [[nodiscard]] const char* Civilization::GetDescription() const { return m_Description ? m_Description->c_str() : nullptr; }

    // Linux XP2 RVA 0x264cfe0
    [[nodiscard]] const char* Civilization::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x28e8a50
    [[nodiscard]] const char* Civilization::GetStartingCivilizationLevelType() const { return m_StartingCivilizationLevelType.c_str(); }

    // Linux XP2 RVA 0x2425a00
    [[nodiscard]] const DefinitionReferenceCollection<Trait>& Civilization::GetTraitCollection() const { return m_TraitCollection; }

    // Linux XP2 RVA 0x231b360
    [[nodiscard]] const char* Civilization::GetTypeName() const { return m_CivilizationType.c_str(); }

    // Linux XP2 RVA 0x263d690
    [[nodiscard]] std::uint32_t Civilization::GetCivilizationTypeHash() const { return m_CivilizationTypeHash; }

    // Linux XP2 RVA 0x25e6f70
    [[nodiscard]] std::uint32_t Civilization::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2a02110
    [[nodiscard]] std::int32_t Civilization::GetRandomCityNameDepth() const { return m_RandomCityNameDepth; }

    // Linux XP2 RVA 0x1fce710
    [[nodiscard]] std::uint32_t Civilization::GetTypeHash() const { return m_CivilizationTypeHash; }

}
