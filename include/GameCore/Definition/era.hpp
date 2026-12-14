#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Era : public IProperties {
public:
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

};
}
