#include "Serialization/GameHeroesSocietiesStream.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "Serialization/Array.hpp"
#include "Serialization/PlayerID.hpp"

#include <stdexcept>

namespace Serialization {
using GameCore::Game::HeroesManager;
using GameCore::Game::SecretSociety;
using GameCore::Game::SecretSocietyManager;

namespace {
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;

constexpr int heroes_version = 3, society_version = 1;

void version(std::istream& in, int expected) {
    int saved;
    Read(in, saved);
    if (saved != expected) throw std::runtime_error("unsupported Heroes or Secret Society version");
}

bool have_definitions() {
    return GameCore::Context::Globals::GetContext() && GameCore::Context::Globals::GetDefinitions();
}

const GameCore::Definition::HeroClassCollection& hero_classes(const HeroesManager& manager) {
    static const GameCore::Definition::HeroClassCollection empty;
    const auto& rows = have_definitions() ? GameCore::Definitions::GetHeroClassDefinitions() : empty;
    if (rows.GetCount() != manager.claimants.size() || rows.GetCount() != manager.valid.size())
        throw std::logic_error("hero class definitions and manager arrays differ in size");
    for (std::uint32_t i = 0; i < rows.GetCount(); ++i)
        if (rows.At(i)->GetCollectionIndex() != i)
            throw std::logic_error("invalid hero class collection index");
    return rows;
}

void require_society_types() {
    if (!have_definitions()) throw std::logic_error("missing Secret Society definitions");
}

void write_count(std::ostream& out, std::size_t size) {
    if (size > INT32_MAX) throw std::length_error("too many Secret Society entries");
    Write(out, std::uint32_t(size));
}

std::uint32_t read_count(std::istream& in) {
    std::uint32_t size;
    Read(in, size);
    if (size > INT32_MAX) throw std::runtime_error("invalid Secret Society entry count");
    return size;
}

void write_players(std::ostream& out, const eastl::vector<GameCore::PlayerTypes>& players) {
    write_count(out, players.size());
    for (auto player : players) Simulation::Initialization::WritePlayerID(out, int(player));
}

void read_players(std::istream& in, eastl::vector<GameCore::PlayerTypes>& players) {
    players.clear();
    for (auto count = read_count(in); count; --count) {
        auto& slot = players.emplace_back();
        int player;
        Simulation::Initialization::ReadPlayerID(in, player);
        slot = GameCore::PlayerTypes(player);
    }
}
} // namespace

// Linux XP2 RVA 0x2654a30
OStream& operator<<(OStream& out, const HeroesManager& manager) {
    Write(out.bytes, heroes_version);
    const auto& rows = hero_classes(manager);
    WriteIndexHashArray(out.bytes, manager.claimants.data(), rows);
    WriteIndexHashArray(out.bytes, manager.valid.data(), rows);
    return out;
}

// Linux XP2 RVA 0x2654aa0
IStream& operator>>(IStream& in, HeroesManager& manager) {
    version(in.bytes, heroes_version);
    const auto& rows = hero_classes(manager);
    ReadIndexHashArrayVersioned(in.bytes, manager.claimants.data(), rows, heroes_version, 2, -1);
    ReadIndexHashArrayVersioned(in.bytes, manager.valid.data(), rows, heroes_version, 3, true,
        [](std::istream& input, bool& value) {
            std::uint8_t flag;
            Read(input, flag);
            if (flag > 1) throw std::runtime_error("invalid hero validity flag");
            value = flag != 0;
        });
    return in;
}

// Linux XP2 RVA 0x2dcbba0
OStream& operator<<(OStream& out, const SecretSociety& row) {
    Write(out.bytes, society_version);
    require_society_types();
    out << row.type;
    Write(out.bytes, row.level);
    Write(out.bytes, row.turn);
    Write(out.bytes, row.location);
    write_players(out.bytes, row.members);
    write_players(out.bytes, row.aware);
    return out;
}

// Linux XP2 RVA 0x2dcbc10
IStream& operator>>(IStream& in, SecretSociety& row) {
    version(in.bytes, society_version);
    require_society_types();
    in >> row.type;
    Read(in.bytes, row.level);
    Read(in.bytes, row.turn);
    Read(in.bytes, row.location);
    read_players(in.bytes, row.members);
    read_players(in.bytes, row.aware);
    return in;
}

// Linux XP2 RVA 0x2dcbc80
OStream& operator<<(OStream& out, const SecretSocietyManager& manager) {
    Write(out.bytes, society_version);
    write_count(out.bytes, manager.societies.size());
    for (const auto& row : manager.societies) out << row;
    return out;
}

// Linux XP2 RVA 0x2dcbcc0
IStream& operator>>(IStream& in, SecretSocietyManager& manager) {
    version(in.bytes, society_version);
    manager.societies.clear();
    // Grow with the payload instead of reserving an unchecked wire count.
    for (auto count = read_count(in.bytes); count; --count) in >> manager.societies.emplace_back();
    return in;
}

} // namespace Serialization
