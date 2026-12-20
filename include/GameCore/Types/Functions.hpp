#pragma once

#include "GameCore/Definition/Collections.hpp"
#include "XP2/Types.hpp"

namespace Simulation { bool IsHash(std::uint32_t) noexcept; }

namespace GameCore::Types {

// Linux XP2 template Types.GetTypeHashT
template<class Collection, class T>
[[nodiscard]] std::uint32_t GetTypeHashT(const Collection& definitions, T type) {
    const auto key = static_cast<std::uint32_t>(type);
    if (key < definitions.GetCount()) {
        const auto* row = definitions.At(key);
        return row ? row->GetTypeHash() : UINT32_MAX;
    }
    const HashID id(key);
    return Simulation::IsHash(id.ID) ? id.ID : UINT32_MAX;
}

// Linux XP2 template Types.GetTypeIndexT
template<class Collection, class T>
[[nodiscard]] T GetTypeIndexT(const Collection& definitions, T type) {
    const auto key = static_cast<std::uint32_t>(type);
    if (key < definitions.GetCount()) return type;
    const HashID id(key);
    if (Simulation::IsHash(id.ID)) {
        if (const auto* row = definitions.Find(id.ID))
            return static_cast<T>(row->GetCollectionIndex());
    }
    return static_cast<T>(-1);
}

namespace detail {
template<class Collection, class T>
const auto* text_row(const Collection& definitions, T type) {
    const auto key = static_cast<std::uint32_t>(type);
    if (key < definitions.GetCount()) return definitions.At(key);
    const HashID id(key);
    return Simulation::IsHash(id.ID) ? definitions.Find(id.ID) : nullptr;
}
} // namespace detail

// Linux XP2 template Types.GetTypeNameT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeNameT(const Collection& definitions, T type) {
    const auto* row = detail::text_row(definitions, type);
    return row ? row->GetTypeName() : "";
}

// Linux XP2 template Types.GetTypeDisplayNameT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeDisplayNameT(const Collection& definitions, T type) {
    const auto* row = detail::text_row(definitions, type);
    return row ? row->GetName() : "";
}

// Linux XP2 template Types.GetTypeDisplayDescriptionT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeDisplayDescriptionT(const Collection& definitions, T type) {
    const auto* row = detail::text_row(definitions, type);
    return row ? row->GetDescription() : "";
}

[[nodiscard]] std::uint32_t GetHash(UnitTypes type);
[[nodiscard]] UnitTypes GetIndex(UnitTypes type);
[[nodiscard]] const char* GetName(UnitTypes type);
[[nodiscard]] const char* GetDisplayName(UnitTypes type);

[[nodiscard]] std::uint32_t GetHash(UnitAbilityTypes type);
[[nodiscard]] UnitAbilityTypes GetIndex(UnitAbilityTypes type);
[[nodiscard]] const char* GetName(UnitAbilityTypes type);

[[nodiscard]] std::uint32_t GetHash(BuildingTypes type);
[[nodiscard]] BuildingTypes GetIndex(BuildingTypes type);
[[nodiscard]] const char* GetName(BuildingTypes type);
[[nodiscard]] const char* GetDisplayName(BuildingTypes type);

[[nodiscard]] std::uint32_t GetHash(CivilizationTypes type);
[[nodiscard]] CivilizationTypes GetIndex(CivilizationTypes type);
[[nodiscard]] const char* GetName(CivilizationTypes type);

[[nodiscard]] std::uint32_t GetHash(CivilizationLevelTypes type);
[[nodiscard]] CivilizationLevelTypes GetIndex(CivilizationLevelTypes type);
[[nodiscard]] const char* GetName(CivilizationLevelTypes type);

[[nodiscard]] std::uint32_t GetHash(LeaderTypes type);
[[nodiscard]] LeaderTypes GetIndex(LeaderTypes type);
[[nodiscard]] const char* GetName(LeaderTypes type);

[[nodiscard]] std::uint32_t GetHash(ImprovementTypes type);
[[nodiscard]] ImprovementTypes GetIndex(ImprovementTypes type);
[[nodiscard]] const char* GetName(ImprovementTypes type);

[[nodiscard]] std::uint32_t GetHash(FeatureTypes type);
[[nodiscard]] FeatureTypes GetIndex(FeatureTypes type);
[[nodiscard]] const char* GetName(FeatureTypes type);

