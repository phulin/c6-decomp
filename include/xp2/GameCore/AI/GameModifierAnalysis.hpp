#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class GameModifierAnalysis {
public:
    // XP2 declaration 0x1fccec0
    ~GameModifierAnalysis();
    // XP2 declaration 0x1fcd340
    GameCore::AI::GameModifierAnalysis & operator=(const GameCore::AI::GameModifierAnalysis &);
    // XP2 declaration 0x20dd370
    GameModifierAnalysis(const GameCore::AI::GameModifierAnalysis &);
    // XP2 declaration 0x20e7cc0
    GameModifierAnalysis();
    // XP2 declaration 0x26c0880
    GameCore::AI::GameModifierAnalysis & operator=(GameCore::AI::GameModifierAnalysis &&);
private:
    GameCore::BeliefTypes Belief;  // 0x0
    GameCore::BuildingTypes Building;  // 0x4
    int Count;  // 0x8
    xp2::Type<"GameCore::Player::ComponentID"> CityId;  // 0x10
    GameCore::CivicTypes Civic;  // 0x18
    GameCore::DistrictTypes District;  // 0x1c
    GameCore::FeatureTypes Feature;  // 0x20
    GameCore::GovernorTypes Governor;  // 0x24
    GameCore::GovernmentTypes Government;  // 0x28
    GameCore::GovernmentSlotTypes GovernmentSlot;  // 0x2c
    GameCore::GreatWorkObjectTypes GreatWorkObject;  // 0x30
    GameCore::HandicapTypes Handicap;  // 0x34
    GameCore::ImprovementTypes Improvement;  // 0x38
    GameCore::MinorCivBonusTypes MinorCivType;  // 0x3c
    GameCore::PlayerTypes Opponent;  // 0x40
    GameCore::PolicyTypes Policy;  // 0x44
    GameCore::ReligionTypes Religion;  // 0x48
    GameCore::ResourceTypes Resource;  // 0x4c
    GameCore::TechTypes Technology;  // 0x50
    GameCore::UnitOperationTypes UnitOperation;  // 0x54
    GameCore::UnitPromotionClassTypes UnitPromotionClass;  // 0x58
    GameCore::UnitTypes Unit1;  // 0x5c
    GameCore::UnitTypes Unit2;  // 0x60
    GameCore::YieldTypes Yield;  // 0x64
    GameCore::ProjectTypes Project;  // 0x68
    GameCore::GreatPersonClassTypes GreatPersonClass;  // 0x6c
    const GameCore::City::Instance * City;  // 0x70
    const GameCore::District::Instance * DistrictInstance;  // 0x78
    const GameCore::Player::Instance * Player;  // 0x80
    const GameCore::Map::Plot::Instance * Plot;  // 0x88
    const GameCore::Unit::Instance * Unit;  // 0x90
    xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> UnitList;  // 0x98
    bool BestImprovement;  // 0xb0
    int StartTurn;  // 0xb4
    int TimeHorizon;  // 0xb8
    float DiscountRate;  // 0xbc
    int ExpectedBonusValue;  // 0xc0
    int ExpectedTurnsToMeet;  // 0xc4
    int AnalysisDepth;  // 0xc8
    xp2::Type<"GameCore::AI::CollectionIndexData"> CollectionIndex;  // 0xcc
};

} // namespace xp2::GameCore::AI
