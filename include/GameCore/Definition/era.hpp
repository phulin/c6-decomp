#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x21e3c50
    const char * GetEraType() const;
    // XP2 declaration 0x21f7a10
    void SetDescription(const char * description);
    // XP2 declaration 0x21f7a70
    void SetEraCivicBackgroundTexture(const char * eraCivicBackgroundTexture);
    // XP2 declaration 0x21f7ad0
    void SetEraTechBackgroundTexture(const char * eraTechBackgroundTexture);
    // XP2 declaration 0x21f7b30
    void SetEraType(const char * eraType);
    // XP2 declaration 0x21f7b70
    void SetName(const char * name);
    // XP2 declaration 0x21f7b90
    void SetWarmongerLevelDescription(const char * warmongerLevelDescription);
    // XP2 declaration 0x22320c0
    static void Construct();
    // XP2 declaration 0x2232220
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2232230
    void SetChronologyIndex(int32_t chronologyIndex);
    // XP2 declaration 0x2232240
    void SetEmbarkedUnitStrength(int32_t embarkedUnitStrength);
    // XP2 declaration 0x2232250
    void SetEraCivicBackgroundTextureOffsetX(int32_t eraCivicBackgroundTextureOffsetX);
    // XP2 declaration 0x2232260
    void SetEraTechBackgroundTextureOffsetX(int32_t eraTechBackgroundTextureOffsetX);
    // XP2 declaration 0x2232270
    void SetGreatPersonBaseCost(int32_t greatPersonBaseCost);
    // XP2 declaration 0x2232280
    // DWARF: void SetTechTreeLayoutMethod(const GameCore::Optional<int> & techTreeLayoutMethod);
    void SetTechTreeLayoutMethod(const ::xp2::Type<"GameCore::Optional<int>"> & techTreeLayoutMethod);
    // XP2 declaration 0x2232290
    void SetWarmongerPoints(int32_t warmongerPoints);
    // XP2 declaration 0x227b7f0
    // XP2 declaration 0x227b8c0
    void Destruct();
    // XP2 declaration 0x22841e0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2290f30
    void SetBonusMinorStartingUnitCollection(GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
    // XP2 declaration 0x2291250
    void SetCivicCollectionReference(GameCore::Definition::CivicReferenceCollection && civicCollectionReference);
    // XP2 declaration 0x22915d0
    void SetMajorStartingUnitCollection(GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
    // XP2 declaration 0x2291690
    void SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
    // XP2 declaration 0x2291980
    void SetStartingCivicBoostedCollection(GameCore::Definition::StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection);
    // XP2 declaration 0x2291a40
    void SetStartingCivicCollection(GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
    // XP2 declaration 0x2291d30
    void SetStartingEraCollection(GameCore::Definition::StartEraReferenceCollection && startingEraCollection);
    // XP2 declaration 0x22920b0
    void SetStartingGovernmentCollection(GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
    // XP2 declaration 0x2292430
    void SetStartingTechnologyBoostedCollection(GameCore::Definition::StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection);
    // XP2 declaration 0x2292750
    void SetTechCollectionReference(GameCore::Definition::TechnologyReferenceCollection && techCollectionReference);
    // XP2 declaration 0x22c8490
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bda0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2bf1ea0
    const char * GetWarmongerLevelDescription() const;
};
}