[[nodiscard]] std::uint32_t GetHash(ResourceTypes type);
[[nodiscard]] ResourceTypes GetIndex(ResourceTypes type);
[[nodiscard]] const char* GetName(ResourceTypes type);
[[nodiscard]] const char* GetDisplayName(ResourceTypes type);

[[nodiscard]] std::uint32_t GetHash(YieldTypes type);
[[nodiscard]] YieldTypes GetIndex(YieldTypes type);
[[nodiscard]] const char* GetName(YieldTypes type);

[[nodiscard]] std::uint32_t GetHash(PolicyTypes type);
[[nodiscard]] PolicyTypes GetIndex(PolicyTypes type);
[[nodiscard]] const char* GetName(PolicyTypes type);

[[nodiscard]] std::uint32_t GetHash(DistrictTypes type);
[[nodiscard]] DistrictTypes GetIndex(DistrictTypes type);
[[nodiscard]] const char* GetName(DistrictTypes type);

[[nodiscard]] std::uint32_t GetHash(TerrainTypes type);
[[nodiscard]] TerrainTypes GetIndex(TerrainTypes type);
[[nodiscard]] const char* GetName(TerrainTypes type);

[[nodiscard]] std::uint32_t GetHash(TerrainClassTypes type);
[[nodiscard]] TerrainClassTypes GetIndex(TerrainClassTypes type);
[[nodiscard]] const char* GetName(TerrainClassTypes type);

[[nodiscard]] std::uint32_t GetHash(EraTypes type);
[[nodiscard]] EraTypes GetIndex(EraTypes type);
[[nodiscard]] const char* GetName(EraTypes type);

[[nodiscard]] std::uint32_t GetHash(MapSizeTypes type);
[[nodiscard]] MapSizeTypes GetIndex(MapSizeTypes type);
[[nodiscard]] const char* GetName(MapSizeTypes type);

[[nodiscard]] std::uint32_t GetHash(ContinentTypes type);
[[nodiscard]] ContinentTypes GetIndex(ContinentTypes type);
[[nodiscard]] const char* GetName(ContinentTypes type);

[[nodiscard]] std::uint32_t GetHash(GovernmentTypes type);
[[nodiscard]] GovernmentTypes GetIndex(GovernmentTypes type);
[[nodiscard]] const char* GetName(GovernmentTypes type);

[[nodiscard]] std::uint32_t GetHash(CivicTypes type);
[[nodiscard]] CivicTypes GetIndex(CivicTypes type);
[[nodiscard]] const char* GetName(CivicTypes type);

[[nodiscard]] std::uint32_t GetHash(GameSpeedTypes type);
[[nodiscard]] GameSpeedTypes GetIndex(GameSpeedTypes type);
[[nodiscard]] const char* GetName(GameSpeedTypes type);

[[nodiscard]] std::uint32_t GetHash(RouteTypes type);
[[nodiscard]] RouteTypes GetIndex(RouteTypes type);
[[nodiscard]] const char* GetName(RouteTypes type);

[[nodiscard]] std::uint32_t GetHash(UnitPromotionTypes type);
[[nodiscard]] UnitPromotionTypes GetIndex(UnitPromotionTypes type);
[[nodiscard]] const char* GetName(UnitPromotionTypes type);

[[nodiscard]] std::uint32_t GetHash(GossipTypes type);
[[nodiscard]] GossipTypes GetIndex(GossipTypes type);
[[nodiscard]] const char* GetName(GossipTypes type);

[[nodiscard]] std::uint32_t GetHash(MomentTypes type);
[[nodiscard]] MomentTypes GetIndex(MomentTypes type);
[[nodiscard]] const char* GetName(MomentTypes type);

[[nodiscard]] std::uint32_t GetHash(WMDTypes type);
[[nodiscard]] WMDTypes GetIndex(WMDTypes type);
[[nodiscard]] const char* GetName(WMDTypes type);

[[nodiscard]] std::uint32_t GetHash(AgendaTypes type);
[[nodiscard]] AgendaTypes GetIndex(AgendaTypes type);
[[nodiscard]] const char* GetName(AgendaTypes type);

[[nodiscard]] std::uint32_t GetHash(HandicapTypes type);
[[nodiscard]] HandicapTypes GetIndex(HandicapTypes type);
[[nodiscard]] const char* GetName(HandicapTypes type);

