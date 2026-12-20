#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/TurnPhase.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Month.hpp"
#include "GameCore/Definition/Season.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"
#include "GameCore/Definition/Civic_XP2.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CivilizationCitizenName.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/DealItem.hpp"
#include "GameCore/Definition/Defeat.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "GameCore/Definition/DiplomaticAction_XP2.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/EmergencyBuff.hpp"
#include "GameCore/Definition/EmergencyReward.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Era_XP1.hpp"
#include "GameCore/Definition/Era_XP2.hpp"
#include "GameCore/Definition/Feature_Floodplain.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/GameSpeed_Turn.hpp"
#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "GameCore/Definition/GoodyHutSubType_XP2.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/Government_XP2.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GovernorPromotionModifier.hpp"
#include "GameCore/Definition/GovernorReplace.hpp"
#include "GameCore/Definition/Governor_XP2.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Happiness_XP1.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Leader_XP2.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/Map_XP2.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Definition/NamedLake.hpp"
#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Definition/NamedOcean.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedSea.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/Project_MODE.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/RandomAgenda.hpp"
#include "GameCore/Definition/RandomAgenda_XP2.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "GameCore/Definition/RandomEvent_Notification.hpp"
#include "GameCore/Definition/RandomEvent_Terrain.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Definition/StartEra_XP2.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/TechnologyPrereq.hpp"
#include "GameCore/Definition/Technology_XP2.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/War.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/Collections.hpp"

#include <stdexcept>

namespace {
using namespace GameCore::Definition;

template<class T>
void check_indexed(std::uint32_t T::*hash, const char* rva) {
    DefinitionCollectionWithTypeIndex<T> rows;
    if (rows.Find(0u)) throw std::runtime_error(rva);
    const auto key = GameCore::Utilities::MakeHash("TEST_ROW");
    for (auto value : {key, 0u, key, UINT32_MAX}) {
        auto row = std::make_unique<T>();
        (*row).*hash = value;
        rows.push_back(std::move(row));
    }
    const std::vector<const T*> sorted{rows.At(1), rows.At(2), rows.At(0), rows.At(3)};
    if (rows.m_DefinitionsByHash != sorted) throw std::runtime_error(rva);
    if (rows.Find(0u) != rows.At(0) || rows.Find(2u) != rows.At(2) ||
        rows.Find(4u) || rows.Find(key - 1) || rows.Find(key + 1) ||
        rows.Find(key) != rows.At(2) || rows.Find("TEST_ROW") != rows.At(2) ||
        rows.Find(UINT32_MAX) != rows.At(3)) throw std::runtime_error(rva);
}

template<class T>
void check_find_index(std::uint32_t T::*hash, std::uint32_t T::*index, const char* rva) {
    DefinitionCollectionWithTypeIndex<T> rows;
    auto& row = rows.m_Definitions.emplace_back(std::make_unique<T>());
    (*row).*hash = GameCore::Utilities::MakeHash("TEST_ROW");
    (*row).*index = 73;
    rows.m_DefinitionsByHash.push_back(row.get());
    if (rows.FindIndex(0u) != 73 || rows.FindIndex("TEST_ROW") != 73 ||
        rows.FindIndex("MISSING") != -1 || rows.FindIndex(1u) != -1) throw std::runtime_error(rva);
}

template<template<class> class Collection, class T>
void check_rows(const char* rva) {
    Collection<T> rows;
    if (rows.At(0) || rows.size() || rows.GetCount()) throw std::runtime_error(rva);
    rows.m_Definitions.emplace_back(std::make_unique<T>());
    rows.m_Definitions.emplace_back(nullptr);
    if (rows.size() != 2 || rows.GetCount() != 2 || rows.At(0) != rows.m_Definitions[0].get() ||
        rows.At(1) || rows.At(2) || rows.At(UINT32_MAX)) throw std::runtime_error(rva);
}

template<class T>
void check_references(const char* rva) {
    T first{}, second{};
    DefinitionReferenceCollection<T> rows;
    if (rows.GetCount() || rows.Contains(nullptr) || rows.At(0)) throw std::runtime_error(rva);
    rows.m_Items = {&first, nullptr, &first};
    auto& same = rows;
    rows = std::move(same);
    DefinitionReferenceCollection<T> dest;
    dest.m_Items = {&second};
    if (&(dest = std::move(rows)) != &dest || !rows.m_Items.empty() || dest.GetCount() != 3 ||
        dest.At(0) != &first || dest.At(1) || dest.At(2) != &first || dest.At(3) || dest.At(UINT32_MAX) ||
        !dest.Contains(&first) || dest.Contains(&second) || !dest.Contains(nullptr)) throw std::runtime_error(rva);
}
}

