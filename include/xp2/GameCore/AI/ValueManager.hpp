#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class ValueManager {
public:
    // XP2 declaration 0x21c2ee0
    // DWARF: static GameCore::FixedPoint Value(GameCore::BeliefTypes belief, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::BeliefTypes belief, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
private:
    // XP2 declaration 0x21c3030
    // DWARF: static GameCore::FixedPoint ModifierValue(GameCore::AI::GameModifierAnalysis & modInfo, const GameCore::AI::ValueManager::ModList & mods, GameCore::AI::AiMapChanges & changes);
    static GameCore::FixedPoint ModifierValue(GameCore::AI::GameModifierAnalysis & modInfo, const xp2::Type<"GameCore::AI::ValueManager::ModList"> & mods, GameCore::AI::AiMapChanges & changes);
public:
    // XP2 declaration 0x21c31b0
    static GameCore::FixedPoint Value(GameCore::BuildingTypes building, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21c4a50
    static GameCore::FixedPoint NormalizePseudoYields(GameCore::FixedPoint initial, GameCore::PseudoYieldTypes yield, const GameCore::Player::Instance * player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21c4bf0
    static GameCore::FixedPoint DiscountIncomeStream(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int time);
    // XP2 declaration 0x21c4f40
    static GameCore::FixedPoint AmenityValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    // XP2 declaration 0x21c53f0
    static GameCore::FixedPoint PowerValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int powerChange, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    // XP2 declaration 0x21c5840
    static GameCore::FixedPoint Value(GameCore::UnitTypes unit, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city);
    // XP2 declaration 0x21c6b00
    static GameCore::FixedPoint HousingModifierValue(const GameCore::AI::CityBuild & cityAi, const GameCore::City::Growth & cityGrowth, GameCore::FixedPoint discountRate, int currentPopulation, int housingIncrease, int startTurn, int endTurn);
    // XP2 declaration 0x21c7040
    static GameCore::FixedPoint CultureBombValue(GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
private:
    // XP2 declaration 0x21c71b0
    static GameCore::FixedPoint AdjacenciesWithChanges(const GameCore::PlotCoord & location, GameCore::AI::AiMapChanges & changes, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city);
public:
    // XP2 declaration 0x21c7290
    static GameCore::FixedPoint NetValue(GameCore::BuildingTypes building, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot);
private:
    // XP2 declaration 0x21c77d0
    static GameCore::FixedPoint HarvestFeatureValue(GameCore::FeatureTypes feature, GameCore::FixedPoint discountRate, const GameCore::Map::Plot::Instance * plot, int startTurn, int endTurn, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21c7c50
    static GameCore::FixedPoint HarvestResourceValue(GameCore::ResourceTypes resource, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player);
public:
    // XP2 declaration 0x21c7f90
    static GameCore::FixedPoint Value(GameCore::ImprovementTypes improvement, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21c8a90
    static GameCore::FixedPoint GainResourceValue(const GameCore::Player::Instance & player, GameCore::ResourceTypes resource, int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    // XP2 declaration 0x21c9530
    // DWARF: static GameCore::FixedPoint Value(GameCore::CivicTypes civic, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1, 0> > & policies, const Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1, 0> > & govts, const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & policyMods, const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & govtMods, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::CivicTypes civic, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const xp2::Type<"Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1, 0> >"> & policies, const xp2::Type<"Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1, 0> >"> & govts, const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & policyMods, const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & govtMods, const xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21ca0b0
    static GameCore::FixedPoint DiscountTimedIncomeStream(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int startTime, int endTime);
    // XP2 declaration 0x21ca190
    // DWARF: static GameCore::FixedPoint Value(GameCore::CommemorationTypes commemoration, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::CommemorationTypes commemoration, const GameCore::Player::Instance & player, const xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21ca260
    static GameCore::FixedPoint Value(GameCore::DistrictTypes district, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21cbfd0
    // DWARF: static GameCore::FixedPoint Value(GameCore::ProjectTypes project, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::ProjectTypes project, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21ccc80
    static GameCore::FixedPoint NetValue(GameCore::DistrictTypes district, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
    // XP2 declaration 0x21cd260
    static GameCore::FixedPoint DiscountFixedAmount(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int time);
    // XP2 declaration 0x21cd4b0
    static GameCore::FixedPoint Value(GameCore::EmergencyTypes emergencyType, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & owner, GameCore::PlayerTypes target, bool & ignoreFavored);
    // XP2 declaration 0x21ce800
    static GameCore::FixedPoint CityCaptureValue(const GameCore::Player::CityID & city, GameCore::FixedPoint discountRate, const GameCore::Player::Instance & player, bool ignoreDefenses, bool checkStartingPoint);
    // XP2 declaration 0x21cf190
    static GameCore::FixedPoint Value(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, bool ignoreCosts);
    // XP2 declaration 0x21cf260
    static GameCore::FixedPoint CityValue(const GameCore::AI::CityKnowledge & cityKnowledge, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21cf6a0
    // DWARF: static GameCore::FixedPoint Value(GameCore::GovernmentTypes government, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::GovernmentTypes government, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21cfab0
    // DWARF: static GameCore::FixedPoint Value(GameCore::GovernorTypes governor, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance * city, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::GovernorTypes governor, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance * city, const xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21d0010
    // DWARF: static GameCore::FixedPoint Value(GameCore::GovernorPromotionTypes govPromotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::GovernorPromotionTypes govPromotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21d0270
    static GameCore::FixedPoint NetValue(GameCore::ImprovementTypes improvement, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
private:
    // XP2 declaration 0x21d0a00
    static GameCore::UnitTypes GetCheapestBuilderForImprovement(GameCore::ImprovementTypes improvement, const GameCore::Player::Instance & player);
public:
    // XP2 declaration 0x21d0b10
    // DWARF: static GameCore::FixedPoint Value(GameCore::PolicyTypes policy, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::PolicyTypes policy, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21d0d00
    static GameCore::FixedPoint Value(GameCore::ResolutionTypes resolution, int option, GameCore::FixedPoint discount, int startTurn, int endTurn, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21d0ec0
    // DWARF: static GameCore::FixedPoint Value(GameCore::TechTypes tech, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::TechTypes tech, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21d2130
    // DWARF: static GameCore::FixedPoint Value(GameCore::UnitPromotionTypes promotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Unit::Instance & unit, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::UnitPromotionTypes promotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Unit::Instance & unit, const xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21d2470
    static GameCore::FixedPoint TradeRouteValue(const GameCore::Player::Instance * player, GameCore::FixedPoint discount, int startTurn, int endTurn, const int extraRoutes);
    // XP2 declaration 0x21d2640
    static GameCore::FixedPoint AllianceValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21d2860
    // DWARF: static GameCore::FixedPoint AllianceBenefits(GameCore::AllianceTypes alliance, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint AllianceBenefits(GameCore::AllianceTypes alliance, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, const xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21d2950
    static GameCore::FixedPoint WarValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21d3220
    static GameCore::FixedPoint WarCost(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21d3430
    static GameCore::FixedPoint WarmongerCost(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21d35e0
    // DWARF: static GameCore::FixedPoint InfluenceValue(int numTokens, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::Player::Instance & recipient, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint InfluenceValue(int numTokens, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::Player::Instance & recipient, const xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
private:
    // XP2 declaration 0x21d3720
    static GameCore::UnitTypes GetBuilderType();
public:
    // XP2 declaration 0x21d3750
    static GameCore::FixedPoint GetBestTradeRouteValue(const GameCore::Player::Instance * player);
    // XP2 declaration 0x21d3790
    static GameCore::FixedPoint LevyValue(const GameCore::Player::Instance & player, GameCore::PlayerTypes minorCiv, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
private:
    xp2::Type<"const GameCore::FixedPoint"> INVALID_PV;
};

} // namespace xp2::GameCore::AI
