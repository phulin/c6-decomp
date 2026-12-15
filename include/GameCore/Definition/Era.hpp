#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Era : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EraTypeHash{};
    std::int32_t m_ChronologyIndex{};
    std::int32_t m_EmbarkedUnitStrength{};
    std::int32_t m_EraCivicBackgroundTextureOffsetX{};
    std::int32_t m_EraTechBackgroundTextureOffsetX{};
    std::int32_t m_GreatPersonBaseCost{};
    std::int32_t m_WarmongerPoints{};
    std::optional<std::int32_t> m_TechTreeLayoutMethod{};
    std::string m_EraType{};
    std::string m_Name{};
    std::optional<std::string> m_Description{};
    std::optional<std::string> m_EraCivicBackgroundTexture{};
    std::optional<std::string> m_EraTechBackgroundTexture{};
    std::optional<std::string> m_WarmongerLevelDescription{};
    DefinitionReferenceCollection<BonusMinorStartingUnit> m_BonusMinorStartingUnitCollection{};
    DefinitionReferenceCollection<Civic> m_CivicCollectionReference{};
    DefinitionReferenceCollection<MajorStartingUnit> m_MajorStartingUnitCollection{};
    DefinitionReferenceCollection<StartingBuilding> m_StartingBuildingCollection{};
    DefinitionReferenceCollection<StartingBoostedCivic> m_StartingCivicBoostedCollection{};
    DefinitionReferenceCollection<StartingCivic> m_StartingCivicCollection{};
    StartEraReferenceCollection m_StartingEraCollection{};
    DefinitionReferenceCollection<StartingGovernment> m_StartingGovernmentCollection{};
    DefinitionReferenceCollection<StartingBoostedTechnology> m_StartingTechnologyBoostedCollection{};
    DefinitionReferenceCollection<Technology> m_TechCollectionReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetChronologyIndex(std::int32_t chronologyIndex);
    void SetEmbarkedUnitStrength(std::int32_t embarkedUnitStrength);
    void SetEraCivicBackgroundTextureOffsetX(std::int32_t eraCivicBackgroundTextureOffsetX);
    void SetEraTechBackgroundTextureOffsetX(std::int32_t eraTechBackgroundTextureOffsetX);
    void SetGreatPersonBaseCost(std::int32_t greatPersonBaseCost);
    void SetTechTreeLayoutMethod(const std::optional<std::int32_t>& techTreeLayoutMethod);
    void SetWarmongerPoints(std::int32_t warmongerPoints);
    void SetBonusMinorStartingUnitCollection(BonusMinorStartingUnitReferenceCollection&& bonusMinorStartingUnitCollection);
    void SetCivicCollectionReference(CivicReferenceCollection&& civicCollectionReference);
    void SetMajorStartingUnitCollection(MajorStartingUnitReferenceCollection&& majorStartingUnitCollection);
    void SetStartingBuildingCollection(StartingBuildingReferenceCollection&& startingBuildingCollection);
    void SetStartingCivicBoostedCollection(StartingBoostedCivicReferenceCollection&& startingCivicBoostedCollection);
    void SetStartingCivicCollection(StartingCivicReferenceCollection&& startingCivicCollection);
    void SetStartingEraCollection(StartEraReferenceCollection&& startingEraCollection);
    void SetStartingGovernmentCollection(StartingGovernmentReferenceCollection&& startingGovernmentCollection);
    void SetStartingTechnologyBoostedCollection(StartingBoostedTechnologyReferenceCollection&& startingTechnologyBoostedCollection);
    void SetTechCollectionReference(TechnologyReferenceCollection&& techCollectionReference);

    [[nodiscard]] const DefinitionReferenceCollection<BonusMinorStartingUnit>& GetBonusMinorStartingUnitCollection() const;
    [[nodiscard]] const DefinitionReferenceCollection<Civic>& GetCivicCollectionReference() const;
    [[nodiscard]] const DefinitionReferenceCollection<MajorStartingUnit>& GetMajorStartingUnitCollection() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const DefinitionReferenceCollection<StartingBuilding>& GetStartingBuildingCollection() const;
    [[nodiscard]] const DefinitionReferenceCollection<StartingBoostedCivic>& GetStartingCivicBoostedCollection() const;
    [[nodiscard]] const DefinitionReferenceCollection<StartingCivic>& GetStartingCivicCollection() const;
    [[nodiscard]] const DefinitionReferenceCollection<StartingGovernment>& GetStartingGovernmentCollection() const;
    [[nodiscard]] const DefinitionReferenceCollection<StartingBoostedTechnology>& GetStartingTechnologyBoostedCollection() const;
    [[nodiscard]] const DefinitionReferenceCollection<Technology>& GetTechCollectionReference() const;
    [[nodiscard]] const char* GetTypeName() const;

    [[nodiscard]] std::int32_t GetChronologyIndex() const;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetEmbarkedUnitStrength() const;
    [[nodiscard]] std::uint32_t GetEraTypeHash() const;
    [[nodiscard]] std::int32_t GetGreatPersonBaseCost() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::int32_t GetWarmongerPoints() const;

    const char * GetEraType() const;
    void SetDescription(const char * description);
    void SetEraCivicBackgroundTexture(const char * eraCivicBackgroundTexture);
    void SetEraTechBackgroundTexture(const char * eraTechBackgroundTexture);
    void SetEraType(const char * eraType);
    void SetName(const char * name);
    void SetWarmongerLevelDescription(const char * warmongerLevelDescription);
    Era();
    ~Era() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetWarmongerLevelDescription() const;
};
}
