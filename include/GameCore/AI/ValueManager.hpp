#pragma once

#include "FixedPointT.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "Simulation/PlotYield/Definitions.hpp"
#include "Simulation/PlotYield/YieldRows.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"
#include <optional>
#include <span>
#include <string_view>
#include <vector>

namespace GameCore::Definition {
class Terrain_YieldChange;
class Feature_YieldChange;
struct Resource_ValidFeature;
}
namespace Simulation { struct BuildingDefinition; }
namespace Simulation::Identity { struct Context; }

namespace GameCore::AI {

// All definition arrays and references retain native collection order.
struct ValueManager {
    using ModList = ::Types::Vector<ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0>>;

    Simulation::PlotYield::YieldTypes types;
    std::vector<Simulation::PlotYield::Yield> yields{};
    std::vector<GameCore::Definition::Terrain> terrains{};
    std::vector<Simulation::PlotYield::BaseYieldRow<GameCore::Definition::Terrain_YieldChange>> terrain_changes{};
    std::vector<GameCore::Definition::Feature> features{};
    std::vector<Simulation::PlotYield::BaseYieldRow<GameCore::Definition::Feature_YieldChange>> feature_changes{};
    std::vector<GameCore::Definition::Resource> resources{};
    std::vector<std::optional<Simulation::PlotYield::Condition>> conditions{};
    std::vector<Simulation::PlotYield::Improvement> improvements{};
    std::vector<Simulation::PlotYield::Adjacency> adjacency{};
    std::vector<Simulation::PlotYield::Exclusion> excluded{};
    std::vector<Simulation::PlotYield::District> districts{};
    std::vector<Simulation::PlotYield::Building> buildings{};
    std::vector<Simulation::PlotYield::DroughtRule> district_xp2{}, improvement_xp2{};
    std::vector<Simulation::PlotYield::Index> great_person_classes{};
    Simulation::PlotYield::Index terrain_class_count = 0;
    Simulation::PlotYield::Index city_food = 2, city_production = 1, drought_loss = 1;
    std::vector<const GameCore::Definition::Resource_ValidFeature*> resource_features{};

