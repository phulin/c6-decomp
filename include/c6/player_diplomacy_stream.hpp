#pragma once

#include "c6/diplomacy.hpp"
#include "c6/growth.hpp"

#include <iosfwd>

namespace c6::city_transfer { struct Diplomacy; }
namespace c6::tourism { struct Player; }

namespace c6::initialization {

// An initialized player's DiplomacyState provides the war rules, conversion
// and action bans, and the game RNG. City effects also live in other managers.
struct PlayerDiplomacyStream {
    using Hashes = std::span<const std::uint32_t>;
    using Ban = std::pair<std::int32_t, std::int32_t>;
    using Causes = std::array<bool, 9>;
    using Gossip = std::map<std::uint32_t, std::uint32_t>;
    using Promises = std::map<std::uint32_t, diplomacy::PromiseData>;
    using Incursions = std::map<std::uint32_t, std::vector<diplomacy::IncursionData>>;
    struct OldPromise {
        std::int32_t turn;
        bool refused, broken;
    };
    using OldPromises = std::map<std::uint32_t, OldPromise>;

    diplomacy::PlayerDiplomacy& player;
    city_transfer::Diplomacy& occupation;
    CityWarWeariness& weariness;
    tourism::Player& tourism;
    Hashes yields, units, actions, visibility_sources;
    Hashes civics{}, technologies{}, civilizations{};
    // The host owns the excluded block between culture and conversion.
    std::function<void(std::ostream&)> write_excluded{};
    std::function<void(std::istream&)> read_excluded{};
    struct LegacyDiscussions {
        Hashes types;
        std::array<std::vector<bool>, 64> by_player{};
    };
    LegacyDiscussions* legacy = nullptr; // Versions 40 and 41 only.

    std::ostream& WriteVisibility(std::ostream&, const diplomacy::VisibilityAddition&) const;
    std::istream& ReadVisibility(std::istream&, diplomacy::VisibilityAddition&) const;
    static std::ostream& WriteWeariness(std::ostream&, const CityWarWeariness::Entry&);
    static std::istream& ReadWeariness(std::istream&, CityWarWeariness::Entry&);
    static std::ostream& WriteOldPromise(std::ostream&, const OldPromise&);
    static std::istream& ReadOldPromise(std::istream&, OldPromise&);
    static std::ostream& WritePromise(std::ostream&, const diplomacy::PromiseData&);
    static std::istream& ReadPromise(std::istream&, diplomacy::PromiseData&);
    static std::ostream& WriteIncursion(std::ostream&, const diplomacy::IncursionData&);
    static std::istream& ReadIncursion(std::istream&, diplomacy::IncursionData&);
    static std::ostream& WriteCauses(std::ostream&, const Causes&);
    static std::istream& ReadCauses(std::istream&, Causes&);
    static std::ostream& WriteMessage(std::ostream&, const diplomacy::Message&);
    static std::istream& ReadMessage(std::istream&, diplomacy::Message&);
    std::ostream& WriteYield(std::ostream&, const diplomacy::DiplomaticYieldModifier&) const;
    std::istream& ReadYield(std::istream&, diplomacy::DiplomaticYieldModifier&) const;
    static std::ostream& WriteMovement(std::ostream&, const diplomacy::DiplomaticMovementModifier&);
    static std::istream& ReadMovement(std::istream&, diplomacy::DiplomaticMovementModifier&);
    static std::ostream& WriteCombat(std::ostream&, const diplomacy::DiplomaticCombatModifier&);
    static std::istream& ReadCombat(std::istream&, diplomacy::DiplomaticCombatModifier&);
    std::ostream& WriteOverride(std::ostream&, const diplomacy::DiploActionPrereqOverride&) const;
    std::istream& ReadOverride(std::istream&, diplomacy::DiploActionPrereqOverride&) const;
    std::ostream& WriteBan(std::ostream&, const Ban&) const;
    std::istream& ReadBan(std::istream&, Ban&) const;

    static std::ostream& WriteGossipPair(std::ostream&, const Gossip::value_type&);
    static std::istream& ReadGossipPair(std::istream&, std::pair<std::uint32_t, Gossip::mapped_type>&);
    static std::ostream& WriteGossip(std::ostream&, const Gossip&);
    static std::istream& ReadGossip(std::istream&, Gossip&);
    static std::ostream& WriteOldPromisePair(std::ostream&, const OldPromises::value_type&);
    static std::istream& ReadOldPromisePair(std::istream&, std::pair<std::uint32_t, OldPromise>&);
    static std::ostream& WriteOldPromises(std::ostream&, const OldPromises&);
    static std::istream& ReadOldPromises(std::istream&, OldPromises&);
    static std::ostream& WritePromisePair(std::ostream&, const Promises::value_type&);
    static std::istream& ReadPromisePair(std::istream&, std::pair<std::uint32_t, Promises::mapped_type>&);
    static std::ostream& WritePromises(std::ostream&, const Promises&);
    static std::istream& ReadPromises(std::istream&, Promises&);
    static std::ostream& WriteIncursionPair(std::ostream&, const Incursions::value_type&);
    static std::istream& ReadIncursionPair(std::istream&, std::pair<std::uint32_t, Incursions::mapped_type>&);
    static std::ostream& WriteIncursions(std::ostream&, const Incursions&);
    static std::istream& ReadIncursions(std::istream&, Incursions&);

    static std::ostream& WriteTracker(std::ostream&, const diplomacy::DiplomaticModifierTracker&);
    static std::istream& ReadTracker(std::istream&, diplomacy::DiplomaticModifierTracker&);
    static std::ostream& WriteBlackboard(std::ostream&, const diplomacy::DiplomacyBlackboard&);
    static std::istream& ReadBlackboard(std::istream&, diplomacy::DiplomacyBlackboard&, Random&);
    static void ClampVisibility(std::int32_t&);
    std::ostream& WriteDiplomacy(std::ostream&) const;
    std::istream& ReadDiplomacy(std::istream&) const;
};

} // namespace c6::initialization
