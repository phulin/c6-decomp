#pragma once

#include "GameCore/Player/Governors.hpp"

#include <iosfwd>

namespace Simulation::Initialization {

// Both adjacent records refer to the same live identity via state.player.
struct PlayerGovernorStream {
    using Hash = Governors::Hash;
    using Id = Governors::Int;
    using Instance = GameCore::Governor::Instance;
    using Grievance = std::pair<Id, Id>;

    GameCore::Player::Governors& state;

    std::ostream& WriteIdentity(std::ostream&) const;
    std::istream& ReadIdentity(std::istream&) const;
    Hash GovernorHash(Hash index) const;
    Id GovernorIndex(Hash key) const;
    void WriteIndexToHash(std::ostream&, Hash index) const;
    std::ostream& WriteType(std::ostream&, Id) const;
    std::istream& ReadType(std::istream&, Id&) const;
    void SkipTypes(std::istream&) const;
    Id PromotionIndex(Hash key) const;
    bool WritePromotions(std::ostream&, const Instance&) const;
    bool ReadPromotions(std::istream&, Instance&) const;
    bool ReadVersionedPromotions(std::istream&, Instance&, Id version, Id since, bool fallback) const;

    static std::ostream& WriteGrievance(std::ostream&, const Grievance&);
    static std::istream& ReadGrievance(std::istream&, Grievance&);
    static std::ostream& WriteGrievances(std::ostream&, const std::vector<Grievance>&);
    static void LoadGrievances(std::istream&, std::vector<Grievance>&);
    std::ostream& WriteInstance(std::ostream&, const Instance&) const;
    std::istream& ReadInstance(std::istream&, Instance&) const;
    std::ostream& WriteContainer(std::ostream&) const;
    std::istream& ReadContainer(std::istream&) const;
    std::ostream& WriteGovernors(std::ostream&) const;
    std::istream& ReadGovernors(std::istream&) const;
};

} // namespace Simulation::Initialization
