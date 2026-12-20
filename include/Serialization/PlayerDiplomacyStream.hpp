#pragma once

#include "Simulation/Diplomacy/PlayerRecords.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"

#include <iosfwd>

namespace Simulation::Initialization {

struct PlayerDiplomacyStream {
    using Hashes = std::span<const std::uint32_t>;
    using Ban = GameCore::Player::BannedDiploActionsSpecificCivilizations;
    using Causes = GameCore::Player::CasusBelliData;
    using Gossip = std::map<std::uint32_t, std::uint32_t>;
    using Promises = std::map<std::uint32_t, GameCore::Player::PromiseData>;
    using Incursions = std::map<std::uint32_t, std::vector<GameCore::Player::IncursionData>>;
    struct OldPromise {
        std::int32_t turn;
        bool refused, broken;
    };
    using OldPromises = std::map<std::uint32_t, OldPromise>;

    GameCore::Player::Diplomacy& player;
    Hashes yields, units, actions, visibility_sources;
    Hashes civics{}, technologies{}, civilizations{};
    struct LegacyDiscussions {
        Hashes types;
        std::array<std::vector<bool>, 64> by_player{};
    };
    LegacyDiscussions* legacy = nullptr; // Versions 40 and 41 only.

    std::ostream& WriteVisibility(std::ostream&, const GameCore::Player::DiploVisibilityAddition&) const;
    std::istream& ReadVisibility(std::istream&, GameCore::Player::DiploVisibilityAddition&) const;
    static std::ostream& WriteWeariness(std::ostream&, const GameCore::Player::CityWarWeariness&);
    static std::istream& ReadWeariness(std::istream&, GameCore::Player::CityWarWeariness&);
    static std::ostream& WriteOldPromise(std::ostream&, const OldPromise&);
    static std::istream& ReadOldPromise(std::istream&, OldPromise&);
    static std::ostream& WritePromise(std::ostream&, const GameCore::Player::PromiseData&);
    static std::istream& ReadPromise(std::istream&, GameCore::Player::PromiseData&);
    static std::ostream& WriteIncursion(std::ostream&, const GameCore::Player::IncursionData&);
    static std::istream& ReadIncursion(std::istream&, GameCore::Player::IncursionData&);
    static std::ostream& WriteCauses(std::ostream&, const Causes&);
    static std::istream& ReadCauses(std::istream&, Causes&);
    static std::ostream& WriteMessage(std::ostream&, const GameCore::Player::MessageData&);
    static std::istream& ReadMessage(std::istream&, GameCore::Player::MessageData&);
    std::ostream& WriteYield(std::ostream&, const GameCore::Player::DiplomaticYieldModifier&) const;
    std::istream& ReadYield(std::istream&, GameCore::Player::DiplomaticYieldModifier&) const;
    static std::ostream& WriteMovement(std::ostream&, const GameCore::Player::DiplomaticMovementModifier&);
    static std::istream& ReadMovement(std::istream&, GameCore::Player::DiplomaticMovementModifier&);
    static std::ostream& WriteCombat(std::ostream&, const GameCore::Player::DiplomaticCombatModifier&);
    static std::istream& ReadCombat(std::istream&, GameCore::Player::DiplomaticCombatModifier&);
    std::ostream& WriteOverride(std::ostream&, const GameCore::Player::DiploActionPrereqOverride&) const;
    std::istream& ReadOverride(std::istream&, GameCore::Player::DiploActionPrereqOverride&) const;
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

    static std::ostream& WriteTracker(std::ostream&, const GameCore::Player::DiplomaticModifierTracker&);
    static std::istream& ReadTracker(std::istream&, GameCore::Player::DiplomaticModifierTracker&);
    static std::ostream& WriteBlackboard(std::ostream&, const GameCore::Player::DiplomacyBlackboard&);
    static std::istream& ReadBlackboard(std::istream&, GameCore::Player::DiplomacyBlackboard&, GameCore::Random&);
    static void ClampVisibility(std::int32_t&);
    std::ostream& WriteDiplomacy(std::ostream&) const;
    std::istream& ReadDiplomacy(std::istream&) const;
};

} // namespace Simulation::Initialization
