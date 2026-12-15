#include "Serialization/PlayerQuestsStream.hpp"
#include "Serialization/PlayerID.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Quests/Manager.hpp"

#include <stdexcept>

namespace Simulation::Initialization {
using MessageStream::Read;
using MessageStream::Write;

// A stream can validate a nullable player slot before binding its owner.
GameCore::Player::Instance* PlayerQuestsStream::GetPlayer(Id id) const {
    return game.GameGetPlayer(id);
}

// Linux XP2 RVA 0x2b5cb40
std::ostream& PlayerQuestsStream::WriteQuests(std::ostream& out) const {
    Write(out, Id{1});
    const auto id = state.m_pPlayer.IsNULL()
        ? (state.influence ? state.influence->id : -1) : state.GetPlayer().GetID();
    return WritePlayerID(out, id);
}

// Linux XP2 RVA 0x2b5cbe0
std::istream& PlayerQuestsStream::ReadQuests(std::istream& in) const {
    Id version, id;
    Read(in, version);
    ReadPlayerID(in, id);
    if (id < 0 || id > Initializer::scratch_id || id != owner.id)
        throw std::invalid_argument("unresolved quest owner");
    auto* player = GetPlayer(id);
    if (!player || player->GetID() != id) throw std::invalid_argument("missing quest player");
    state.influence = &owner;
    state.Initialize(player);
    return in;
}

// Linux XP2 RVA 0x1feff10
std::ostream& PlayerImprovementsStream::WritePlots(std::ostream& out, std::span<const Id> plots) {
    if (plots.size() > UINT32_MAX) throw std::length_error("improvement list too large");
    Write(out, static_cast<Hash>(plots.size()));
    for (Id plot : plots) Write(out, plot);
    return out;
}

// Grow as values arrive, so an untrusted count cannot force a large reservation.
// Linux XP2 RVA 0x1fefe20
void PlayerImprovementsStream::ReadPlots(std::istream& in, GameCore::Player::Improvements::PlotList& plots) {
    plots.clear();
    Hash count;
    Read(in, count);
    for (; count; --count) Read(in, plots.emplace_back());
}

// Linux XP2 RVA 0x2b1cd70
std::ostream& PlayerImprovementsStream::WriteImprovements(std::ostream& out) const {
    Write(out, Id{1});
    WritePlots(out, state.Plots());
    return Write(out, state.ArraySize());
}

// Linux XP2 RVA 0x2b1cdc0
std::istream& PlayerImprovementsStream::ReadImprovements(std::istream& in) const {
    Id version;
    Read(in, version);
    ReadPlots(in, state.EditPlots());
    return Read(in, state.EditArraySize());
}

} // namespace Simulation::Initialization