namespace {
void catalog_fields() {
    {
        GameCore::Definition::TurnSegment row{};
        row.collection_index = 47;
        if (row.GetTypeHash() != row.single_player || row.GetCollectionIndex() != 47)
            throw std::runtime_error("GameCore::Definition::TurnSegment definition fields");
    }
    {
        GameCore::Definition::GameSpeed row{};
        row.hash = 42; row.collection_index = 2; row.cost_multiplier = 135;
        if (row.GetCollectionIndex() != 2 || row.GetTypeHash() != 42 || row.GetCostMultiplier() != 135 ||
            &row.GetGameSpeedScalingCollection() != &row.scaling || &row.GetGameSpeedTurnCollection() != &row.turns)
            throw std::runtime_error("GameCore::Definition::GameSpeed definition fields");
    }
    {
        GameCore::Definition::Government row{};
        if (row.GetTier()) throw std::runtime_error("absent government tier");
        row.hash = 51; row.collection_index = 3; row.type = "GOVERNMENT_A"; row.tier = "TIER_1";
        GameCore::Definition::Civic civic{};
        row.prerequisite = &civic;
        if (row.GetCollectionIndex() != 3 || row.GetTypeHash() != 51 || row.GetGovernmentTypeHash() != 51 ||
            row.GetGovernmentType() != row.type || row.GetTypeName() != row.type || row.GetTier() != *row.tier ||
            &row.GetGovernmentSlotsReference() != &row.slots || row.GetPolicyToUnlockReference() ||
            row.GetPrereqCivicReference() != &civic)
            throw std::runtime_error("GameCore::Definition::Government definition fields");
    }
    {
        GameCore::Definition::Improvement_XP2 row{};
        row.improvement_type_hash = 7; row.disaster_resistant = true;
        if (!row.IsDisasterResistant() || row.IsPreventsDrought()) throw std::runtime_error("independent flags");
        row.disaster_resistant = false; row.prevents_drought = true;
        if (row.IsDisasterResistant() || !row.IsPreventsDrought() ||
            row.GetTypeHash() != 7 || row.GetImprovementTypeHash() != 7)
            throw std::runtime_error("GameCore::Definition::Improvement_XP2 definition fields");
    }
    {
        GameCore::Definition::Route row{};
        row.hash = 17; row.collection_index = 63; row.type = "ROUTE_A"; row.movement_cost = 0.625f;
        Era era{};
        row.prerequisite_era = &era;
        if (row.GetCollectionIndex() != 63 || row.GetTypeHash() != 17 || row.GetRouteTypeHash() != 17 ||
            row.GetTypeName() != row.type || row.GetMovementCost() != 0.625f || row.GetPrereqEraReference() != &era)
            throw std::runtime_error("GameCore::Definition::Route definition fields");
    }
    {
        GameCore::Definition::Route_XP2 row{};
        row.hash = 64;
        Technology tech{};
        row.prerequisite_tech = &tech;
        if (row.GetTypeHash() != 64 || row.GetPrereqTechReference() != &tech)
            throw std::runtime_error("GameCore::Definition::Route_XP2 definition fields");
    }
    {
        GameCore::Definition::Route_ResourceCost row{};
        Resource resource{};
        Route route{};
        row.resource_reference = &resource; row.route_reference = &route;
        if (row.GetResourceReference() != &resource || row.GetRouteReference() != &route)
            throw std::runtime_error("GameCore::Definition::Route_ResourceCost definition fields");
    }
    if (Simulation::Builder::Base::RemoveImprovement::GetOperationHash() != 0xb1a33524)
        throw std::runtime_error("RemoveImprovement base operation hash");
    if (Simulation::Builder::Base::BuildRoute::GetOperationHash() != 0x06e68aef)
        throw std::runtime_error("BuildRoute base operation hash");
}
}