[[nodiscard]] std::uint32_t GetHash(TechTypes type);
[[nodiscard]] TechTypes GetIndex(TechTypes type);
[[nodiscard]] const char* GetName(TechTypes type);
[[nodiscard]] const char* GetDisplayName(TechTypes type);

[[nodiscard]] std::uint32_t GetHash(ReligionTypes type);
[[nodiscard]] ReligionTypes GetIndex(ReligionTypes type);
[[nodiscard]] const char* GetName(ReligionTypes type);

[[nodiscard]] std::uint32_t GetHash(BeliefTypes type);
[[nodiscard]] BeliefTypes GetIndex(BeliefTypes type);
[[nodiscard]] const char* GetName(BeliefTypes type);

[[nodiscard]] std::uint32_t GetHash(AllianceTypes type);
[[nodiscard]] AllianceTypes GetIndex(AllianceTypes type);
[[nodiscard]] const char* GetName(AllianceTypes type);
[[nodiscard]] const char* GetDisplayName(AllianceTypes type);

[[nodiscard]] std::uint32_t GetHash(EmergencyTypes type);
[[nodiscard]] EmergencyTypes GetIndex(EmergencyTypes type);
[[nodiscard]] const char* GetName(EmergencyTypes type);

[[nodiscard]] std::uint32_t GetHash(AI::AiEvent type);
[[nodiscard]] AI::AiEvent GetIndex(AI::AiEvent type);
[[nodiscard]] const char* GetName(AI::AiEvent type);

[[nodiscard]] std::uint32_t GetHash(AI::CitySiteConditions type);
[[nodiscard]] AI::CitySiteConditions GetIndex(AI::CitySiteConditions type);
[[nodiscard]] const char* GetName(AI::CitySiteConditions type);

[[nodiscard]] std::uint32_t GetHash(AI::CitySettlementPreferences type);
[[nodiscard]] AI::CitySettlementPreferences GetIndex(AI::CitySettlementPreferences type);
[[nodiscard]] const char* GetName(AI::CitySettlementPreferences type);

[[nodiscard]] std::uint32_t GetHash(AI::AiScoutUseType type);
[[nodiscard]] AI::AiScoutUseType GetIndex(AI::AiScoutUseType type);
[[nodiscard]] const char* GetName(AI::AiScoutUseType type);

[[nodiscard]] std::uint32_t GetHash(AI::AiTargetType type);
[[nodiscard]] AI::AiTargetType GetIndex(AI::AiTargetType type);
[[nodiscard]] const char* GetName(AI::AiTargetType type);

[[nodiscard]] std::uint32_t GetHash(AI::DiplomaticActions type);
[[nodiscard]] AI::DiplomaticActions GetIndex(AI::DiplomaticActions type);
[[nodiscard]] const char* GetName(AI::DiplomaticActions type);
[[nodiscard]] const char* GetDisplayName(AI::DiplomaticActions type);

[[nodiscard]] std::uint32_t GetHash(AI::DiplomaticStates type);
[[nodiscard]] AI::DiplomaticStates GetIndex(AI::DiplomaticStates type);
[[nodiscard]] const char* GetName(AI::DiplomaticStates type);

[[nodiscard]] std::uint32_t GetHash(AI::MoveType type);
[[nodiscard]] AI::MoveType GetIndex(AI::MoveType type);
[[nodiscard]] const char* GetName(AI::MoveType type);

[[nodiscard]] std::uint32_t GetHash(PseudoYieldTypes type);
[[nodiscard]] PseudoYieldTypes GetIndex(PseudoYieldTypes type);
[[nodiscard]] const char* GetName(PseudoYieldTypes type);

[[nodiscard]] std::uint32_t GetHash(AI::BehaviorTree::NODE_TYPE type);
[[nodiscard]] AI::BehaviorTree::NODE_TYPE GetIndex(AI::BehaviorTree::NODE_TYPE type);
[[nodiscard]] const char* GetName(AI::BehaviorTree::NODE_TYPE type);

[[nodiscard]] std::uint32_t GetHash(GreatWorkTypes type);
[[nodiscard]] GreatWorkTypes GetIndex(GreatWorkTypes type);
[[nodiscard]] const char* GetName(GreatWorkTypes type);
[[nodiscard]] const char* GetDisplayName(GreatWorkTypes type);

[[nodiscard]] std::uint32_t GetHash(GreatPersonIndividualTypes type);
[[nodiscard]] GreatPersonIndividualTypes GetIndex(GreatPersonIndividualTypes type);
[[nodiscard]] const char* GetName(GreatPersonIndividualTypes type);

