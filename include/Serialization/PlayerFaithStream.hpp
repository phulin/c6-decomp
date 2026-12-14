#pragma once

#include "GameCore/Game/GreatPeople.hpp"
#include "Serialization/PlayerStream.hpp"
#include "GameCore/Player/Religion.hpp"

namespace Simulation::Initialization {

// Scalar yields are ordinals even in the resource modifier record.
std::ostream& WriteYieldType(std::ostream&, Id);
std::istream& ReadYieldType(std::istream&, Id&);
std::ostream& WriteBeliefYieldType(std::ostream&, Simulation::Religion::BeliefYieldType);
std::istream& ReadBeliefYieldType(std::istream&, Simulation::Religion::BeliefYieldType&);

struct PlayerReligionStream {
    GameCore::Player::Religion& player;
    World::Religion& world;
    RangedOperations::PlayerWalls& walls;
    const GameCore::Game::Techs& techs;
    CityOperations::Types<ProductionKind::district> districts{};
    std::span<const Hash> beliefs{}, individuals{}, promotion_classes{};

    std::ostream& WriteBelief(std::ostream&, Id) const;
    std::istream& ReadBelief(std::istream&, Id&) const;
    std::ostream& WriteIndividual(std::ostream&, Id) const;
    std::istream& ReadIndividual(std::istream&, Id&) const;
    std::ostream& WriteBeliefYield(std::ostream&, const Simulation::Religion::BeliefYield&) const;
    std::istream& ReadBeliefYield(std::istream&, Simulation::Religion::BeliefYield&) const;
    static std::ostream& WriteWorshipModifier(std::ostream&, const WorshipModifier&);
    static std::istream& ReadWorshipModifier(std::istream&, WorshipModifier&);
    std::ostream& WriteReligion(std::ostream&) const;
    std::istream& ReadReligion(std::istream&) const;
};

struct GreatPeoplePointsStream {
    GameCore::Player::GreatPeoplePoints& points;
    GreatPeople::Player& owner; // Resolve the saved player ID before Initialize.
    const GameCore::AI::ValueManager& definitions;
    std::span<const Hash> classes{}, yields{};

    std::ostream& WriteClass(std::ostream&, Id) const;
    std::istream& ReadClass(std::istream&, Id&) const;
    std::ostream& WriteResourceModifier(std::ostream&, const PlotYield::ResourceModifier&) const;
    std::istream& ReadResourceModifier(std::istream&, PlotYield::ResourceModifier&) const;
    std::ostream& WriteBoost(std::ostream&, const GreatPeople::GreatPersonEarnedBoost&) const;
    std::istream& ReadBoost(std::istream&, GreatPeople::GreatPersonEarnedBoost&) const;
    std::ostream& WritePoints(std::ostream&) const;
    std::istream& ReadPoints(std::istream&) const;
};

} // namespace Simulation::Initialization
