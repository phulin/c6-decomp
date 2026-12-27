#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/AI/CollectionIndexData.hpp"
#include "GameCore/BeliefTypes.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/GovernmentSlotTypes.hpp"
#include "GameCore/GovernmentTypes.hpp"
#include "GameCore/GovernorTypes.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/GreatWorkObjectTypes.hpp"
#include "GameCore/HandicapTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/MinorCivBonusTypes.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PolicyTypes.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameCore/UnitOperationTypes.hpp"
#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

struct GameModifierAnalysis {
    GameCore::BeliefTypes Belief;
    GameCore::BuildingTypes Building;
    int Count;
    GameCore::Player::ComponentID CityId;
    GameCore::CivicTypes Civic;
    GameCore::DistrictTypes District;
    GameCore::FeatureTypes Feature;
    GameCore::GovernorTypes Governor;
    GameCore::GovernmentTypes Government;
    GameCore::GovernmentSlotTypes GovernmentSlot;
    GameCore::GreatWorkObjectTypes GreatWorkObject;
    GameCore::HandicapTypes Handicap;
    GameCore::ImprovementTypes Improvement;
    GameCore::MinorCivBonusTypes MinorCivType;
    GameCore::PlayerTypes Opponent;
    GameCore::PolicyTypes Policy;
    GameCore::ReligionTypes Religion;
    GameCore::ResourceTypes Resource;
    GameCore::TechTypes Technology;
    GameCore::UnitOperationTypes UnitOperation;
    GameCore::UnitPromotionClassTypes UnitPromotionClass;
    GameCore::UnitTypes Unit1;
    GameCore::UnitTypes Unit2;
    GameCore::YieldTypes Yield;
    GameCore::ProjectTypes Project;
    GameCore::GreatPersonClassTypes GreatPersonClass;
    const GameCore::City::Instance * City;
    const GameCore::District::Instance * DistrictInstance;
    const GameCore::Player::Instance * Player;
    const GameCore::Map::Plot::Instance * Plot;
    const GameCore::Unit::Instance * Unit;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > UnitList;
    bool BestImprovement;
    int StartTurn;
    int TimeHorizon;
    float DiscountRate;
    int ExpectedBonusValue;
    int ExpectedTurnsToMeet;
    int AnalysisDepth;
    GameCore::AI::CollectionIndexData CollectionIndex;
    // XP2 declaration 0x20e7cc0
    GameModifierAnalysis();
};

} // namespace GameCore::AI
