#pragma once

#include "c6/definition/definition_i_properties.hpp"

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictAdjacencyAppealYieldChangesPropertyBuilder
namespace GameCore::Definition {
class DistrictAdjacencyAppealYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAdjacencyAppealYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange> > {
public:
    // XP2 declaration 0x228d1e0
    static const char * GetPropertySql();
    // XP2 declaration 0x228d290
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictAdjacencyYieldChangesPropertyBuilder
namespace GameCore::Definition {
class DistrictAdjacencyYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency> > {
public:
    // XP2 declaration 0x228d570
    static const char * GetPropertySql();
    // XP2 declaration 0x228d600
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictAppealHousingChangeReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictAppealHousingChangeReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAppealHousingChangeReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange> > {
public:
    // XP2 declaration 0x228d8f0
    static const char * GetPropertySql();
    // XP2 declaration 0x228d980
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::AppealHousingChangeReferenceCollection && appealHousingChangeReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictBuildingCollectionReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictBuildingCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x228dc70
    static const char * GetPropertySql();
    // XP2 declaration 0x228dc80
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictCitizenGreatPersonPointsReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictCitizenGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictCitizenGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint> > {
public:
    // XP2 declaration 0x228dca0
    static const char * GetPropertySql();
    // XP2 declaration 0x228dd30
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictCitizenYieldChangesReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictCitizenYieldChangesReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictCitizenYieldChangesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange> > {
public:
    // XP2 declaration 0x228e020
    static const char * GetPropertySql();
    // XP2 declaration 0x228e0b0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictCollectionBuilder
namespace GameCore::Definition {
class DistrictCollectionBuilder {
public:
    // XP2 declaration 0x21f4bb0
    static GameCore::Definition::District * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f51d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f51e0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictExclusionReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictExclusionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictExclusionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict> > {
public:
    // XP2 declaration 0x228e3a0
    static const char * GetPropertySql();
    // XP2 declaration 0x228e430
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::ExcludedDistrictReferenceCollection && exclusionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictGreatPersonPointsReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint> > {
public:
    // XP2 declaration 0x228e720
    static const char * GetPropertySql();
    // XP2 declaration 0x228e7b0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictMutuallyExclusiveDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictMutuallyExclusiveDistrictReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictMutuallyExclusiveDistrictReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict> > {
public:
    // XP2 declaration 0x228eaa0
    static const char * GetPropertySql();
    // XP2 declaration 0x228eb30
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228ee20
    static const char * GetPropertySql();
    // XP2 declaration 0x228ee30
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228ee50
    static const char * GetPropertySql();
    // XP2 declaration 0x228ee60
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictProjectCollectionPropertyBuilder
namespace GameCore::Definition {
class DistrictProjectCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> > {
public:
    // XP2 declaration 0x228ee80
    static const char * GetPropertySql();
    // XP2 declaration 0x228eec0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::ProjectReferenceCollection && projectCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictReplacedByCollectionPropertyBuilder
namespace GameCore::Definition {
class DistrictReplacedByCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace> > {
public:
    // XP2 declaration 0x228f1a0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f230
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::DistrictReplaceReferenceCollection && replacedByCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictReplacesCollectionPropertyBuilder
namespace GameCore::Definition {
class DistrictReplacesCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace> > {
public:
    // XP2 declaration 0x228f520
    static const char * GetPropertySql();
    // XP2 declaration 0x228f530
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::DistrictReplaceReferenceCollection && replacesCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictRequiredFeaturesPropertyBuilder
namespace GameCore::Definition {
class DistrictRequiredFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictRequiredFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x228f550
    static const char * GetPropertySql();
    // XP2 declaration 0x228f560
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictStartingBuildingCollectionPropertyBuilder
namespace GameCore::Definition {
class DistrictStartingBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> > {
public:
    // XP2 declaration 0x228f580
    static const char * GetPropertySql();
    // XP2 declaration 0x228f590
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictTradeRouteYieldChangesPropertyBuilder
namespace GameCore::Definition {
class DistrictTradeRouteYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictTradeRouteYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield> > {
public:
    // XP2 declaration 0x228f5b0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f640
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictTraitReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228f930
    static const char * GetPropertySql();
    // XP2 declaration 0x228f940
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Trait * traitReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictValidTerrainsPropertyBuilder
namespace GameCore::Definition {
class DistrictValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x228f960
    static const char * GetPropertySql();
    // XP2 declaration 0x228f970
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};
}
#endif // XP2 scaffold

namespace GameCore::Definition {
class District : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CostProgressionModelHash{};
    std::uint32_t m_DistrictTypeHash{};
    std::uint32_t m_MilitaryDomainHash{};
    std::uint32_t m_PlunderTypeHash{};
    std::int32_t m_AirSlots{};
    std::int32_t m_CityStrengthModifier{};
    std::int32_t m_Cost{};
    std::int32_t m_CostProgressionParam1{};
    std::int32_t m_Entertainment{};
    std::int32_t m_Housing{};
    std::int32_t m_Maintenance{};
    std::int32_t m_PlunderAmount{};

    // Linux XP2 RVA 0x2849be0
    [[nodiscard]] std::int32_t GetAirSlots() const { return m_AirSlots; }
    // Linux XP2 RVA 0x2921a80
    [[nodiscard]] std::int32_t GetCityStrengthModifier() const { return m_CityStrengthModifier; }
    // Linux XP2 RVA 0x1fcccf0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2003810
    [[nodiscard]] std::int32_t GetCost() const { return m_Cost; }
    // Linux XP2 RVA 0x2ae42f0
    [[nodiscard]] std::uint32_t GetCostProgressionModelHash() const { return m_CostProgressionModelHash; }
    // Linux XP2 RVA 0x2ae4300
    [[nodiscard]] std::int32_t GetCostProgressionParam1() const { return m_CostProgressionParam1; }
    // Linux XP2 RVA 0x21d56f0
    [[nodiscard]] std::uint32_t GetDistrictTypeHash() const { return m_DistrictTypeHash; }
    // Linux XP2 RVA 0x284bfa0
    [[nodiscard]] std::int32_t GetEntertainment() const { return m_Entertainment; }
    // Linux XP2 RVA 0x21d5970
    [[nodiscard]] std::int32_t GetHousing() const { return m_Housing; }
    // Linux XP2 RVA 0x21d5910
    [[nodiscard]] std::int32_t GetMaintenance() const { return m_Maintenance; }
    // Linux XP2 RVA 0x200dd20
    [[nodiscard]] std::uint32_t GetMilitaryDomainHash() const { return m_MilitaryDomainHash; }
    // Linux XP2 RVA 0x20e08d0
    [[nodiscard]] std::int32_t GetPlunderAmount() const { return m_PlunderAmount; }
    // Linux XP2 RVA 0x28e0b40
    [[nodiscard]] std::uint32_t GetPlunderTypeHash() const { return m_PlunderTypeHash; }
    // Linux XP2 RVA 0x1fe5b80
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DistrictTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::District
    // XP2 declaration 0x222e470
    District();
    // XP2 declaration 0x227ad20
    // XP2 declaration 0x227ae70
    virtual ~District();  // virtual slot 0
    // No separate body
    District(const GameCore::Definition::District &);
    // No separate body
    District(GameCore::Definition::District &&);
    // No separate body
    GameCore::Definition::District & operator=(const GameCore::Definition::District &);
    // No separate body
    GameCore::Definition::District & operator=(GameCore::Definition::District &&);
    // XP2 declaration 0x21127d0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222e6c0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22c2b60
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e2c10  stock catalog-id
    const char * GetTypeName() const;
    // XP2 declaration 0x2a3e280  stock definition
    bool IsAdjacentToLand() const;
    // XP2 declaration 0x222e6d0
    void SetIsAdjacentToLand(bool adjacentToLand);
    // No separate body
    const char * GetAdvisorType() const;
    // XP2 declaration 0x21f4860
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x222e6f0
    void SetAirSlots(int32 airSlots);
    // XP2 declaration 0x2883220  stock definition
    bool IsAllowsHolyCity() const;
    // XP2 declaration 0x222e700
    void SetIsAllowsHolyCity(bool allowsHolyCity);
    // XP2 declaration 0x222e720
    void SetAppeal(int32 appeal);
    // XP2 declaration 0x21d58d0  stock definition
    bool IsAqueduct() const;
    // XP2 declaration 0x222e730
    void SetIsAqueduct(bool aqueduct);
    // No separate body
    bool IsCanAttack() const;
    // XP2 declaration 0x222e750
    void SetIsCanAttack(bool canAttack);
    // XP2 declaration 0x28e1180  stock definition
    bool IsCaptureRemovesBuildings() const;
    // XP2 declaration 0x222e770
    void SetIsCaptureRemovesBuildings(bool captureRemovesBuildings);
    // XP2 declaration 0x28e11a0  stock definition
    bool IsCaptureRemovesCityDefenses() const;
    // XP2 declaration 0x222e790
    void SetIsCaptureRemovesCityDefenses(bool captureRemovesCityDefenses);
    // XP2 declaration 0x28bcf20  stock definition
    bool IsCaptureRemovesDistrict() const;
    // XP2 declaration 0x222e7b0
    void SetIsCaptureRemovesDistrict(bool captureRemovesDistrict);
    // XP2 declaration 0x2870fa0  stock definition
    GameCore::Optional<int> GetCitizenSlots() const;
    // XP2 declaration 0x222e7d0
    void SetCitizenSlots(const GameCore::Optional<int> & citizenSlots);
    // XP2 declaration 0x20a1000  stock definition
    bool IsCityCenter() const;
    // XP2 declaration 0x222e7e0
    void SetIsCityCenter(bool cityCenter);
    // XP2 declaration 0x222e800
    void SetCityStrengthModifier(int32 cityStrengthModifier);
    // XP2 declaration 0x21d5710  stock definition
    bool IsCoast() const;
    // XP2 declaration 0x222e810
    void SetIsCoast(bool coast);
    // XP2 declaration 0x222e830
    void SetCost(int32 cost);
    // No separate body
    const char * GetCostProgressionModel() const;
    // XP2 declaration 0x21f48d0
    void SetCostProgressionModel(const char * costProgressionModel);
    // XP2 declaration 0x222e840
    void SetCostProgressionParam1(int32 costProgressionParam1);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21f4910
    void SetDescription(const char * description);
    // XP2 declaration 0x200dcb0  stock definition
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f4980
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x222e850
    void SetEntertainment(int32 entertainment);
    // XP2 declaration 0x2beefb0  stock definition
    bool IsFreeEmbark() const;
    // XP2 declaration 0x222e860
    void SetIsFreeEmbark(bool freeEmbark);
    // XP2 declaration 0x1fe4c70  stock definition
    GameCore::Optional<int> GetHitPoints() const;
    // XP2 declaration 0x222e880
    void SetHitPoints(const GameCore::Optional<int> & hitPoints);
    // XP2 declaration 0x222e890
    void SetHousing(int32 housing);
    // XP2 declaration 0x1fe2500  stock definition
    bool IsInternalOnly() const;
    // XP2 declaration 0x222e8a0
    void SetIsInternalOnly(bool internalOnly);
    // XP2 declaration 0x222e8c0
    void SetMaintenance(int32 maintenance);
    // XP2 declaration 0x285fd10  stock definition
    float GetMaxPerPlayer() const;
    // XP2 declaration 0x222e8d0
    void SetMaxPerPlayer(float maxPerPlayer);
    // XP2 declaration 0x21d58f0  stock definition
    const char * GetMilitaryDomain() const;
    // XP2 declaration 0x21f49c0
    void SetMilitaryDomain(const char * militaryDomain);
    // XP2 declaration 0x284bfb0
    const char * GetName() const;
    // XP2 declaration 0x21f4a00
    void SetName(const char * name);
    // XP2 declaration 0x26ad830  stock definition
    bool IsNoAdjacentCity() const;
    // XP2 declaration 0x222e8e0
    void SetIsNoAdjacentCity(bool noAdjacentCity);
    // XP2 declaration 0x1fe24f0  stock definition
    bool IsOnePerCity() const;
    // XP2 declaration 0x222e900
    void SetIsOnePerCity(bool onePerCity);
    // XP2 declaration 0x222e920
    void SetPlunderAmount(int32 plunderAmount);
    // No separate body
    const char * GetPlunderType() const;
    // XP2 declaration 0x21f4a20
    void SetPlunderType(const char * plunderType);
    // XP2 declaration 0x2a81250
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x21f4a60
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2b8e800
    const char * GetPrereqTech() const;
    // XP2 declaration 0x21f4ad0
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x28601b0  stock definition
    bool IsRequiresPlacement() const;
    // XP2 declaration 0x222e930
    void SetIsRequiresPlacement(bool requiresPlacement);
    // XP2 declaration 0x1fe2af0  stock definition
    bool IsRequiresPopulation() const;
    // XP2 declaration 0x222e950
    void SetIsRequiresPopulation(bool requiresPopulation);
    // XP2 declaration 0x2c10d70  stock definition
    bool IsTradeEmbark() const;
    // XP2 declaration 0x222e970
    void SetIsTradeEmbark(bool tradeEmbark);
    // No separate body
    const char * GetTraitType() const;
    // XP2 declaration 0x21f4b40
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x222e990
    void SetTravelTime(int32 travelTime);
    // XP2 declaration 0x26f91a0
    GameCore::Optional<bool> IsZOC() const;
    // XP2 declaration 0x222e9a0
    void SetIsZOC(const GameCore::Optional<bool> & zOC);
    // XP2 declaration 0x2bf6ae0  stock definition
    const GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection & GetAdjacencyAppealYieldChanges() const;
    // XP2 declaration 0x228d4d0
    void SetAdjacencyAppealYieldChanges(GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges);
    // XP2 declaration 0x21d57f0  stock definition
    const GameCore::Definition::District_AdjacencyReferenceCollection & GetAdjacencyYieldChanges() const;
    // XP2 declaration 0x228d850
    void SetAdjacencyYieldChanges(GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges);
    // XP2 declaration 0x288c6d0  stock definition
    const GameCore::Definition::AppealHousingChangeReferenceCollection & GetAppealHousingChangeReference() const;
    // XP2 declaration 0x228dbd0
    void SetAppealHousingChangeReference(GameCore::Definition::AppealHousingChangeReferenceCollection && appealHousingChangeReference);
    // XP2 declaration 0x20dd970  stock definition
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollectionReference() const;
    // XP2 declaration 0x228dc90
    void SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
    // No separate body
    const GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection & GetCitizenGreatPersonPointsReference() const;
    // XP2 declaration 0x228df80
    void SetCitizenGreatPersonPointsReference(GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference);
    // XP2 declaration 0x2bf6910  stock definition
    const GameCore::Definition::District_CitizenYieldChangeReferenceCollection & GetCitizenYieldChangesReference() const;
    // XP2 declaration 0x228e300
    void SetCitizenYieldChangesReference(GameCore::Definition::District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
    // XP2 declaration 0x2ae47f0  stock definition
    const GameCore::Definition::ExcludedDistrictReferenceCollection & GetExclusionReference() const;
    // XP2 declaration 0x228e680
    void SetExclusionReference(GameCore::Definition::ExcludedDistrictReferenceCollection && exclusionReference);
    // XP2 declaration 0x21d5920
    const GameCore::Definition::District_GreatPersonPointReferenceCollection & GetGreatPersonPointsReference() const;
    // XP2 declaration 0x228ea00
    void SetGreatPersonPointsReference(GameCore::Definition::District_GreatPersonPointReferenceCollection && greatPersonPointsReference);
    // XP2 declaration 0x285fca0  stock definition
    const GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection & GetMutuallyExclusiveDistrictReference() const;
    // XP2 declaration 0x228ed80
    void SetMutuallyExclusiveDistrictReference(GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference);
    // XP2 declaration 0x1fe2570  stock definition
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x228ee40
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x1fe2550  stock definition
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x228ee70
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x21d5a50
    const GameCore::Definition::ProjectReferenceCollection & GetProjectCollection() const;
    // XP2 declaration 0x228f100
    void SetProjectCollection(GameCore::Definition::ProjectReferenceCollection && projectCollection);
    // XP2 declaration 0x20f3280  stock definition
    const GameCore::Definition::DistrictReplaceReferenceCollection & GetReplacedByCollection() const;
    // XP2 declaration 0x228f480
    void SetReplacedByCollection(GameCore::Definition::DistrictReplaceReferenceCollection && replacedByCollection);
    // XP2 declaration 0x20dd920  stock definition
    const GameCore::Definition::DistrictReplaceReferenceCollection & GetReplacesCollection() const;
    // XP2 declaration 0x228f540
    void SetReplacesCollection(GameCore::Definition::DistrictReplaceReferenceCollection && replacesCollection);
    // XP2 declaration 0x21d5a90  stock definition
    const GameCore::Definition::FeatureReferenceCollection & GetRequiredFeatures() const;
    // XP2 declaration 0x228f570
    void SetRequiredFeatures(GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
    // No separate body
    const GameCore::Definition::StartingBuildingReferenceCollection & GetStartingBuildingCollection() const;
    // XP2 declaration 0x228f5a0
    void SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
    // No separate body
    const GameCore::Definition::District_TradeRouteYieldReferenceCollection & GetTradeRouteYieldChanges() const;
    // XP2 declaration 0x228f890
    void SetTradeRouteYieldChanges(GameCore::Definition::District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
    // XP2 declaration 0x20a0ff0  stock definition
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x228f950
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x2a3e2a0  stock definition
    const GameCore::Definition::TerrainReferenceCollection & GetValidTerrains() const;
    // XP2 declaration 0x228f980
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x231ba30
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    int32 m_Appeal;  // offset 0x2c
    int32 m_TravelTime;  // offset 0x4c
    GameCore::Optional<int> m_CitizenSlots;  // offset 0x50
    GameCore::Optional<int> m_HitPoints;  // offset 0x58
    float m_MaxPerPlayer;  // offset 0x60
    String::Basic m_CostProgressionModel;  // offset 0x68
    String::Basic m_DistrictType;  // offset 0x70
    String::Basic m_MilitaryDomain;  // offset 0x78
    String::Basic m_Name;  // offset 0x80
    String::Basic m_PlunderType;  // offset 0x88
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AdvisorType;  // offset 0x90
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0xa0
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqCivic;  // offset 0xb0
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqTech;  // offset 0xc0
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_TraitType;  // offset 0xd0
    bool m_AdjacentToLand : 1;  // offset 0xe0
    bool m_AllowsHolyCity : 1;  // offset 0xe0
    bool m_Aqueduct : 1;  // offset 0xe0
    bool m_CanAttack : 1;  // offset 0xe0
    bool m_CaptureRemovesBuildings : 1;  // offset 0xe0
    bool m_CaptureRemovesCityDefenses : 1;  // offset 0xe0
    bool m_CaptureRemovesDistrict : 1;  // offset 0xe0
    bool m_CityCenter : 1;  // offset 0xe0
    bool m_Coast : 1;  // offset 0xe1
    bool m_FreeEmbark : 1;  // offset 0xe1
    bool m_InternalOnly : 1;  // offset 0xe1
    bool m_NoAdjacentCity : 1;  // offset 0xe1
    bool m_OnePerCity : 1;  // offset 0xe1
    bool m_RequiresPlacement : 1;  // offset 0xe1
    bool m_RequiresPopulation : 1;  // offset 0xe1
    bool m_TradeEmbark : 1;  // offset 0xe1
    GameCore::Optional<bool> m_ZOC;  // offset 0xe2
    GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection m_AdjacencyAppealYieldChanges;  // offset 0xe8
    GameCore::Definition::District_AdjacencyReferenceCollection m_AdjacencyYieldChanges;  // offset 0x100
    GameCore::Definition::AppealHousingChangeReferenceCollection m_AppealHousingChangeReference;  // offset 0x118
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollectionReference;  // offset 0x130
    GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection m_CitizenGreatPersonPointsReference;  // offset 0x148
    GameCore::Definition::District_CitizenYieldChangeReferenceCollection m_CitizenYieldChangesReference;  // offset 0x160
    GameCore::Definition::ExcludedDistrictReferenceCollection m_ExclusionReference;  // offset 0x178
    GameCore::Definition::District_GreatPersonPointReferenceCollection m_GreatPersonPointsReference;  // offset 0x190
    GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection m_MutuallyExclusiveDistrictReference;  // offset 0x1a8
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // offset 0x1c0
    const GameCore::Definition::Technology * m_PrereqTechReference;  // offset 0x1c8
    GameCore::Definition::ProjectReferenceCollection m_ProjectCollection;  // offset 0x1d0
    GameCore::Definition::DistrictReplaceReferenceCollection m_ReplacedByCollection;  // offset 0x1e8
    GameCore::Definition::DistrictReplaceReferenceCollection m_ReplacesCollection;  // offset 0x200
    GameCore::Definition::FeatureReferenceCollection m_RequiredFeatures;  // offset 0x218
    GameCore::Definition::StartingBuildingReferenceCollection m_StartingBuildingCollection;  // offset 0x230
    GameCore::Definition::District_TradeRouteYieldReferenceCollection m_TradeRouteYieldChanges;  // offset 0x248
    const GameCore::Definition::Trait * m_TraitReference;  // offset 0x260
    GameCore::Definition::TerrainReferenceCollection m_ValidTerrains;  // offset 0x268
#endif // XP2 scaffold
};
}
