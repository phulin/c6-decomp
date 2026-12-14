#pragma once

#include "c6/great_people/great_people.hpp"
#include "c6/initialization/player_stream.hpp"
#include "c6/religion/religion.hpp"

namespace c6::initialization {

// Scalar yields are ordinals even in the resource modifier record.
std::ostream& WriteYieldType(std::ostream&, Id);
std::istream& ReadYieldType(std::istream&, Id&);
std::ostream& WriteBeliefYieldType(std::ostream&, religion::BeliefYieldType);
std::istream& ReadBeliefYieldType(std::istream&, religion::BeliefYieldType&);

struct PlayerReligionStream {
    religion::PlayerReligion& player;
    world::Religion& world;
    ranged_operations::PlayerWalls& walls;
    const research::GameTechs& techs;
    city_operations::Types<ProductionKind::district> districts{};
    std::span<const Hash> beliefs{}, individuals{}, promotion_classes{};

    std::ostream& WriteBelief(std::ostream&, Id) const;
    std::istream& ReadBelief(std::istream&, Id&) const;
    std::ostream& WriteIndividual(std::ostream&, Id) const;
    std::istream& ReadIndividual(std::istream&, Id&) const;
    std::ostream& WriteBeliefYield(std::ostream&, const religion::BeliefYield&) const;
    std::istream& ReadBeliefYield(std::istream&, religion::BeliefYield&) const;
    static std::ostream& WriteWorshipModifier(std::ostream&, const WorshipModifier&);
    static std::istream& ReadWorshipModifier(std::istream&, WorshipModifier&);
    std::ostream& WriteReligion(std::ostream&) const;
    std::istream& ReadReligion(std::istream&) const;
};

struct GreatPeoplePointsStream {
    great_people::GreatPeoplePoints& points;
    great_people::Player& owner; // Resolve the saved player ID before Initialize.
    const plot_yield::Definitions& definitions;
    std::span<const Hash> classes{}, yields{};

    std::ostream& WriteClass(std::ostream&, Id) const;
    std::istream& ReadClass(std::istream&, Id&) const;
    std::ostream& WriteResourceModifier(std::ostream&, const plot_yield::ResourceModifier&) const;
    std::istream& ReadResourceModifier(std::istream&, plot_yield::ResourceModifier&) const;
    std::ostream& WriteBoost(std::ostream&, const great_people::GreatPersonEarnedBoost&) const;
    std::istream& ReadBoost(std::istream&, great_people::GreatPersonEarnedBoost&) const;
    std::ostream& WritePoints(std::ostream&) const;
    std::istream& ReadPoints(std::istream&) const;
};

} // namespace c6::initialization