[[nodiscard]] std::uint32_t GetHash(ProjectTypes type);
[[nodiscard]] ProjectTypes GetIndex(ProjectTypes type);
[[nodiscard]] const char* GetName(ProjectTypes type);

[[nodiscard]] std::uint32_t GetHash(DefeatTypes type);
[[nodiscard]] DefeatTypes GetIndex(DefeatTypes type);
[[nodiscard]] const char* GetName(DefeatTypes type);

[[nodiscard]] std::uint32_t GetHash(VictoryTypes type);
[[nodiscard]] VictoryTypes GetIndex(VictoryTypes type);
[[nodiscard]] const char* GetName(VictoryTypes type);

[[nodiscard]] std::uint32_t GetHash(UnitOperationTypes type);
[[nodiscard]] UnitOperationTypes GetIndex(UnitOperationTypes type);
[[nodiscard]] const char* GetName(UnitOperationTypes type);

[[nodiscard]] std::uint32_t GetHash(GovernmentBonusTypes type);
[[nodiscard]] GovernmentBonusTypes GetIndex(GovernmentBonusTypes type);
[[nodiscard]] const char* GetName(GovernmentBonusTypes type);

[[nodiscard]] std::uint32_t GetHash(UnitCommandTypes type);
[[nodiscard]] UnitCommandTypes GetIndex(UnitCommandTypes type);
[[nodiscard]] const char* GetName(UnitCommandTypes type);

[[nodiscard]] std::uint32_t GetHash(GreatWorkSlotTypes type);
[[nodiscard]] GreatWorkSlotTypes GetIndex(GreatWorkSlotTypes type);
[[nodiscard]] const char* GetName(GreatWorkSlotTypes type);

[[nodiscard]] std::uint32_t GetHash(GreatWorkObjectTypes type);
[[nodiscard]] GreatWorkObjectTypes GetIndex(GreatWorkObjectTypes type);
[[nodiscard]] const char* GetName(GreatWorkObjectTypes type);

[[nodiscard]] std::uint32_t GetHash(QuestTypes type);
[[nodiscard]] QuestTypes GetIndex(QuestTypes type);
[[nodiscard]] const char* GetName(QuestTypes type);

[[nodiscard]] std::uint32_t GetHash(WarTypes type);
[[nodiscard]] WarTypes GetIndex(WarTypes type);
[[nodiscard]] const char* GetName(WarTypes type);

[[nodiscard]] std::uint32_t GetHash(TurnSegmentTypes type);
[[nodiscard]] TurnSegmentTypes GetIndex(TurnSegmentTypes type);
[[nodiscard]] const char* GetName(TurnSegmentTypes type);

[[nodiscard]] std::uint32_t GetHash(GovernorTypes type);
[[nodiscard]] GovernorTypes GetIndex(GovernorTypes type);
[[nodiscard]] const char* GetName(GovernorTypes type);

[[nodiscard]] std::uint32_t GetHash(GovernorPromotionTypes type);
[[nodiscard]] GovernorPromotionTypes GetIndex(GovernorPromotionTypes type);
[[nodiscard]] const char* GetName(GovernorPromotionTypes type);

[[nodiscard]] std::uint32_t GetHash(HappinessTypes type);
[[nodiscard]] HappinessTypes GetIndex(HappinessTypes type);
[[nodiscard]] const char* GetName(HappinessTypes type);

[[nodiscard]] std::uint32_t GetHash(CommemorationTypes type);
[[nodiscard]] CommemorationTypes GetIndex(CommemorationTypes type);
[[nodiscard]] const char* GetName(CommemorationTypes type);

[[nodiscard]] std::uint32_t GetHash(LoyaltyLevels type);
[[nodiscard]] LoyaltyLevels GetIndex(LoyaltyLevels type);
[[nodiscard]] const char* GetName(LoyaltyLevels type);

[[nodiscard]] std::uint32_t GetHash(SecretSocietyTypes type);
[[nodiscard]] SecretSocietyTypes GetIndex(SecretSocietyTypes type);
[[nodiscard]] const char* GetName(SecretSocietyTypes type);

[[nodiscard]] std::uint32_t GetHash(HeroClassTypes type);
[[nodiscard]] HeroClassTypes GetIndex(HeroClassTypes type);
[[nodiscard]] const char* GetName(HeroClassTypes type);

