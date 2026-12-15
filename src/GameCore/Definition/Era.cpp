#include "GameCore/Definition/Era.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e3c50
const char* Era::GetEraType() const {
    return m_EraType.c_str();
}

// Linux XP2 RVA 0x21f7a10
void Era::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f7a70
void Era::SetEraCivicBackgroundTexture(const char* eraCivicBackgroundTexture) {
    if (eraCivicBackgroundTexture) m_EraCivicBackgroundTexture = eraCivicBackgroundTexture;
    else m_EraCivicBackgroundTexture.reset();
}

// Linux XP2 RVA 0x21f7ad0
void Era::SetEraTechBackgroundTexture(const char* eraTechBackgroundTexture) {
    if (eraTechBackgroundTexture) m_EraTechBackgroundTexture = eraTechBackgroundTexture;
    else m_EraTechBackgroundTexture.reset();
}

// Linux XP2 RVA 0x21f7b30
void Era::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x21f7b70
void Era::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f7b90
void Era::SetWarmongerLevelDescription(const char* warmongerLevelDescription) {
    if (warmongerLevelDescription) m_WarmongerLevelDescription = warmongerLevelDescription;
    else m_WarmongerLevelDescription.reset();
}

// Linux XP2 RVA 0x22320c0
Era::Era() = default;

// Linux XP2 RVA 0x227b7f0
// Linux XP2 RVA 0x227b8c0
Era::~Era() = default;

