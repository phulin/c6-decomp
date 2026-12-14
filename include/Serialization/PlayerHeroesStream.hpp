#pragma once

#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/History/Stream.hpp"
#include "Serialization/PlayerStream.hpp"

namespace c6::initialization {

struct PlayerHeroesStream {
    heroes::Player& player;
    history::Archive eras;
    std::span<const Hash> classes{}; // Type hashes in hero class definition order.

    [[nodiscard]] Id HashToIndex(Hash) const;
    [[nodiscard]] Hash IndexToHash(Id) const;
    void WriteIndexToHash(std::ostream&, Id) const;
    std::ostream& WriteClass(std::ostream&, Id) const;
    std::istream& ReadClass(std::istream&, Id&) const;
    bool WriteIndexHashArray(std::ostream&, const std::vector<bool>&) const;
    bool ReadIndexHashArray(std::istream&, std::vector<bool>&) const;
    std::ostream& WriteWeight(std::ostream&, const heroes::Weight&) const;
    std::istream& ReadWeight(std::istream&, heroes::Weight&) const;
    std::ostream& WriteClaim(std::ostream&, const heroes::Claim&) const;
    std::istream& ReadClaim(std::istream&, heroes::Claim&) const;
    std::ostream& WriteWeights(std::ostream&, const std::vector<heroes::Weight>&) const;
    void ReadWeights(std::istream&, std::vector<heroes::Weight>&) const;
    std::ostream& WriteClaims(std::ostream&, const std::vector<heroes::Claim>&) const;
    void ReadClaims(std::istream&, std::vector<heroes::Claim>&) const;
    std::ostream& WriteHeroes(std::ostream&) const;
    std::istream& ReadHeroes(std::istream&) const;
};

} // namespace c6::initialization