[[nodiscard]] std::uint32_t GetHash(RandomEventTypes type);
[[nodiscard]] RandomEventTypes GetIndex(RandomEventTypes type);
[[nodiscard]] const char* GetName(RandomEventTypes type);

[[nodiscard]] std::uint32_t GetHash(NamedDesertTypes type);
[[nodiscard]] NamedDesertTypes GetIndex(NamedDesertTypes type);
[[nodiscard]] const char* GetName(NamedDesertTypes type);

[[nodiscard]] std::uint32_t GetHash(NamedMountainTypes type);
[[nodiscard]] NamedMountainTypes GetIndex(NamedMountainTypes type);
[[nodiscard]] const char* GetName(NamedMountainTypes type);

[[nodiscard]] std::uint32_t GetHash(NamedRiverTypes type);
[[nodiscard]] NamedRiverTypes GetIndex(NamedRiverTypes type);
[[nodiscard]] const char* GetName(NamedRiverTypes type);

[[nodiscard]] std::uint32_t GetHash(NamedVolcanoTypes type);
[[nodiscard]] NamedVolcanoTypes GetIndex(NamedVolcanoTypes type);
[[nodiscard]] const char* GetName(NamedVolcanoTypes type);

[[nodiscard]] std::uint32_t GetHash(RealismSettingTypes type);
[[nodiscard]] RealismSettingTypes GetIndex(RealismSettingTypes type);
[[nodiscard]] const char* GetName(RealismSettingTypes type);

[[nodiscard]] std::uint32_t GetHash(ResolutionTypes type);
[[nodiscard]] ResolutionTypes GetIndex(ResolutionTypes type);
[[nodiscard]] const char* GetName(ResolutionTypes type);

[[nodiscard]] std::uint32_t GetHash(DiscussionTypes type);
[[nodiscard]] DiscussionTypes GetIndex(DiscussionTypes type);
[[nodiscard]] const char* GetName(DiscussionTypes type);

[[nodiscard]] std::uint32_t GetHash(RockBandResultTypes type);
[[nodiscard]] RockBandResultTypes GetIndex(RockBandResultTypes type);
[[nodiscard]] const char* GetName(RockBandResultTypes type);

[[nodiscard]] std::uint32_t GetHash(GreatPersonClassTypes type);
[[nodiscard]] GreatPersonClassTypes GetIndex(GreatPersonClassTypes type);
[[nodiscard]] const char* GetName(GreatPersonClassTypes type);

[[nodiscard]] std::uint32_t GetHash(UnitPromotionClassTypes type);
[[nodiscard]] UnitPromotionClassTypes GetIndex(UnitPromotionClassTypes type);
[[nodiscard]] const char* GetName(UnitPromotionClassTypes type);

[[nodiscard]] std::uint32_t GetHash(MinorCivBonusTypes type);
[[nodiscard]] MinorCivBonusTypes GetIndex(MinorCivBonusTypes type);
[[nodiscard]] const char* GetName(MinorCivBonusTypes type);

[[nodiscard]] std::uint32_t GetHash(DeforestationTypes type);
[[nodiscard]] DeforestationTypes GetIndex(DeforestationTypes type);
[[nodiscard]] const char* GetName(DeforestationTypes type);

[[nodiscard]] std::uint32_t GetHash(DeforestationEffectTypes type);
[[nodiscard]] DeforestationEffectTypes GetIndex(DeforestationEffectTypes type);
[[nodiscard]] const char* GetName(DeforestationEffectTypes type);

[[nodiscard]] std::uint32_t GetHash(CoastalLowlandTypes type);
[[nodiscard]] CoastalLowlandTypes GetIndex(CoastalLowlandTypes type);
[[nodiscard]] const char* GetName(CoastalLowlandTypes type);

// Linux XP2 template Types.GetHashT
template<class T>
[[nodiscard]] std::uint32_t GetHashT(HashID id) {
    return GetHash(static_cast<T>(id.ID));
}

// Linux XP2 template Types.GetIndexT
template<class T>
[[nodiscard]] T GetIndexT(HashID id) {
    return GetIndex(static_cast<T>(id.ID));
}

// Linux XP2 template Types.GetNameT
template<class T>
[[nodiscard]] const char* GetNameT(HashID id) {
    return GetName(static_cast<T>(id.ID));
}

} // namespace GameCore::Types
