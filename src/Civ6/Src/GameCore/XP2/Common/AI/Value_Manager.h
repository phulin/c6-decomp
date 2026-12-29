#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { class CityBuild; }
namespace GameCore::AI { class CityKnowledge; }
namespace GameCore::AI { struct GameModifierAnalysis; }
namespace GameCore::AI { struct ModifierAnalyzer; }
namespace GameCore::City { class Growth; }
namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI {

class ValueManager {
    using ModList = ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >;
public:
    static const GameCore::FixedPoint INVALID_PV;
    // XP2 declaration 0x21c2ee0
    static GameCore::FixedPoint Value(GameCore::BeliefTypes belief, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    // XP2 declaration 0x21c31b0
    static GameCore::FixedPoint Value(GameCore::BuildingTypes building, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21c7290
    static GameCore::FixedPoint NetValue(GameCore::BuildingTypes building, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot);
    // XP2 declaration 0x21c9530
    static GameCore::FixedPoint Value(GameCore::CivicTypes civic, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ::Types::Vector<GameCore::PolicyTypes, ::Types::LinearAlloc::Default<1, 0> > & policies, const ::Types::Vector<GameCore::GovernmentTypes, ::Types::LinearAlloc::Default<1, 0> > & govts, const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & policyMods, const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & govtMods, const GameCore::AI::ValueManager::ModList * mods);
    // XP2 declaration 0x21ca190
    static GameCore::FixedPoint Value(GameCore::CommemorationTypes commemoration, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    // XP2 declaration 0x21ca260
    static GameCore::FixedPoint Value(GameCore::DistrictTypes district, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21ccc80
    static GameCore::FixedPoint NetValue(GameCore::DistrictTypes district, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
    // XP2 declaration 0x21cd4b0
    static GameCore::FixedPoint Value(GameCore::EmergencyTypes emergencyType, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & owner, GameCore::PlayerTypes target, bool & ignoreFavored);
    // XP2 declaration 0x21cf6a0
    static GameCore::FixedPoint Value(GameCore::GovernmentTypes government, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    // XP2 declaration 0x21cfab0
    static GameCore::FixedPoint Value(GameCore::GovernorTypes governor, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance * city, const GameCore::AI::ValueManager::ModList * mods);
    // XP2 declaration 0x21d0010
    static GameCore::FixedPoint Value(GameCore::GovernorPromotionTypes govPromotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    // XP2 declaration 0x21c7f90
    static GameCore::FixedPoint Value(GameCore::ImprovementTypes improvement, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21d0270
    static GameCore::FixedPoint NetValue(GameCore::ImprovementTypes improvement, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
    // XP2 declaration 0x21d0b10
    static GameCore::FixedPoint Value(GameCore::PolicyTypes policy, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    // XP2 declaration 0x21cbfd0
    static GameCore::FixedPoint Value(GameCore::ProjectTypes project, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::AI::ValueManager::ModList * mods);
    // XP2 declaration 0x21d0d00
    static GameCore::FixedPoint Value(GameCore::ResolutionTypes resolution, int option, GameCore::FixedPoint discount, int startTurn, int endTurn, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21d0ec0
    static GameCore::FixedPoint Value(GameCore::TechTypes tech, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    // XP2 declaration 0x21d2130
    static GameCore::FixedPoint Value(GameCore::UnitPromotionTypes promotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Unit::Instance & unit, const GameCore::AI::ValueManager::ModList * mods);
    // XP2 declaration 0x21c5840
    static GameCore::FixedPoint Value(GameCore::UnitTypes unit, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city);
    // XP2 declaration 0x21cf190
    static GameCore::FixedPoint Value(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, bool ignoreCosts);
    // XP2 declaration 0x21ce800
    static GameCore::FixedPoint CityCaptureValue(const GameCore::Player::CityID & city, GameCore::FixedPoint discountRate, const GameCore::Player::Instance & player, bool ignoreDefenses, bool checkStartingPoint);
    // XP2 declaration 0x21d35e0
    static GameCore::FixedPoint InfluenceValue(int numTokens, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::Player::Instance & recipient, const GameCore::AI::ValueManager::ModList * mods);
    // XP2 declaration 0x21c4a50
    static GameCore::FixedPoint NormalizePseudoYields(GameCore::FixedPoint initial, GameCore::PseudoYieldTypes yield, const GameCore::Player::Instance * player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21c4950
    static GameCore::FixedPoint NormalizeYields(GameCore::FixedPoint initial, GameCore::YieldTypes yield, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21cd260
    static GameCore::FixedPoint DiscountFixedAmount(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int time);
    // XP2 declaration 0x21c4bf0
    static GameCore::FixedPoint DiscountIncomeStream(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int time);
    // XP2 declaration 0x21ca0b0
    static GameCore::FixedPoint DiscountTimedIncomeStream(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int startTime, int endTime);
    // XP2 declaration 0x21c8a90
    static GameCore::FixedPoint GainResourceValue(const GameCore::Player::Instance & player, GameCore::ResourceTypes resource, int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    // XP2 declaration 0x21c6b00
    static GameCore::FixedPoint HousingModifierValue(const GameCore::AI::CityBuild & cityAi, const GameCore::City::Growth & cityGrowth, GameCore::FixedPoint discountRate, int currentPopulation, int housingIncrease, int startTurn, int endTurn);
    // XP2 declaration 0x21c4f40
    static GameCore::FixedPoint AmenityValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    // XP2 declaration 0x21c53f0
    static GameCore::FixedPoint PowerValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int powerChange, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    // XP2 declaration 0x21cf260
    static GameCore::FixedPoint CityValue(const GameCore::AI::CityKnowledge & cityKnowledge, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21c7040
    static GameCore::FixedPoint CultureBombValue(GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
    // XP2 declaration 0x21d3750
    static GameCore::FixedPoint GetBestTradeRouteValue(const GameCore::Player::Instance * player);
    // XP2 declaration 0x21d2470
    static GameCore::FixedPoint TradeRouteValue(const GameCore::Player::Instance * player, GameCore::FixedPoint discount, int startTurn, int endTurn, const int extraRoutes);
    // XP2 declaration 0x21d3790
    static GameCore::FixedPoint LevyValue(const GameCore::Player::Instance & player, GameCore::PlayerTypes minorCiv, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    // XP2 declaration 0x21d2640
    static GameCore::FixedPoint AllianceValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21d2860
    static GameCore::FixedPoint AllianceBenefits(GameCore::AllianceTypes alliance, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, const GameCore::AI::ValueManager::ModList * mods);
    // XP2 declaration 0x21d2950
    static GameCore::FixedPoint WarValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21d3220
    static GameCore::FixedPoint WarCost(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21d3430
    static GameCore::FixedPoint WarmongerCost(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
private:
    // XP2 declaration 0x21c77d0
    static GameCore::FixedPoint HarvestFeatureValue(GameCore::FeatureTypes feature, GameCore::FixedPoint discountRate, const GameCore::Map::Plot::Instance * plot, int startTurn, int endTurn, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21c7c50
    static GameCore::FixedPoint HarvestResourceValue(GameCore::ResourceTypes resource, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21c3030
    static GameCore::FixedPoint ModifierValue(GameCore::AI::GameModifierAnalysis & modInfo, const GameCore::AI::ValueManager::ModList & mods, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21d3720
    static GameCore::UnitTypes GetBuilderType();
    // XP2 declaration 0x21d0a00
    static GameCore::UnitTypes GetCheapestBuilderForImprovement(GameCore::ImprovementTypes improvement, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21c71b0
    static GameCore::FixedPoint AdjacenciesWithChanges(const GameCore::PlotCoord & location, GameCore::AI::AiMapChanges & changes, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city);
};

} // namespace GameCore::AI
