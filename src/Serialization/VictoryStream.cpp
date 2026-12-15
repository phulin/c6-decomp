#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/Stream.hpp"

namespace Serialization {

// Linux XP2 RVA 0x2a31790
OStream& operator<<(OStream& stream, const GameCore::Game::VictoryManager& manager) {
    using Simulation::MessageStream::Write;
    using GameCore::Types::GetHash;
    using GameCore::Context::Globals;
    if (!Globals::GetContext() || !Globals::GetDefinitions())
        throw std::invalid_argument("missing victory definitions");
    auto& out = stream.bytes;
    Write(out, 3);
    Write(out, manager.winning_team_);
    Write(out, GetHash(manager.winning_victory_));
    if (manager.saved_.size() > UINT32_MAX) throw std::length_error("too many victory progress rows");
    Write(out, std::uint32_t(manager.saved_.size()));
    for (const auto& [team, victory, current, total] : manager.saved_) {
        Write(out, team);
        Write(out, GetHash(victory));
        Write(out, current);
        Write(out, total);
    }
    return stream;
}

// Linux XP2 RVA 0x2a31870
IStream& operator>>(IStream& stream, GameCore::Game::VictoryManager& manager) {
    using Simulation::MessageStream::Read;
    using GameCore::Types::GetIndex;
    using GameCore::Context::Globals;
    if (!Globals::GetContext() || !Globals::GetDefinitions())
        throw std::invalid_argument("missing victory definitions");
    auto& in = stream.bytes;
    int version;
    Read(in, version);
    if (version != 3) throw std::invalid_argument("unsupported victory manager version");
    Read(in, manager.winning_team_);
    std::uint32_t winner, count;
    Read(in, winner);
    manager.winning_victory_ = GetIndex(GameCore::VictoryTypes(winner));
    manager.saved_.clear();
    Read(in, count);
    for (std::uint32_t i = 0; i < count; ++i) {
        GameCore::TeamTypes team;
        std::uint32_t hash;
        int current, total;
        Read(in, team);
        Read(in, hash);
        Read(in, current);
        Read(in, total);
        // 0x2a319a6 reloads the winner at rsp+0xc despite reading the row hash at rsp+0x2c.
        manager.saved_.emplace_back(team, GetIndex(GameCore::VictoryTypes(winner)), current, total);
    }
    if (manager.winning_team_ != GameCore::TeamTypes{-1})
        manager.DetachVictories();
    return stream;
}

} // namespace Serialization
