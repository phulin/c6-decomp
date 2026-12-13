#pragma once

#include "c6/governors.hpp"
#include "c6/plot_yield.hpp"
#include "c6/requirements.hpp"

namespace c6::builder { struct Planting; }

namespace c6::appeal {
using plot_yield::Index;
using plot_yield::Hash;
using Plot = Map::Plot;

struct AdjustCityAppeal {
    Index amount = 0;
    bool Initialize(std::optional<Index> amount_q8);
    bool Apply(City&) const;
    bool Remove(City&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAppeal
public:
    // XP2 declaration 0x24311f0
    virtual ~AdjustCityAppeal();  // virtual slot 0
    // XP2 declaration 0x2471ca0
    AdjustCityAppeal();
    // XP2 declaration 0x23462c0
    static const char * GetTypeName();
    // XP2 declaration 0x23462d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustFeatureAppealModifier {
    Index feature = -1, amount = 0;
    bool Initialize(std::optional<Index> amount_q8, std::optional<Index> resolved_feature);
    bool Apply(City&) const;
    bool Remove(City&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFeatureAppealModifier
public:
    // XP2 declaration 0x2431c10
    virtual ~AdjustFeatureAppealModifier();  // virtual slot 0
    // XP2 declaration 0x24894e0
    AdjustFeatureAppealModifier();
    // XP2 declaration 0x234c050
    static const char * GetTypeName();
    // XP2 declaration 0x234c060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct Instance {
    const builder::Planting& planting;
    std::map<Index, const governors::Governors*> governors_by_owner{};
    requirements::Signal<const Plot&, Index> changed{};
    std::function<void(Hash, PlotCoord)> report{};
    std::function<void()> track_plot_edit{};
    Index state = 0;

    void Initialize();
    [[nodiscard]] Hash GetID() const;
    [[nodiscard]] bool HasFeatureBeenAdded(const Plot&) const;
    [[nodiscard]] Index GetAddCivicReference(Index feature) const;
    void AccumulateAdjacent(const Plot&, Index& total) const;
    [[nodiscard]] Index GetAppeal(const Plot&) const;
    [[nodiscard]] const Plot* EditPlot(PlotCoord location) const;
    void UpdateOnly(const Plot*);
    void Update(const Plot*);
    void Update(PlotCoord location);
    void UpdateAndTestAdjacent(const Plot*, std::function<bool(const Plot&)> test);

    // Borrow this instance for the lifetime of the installed callbacks.
    void BindMap();
    void BindWorkers(WorkerInputs&);
    [[nodiscard]] std::function<void(Index)> CityUpdater();
    [[nodiscard]] plot_yield::Rules& Yields() const;

#if 0 // XP2 scaffold
// GameCore::Rules::Appeal::Instance
public:
    // XP2 declaration 0x2bd3dc0
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2bd3520
    Instance();
    // XP2 declaration 0x2bd34f0
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bd3510
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bd3580
    virtual void InitializePostLoad();  // virtual slot 6
    // XP2 declaration 0x2bd3590
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bd3550
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bd3560
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
#endif // XP2 scaffold
};

// Resolve the subject's current plot on each query. A mobile unit has a
// movement signal selected by its component ID at initialization.
struct PlotQueries {
    std::function<const Plot*(const requirements::Object&)> plot;
    std::function<requirements::Signal<>*(const requirements::Object&)> unit_moves{};
    std::function<Index(const requirements::Object&)> plot_index{};
};

class PlotRequirement : public requirements::SimpleRequirement {
public:
    explicit PlotRequirement(PlotQueries queries);
    ~PlotRequirement() override;
    bool OnInitialize(const requirements::Parameters&) override;
    virtual bool PlotRequirement_OnInitialize(const requirements::Parameters&);
    [[nodiscard]] bool IsFixedPlot() const;
    requirements::State Test() override;
    virtual requirements::State TestPlot(const Plot*) = 0;
protected:
    PlotQueries queries_;
private:
    bool fixed_ = true;
    requirements::Unsubscribe moved_{};

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotRequirement
public:
    // XP2 declaration 0x2539b40
    PlotRequirement();
protected:
    // XP2 declaration 0x238f0b0
    // XP2 declaration 0x23f8b20
    virtual ~PlotRequirement();  // virtual slot 0
    // No separate body
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance *) = 0;  // virtual slot 25
#endif // XP2 scaffold
};

class PlotIsAppealBetween final : public PlotRequirement {
public:
    PlotIsAppealBetween(PlotQueries queries, Instance&, std::optional<Index> minimum_q8 = {},
                        std::optional<Index> maximum_q8 = {});
    ~PlotIsAppealBetween() override;
    bool PlotRequirement_OnInitialize(const requirements::Parameters&) override;
    requirements::State TestPlot(const Plot*) override;
    void OnPlotAppealChanged(const Plot&);
private:
    Instance& rules_;
    std::optional<Index> minimum_q8_, maximum_q8_;
    Index minimum_ = 0, maximum_ = 0;
    requirements::Unsubscribe changed_{};

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsAppealBetween
public:
    // XP2 declaration 0x2545160
    PlotIsAppealBetween();
    // XP2 declaration 0x238e400
    // XP2 declaration 0x238e460
    virtual ~PlotIsAppealBetween();  // virtual slot 0
    // XP2 declaration 0x238e480
    static const char * GetTypeName();
    // XP2 declaration 0x238e490
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};
} // namespace c6::appeal

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::District
namespace GameCore::Definition {
class District : public GameCore::Definition::IProperties {
public:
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
    // XP2 declaration 0x1fcccf0  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c2b60
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1fe5b80  stock catalog-id
    uint32 GetTypeHash() const;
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
    // XP2 declaration 0x2849be0  stock definition
    int32 GetAirSlots() const;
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
    // XP2 declaration 0x2921a80  stock definition
    int32 GetCityStrengthModifier() const;
    // XP2 declaration 0x222e800
    void SetCityStrengthModifier(int32 cityStrengthModifier);
    // XP2 declaration 0x21d5710  stock definition
    bool IsCoast() const;
    // XP2 declaration 0x222e810
    void SetIsCoast(bool coast);
    // XP2 declaration 0x2003810  stock definition
    int32 GetCost() const;
    // XP2 declaration 0x222e830
    void SetCost(int32 cost);
    // No separate body
    const char * GetCostProgressionModel() const;
    // XP2 declaration 0x2ae42f0  stock definition
    uint32 GetCostProgressionModelHash() const;
    // XP2 declaration 0x21f48d0
    void SetCostProgressionModel(const char * costProgressionModel);
    // XP2 declaration 0x2ae4300  stock definition
    int32 GetCostProgressionParam1() const;
    // XP2 declaration 0x222e840
    void SetCostProgressionParam1(int32 costProgressionParam1);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21f4910
    void SetDescription(const char * description);
    // XP2 declaration 0x200dcb0  stock definition
    const char * GetDistrictType() const;
    // XP2 declaration 0x21d56f0  stock definition
    uint32 GetDistrictTypeHash() const;
    // XP2 declaration 0x21f4980
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x284bfa0  stock definition
    int32 GetEntertainment() const;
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
    // XP2 declaration 0x21d5970  stock definition
    int32 GetHousing() const;
    // XP2 declaration 0x222e890
    void SetHousing(int32 housing);
    // XP2 declaration 0x1fe2500  stock definition
    bool IsInternalOnly() const;
    // XP2 declaration 0x222e8a0
    void SetIsInternalOnly(bool internalOnly);
    // XP2 declaration 0x21d5910  stock definition
    int32 GetMaintenance() const;
    // XP2 declaration 0x222e8c0
    void SetMaintenance(int32 maintenance);
    // XP2 declaration 0x285fd10  stock definition
    float GetMaxPerPlayer() const;
    // XP2 declaration 0x222e8d0
    void SetMaxPerPlayer(float maxPerPlayer);
    // XP2 declaration 0x21d58f0  stock definition
    const char * GetMilitaryDomain() const;
    // XP2 declaration 0x200dd20  stock definition
    uint32 GetMilitaryDomainHash() const;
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
    // XP2 declaration 0x20e08d0  stock definition
    int32 GetPlunderAmount() const;
    // XP2 declaration 0x222e920
    void SetPlunderAmount(int32 plunderAmount);
    // No separate body
    const char * GetPlunderType() const;
    // XP2 declaration 0x28e0b40  stock definition
    uint32 GetPlunderTypeHash() const;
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
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_CostProgressionModelHash;  // offset 0x18
    uint32 m_DistrictTypeHash;  // offset 0x1c
    uint32 m_MilitaryDomainHash;  // offset 0x20
    uint32 m_PlunderTypeHash;  // offset 0x24
    int32 m_AirSlots;  // offset 0x28
    int32 m_Appeal;  // offset 0x2c
    int32 m_CityStrengthModifier;  // offset 0x30
    int32 m_Cost;  // offset 0x34
    int32 m_CostProgressionParam1;  // offset 0x38
    int32 m_Entertainment;  // offset 0x3c
    int32 m_Housing;  // offset 0x40
    int32 m_Maintenance;  // offset 0x44
    int32 m_PlunderAmount;  // offset 0x48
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
};
}
#endif // XP2 scaffold
