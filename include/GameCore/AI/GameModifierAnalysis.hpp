#pragma once

#include "GameCore/AI/CollectionIndexData.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"

#include "XP2/Types.hpp"

namespace GameCore::AI {

class GameModifierAnalysis {
public:
    ~GameModifierAnalysis();
    GameCore::AI::GameModifierAnalysis & operator=(const GameCore::AI::GameModifierAnalysis &);
    GameModifierAnalysis(const GameCore::AI::GameModifierAnalysis &);
    GameModifierAnalysis();
    GameCore::AI::GameModifierAnalysis & operator=(GameCore::AI::GameModifierAnalysis &&);
    GameCore::BeliefTypes Belief{-1};  // 0x0
    GameCore::BuildingTypes Building{-1};  // 0x4
    int Count{};  // 0x8
    alignas(8) GameCore::Player::ComponentID CityId;  // 0x10
    GameCore::CivicTypes Civic{-1};  // 0x18
    GameCore::DistrictTypes District{-1};  // 0x1c
    GameCore::FeatureTypes Feature{-1};  // 0x20
    GameCore::GovernorTypes Governor{-1};  // 0x24
    GameCore::GovernmentTypes Government{-1};  // 0x28
    GameCore::GovernmentSlotTypes GovernmentSlot{-1};  // 0x2c
    GameCore::GreatWorkObjectTypes GreatWorkObject{-1};  // 0x30
    GameCore::HandicapTypes Handicap{-1};  // 0x34
    GameCore::ImprovementTypes Improvement{-1};  // 0x38
    GameCore::MinorCivBonusTypes MinorCivType{-1};  // 0x3c
    GameCore::PlayerTypes Opponent{-1};  // 0x40
    GameCore::PolicyTypes Policy{-1};  // 0x44
    GameCore::ReligionTypes Religion{-1};  // 0x48
    GameCore::ResourceTypes Resource{-1};  // 0x4c
    GameCore::TechTypes Technology{-1};  // 0x50
    GameCore::UnitOperationTypes UnitOperation{-1};  // 0x54
    GameCore::UnitPromotionClassTypes UnitPromotionClass{UnitPromotionClassTypes::NO_PROMOTION_CLASS};  // 0x58
    GameCore::UnitTypes Unit1{-1};  // 0x5c
    GameCore::UnitTypes Unit2{-1};  // 0x60
    GameCore::YieldTypes Yield{-1};  // 0x64
    GameCore::ProjectTypes Project{-1};  // 0x68
    GameCore::GreatPersonClassTypes GreatPersonClass{-1};  // 0x6c
    const GameCore::City::Instance * City{};  // 0x70
    const GameCore::District::Instance * DistrictInstance{};  // 0x78
    const GameCore::Player::Instance * Player{};  // 0x80
    const GameCore::Map::Plot::Instance * Plot{};  // 0x88
    const GameCore::Unit::Instance * Unit{};  // 0x90
    std::vector<unsigned> UnitList;  // 0x98
    bool BestImprovement{};  // 0xb0
    int StartTurn{};  // 0xb4
    int TimeHorizon{1};  // 0xb8
    float DiscountRate{};  // 0xbc
    int ExpectedBonusValue{};  // 0xc0
    int ExpectedTurnsToMeet{};  // 0xc4
    int AnalysisDepth{};  // 0xc8
    CollectionIndexData CollectionIndex;  // 0xcc
};

} // namespace GameCore::AI
