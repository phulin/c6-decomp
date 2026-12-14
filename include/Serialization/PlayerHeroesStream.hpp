#pragma once

#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/History/Stream.hpp"
#include "Serialization/PlayerStream.hpp"

namespace Simulation::Initialization {

struct PlayerHeroesStream {
    GameCore::Player::Heroes& player;
    History::Archive eras;
    std::span<const Hash> classes{}; // Type hashes in hero class definition order.

    [[nodiscard]] Id HashToIndex(Hash) const;
    [[nodiscard]] Hash IndexToHash(Id) const;
    void WriteIndexToHash(std::ostream&, Id) const;
    std::ostream& WriteClass(std::ostream&, Id) const;
    std::istream& ReadClass(std::istream&, Id&) const;
    bool WriteIndexHashArray(std::ostream&, const std::vector<bool>&) const;
    bool ReadIndexHashArray(std::istream&, std::vector<bool>&) const;
    std::ostream& WriteWeight(std::ostream&, const Heroes::Weight&) const;
    std::istream& ReadWeight(std::istream&, Heroes::Weight&) const;
    std::ostream& WriteClaim(std::ostream&, const GameCore::Player::HeroClaimData&) const;
    std::istream& ReadClaim(std::istream&, GameCore::Player::HeroClaimData&) const;
    std::ostream& WriteWeights(std::ostream&, const std::vector<Heroes::Weight>&) const;
    void ReadWeights(std::istream&, std::vector<Heroes::Weight>&) const;
    std::ostream& WriteClaims(std::ostream&, const std::vector<GameCore::Player::HeroClaimData>&) const;
    void ReadClaims(std::istream&, std::vector<GameCore::Player::HeroClaimData>&) const;
    std::ostream& WriteHeroes(std::ostream&) const;
    std::istream& ReadHeroes(std::istream&) const;
};

} // namespace Simulation::Initialization
