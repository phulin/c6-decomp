#pragma once

#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "Serialization/PlayerStream.hpp"

namespace c6::initialization {

// The four bonus tables are shared with Congress, envoy and route orders.
// PlayerRecords supplies the same Great Person modifier used by player effects.
struct CongressStream {
    congress::Player& council;
    influence::EnvoyPlayer& envoys;
    trade_operations::BonusFavor& routes;
    PlayerStream::Definitions minor_bonuses{}, resolutions{};

    Hash ResolutionHash(Hash index) const;
    Id ResolutionIndex(Hash key) const;
    void WriteResolutionHash(std::ostream&, Hash index) const;
    std::ostream& WriteResolution(std::ostream&, Id) const;
    std::istream& ReadResolution(std::istream&, Id&) const;
    std::ostream& WriteRefund(std::ostream&, const congress::Refund&) const;
    std::istream& ReadRefund(std::istream&, congress::Refund&) const;
    std::ostream& WriteRefunds(std::ostream&) const;
    void ReadRefunds(std::istream&) const;

    Id MinorBonusIndex(Hash key) const;
    bool WriteMinorBonuses(std::ostream&, std::span<const Id>) const;
    bool ReadMinorBonuses(std::istream&, std::vector<Id>&) const;
    bool ReadVersionedBonuses(std::istream&, std::vector<Id>&, Id version, Id since, Id fallback) const;
    std::ostream& WriteCongress(std::ostream&, const player_effects::Bonuses&) const;
    std::istream& ReadCongress(std::istream&, player_effects::Bonuses&) const;
};

struct InfluenceStream {
    influence::EnvoyPlayer& envoys;
    PlayerStream::Definitions yields{};
    std::function<void()> initialize_log{};

    std::ostream& WriteInfluence(std::ostream&) const;
    std::istream& ReadInfluence(std::istream&, std::optional<Id> expected_owner = {}) const;
};

} // namespace c6::initialization