// Linux XP2 RVA 0x231bda0
void Era::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2bf1ea0
const char* Era::GetWarmongerLevelDescription() const {
    return m_WarmongerLevelDescription ? m_WarmongerLevelDescription->c_str() : nullptr;
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22841e0
    [[nodiscard]] std::int32_t Era::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2232220
    void Era::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c8490
    void Era::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2232230
    void Era::SetChronologyIndex(std::int32_t chronologyIndex) { m_ChronologyIndex = chronologyIndex; }

    // Linux XP2 RVA 0x2232240
    void Era::SetEmbarkedUnitStrength(std::int32_t embarkedUnitStrength) { m_EmbarkedUnitStrength = embarkedUnitStrength; }

    // Linux XP2 RVA 0x2232250
    void Era::SetEraCivicBackgroundTextureOffsetX(std::int32_t eraCivicBackgroundTextureOffsetX) { m_EraCivicBackgroundTextureOffsetX = eraCivicBackgroundTextureOffsetX; }

    // Linux XP2 RVA 0x2232260
    void Era::SetEraTechBackgroundTextureOffsetX(std::int32_t eraTechBackgroundTextureOffsetX) { m_EraTechBackgroundTextureOffsetX = eraTechBackgroundTextureOffsetX; }

    // Linux XP2 RVA 0x2232270
    void Era::SetGreatPersonBaseCost(std::int32_t greatPersonBaseCost) { m_GreatPersonBaseCost = greatPersonBaseCost; }

    // Linux XP2 RVA 0x2232280
    void Era::SetTechTreeLayoutMethod(const std::optional<std::int32_t>& techTreeLayoutMethod) { m_TechTreeLayoutMethod = techTreeLayoutMethod; }

    // Linux XP2 RVA 0x2232290
    void Era::SetWarmongerPoints(std::int32_t warmongerPoints) { m_WarmongerPoints = warmongerPoints; }

    // Linux XP2 RVA 0x2290f30
    void Era::SetBonusMinorStartingUnitCollection(BonusMinorStartingUnitReferenceCollection&& bonusMinorStartingUnitCollection) { m_BonusMinorStartingUnitCollection = std::move(bonusMinorStartingUnitCollection); }

    // Linux XP2 RVA 0x2291250
    void Era::SetCivicCollectionReference(CivicReferenceCollection&& civicCollectionReference) { m_CivicCollectionReference = std::move(civicCollectionReference); }

    // Linux XP2 RVA 0x22915d0
    void Era::SetMajorStartingUnitCollection(MajorStartingUnitReferenceCollection&& majorStartingUnitCollection) { m_MajorStartingUnitCollection = std::move(majorStartingUnitCollection); }

    // Linux XP2 RVA 0x2291690
    void Era::SetStartingBuildingCollection(StartingBuildingReferenceCollection&& startingBuildingCollection) { m_StartingBuildingCollection = std::move(startingBuildingCollection); }

    // Linux XP2 RVA 0x2291980
    void Era::SetStartingCivicBoostedCollection(StartingBoostedCivicReferenceCollection&& startingCivicBoostedCollection) { m_StartingCivicBoostedCollection = std::move(startingCivicBoostedCollection); }

    // Linux XP2 RVA 0x2291a40
    void Era::SetStartingCivicCollection(StartingCivicReferenceCollection&& startingCivicCollection) { m_StartingCivicCollection = std::move(startingCivicCollection); }

    // Linux XP2 RVA 0x2291d30
    void Era::SetStartingEraCollection(StartEraReferenceCollection&& startingEraCollection) { m_StartingEraCollection = std::move(startingEraCollection); }

    // Linux XP2 RVA 0x22920b0
    void Era::SetStartingGovernmentCollection(StartingGovernmentReferenceCollection&& startingGovernmentCollection) { m_StartingGovernmentCollection = std::move(startingGovernmentCollection); }

    // Linux XP2 RVA 0x2292430
    void Era::SetStartingTechnologyBoostedCollection(StartingBoostedTechnologyReferenceCollection&& startingTechnologyBoostedCollection) { m_StartingTechnologyBoostedCollection = std::move(startingTechnologyBoostedCollection); }

    // Linux XP2 RVA 0x2292750
    void Era::SetTechCollectionReference(TechnologyReferenceCollection&& techCollectionReference) { m_TechCollectionReference = std::move(techCollectionReference); }

    // Linux XP2 RVA 0x2b2c3c0
    [[nodiscard]] const DefinitionReferenceCollection<BonusMinorStartingUnit>& Era::GetBonusMinorStartingUnitCollection() const { return m_BonusMinorStartingUnitCollection; }

    // Linux XP2 RVA 0x20e0130
    [[nodiscard]] const DefinitionReferenceCollection<Civic>& Era::GetCivicCollectionReference() const { return m_CivicCollectionReference; }

    // Linux XP2 RVA 0x2b2c2e0
    [[nodiscard]] const DefinitionReferenceCollection<MajorStartingUnit>& Era::GetMajorStartingUnitCollection() const { return m_MajorStartingUnitCollection; }

    // Linux XP2 RVA 0x278e9d0
    [[nodiscard]] const char* Era::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x2b2c640
    [[nodiscard]] const DefinitionReferenceCollection<StartingBuilding>& Era::GetStartingBuildingCollection() const { return m_StartingBuildingCollection; }

    // Linux XP2 RVA 0x2b2c510
    [[nodiscard]] const DefinitionReferenceCollection<StartingBoostedCivic>& Era::GetStartingCivicBoostedCollection() const { return m_StartingCivicBoostedCollection; }

    // Linux XP2 RVA 0x2b2c4c0
    [[nodiscard]] const DefinitionReferenceCollection<StartingCivic>& Era::GetStartingCivicCollection() const { return m_StartingCivicCollection; }

    // Linux XP2 RVA 0x2b2c470
    [[nodiscard]] const DefinitionReferenceCollection<StartingGovernment>& Era::GetStartingGovernmentCollection() const { return m_StartingGovernmentCollection; }

    // Linux XP2 RVA 0x2b2c550
    [[nodiscard]] const DefinitionReferenceCollection<StartingBoostedTechnology>& Era::GetStartingTechnologyBoostedCollection() const { return m_StartingTechnologyBoostedCollection; }

    // Linux XP2 RVA 0x20dfcd0
    [[nodiscard]] const DefinitionReferenceCollection<Technology>& Era::GetTechCollectionReference() const { return m_TechCollectionReference; }

    // Linux XP2 RVA 0x20e2c20
    [[nodiscard]] const char* Era::GetTypeName() const { return m_EraType.c_str(); }

    // Linux XP2 RVA 0x20368d0
    [[nodiscard]] std::int32_t Era::GetChronologyIndex() const { return m_ChronologyIndex; }

    // Linux XP2 RVA 0x2059240
    [[nodiscard]] std::uint32_t Era::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2c2c4c0
    [[nodiscard]] std::int32_t Era::GetEmbarkedUnitStrength() const { return m_EmbarkedUnitStrength; }

    // Linux XP2 RVA 0x24226e0
    [[nodiscard]] std::uint32_t Era::GetEraTypeHash() const { return m_EraTypeHash; }

    // Linux XP2 RVA 0x29d4280
    [[nodiscard]] std::int32_t Era::GetGreatPersonBaseCost() const { return m_GreatPersonBaseCost; }

    // Linux XP2 RVA 0x21df1a0
    [[nodiscard]] std::uint32_t Era::GetTypeHash() const { return m_EraTypeHash; }

    // Linux XP2 RVA 0x28e1270
    [[nodiscard]] std::int32_t Era::GetWarmongerPoints() const { return m_WarmongerPoints; }

}
