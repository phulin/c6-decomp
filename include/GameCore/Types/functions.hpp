#pragma once

#include "GameCore/Definition/collections.hpp"
#include "xp2/types.hpp"

#include <concepts>

namespace c6 { bool IsHash(std::uint32_t) noexcept; }

namespace GameCore::Types {

// XP2's overloaded accessors select a single catalog for each enum.
template<class T> struct RowFor;
template<> struct RowFor<AgendaTypes> { using type = Definition::Agenda; };
template<> struct RowFor<AI::AiEvent> { using type = Definition::AiEvent; };
template<> struct RowFor<AI::AiScoutUseType> { using type = Definition::AiScoutUse; };
template<> struct RowFor<AllianceTypes> { using type = Definition::Alliance; };
template<> struct RowFor<AI::MoveType> { using type = Definition::AllowedMove; };
template<> struct RowFor<BeliefTypes> { using type = Definition::Belief; };
template<> struct RowFor<BuildingTypes> { using type = Definition::Building; };
template<> struct RowFor<CivicTypes> { using type = Definition::Civic; };
template<> struct RowFor<CivilizationTypes> { using type = Definition::Civilization; };
template<> struct RowFor<CivilizationLevelTypes> { using type = Definition::CivilizationLevel; };
template<> struct RowFor<CoastalLowlandTypes> { using type = Definition::CoastalLowland; };
template<> struct RowFor<CommemorationTypes> { using type = Definition::CommemorationType; };
template<> struct RowFor<ContinentTypes> { using type = Definition::Continent; };
template<> struct RowFor<DefeatTypes> { using type = Definition::Defeat; };
template<> struct RowFor<DeforestationEffectTypes> { using type = Definition::DeforestationEffect; };
template<> struct RowFor<DeforestationTypes> { using type = Definition::DeforestationLevel; };
template<> struct RowFor<HandicapTypes> { using type = Definition::Difficulty; };
template<> struct RowFor<AI::DiplomaticActions> { using type = Definition::DiplomaticAction; };
template<> struct RowFor<AI::DiplomaticStates> { using type = Definition::DiplomaticState; };
template<> struct RowFor<DiscussionTypes> { using type = Definition::Discussion; };
template<> struct RowFor<DistrictTypes> { using type = Definition::District; };
template<> struct RowFor<EmergencyTypes> { using type = Definition::EmergencyAlliance; };
template<> struct RowFor<EraTypes> { using type = Definition::Era; };
template<> struct RowFor<FeatureTypes> { using type = Definition::Feature; };
template<> struct RowFor<GameSpeedTypes> { using type = Definition::GameSpeed; };
template<> struct RowFor<GossipTypes> { using type = Definition::Gossip; };
template<> struct RowFor<GovernmentTypes> { using type = Definition::Government; };
template<> struct RowFor<GovernmentBonusTypes> { using type = Definition::GovernmentBonusName; };
template<> struct RowFor<GovernorTypes> { using type = Definition::Governor; };
template<> struct RowFor<GovernorPromotionTypes> { using type = Definition::GovernorPromotion; };
template<> struct RowFor<GreatPersonClassTypes> { using type = Definition::GreatPersonClass; };
template<> struct RowFor<GreatPersonIndividualTypes> { using type = Definition::GreatPersonIndividual; };
template<> struct RowFor<GreatWorkTypes> { using type = Definition::GreatWork; };
template<> struct RowFor<GreatWorkObjectTypes> { using type = Definition::GreatWorkObjectType; };
template<> struct RowFor<GreatWorkSlotTypes> { using type = Definition::GreatWorkSlotType; };
template<> struct RowFor<HappinessTypes> { using type = Definition::Happiness; };
template<> struct RowFor<HeroClassTypes> { using type = Definition::HeroClass; };
template<> struct RowFor<ImprovementTypes> { using type = Definition::Improvement; };
template<> struct RowFor<LeaderTypes> { using type = Definition::Leader; };
template<> struct RowFor<LoyaltyLevels> { using type = Definition::LoyaltyLevel; };
template<> struct RowFor<MapSizeTypes> { using type = Definition::Map; };
template<> struct RowFor<MinorCivBonusTypes> { using type = Definition::MinorCivBonus; };
template<> struct RowFor<MomentTypes> { using type = Definition::Moment; };
template<> struct RowFor<NamedDesertTypes> { using type = Definition::NamedDesert; };
template<> struct RowFor<NamedMountainTypes> { using type = Definition::NamedMountain; };
template<> struct RowFor<NamedRiverTypes> { using type = Definition::NamedRiver; };
template<> struct RowFor<NamedVolcanoTypes> { using type = Definition::NamedVolcano; };
template<> struct RowFor<AI::BehaviorTree::NODE_TYPE> { using type = Definition::NodeDefinition; };
template<> struct RowFor<AI::CitySiteConditions> { using type = Definition::PlotEvalCondition; };
template<> struct RowFor<PolicyTypes> { using type = Definition::Policy; };
template<> struct RowFor<ProjectTypes> { using type = Definition::Project; };
template<> struct RowFor<PseudoYieldTypes> { using type = Definition::PseudoYield; };
template<> struct RowFor<QuestTypes> { using type = Definition::Quest; };
template<> struct RowFor<RandomEventTypes> { using type = Definition::RandomEvent; };
template<> struct RowFor<RealismSettingTypes> { using type = Definition::RealismSetting; };
template<> struct RowFor<ReligionTypes> { using type = Definition::Religion; };
template<> struct RowFor<ResolutionTypes> { using type = Definition::Resolution; };
template<> struct RowFor<ResourceTypes> { using type = Definition::Resource; };
template<> struct RowFor<RouteTypes> { using type = Definition::Route; };
template<> struct RowFor<SecretSocietyTypes> { using type = Definition::SecretSociety; };
template<> struct RowFor<AI::CitySettlementPreferences> { using type = Definition::SettlementPreference; };
template<> struct RowFor<AI::AiTargetType> { using type = Definition::TargetType; };
template<> struct RowFor<TechTypes> { using type = Definition::Technology; };
template<> struct RowFor<TerrainTypes> { using type = Definition::Terrain; };
template<> struct RowFor<TerrainClassTypes> { using type = Definition::TerrainClass; };
template<> struct RowFor<TurnSegmentTypes> { using type = Definition::TurnSegment; };
template<> struct RowFor<UnitTypes> { using type = Definition::Unit; };
template<> struct RowFor<UnitAbilityTypes> { using type = Definition::UnitAbility; };
template<> struct RowFor<UnitCommandTypes> { using type = Definition::UnitCommand; };
template<> struct RowFor<UnitOperationTypes> { using type = Definition::UnitOperation; };
template<> struct RowFor<UnitPromotionTypes> { using type = Definition::UnitPromotion; };
template<> struct RowFor<UnitPromotionClassTypes> { using type = Definition::UnitPromotionClass; };
template<> struct RowFor<RockBandResultTypes> { using type = Definition::Unit_RockbandResult_XP2; };
template<> struct RowFor<VictoryTypes> { using type = Definition::Victory; };
template<> struct RowFor<WMDTypes> { using type = Definition::WMD; };
template<> struct RowFor<WarTypes> { using type = Definition::War; };
template<> struct RowFor<YieldTypes> { using type = Definition::Yield; };

template<class T>
using Catalog = Definition::DefinitionCollectionWithTypeIndex<typename RowFor<T>::type>;

// Linux XP2 template Types.GetTypeHashT
template<class Collection, class T> requires std::same_as<Collection, Catalog<T>>
[[nodiscard]] std::uint32_t GetTypeHashT(const Collection& definitions, T type) {
    const auto key = static_cast<std::uint32_t>(type);
    if (key < definitions.GetCount()) {
        const auto* row = definitions.At(key);
        return row ? row->GetTypeHash() : UINT32_MAX;
    }
    const HashID id(key);
    return c6::IsHash(id.ID) ? id.ID : UINT32_MAX;
}

// Linux XP2 template Types.GetTypeIndexT
template<class Collection, class T> requires std::same_as<Collection, Catalog<T>>
[[nodiscard]] T GetTypeIndexT(const Collection& definitions, T type) {
    const auto key = static_cast<std::uint32_t>(type);
    if (key < definitions.GetCount()) return type;
    const HashID id(key);
    if (c6::IsHash(id.ID)) {
        if (const auto* row = definitions.Find(id.ID))
            return static_cast<T>(row->GetCollectionIndex());
    }
    return static_cast<T>(-1);
}

namespace detail {
template<class T>
const auto* text_row(const Catalog<T>& definitions, T type) {
    const auto key = static_cast<std::uint32_t>(type);
    if (key < definitions.GetCount()) return definitions.At(key);
    const HashID id(key);
    return c6::IsHash(id.ID) ? definitions.Find(id.ID) : nullptr;
}
} // namespace detail

// Linux XP2 template Types.GetTypeNameT
template<class Collection, class T> requires std::same_as<Collection, Catalog<T>>
[[nodiscard]] const char* GetTypeNameT(const Collection& definitions, T type) {
    const auto* row = detail::text_row(definitions, type);
    return row ? row->GetTypeName() : "";
}

// Linux XP2 template Types.GetTypeDisplayNameT
template<class Collection, class T> requires std::same_as<Collection, Catalog<T>>
[[nodiscard]] const char* GetTypeDisplayNameT(const Collection& definitions, T type) {
    const auto* row = detail::text_row(definitions, type);
    return row ? row->GetName() : "";
}

// Linux XP2 template Types.GetTypeDisplayDescriptionT
template<class Collection, class T> requires std::same_as<Collection, Catalog<T>>
[[nodiscard]] const char* GetTypeDisplayDescriptionT(const Collection& definitions, T type) {
    const auto* row = detail::text_row(definitions, type);
    return row ? row->GetDescription() : "";
}

// Supply the result of Definitions::Get...Definitions() explicitly until
// the native global repository is available.
// Linux XP2 template Types.GetHash
template<class T>
[[nodiscard]] std::uint32_t GetHash(const Catalog<T>& definitions, T type) {
    return GetTypeHashT(definitions, type);
}

// Linux XP2 template Types.GetIndex
template<class T>
[[nodiscard]] T GetIndex(const Catalog<T>& definitions, T type) {
    return GetTypeIndexT(definitions, type);
}

// Linux XP2 template Types.GetName
template<class T>
[[nodiscard]] const char* GetName(const Catalog<T>& definitions, T type) {
    return GetTypeNameT(definitions, type);
}

// Linux XP2 template Types.GetHashT
template<class T>
[[nodiscard]] std::uint32_t GetHashT(const Catalog<T>& definitions, HashID id) {
    return GetHash(definitions, static_cast<T>(id.ID));
}

// Linux XP2 template Types.GetIndexT
template<class T>
[[nodiscard]] T GetIndexT(const Catalog<T>& definitions, HashID id) {
    return GetIndex(definitions, static_cast<T>(id.ID));
}

// Linux XP2 template Types.GetNameT
template<class T>
[[nodiscard]] const char* GetNameT(const Catalog<T>& definitions, HashID id) {
    return GetName(definitions, static_cast<T>(id.ID));
}

} // namespace GameCore::Types
