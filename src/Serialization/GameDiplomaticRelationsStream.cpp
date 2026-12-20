#include "GameCore/Player/Diplomacy.hpp"
#include "Serialization/TypeHelpers.hpp"
#include "Serialization/GameDiplomaticRelationsStream.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/War.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Techs.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/PlayerID.hpp"
#include "Serialization/StringStream.hpp"

namespace Serialization {
namespace {
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;
using Simulation::Initialization::ReadPlayerID;
using Simulation::Initialization::WritePlayerID;
namespace defs = GameCore::Definitions;
using Relations = GameCore::Game::DiplomaticRelations;
constexpr int version = 16;

void checkVersion(std::istream& in) {
    int saved;
    Read(in, saved);
    if (saved != version) throw std::runtime_error("unsupported DiplomaticRelations version");
}

void requireDefinitions() {
    using Globals = GameCore::Context::Globals;
    if (!Globals::GetContext() || !Globals::GetDefinitions())
        throw std::logic_error("missing diplomacy definitions");
}

std::uint32_t warHash(std::uint32_t value) {
    requireDefinitions();
    return ValidateHash(value, defs::GetWarDefinitions());
}

bool readBool(std::istream& in) {
    std::uint8_t value;
    Read(in, value);
    if (value > 1) throw std::runtime_error("invalid diplomatic flag");
    return value != 0;
}

std::uint32_t pairCount(int players) {
    if (players < 0 || players > 64) throw std::runtime_error("invalid diplomatic player count");
    return players * (players - 1) / 2;
}

void restorePlayerViews(const Relations& game) {
    // Player.Diplomacy does not serialize these views. Refresh them without
    // invoking setters, which would stamp turns, alter pacts and send signals.
    for (int a = 0; a < game.player_count; ++a) {
        auto* player = game.players[a];
        if (!player) continue;
        for (int b = 0; b < game.player_count; ++b) {
            if (a == b) continue;
            player->met[b] = game.HasMet(a, b);
            player->at_war[b] = game.IsAtWar(a, b);
            player->allied[b] = game.IsAllied(a, b);
        }
    }
}
} // namespace

// Linux XP2 RVA 0x2d50360
OStream& operator<<(OStream& out, const GameCore::WarTypes& value) {
    Write(out.bytes, warHash(std::uint32_t(value)));
    return out;
}

// Linux XP2 RVA 0x2d503a0
IStream& operator>>(IStream& in, GameCore::WarTypes& value) {
    std::uint32_t hash;
    Read(in.bytes, hash);
    value = GameCore::WarTypes(warHash(hash));
    return in;
}

// Linux XP2 RVA 0x29806c0
OStream& operator<<(OStream& out, const GameCore::Game::GrievanceLogItem& row) {
    Write(out.bytes, version);
    WritePlayerID(out.bytes, row.player);
    WritePlayerID(out.bytes, row.other);
    Write(out.bytes, row.amount);
    Write(out.bytes, row.turn);
    Simulation::MessageStream::WriteString(out.bytes, row.reason.c_str());
    Simulation::MessageStream::WriteString(out.bytes, row.detail.c_str());
    return out;
}

// Linux XP2 RVA 0x2980730
IStream& operator>>(IStream& in, GameCore::Game::GrievanceLogItem& row) {
    checkVersion(in.bytes);
    ReadPlayerID(in.bytes, row.player);
    ReadPlayerID(in.bytes, row.other);
    Read(in.bytes, row.amount);
    Read(in.bytes, row.turn);
    row.reason.Empty();
    row.detail.Empty();
    std::string key;
    Simulation::MessageStream::ReadString(in.bytes, key);
    row.reason.Assign(key.data(), key.size());
    Simulation::MessageStream::ReadString(in.bytes, key);
    row.detail.Assign(key.data(), key.size());
    return in;
}

// Linux XP2 RVA 0x29807b0
OStream& operator<<(OStream& out, const GameCore::Game::DiplomaticRelations& game) {
    requireDefinitions();
    const auto count = pairCount(game.player_count);
    if (game.pairs.size() != count || game.friendships.size() != count || game.tensions.size() != count ||
        game.permanent.size() != count || game.war_types.size() != count || game.alliance_types.size() != count)
        throw std::logic_error("inconsistent diplomatic tables");
    auto& bytes = out.bytes;
    Write(bytes, version);
    Write(bytes, game.player_count);
    auto vector = [&](auto emit) {
        Write(bytes, count);
        for (std::uint32_t i = 0; i < count; ++i) {
            const int stamp = emit(game.pairs[i], i);
            Write(bytes, stamp);
        }
    };
    vector([&](auto& p, auto) { Write(bytes, p.met); return p.met_turn; });
    vector([&](auto&, auto i) {
        Write(bytes, game.friendships[i].value.value());
        return game.friendships[i].game_turn;
    });
    vector([&](auto& p, auto i) { Write(bytes, game.permanent[i]); return p.permanent_turn; });
    vector([&](auto& p, auto) { Write(bytes, p.defensive_pact); return p.pact_turn; });
    vector([&](auto& p, auto) {
        WriteIndexToHash(bytes, p.research_tech, defs::GetTechnologyDefinitions());
        return p.research_turn;
    });
    vector([&](auto& p, auto i) { out << GameCore::WarTypes(game.war_types[i]); return p.war_turn; });
    vector([&](auto& p, auto) { WritePlayerID(bytes, p.aggressor); return p.aggressor_turn; });
    vector([&](auto& p, auto) { WritePlayerID(bytes, p.joint_target); return p.joint_turn; });
    Write(bytes, game.allies_share_vis_flag);
    vector([&](auto& p, auto i) {
        WriteIndexToHash(bytes, game.alliance_types[i], defs::GetAllianceDefinitions());
        return p.game_turn;
    });
    vector([&](auto& p, auto) { Write(bytes, p.shares_suzerain); return p.shared_turn; });
    vector([&](auto& p, auto) {
        WriteIndexToHash(bytes, p.modifier_type, defs::GetAllianceDefinitions());
        return p.modifier_amount;
    });
    vector([&](auto& p, auto) { Write(bytes, p.grievance); return p.grievance_turn; });
    vector([&](auto& p, auto) { WritePlayerID(bytes, p.holder); return p.holder_turn; });
    vector([&](auto&, auto i) {
        Write(bytes, game.tensions[i].value.value());
        return game.tensions[i].game_turn;
    });
    if (game.grievance_log.size() > INT32_MAX) throw std::length_error("oversize grievance log");
    Write(bytes, std::uint32_t(game.grievance_log.size()));
    for (const auto& row : game.grievance_log) out << row;
    return out;
}

// Linux XP2 RVA 0x29808e0
IStream& operator>>(IStream& in, GameCore::Game::DiplomaticRelations& game) {
    game.Reset();
    auto& bytes = in.bytes;
    checkVersion(bytes);
    int slots;
    Read(bytes, slots);
    const auto count = pairCount(slots);
    requireDefinitions();
    // Stage only until all fourteen vector shapes and the final log are
    // known. Keep the live component, its bound players and listeners.
    Relations saved(slots);
    // Linux XP2 RVA 0x2980e80
    auto pairIndex = [count = int(count)](int a, int b) {
        const auto [low, high] = std::minmax(a, b);
        return count - high * (high + 1) / 2 + low;
    };
    auto vector = [&](auto load) {
        std::uint32_t size;
        Read(bytes, size);
        if (size != count) throw std::runtime_error("invalid diplomatic pair count");
        // The wire visits the longest row first.
        for (int high = slots - 1; high > 0; --high) {
            for (int low = 0; low < high; ++low) {
                const int i = pairIndex(low, high);
                load(saved.pairs[i], i);
            }
        }
    };
    auto player = [&](int& id) {
        ReadPlayerID(bytes, id);
        if (id < -1 || id >= slots) throw std::runtime_error("invalid diplomatic player");
    };
    vector([&](auto& p, auto) { p.met = readBool(bytes); Read(bytes, p.met_turn); });
    vector([&](auto&, auto i) {
        saved.friendships[i].value = readBool(bytes);
        Read(bytes, saved.friendships[i].game_turn);
    });
    vector([&](auto& p, auto i) { saved.permanent[i] = readBool(bytes); Read(bytes, p.permanent_turn); });
    vector([&](auto& p, auto) { p.defensive_pact = readBool(bytes); Read(bytes, p.pact_turn); });
    vector([&](auto& p, auto) {
        p.research_tech = ReadHashToIndex(bytes, defs::GetTechnologyDefinitions());
        Read(bytes, p.research_turn);
    });
    vector([&](auto& p, auto i) {
        GameCore::WarTypes type;
        in >> type;
        saved.war_types[i] = int(type);
        Read(bytes, p.war_turn);
    });
    vector([&](auto& p, auto) { player(p.aggressor); Read(bytes, p.aggressor_turn); });
    vector([&](auto& p, auto) { player(p.joint_target); Read(bytes, p.joint_turn); });
    saved.allies_share_vis_flag = readBool(bytes);
    vector([&](auto& p, auto i) {
        saved.alliance_types[i] = ReadHashToIndex(bytes, defs::GetAllianceDefinitions());
        Read(bytes, p.game_turn);
    });
    vector([&](auto& p, auto) { p.shares_suzerain = readBool(bytes); Read(bytes, p.shared_turn); });
    vector([&](auto& p, auto) {
        p.modifier_type = ReadHashToIndex(bytes, defs::GetAllianceDefinitions());
        Read(bytes, p.modifier_amount);
    });
    vector([&](auto& p, auto) { Read(bytes, p.grievance); Read(bytes, p.grievance_turn); });
    vector([&](auto& p, auto) { player(p.holder); Read(bytes, p.holder_turn); });
    vector([&](auto&, auto i) {
        int tension;
        Read(bytes, tension);
        saved.tensions[i].value = tension;
        Read(bytes, saved.tensions[i].game_turn);
    });
    std::uint32_t entries;
    Read(bytes, entries);
    if (entries > INT32_MAX) throw std::runtime_error("invalid grievance log count");
    for (; entries; --entries) in >> saved.grievance_log.emplace_back();

    game.player_count = slots;
    game.allies_share_vis_flag = saved.allies_share_vis_flag;
    game.pairs.swap(saved.pairs);
    game.friendships.swap(saved.friendships);
    game.permanent.swap(saved.permanent);
    game.war_types.swap(saved.war_types);
    game.alliance_types.swap(saved.alliance_types);
    game.tensions.swap(saved.tensions);
    game.grievance_log.swap(saved.grievance_log);
    restorePlayerViews(game);
    return in;
}
} // namespace Serialization