int main() {
    using namespace GameCore::Definition;
    catalog_fields();
    check_find_index(&Route::hash, &Route::collection_index, "0x290b3f0 0x2907610");
    check_indexed(&Building_XP2::building_type_hash, "0x20a11f0");
    check_indexed(&Feature::hash, "0x1fe7fc0");
    check_indexed(&GameSpeed::hash, "0x21e3c60");
    check_indexed(&Government::hash, "0x203d810");
    check_indexed(&Improvement_XP2::improvement_type_hash, "0x2a137e0");
    check_indexed(&Resource_Consumption::type_hash, "0x20e0220");
    check_indexed(&Route::hash, "0x242d5c0");
    check_indexed(&Route_XP2::hash, "0x2bcea60");
    check_indexed(&Terrain::hash, "0x20f36d0");
    check_indexed(&TurnSegment::hash, "0x295d1c0");
    check_references<Boost>("0x2279970 0x2288030 0x1fcca00");
    check_references<Feature>("0x26d1540 0x2a3e270");
    check_references<Government>("0x2279990");
    check_references<Project>("0x227acf0");
    check_references<Terrain>("0x2a3e0e0 0x2a3e2b0");
    check_rows<DefinitionCollection, Boost>("0x22afbb0 0x2849970");
    check_rows<DefinitionCollection, DiplomaticStateTransition>("0x206fff0 0x206ba90");
    check_rows<DefinitionCollectionWithTypeIndex, BeliefClass>("0x22af0a0 0x2a17d40");
    check_rows<DefinitionCollectionWithTypeIndex, Feature>("0x1fe25c0 0x1fe8030 0x1fe7fa0");
    check_rows<DefinitionCollectionWithTypeIndex, GameSpeed>("0x2849bb0 0x22cddd0 0x295bd50");
    check_rows<DefinitionCollectionWithTypeIndex, Government>("0x203ba60 0x2052710 0x203a8f0");
    check_rows<DefinitionCollectionWithTypeIndex, Month>("0x22e8030 0x2965160");
    check_rows<DefinitionCollectionWithTypeIndex, Route>("0x295bdb0 0x2300a80 0x295bda0");
    check_rows<DefinitionCollectionWithTypeIndex, Season>("0x2303c60 0x2965170");
    check_rows<DefinitionCollectionWithTypeIndex, Terrain>("0x2194cb0 0x2194f90 0x2194f80");
    check_rows<DefinitionCollectionWithTypeIndex, TurnSegment>("0x295d1a0 0x230de60 0x295d190");
    check_find_index(&Improvement::m_ImprovementTypeHash, &Improvement::m_CollectionIndex, "0x28e13f0 0x29ec8c0");
    check_find_index(&UnitAbility::m_UnitAbilityTypeHash, &UnitAbility::m_CollectionIndex, "0x2929e90 0x2921ad0");
    check_indexed(&Agenda::m_AgendaTypeHash, "0x2104040");
    check_indexed(&AiOperationType::m_OperationTypeHash, "0x206dd60");
    check_indexed(&AiScoutUse::m_ScoutUseTypeHash, "0x21512f0");
    check_indexed(&Alliance::m_AllianceTypeHash, "0x206f1a0");
    check_indexed(&Belief::m_BeliefTypeHash, "0x20e9100");
    check_indexed(&Building_TourismBomb_XP2::m_BuildingTypeHash, "0x2bf3be0");
    check_indexed(&Civic_XP2::m_CivicTypeHash, "0x297af00");
    check_indexed(&Civilization::m_CivilizationTypeHash, "0x1fce240 0x28e8be0");
    check_indexed(&CivilizationLevel::m_CivilizationLevelTypeHash, "0x1fe22a0");
    check_indexed(&CoastalLowland::m_CoastalLowlandTypeHash, "0x295e810");
    check_indexed(&Continent::m_ContinentTypeHash, "0x2907510");
    check_indexed(&DealItem::m_DealItemTypeHash, "0x2c70e40");
    check_indexed(&Difficulty::m_DifficultyTypeHash, "0x20e9370");
    check_indexed(&DiplomaticAction::m_DiplomaticActionTypeHash, "0x2017f40");
    check_indexed(&DiplomaticAction_XP1::m_DiplomaticActionTypeHash, "0x208ecb0");
    check_indexed(&DiplomaticAction_XP2::m_DiplomaticActionTypeHash, "0x2ab6e10");
    check_indexed(&DiplomaticVisibilitySource::m_VisibilitySourceTypeHash, "0x29b3650");
    check_indexed(&DiplomaticVisibilitySource_XP1::m_VisibilitySourceTypeHash, "0x21b6f10");
    check_indexed(&Discussion::m_DiscussionTypeHash, "0x2038d50");
    check_indexed(&DistrictReplace::m_CivUniqueDistrictTypeHash, "0x2baaf80");
    check_indexed(&District_XP2::m_DistrictTypeHash, "0x21d5680");
    check_indexed(&EmergencyAlliance_XP2::m_EmergencyTypeHash, "0x203baf0");
    check_indexed(&Era::m_EraTypeHash, "0x21de190");
    check_indexed(&Era_XP1::m_EraTypeHash, "0x299dd80");
    check_indexed(&Era_XP2::m_EraTypeHash, "0x2988970");
    check_indexed(&Feature_Floodplain::m_FeatureTypeHash, "0x2dea360");
    check_indexed(&Feature_XP2::m_FeatureTypeHash, "0x21d54e0");
    check_indexed(&GoodyHut::m_GoodyHutTypeHash, "0x29edfa0 0x29eb660");
    check_indexed(&GoodyHutSubType::m_SubTypeGoodyHutHash, "0x29eb5f0");
    check_indexed(&GoodyHutSubType_XP2::m_SubTypeGoodyHutHash, "0x2b07be0");
    check_indexed(&GovernmentBonusName::m_GovernmentBonusTypeHash, "0x295c950");
    check_indexed(&GovernmentSlot::m_GovernmentSlotTypeHash, "0x203c3f0");
    check_indexed(&GovernmentTier::m_TierTypeHash, "0x284a570 0x2849ce0");
    check_indexed(&Government_XP2::m_GovernmentTypeHash, "0x21d5b00");
    check_indexed(&GovernorPromotion::m_GovernorPromotionTypeHash, "0x21195d0");
    check_indexed(&Governor_XP2::m_GovernorTypeHash, "0x2b0d7c0");
    check_indexed(&GreatPersonClass::m_GreatPersonClassTypeHash, "0x20de6d0");
    check_indexed(&GreatWorkObjectType::m_GreatWorkObjectTypeHash, "0x203bea0");
    check_indexed(&GreatWorkSlotType::m_GreatWorkSlotTypeHash, "0x295cbb0");
    check_indexed(&GreatWork_MODE::m_GreatWorkTypeHash, "0x297a9c0");
    check_indexed(&Happiness::m_HappinessTypeHash, "0x284bf10");
    check_indexed(&Happiness_XP1::m_HappinessTypeHash, "0x2be58d0");
    check_indexed(&Improvement::m_ImprovementTypeHash, "0x1ffbea0 0x29077c0");
    check_indexed(&Improvement_MODE::m_ImprovementTypeHash, "0x264ca30");
    check_indexed(&Improvement_Tourism::m_ImprovementTypeHash, "0x2883160");
    check_indexed(&Leader::m_LeaderTypeHash, "0x2425920 0x28e8c00");
    check_indexed(&Leader_XP2::m_LeaderTypeHash, "0x2b352c0");
    check_indexed(&Map_XP2::m_MapSizeTypeHash, "0x2973db0");
    check_indexed(&MinorCivBonus::m_MinorCivBonusTypeHash, "0x20e95d0 0x2b35330");
    check_indexed(&Moment::m_MomentTypeHash, "0x242fad0");
    check_indexed(&NamedDesert::m_NamedDesertTypeHash, "0x295d880");
    check_indexed(&NamedLake::m_NamedLakeTypeHash, "0x2df2890");
    check_indexed(&NamedMountain::m_NamedMountainTypeHash, "0x295daa0");
    check_indexed(&NamedOcean::m_NamedOceanTypeHash, "0x2df29c0");
    check_indexed(&NamedRiver::m_NamedRiverTypeHash, "0x295dcc0");
    check_indexed(&NamedSea::m_NamedSeaTypeHash, "0x2df2930");
    check_indexed(&NamedVolcano::m_NamedVolcanoTypeHash, "0x2907590");
    check_indexed(&Notification::m_NotificationTypeHash, "0x2c85140");
    check_indexed(&Policy::m_PolicyTypeHash, "0x203c1c0");
    check_indexed(&Policy_XP1::m_PolicyTypeHash, "0x2036820");
    check_indexed(&Project_MODE::m_ProjectTypeHash, "0x285fdc0");
    check_indexed(&Project_XP1::m_ProjectTypeHash, "0x21d6110");
    check_indexed(&Project_XP2::m_ProjectTypeHash, "0x1fe27d0");
    check_indexed(&PseudoYield::m_PseudoYieldTypeHash, "0x1ff8220");
    check_indexed(&RandomAgenda_XP2::m_AgendaTypeHash, "0x29fbb70");
    check_indexed(&RandomEvent::m_RandomEventTypeHash, "0x29077e0");
    check_indexed(&RealismSetting::m_RealismSettingTypeHash, "0x295df20");
    check_indexed(&Religion::m_ReligionTypeHash, "0x217a750");
    check_indexed(&ResourceIndustry::m_ResourceTypeHash, "0x2d98730");
    check_indexed(&StartEra_XP2::m_EraTypeHash, "0x2b2c250");
    check_indexed(&TargetType::m_TargetTypeHash, "0x21699b0");
    check_indexed(&Technology_XP2::m_TechnologyTypeHash, "0x2a2e6c0");
    check_indexed(&TerrainClass::m_TerrainClassTypeHash, "0x295bab0");
    check_indexed(&Trait::m_TraitTypeHash, "0x2425990");
    check_indexed(&UnitAbility::m_UnitAbilityTypeHash, "0x242e000");
    check_indexed(&UnitCommand::m_CommandTypeHash, "0x285fac0");
    check_indexed(&UnitPromotion::m_UnitPromotionTypeHash, "0x242df90");
    check_indexed(&Unit_MODE::m_UnitTypeHash, "0x21d6430");
    check_indexed(&Unit_RockbandResult_XP2::m_ResultTypeHash, "0x295e170");
    check_indexed(&Unit_XP2::m_UnitTypeHash, "0x21c1030");
    check_indexed(&War::m_WarTypeHash, "0x295cfb0");
    check_references<BarbarianTribeName>("0x2833200 0x28331f0");
    check_references<Building>("0x2278eb0 0x21d5330");
    check_references<Building_GreatWork>("0x2869c20 0x21d5260");
    check_references<CivicPrereq>("0x22799c0 0x22891b0");
    check_references<CivilizationCitizenName>("0x29b36f0 0x29b36e0");
    check_references<District>("0x2279980");
    check_references<EmergencyBuff>("0x272e8f0");
    check_references<EmergencyReward>("0x2939110");
    check_references<Feature_Remove>("0x285f840");
    check_references<GameSpeed_Turn>("0x2965210 0x2965200");
    check_references<GoodyHutSubType>("0x2b07a50 0x2b07a40");
    check_references<Government_SlotCount>("0x2a81750");
    check_references<GreatWork>("0x203b8c0");
    check_references<Improvement>("0x2280a60");
    check_references<Improvement_InvalidAdjacentFeature>("0x2a3e0b0");
    check_references<Improvement_Tourism>("0x22799a0");
    check_references<Improvement_ValidAdjacentResource>("0x2a3e1d0");
    check_references<Improvement_ValidAdjacentTerrain>("0x2a3e090");
    check_references<Improvement_ValidBuildUnit>("0x2daa700");
    check_references<Improvement_ValidResource>("0x2a3e120");
    check_references<Policy>("0x22799b0");
    check_references<RandomEvent_Terrain>("0x29749a0");
    check_references<Resource_Harvest>("0x2bcd390 0x21d5570");
    check_references<StartingCivic>("0x22799d0");
    check_references<TechnologyPrereq>("0x2280a70");
    check_references<TerrainClass>("0x2a4f7b0 0x2a4f7a0");
    check_references<Trait>("0x2425a10");
    check_references<Unit>("0x2278f20");
    check_references<UnitReplace>("0x2bf54e0");
    check_rows<DefinitionCollection, GovernorPromotionModifier>("0x22d6c00");
    check_rows<DefinitionCollection, GovernorReplace>("0x22d7500 0x2b0d580");
    check_rows<DefinitionCollection, Improvement_ValidFeature>("0x2a3e4d0");
    check_rows<DefinitionCollection, Improvement_ValidTerrain>("0x2a3e150");
    check_rows<DefinitionCollection, RandomEvent_Damage>("0x2a133c0");
    check_rows<DefinitionCollection, RandomEvent_Notification>("0x2974f70");
    check_rows<DefinitionCollectionWithTypeIndex, Agenda>("0x1fce7d0 0x210b290 0x210b280");
    check_rows<DefinitionCollectionWithTypeIndex, AiOperationType>("0x214fe40 0x2114230 0x2114220");
    check_rows<DefinitionCollectionWithTypeIndex, AiScoutUse>("0x210f840 0x210f830");
    check_rows<DefinitionCollectionWithTypeIndex, Alliance>("0x206f900 0x207f420 0x207f3a0");
    check_rows<DefinitionCollectionWithTypeIndex, BarbarianTribe>("0x263cf80");
    check_rows<DefinitionCollectionWithTypeIndex, BarbarianTribeName>("0x26b3270");
    check_rows<DefinitionCollectionWithTypeIndex, Belief>("0x20e90d0 0x20e9170 0x20e90c0");
    check_rows<DefinitionCollectionWithTypeIndex, Civilization>("0x263d5e0 0x22b7510 0x295ba10");
    check_rows<DefinitionCollectionWithTypeIndex, CoastalLowland>("0x295e7f0 0x22b8e50 0x295e7e0");
    check_rows<DefinitionCollectionWithTypeIndex, Continent>("0x295bcf0 0x22ba7a0 0x27990e0");
    check_rows<DefinitionCollectionWithTypeIndex, Defeat>("0x22bbb00 0x295c6b0");
    check_rows<DefinitionCollectionWithTypeIndex, Difficulty>("0x20e9340 0x20e93e0 0x20e9330");
    check_rows<DefinitionCollectionWithTypeIndex, DiplomaticAction>("0x20181e0 0x2018200 0x20181d0");
    check_rows<DefinitionCollectionWithTypeIndex, DiplomaticState>("0x208c480");
    check_rows<DefinitionCollectionWithTypeIndex, DiplomaticVisibilitySource>("0x29b3480 0x22c1320 0x29b3150");
    check_rows<DefinitionCollectionWithTypeIndex, Discussion>("0x295e120 0x210e450 0x210e440");
    check_rows<DefinitionCollectionWithTypeIndex, Era>("0x2036910 0x205b720 0x2059b00");
    check_rows<DefinitionCollectionWithTypeIndex, GoodyHut>("0x2b079f0 0x22cf420 0x2b079d0");
    check_rows<DefinitionCollectionWithTypeIndex, GoodyHutSubType>("0x242f980");
    check_rows<DefinitionCollectionWithTypeIndex, GovernmentBonusName>("0x295c930 0x22d2810 0x295c920");
    check_rows<DefinitionCollectionWithTypeIndex, GovernmentSlot>("0x203b470 0x2052460 0x203a7a0");
    check_rows<DefinitionCollectionWithTypeIndex, GovernmentTier>("0x2a829b0 0x22d3850 0x2a80130");
    check_rows<DefinitionCollectionWithTypeIndex, GovernorPromotion>("0x21195a0 0x2115760 0x2104350");
    check_rows<DefinitionCollectionWithTypeIndex, GreatPersonClass>("0x20de5b0 0x20e9b60 0x20e9b50");
    check_rows<DefinitionCollectionWithTypeIndex, GreatWorkObjectType>("0x203be70 0x203c0a0 0x2035590");
    check_rows<DefinitionCollectionWithTypeIndex, GreatWorkSlotType>("0x22db1f0 0x295cb80");
    check_rows<DefinitionCollectionWithTypeIndex, Happiness>("0x242d310 0x22dba20 0x295d3f0");
    check_rows<DefinitionCollectionWithTypeIndex, Improvement>("0x1fe5b30 0x1fe8290 0x1fe2270");
    check_rows<DefinitionCollectionWithTypeIndex, Leader>("0x1fcc2f0 0x2115770 0x2104390");
    check_rows<DefinitionCollectionWithTypeIndex, LoyaltyLevel>("0x288c590");
    check_rows<DefinitionCollectionWithTypeIndex, MinorCivBonus>("0x20e95a0 0x20a2d10 0x20a2d00");
    check_rows<DefinitionCollectionWithTypeIndex, NamedRiver>("0x295dca0 0x22ebb20 0x295dc90");
    check_rows<DefinitionCollectionWithTypeIndex, NamedVolcano>("0x295dec0 0x22ed180 0x295deb0");
    check_rows<DefinitionCollectionWithTypeIndex, Policy>("0x20367e0 0x2052610 0x203a870");
    check_rows<DefinitionCollectionWithTypeIndex, PseudoYield>("0x1ff84f0 0x1ff81e0 0x1ff81d0");
    check_rows<DefinitionCollectionWithTypeIndex, RandomAgenda>("0x29fbcf0 0x22f6180 0x29fbad0");
    check_rows<DefinitionCollectionWithTypeIndex, RandomEvent>("0x295d820 0x22f8840 0x295d810");
    check_rows<DefinitionCollectionWithTypeIndex, RealismSetting>("0x295df00");
    check_rows<DefinitionCollectionWithTypeIndex, Religion>("0x217a720 0x217a7c0 0x217a710");
    check_rows<DefinitionCollectionWithTypeIndex, ScoringCategory>("0x27e35e0");
    check_rows<DefinitionCollectionWithTypeIndex, TargetType>("0x213d780 0x21ad210 0x21ad200");
    check_rows<DefinitionCollectionWithTypeIndex, TerrainClass>("0x295ba90 0x230bfd0 0x295ba80");
    check_rows<DefinitionCollectionWithTypeIndex, UnitAbility>("0x20dfb90 0x2311d70 0x295b9d0");
    check_rows<DefinitionCollectionWithTypeIndex, UnitPromotion>("0x21d6340 0x2314f20 0x26b0c30");
    check_rows<DefinitionCollectionWithTypeIndex, Unit_RockbandResult_XP2>("0x2310d20 0x295e140");
    check_rows<DefinitionCollectionWithTypeIndex, Victory>("0x2317090 0x295c8d0");
    check_rows<DefinitionCollectionWithTypeIndex, War>("0x295cf90 0x2319140 0x295cf80");
    check_rows<DefinitionCollectionWithTypeIndex, Yield>("0x1fe47a0 0x1fe8430 0x1fe2360");
}
