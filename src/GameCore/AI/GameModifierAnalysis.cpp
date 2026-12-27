#include "AutoVariableString.hpp"
#include "GameCore/AI/CollectionIndexData.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "Types/Vector.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/GameModifierAnalysis.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e7cc0
GameModifierAnalysis::GameModifierAnalysis()
    : Belief(static_cast<GameCore::BeliefTypes>(-1)),
      Building(static_cast<GameCore::BuildingTypes>(-1)),
      Count(0),
      CityId(),
      Civic(static_cast<GameCore::CivicTypes>(-1)),
      District(static_cast<GameCore::DistrictTypes>(-1)),
      Feature(static_cast<GameCore::FeatureTypes>(-1)),
      Governor(static_cast<GameCore::GovernorTypes>(-1)),
      Government(static_cast<GameCore::GovernmentTypes>(-1)),
      GovernmentSlot(static_cast<GameCore::GovernmentSlotTypes>(-1)),
      GreatWorkObject(static_cast<GameCore::GreatWorkObjectTypes>(-1)),
      Handicap(static_cast<GameCore::HandicapTypes>(-1)),
      Improvement(static_cast<GameCore::ImprovementTypes>(-1)),
      MinorCivType(static_cast<GameCore::MinorCivBonusTypes>(-1)),
      Opponent(static_cast<GameCore::PlayerTypes>(-1)),
      Policy(static_cast<GameCore::PolicyTypes>(-1)),
      Religion(static_cast<GameCore::ReligionTypes>(-1)),
      Resource(static_cast<GameCore::ResourceTypes>(-1)),
      Technology(static_cast<GameCore::TechTypes>(-1)),
      UnitOperation(static_cast<GameCore::UnitOperationTypes>(-1)),
      UnitPromotionClass(static_cast<GameCore::UnitPromotionClassTypes>(-1)),
      Unit1(static_cast<GameCore::UnitTypes>(-1)),
      Unit2(static_cast<GameCore::UnitTypes>(-1)),
      Yield(static_cast<GameCore::YieldTypes>(-1)),
      Project(static_cast<GameCore::ProjectTypes>(-1)),
      GreatPersonClass(static_cast<GameCore::GreatPersonClassTypes>(-1)),
      City(nullptr),
      DistrictInstance(nullptr),
      Player(nullptr),
      Plot(nullptr),
      Unit(nullptr),
      UnitList(),
      BestImprovement(false),
      StartTurn(0),
      TimeHorizon(1),
      DiscountRate(0.0f),
      ExpectedBonusValue(0),
      ExpectedTurnsToMeet(0),
      AnalysisDepth(0),
      CollectionIndex() {}

} // namespace GameCore::AI

// Linux XP2 RVA 0x20e4050
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GameModifierAnalysis & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("Modifier Analysis");
    return saveTo;
}
