#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Era : public IProperties {
public:
    std::optional<std::string> m_Description{};
    std::optional<std::string> m_EraCivicBackgroundTexture{};
    std::optional<std::string> m_EraTechBackgroundTexture{};
    std::optional<std::string> m_WarmongerLevelDescription{};

    std::int32_t m_DatabaseRowId{};
    std::int32_t m_EraCivicBackgroundTextureOffsetX{};
    std::int32_t m_EraTechBackgroundTextureOffsetX{};
    std::optional<std::int32_t> m_TechTreeLayoutMethod{};
    StartEraReferenceCollection m_StartingEraCollection{};

    // Linux XP2 RVA 0x22841e0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2232220
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c8490
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2232230
    void SetChronologyIndex(std::int32_t chronologyIndex) { m_ChronologyIndex = chronologyIndex; }
    // Linux XP2 RVA 0x2232240
    void SetEmbarkedUnitStrength(std::int32_t embarkedUnitStrength) { m_EmbarkedUnitStrength = embarkedUnitStrength; }
    // Linux XP2 RVA 0x2232250
    void SetEraCivicBackgroundTextureOffsetX(std::int32_t eraCivicBackgroundTextureOffsetX) { m_EraCivicBackgroundTextureOffsetX = eraCivicBackgroundTextureOffsetX; }
    // Linux XP2 RVA 0x2232260
    void SetEraTechBackgroundTextureOffsetX(std::int32_t eraTechBackgroundTextureOffsetX) { m_EraTechBackgroundTextureOffsetX = eraTechBackgroundTextureOffsetX; }
    // Linux XP2 RVA 0x2232270
    void SetGreatPersonBaseCost(std::int32_t greatPersonBaseCost) { m_GreatPersonBaseCost = greatPersonBaseCost; }
    // Linux XP2 RVA 0x2232280
    void SetTechTreeLayoutMethod(const std::optional<std::int32_t>& techTreeLayoutMethod) { m_TechTreeLayoutMethod = techTreeLayoutMethod; }
    // Linux XP2 RVA 0x2232290
    void SetWarmongerPoints(std::int32_t warmongerPoints) { m_WarmongerPoints = warmongerPoints; }
    // Linux XP2 RVA 0x2290f30
    void SetBonusMinorStartingUnitCollection(BonusMinorStartingUnitReferenceCollection&& bonusMinorStartingUnitCollection) { m_BonusMinorStartingUnitCollection = std::move(bonusMinorStartingUnitCollection); }
    // Linux XP2 RVA 0x2291250
    void SetCivicCollectionReference(CivicReferenceCollection&& civicCollectionReference) { m_CivicCollectionReference = std::move(civicCollectionReference); }
    // Linux XP2 RVA 0x22915d0
    void SetMajorStartingUnitCollection(MajorStartingUnitReferenceCollection&& majorStartingUnitCollection) { m_MajorStartingUnitCollection = std::move(majorStartingUnitCollection); }
    // Linux XP2 RVA 0x2291690
    void SetStartingBuildingCollection(StartingBuildingReferenceCollection&& startingBuildingCollection) { m_StartingBuildingCollection = std::move(startingBuildingCollection); }
    // Linux XP2 RVA 0x2291980
    void SetStartingCivicBoostedCollection(StartingBoostedCivicReferenceCollection&& startingCivicBoostedCollection) { m_StartingCivicBoostedCollection = std::move(startingCivicBoostedCollection); }
    // Linux XP2 RVA 0x2291a40
    void SetStartingCivicCollection(StartingCivicReferenceCollection&& startingCivicCollection) { m_StartingCivicCollection = std::move(startingCivicCollection); }
    // Linux XP2 RVA 0x2291d30
    void SetStartingEraCollection(StartEraReferenceCollection&& startingEraCollection) { m_StartingEraCollection = std::move(startingEraCollection); }
    // Linux XP2 RVA 0x22920b0
    void SetStartingGovernmentCollection(StartingGovernmentReferenceCollection&& startingGovernmentCollection) { m_StartingGovernmentCollection = std::move(startingGovernmentCollection); }
    // Linux XP2 RVA 0x2292430
    void SetStartingTechnologyBoostedCollection(StartingBoostedTechnologyReferenceCollection&& startingTechnologyBoostedCollection) { m_StartingTechnologyBoostedCollection = std::move(startingTechnologyBoostedCollection); }
    // Linux XP2 RVA 0x2292750
    void SetTechCollectionReference(TechnologyReferenceCollection&& techCollectionReference) { m_TechCollectionReference = std::move(techCollectionReference); }

    std::string m_EraType{};
    std::string m_Name{};
    DefinitionReferenceCollection<BonusMinorStartingUnit> m_BonusMinorStartingUnitCollection{};
    DefinitionReferenceCollection<Civic> m_CivicCollectionReference{};
    DefinitionReferenceCollection<MajorStartingUnit> m_MajorStartingUnitCollection{};
    DefinitionReferenceCollection<StartingBuilding> m_StartingBuildingCollection{};
    DefinitionReferenceCollection<StartingBoostedCivic> m_StartingCivicBoostedCollection{};
    DefinitionReferenceCollection<StartingCivic> m_StartingCivicCollection{};
    DefinitionReferenceCollection<StartingGovernment> m_StartingGovernmentCollection{};
    DefinitionReferenceCollection<StartingBoostedTechnology> m_StartingTechnologyBoostedCollection{};
    DefinitionReferenceCollection<Technology> m_TechCollectionReference{};

    // Linux XP2 RVA 0x2b2c3c0
    [[nodiscard]] const DefinitionReferenceCollection<BonusMinorStartingUnit>& GetBonusMinorStartingUnitCollection() const { return m_BonusMinorStartingUnitCollection; }
    // Linux XP2 RVA 0x20e0130
    [[nodiscard]] const DefinitionReferenceCollection<Civic>& GetCivicCollectionReference() const { return m_CivicCollectionReference; }
    // Linux XP2 RVA 0x2b2c2e0
    [[nodiscard]] const DefinitionReferenceCollection<MajorStartingUnit>& GetMajorStartingUnitCollection() const { return m_MajorStartingUnitCollection; }
    // Linux XP2 RVA 0x278e9d0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2b2c640
    [[nodiscard]] const DefinitionReferenceCollection<StartingBuilding>& GetStartingBuildingCollection() const { return m_StartingBuildingCollection; }
    // Linux XP2 RVA 0x2b2c510
    [[nodiscard]] const DefinitionReferenceCollection<StartingBoostedCivic>& GetStartingCivicBoostedCollection() const { return m_StartingCivicBoostedCollection; }
    // Linux XP2 RVA 0x2b2c4c0
    [[nodiscard]] const DefinitionReferenceCollection<StartingCivic>& GetStartingCivicCollection() const { return m_StartingCivicCollection; }
    // Linux XP2 RVA 0x2b2c470
    [[nodiscard]] const DefinitionReferenceCollection<StartingGovernment>& GetStartingGovernmentCollection() const { return m_StartingGovernmentCollection; }
    // Linux XP2 RVA 0x2b2c550
    [[nodiscard]] const DefinitionReferenceCollection<StartingBoostedTechnology>& GetStartingTechnologyBoostedCollection() const { return m_StartingTechnologyBoostedCollection; }
    // Linux XP2 RVA 0x20dfcd0
    [[nodiscard]] const DefinitionReferenceCollection<Technology>& GetTechCollectionReference() const { return m_TechCollectionReference; }
    // Linux XP2 RVA 0x20e2c20
    [[nodiscard]] const char* GetTypeName() const { return m_EraType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EraTypeHash{};
    std::int32_t m_ChronologyIndex{};
    std::int32_t m_EmbarkedUnitStrength{};
    std::int32_t m_GreatPersonBaseCost{};
    std::int32_t m_WarmongerPoints{};

    // Linux XP2 RVA 0x20368d0
    [[nodiscard]] std::int32_t GetChronologyIndex() const { return m_ChronologyIndex; }
    // Linux XP2 RVA 0x2059240
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2c2c4c0
    [[nodiscard]] std::int32_t GetEmbarkedUnitStrength() const { return m_EmbarkedUnitStrength; }
    // Linux XP2 RVA 0x24226e0
    [[nodiscard]] std::uint32_t GetEraTypeHash() const { return m_EraTypeHash; }
    // Linux XP2 RVA 0x29d4280
    [[nodiscard]] std::int32_t GetGreatPersonBaseCost() const { return m_GreatPersonBaseCost; }
    // Linux XP2 RVA 0x21df1a0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EraTypeHash; }
    // Linux XP2 RVA 0x28e1270
    [[nodiscard]] std::int32_t GetWarmongerPoints() const { return m_WarmongerPoints; }

    const char * GetEraType() const;
    void SetDescription(const char * description);
    void SetEraCivicBackgroundTexture(const char * eraCivicBackgroundTexture);
    void SetEraTechBackgroundTexture(const char * eraTechBackgroundTexture);
    void SetEraType(const char * eraType);
    void SetName(const char * name);
    void SetWarmongerLevelDescription(const char * warmongerLevelDescription);
    // XP2 declaration 0x22320c0
    static void Construct();
    // XP2 declaration 0x227b7f0
    // XP2 declaration 0x227b8c0
    void Destruct();
    // XP2 declaration 0x231bda0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetWarmongerLevelDescription() const;
};
}