    [[nodiscard]] bool AreSameOrReplacement(Simulation::PlotYield::Index first, Simulation::PlotYield::Index second) const;
    [[nodiscard]] static FixedPointT<8> NormalizeYields(FixedPointT<8> initial, GameCore::YieldTypes yield,
        const GameCore::Player::Instance* player);
    [[nodiscard]] Simulation::PlotYield::Index NormalizeYields(Simulation::PlotYield::Index value_q8, Simulation::PlotYield::Index yield,
        std::optional<Simulation::PlotYield::Index> strategic_bonus_q8 = {}) const;

public:
    // XP2 declaration 0x21c2ee0
    static GameCore::FixedPoint Value(GameCore::BeliefTypes belief, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ModList * mods);
    static GameCore::FixedPoint ModifierValue(GameCore::AI::GameModifierAnalysis & modInfo, const ModList & mods, GameCore::AI::AiMapChanges & changes);
    static FixedPointT<8> Value(GameCore::BuildingTypes building, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot, GameCore::AI::AiMapChanges & changes);
    [[nodiscard]] static Simulation::PlotYield::Index PseudoYieldIndex(std::string_view name);
    [[nodiscard]] static FixedPointT<8> NormalizePseudoYields(FixedPointT<8> initial, GameCore::PseudoYieldTypes yield, const GameCore::Player::Instance* player, GameCore::PlayerTypes opponent);
    [[nodiscard]] static FixedPointT<8> DiscountIncomeStream(FixedPointT<8> initial, FixedPointT<8> discount, int time);
    static GameCore::FixedPoint AmenityValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    static GameCore::FixedPoint PowerValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int powerChange, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    static GameCore::FixedPoint Value(GameCore::UnitTypes unit, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city);
    static FixedPointT<8> HousingModifierValue(const GameCore::AI::CityBuild & cityAi, const GameCore::City::Growth & cityGrowth, FixedPointT<8> discountRate, int currentPopulation, int housingIncrease, int startTurn, int endTurn);
    static GameCore::FixedPoint CultureBombValue(GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
    static FixedPointT<8> AdjacenciesWithChanges(const GameCore::PlotCoord & location, GameCore::AI::AiMapChanges & changes, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city);
    static FixedPointT<8> NetValue(GameCore::BuildingTypes building, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot);
    static GameCore::FixedPoint HarvestFeatureValue(GameCore::FeatureTypes feature, GameCore::FixedPoint discountRate, const GameCore::Map::Plot::Instance * plot, int startTurn, int endTurn, const GameCore::Player::Instance & player);
    static GameCore::FixedPoint HarvestResourceValue(GameCore::ResourceTypes resource, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player);
    static FixedPointT<8> Value(GameCore::ImprovementTypes improvement, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes);
    [[nodiscard]] static GameCore::FixedPoint GainResourceValue(const GameCore::Player::Instance& player,
        GameCore::ResourceTypes resource, int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    static GameCore::FixedPoint Value(GameCore::CivicTypes civic, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ::Types::Vector<GameCore::PolicyTypes, ::Types::LinearAlloc::Default<1, 0>> & policies, const ::Types::Vector<GameCore::GovernmentTypes, ::Types::LinearAlloc::Default<1, 0>> & govts, const ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>> & policyMods, const ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>> & govtMods, const ModList * mods);
    [[nodiscard]] static FixedPointT<8> DiscountTimedIncomeStream(FixedPointT<8> initial, FixedPointT<8> discount, int startTime, int endTime);
    // XP2 declaration 0x21ca190
    static GameCore::FixedPoint Value(GameCore::CommemorationTypes commemoration, const GameCore::Player::Instance & player, const ModList * mods);
    static FixedPointT<8> Value(GameCore::DistrictTypes district, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes);
    static FixedPointT<8> Value(GameCore::ProjectTypes project, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const ModList * mods);
    static FixedPointT<8> NetValue(GameCore::DistrictTypes district, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
    [[nodiscard]] static FixedPointT<8> DiscountFixedAmount(FixedPointT<8> initial, FixedPointT<8> discount, int time);
    // XP2 declaration 0x21cd4b0
    static GameCore::FixedPoint Value(GameCore::EmergencyTypes emergencyType, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & owner, GameCore::PlayerTypes target, bool & ignoreFavored);
    static GameCore::FixedPoint CityCaptureValue(const GameCore::Player::CityID & city, GameCore::FixedPoint discountRate, const GameCore::Player::Instance & player, bool ignoreDefenses, bool checkStartingPoint);
    static GameCore::FixedPoint Value(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, bool ignoreCosts);
    static GameCore::FixedPoint CityValue(const GameCore::AI::CityKnowledge& cityKnowledge,
                                          const GameCore::Player::Instance* player);
    // Standalone observations can supply the same rules without an active map.
    FixedPointT<8> CityValue(const GameCore::AI::CityKnowledge& city, const GameCore::Player::Instance* player,
        std::span<const Simulation::BuildingDefinition> buildings, const Simulation::Identity::Context& identities) const;
    static GameCore::FixedPoint Value(GameCore::GovernmentTypes government, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ModList * mods);
    // XP2 declaration 0x21cfab0
    static GameCore::FixedPoint Value(GameCore::GovernorTypes governor, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance * city, const ModList * mods);
    // XP2 declaration 0x21d0010
    static GameCore::FixedPoint Value(GameCore::GovernorPromotionTypes govPromotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ModList * mods);
    static FixedPointT<8> NetValue(GameCore::ImprovementTypes improvement, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
    static GameCore::UnitTypes GetCheapestBuilderForImprovement(GameCore::ImprovementTypes improvement, const GameCore::Player::Instance & player);
    static GameCore::FixedPoint Value(GameCore::PolicyTypes policy, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ModList * mods);
    // XP2 declaration 0x21d0d00
    static GameCore::FixedPoint Value(GameCore::ResolutionTypes resolution, int option, GameCore::FixedPoint discount, int startTurn, int endTurn, const GameCore::Player::Instance & player);
    static GameCore::FixedPoint Value(GameCore::TechTypes tech, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ModList * mods);
    static GameCore::FixedPoint Value(GameCore::UnitPromotionTypes promotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Unit::Instance & unit, const ModList * mods);
    static GameCore::FixedPoint TradeRouteValue(const GameCore::Player::Instance * player, GameCore::FixedPoint discount, int startTurn, int endTurn, const int extraRoutes);
    static GameCore::FixedPoint AllianceValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    static GameCore::FixedPoint AllianceBenefits(GameCore::AllianceTypes alliance, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, const ModList * mods);
    static GameCore::FixedPoint WarValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    static GameCore::FixedPoint WarCost(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    static GameCore::FixedPoint WarmongerCost(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    static GameCore::FixedPoint InfluenceValue(int numTokens, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::Player::Instance & recipient, const ModList * mods);
    static GameCore::UnitTypes GetBuilderType();
    static GameCore::FixedPoint GetBestTradeRouteValue(const GameCore::Player::Instance * player);
    static GameCore::FixedPoint LevyValue(const GameCore::Player::Instance & player, GameCore::PlayerTypes minorCiv, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
};

} // namespace GameCore::AI
