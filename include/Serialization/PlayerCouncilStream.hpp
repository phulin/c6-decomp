#pragma once

#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "Serialization/PlayerStream.hpp"

namespace Simulation::Initialization {

// The four bonus tables are shared with Congress, envoy and route orders.
// PlayerRecords supplies the same Great Person modifier used by player effects.
struct CongressStream {
    GameCore::Player::Congress& council;
    Influence::EnvoyPlayer& envoys;
    TradeOperations::BonusFavor& routes;
    PlayerStream::Definitions minor_bonuses{}, resolutions{};

    Hash ResolutionHash(Hash index) const;
    Id ResolutionIndex(Hash key) const;
    void WriteResolutionHash(std::ostream&, Hash index) const;
    std::ostream& WriteResolution(std::ostream&, Id) const;
    std::istream& ReadResolution(std::istream&, Id&) const;
    std::ostream& WriteRefund(std::ostream&, const Congress::Refund&) const;
    std::istream& ReadRefund(std::istream&, Congress::Refund&) const;
    std::ostream& WriteRefunds(std::ostream&) const;
    void ReadRefunds(std::istream&) const;

    Id MinorBonusIndex(Hash key) const;
    bool WriteMinorBonuses(std::ostream&, std::span<const Id>) const;
    bool ReadMinorBonuses(std::istream&, std::vector<Id>&) const;
    bool ReadVersionedBonuses(std::istream&, std::vector<Id>&, Id version, Id since, Id fallback) const;
    std::ostream& WriteCongress(std::ostream&, const PlayerEffects::Bonuses&) const;
    std::istream& ReadCongress(std::istream&, PlayerEffects::Bonuses&) const;
};

struct InfluenceStream {
    Influence::EnvoyPlayer& envoys;
    PlayerStream::Definitions yields{};
    std::function<void()> initialize_log{};

    std::ostream& WriteInfluence(std::ostream&) const;
    std::istream& ReadInfluence(std::istream&, std::optional<Id> expected_owner = {}) const;
};

} // namespace Simulation::Initialization
