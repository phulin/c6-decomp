#include "Serialization/PlayerHeroesStream.hpp"

#include "Serialization/MessageStream.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Initialization {
namespace {
using MessageStream::Read;
using MessageStream::Write;
constexpr Id current_version = 6;

void write_count(std::ostream& out, std::size_t count) {
    if (count > UINT32_MAX) throw std::length_error("heroes sequence too large");
    Write(out, Hash(count));
}

Hash read_count(std::istream& in) {
    Hash count;
    Read(in, count);
    return count;
}
} // namespace

// Linux XP2 RVA 0x265b700
Id PlayerHeroesStream::HashToIndex(Hash key) const {
    if (key < classes.size()) return Id(key);
    const auto it = std::ranges::find(classes, key);
    return it == classes.end() ? -1 : Id(it - classes.begin());
}

// Linux XP2 RVA 0x2d51b40
Hash PlayerHeroesStream::IndexToHash(Id hero) const {
    if (Hash(hero) < classes.size()) return classes[hero];
    return HashToIndex(Hash(hero)) < 0 ? none : Hash(hero);
}

// Linux XP2 RVA 0x2d514a0
void PlayerHeroesStream::WriteIndexToHash(std::ostream& out, Id hero) const {
    Write(out, IndexToHash(hero));
}

// Linux XP2 RVA 0x2d4fa40
std::ostream& PlayerHeroesStream::WriteClass(std::ostream& out, Id hero) const {
    WriteIndexToHash(out, hero);
    return out;
}

// Linux XP2 RVA 0x2d4fa70
std::istream& PlayerHeroesStream::ReadClass(std::istream& in, Id& hero) const {
    Hash key;
    Read(in, key);
    hero = HashToIndex(key);
    return in;
}

// Linux XP2 RVA 0x265a200
bool PlayerHeroesStream::WriteIndexHashArray(std::ostream& out, const std::vector<bool>& flags) const {
    if (classes.size() != flags.size()) throw std::invalid_argument("hero class count mismatch");
    write_count(out, classes.size());
    for (std::size_t i = 0; i < classes.size(); ++i) {
        Write(out, classes[i]);
        Write(out, flags[i]);
    }
    return true;
}

// Linux XP2 RVA 0x265b900
bool PlayerHeroesStream::ReadIndexHashArray(std::istream& in, std::vector<bool>& flags) const {
    if (classes.size() != flags.size()) throw std::invalid_argument("hero class count mismatch");
    for (auto n = read_count(in); n; --n) {
        Id hero;
        ReadClass(in, hero);
        bool value;
        Read(in, value);
        if (hero >= 0) flags[hero] = value;
    }
    return true;
}

// Linux XP2 RVA 0x269b4c0
std::ostream& PlayerHeroesStream::WriteWeight(std::ostream& out, const Heroes::Weight& row) const {
    Write(out, current_version);
    WriteClass(out, row.hero);
    return Write(out, row.weight);
}

// Linux XP2 RVA 0x269b500
std::istream& PlayerHeroesStream::ReadWeight(std::istream& in, Heroes::Weight& row) const {
    Id version;
    Read(in, version);
    ReadClass(in, row.hero);
    return Read(in, row.weight);
}

// Linux XP2 RVA 0x269b540
std::ostream& PlayerHeroesStream::WriteClaim(std::ostream& out, const GameCore::Player::HeroClaimData& row) const {
    Write(out, current_version);
    WriteClass(out, row.hero);
    eras.WriteEra(out, row.era);
    Write(out, row.turn);
    return eras.WriteEra(out, row.last_era);
}

// Linux XP2 RVA 0x269b5a0
std::istream& PlayerHeroesStream::ReadClaim(std::istream& in, GameCore::Player::HeroClaimData& row) const {
    Id version;
    Read(in, version);
    ReadClass(in, row.hero);
    eras.ReadEra(in, row.era);
    Read(in, row.turn);
    if (version >= 6) eras.ReadEra(in, row.last_era);
    return in;
}

// Linux XP2 RVA 0x26a2af0
std::ostream& PlayerHeroesStream::WriteWeights(std::ostream& out, const std::vector<Heroes::Weight>& rows) const {
    write_count(out, rows.size());
    for (const auto& row : rows) WriteWeight(out, row);
    return out;
}

// Linux XP2 RVA 0x269f2d0
void PlayerHeroesStream::ReadWeights(std::istream& in, std::vector<Heroes::Weight>& rows) const {
    rows.clear();
    for (auto n = read_count(in); n; --n) ReadWeight(in, rows.emplace_back());
}

// Linux XP2 RVA 0x26a39e0
std::ostream& PlayerHeroesStream::WriteClaims(std::ostream& out, const std::vector<GameCore::Player::HeroClaimData>& rows) const {
    write_count(out, rows.size());
    for (const auto& row : rows) WriteClaim(out, row);
    return out;
}

// Linux XP2 RVA 0x269fa60
void PlayerHeroesStream::ReadClaims(std::istream& in, std::vector<GameCore::Player::HeroClaimData>& rows) const {
    rows.clear();
    for (auto n = read_count(in); n; --n) ReadClaim(in, rows.emplace_back());
}

// Linux XP2 RVA 0x269b310
std::ostream& PlayerHeroesStream::WriteHeroes(std::ostream& out) const {
    Write(out, current_version);
    WriteIndexHashArray(out, player.discovered);
    Write(out, player.hut_chance);
    for (const auto* counts : {&player.influence_chance, &player.suzerain_count}) {
        write_count(out, counts->size());
        for (Id value : *counts) Write(out, value);
    }
    WriteWeights(out, player.order);
    return WriteClaims(out, player.claims);
}

// Linux XP2 RVA 0x269b3a0
std::istream& PlayerHeroesStream::ReadHeroes(std::istream& in) const {
    Id version;
    Read(in, version);
    ReadIndexHashArray(in, player.discovered);
    Read(in, player.hut_chance);
    // Every omitted vector has itself as the fallback, including nonempty prior state.
    auto read_counts = [&](std::vector<Id>& counts) {
        counts.clear();
        for (auto n = read_count(in); n; --n) Read(in, counts.emplace_back());
    };
    if (version >= 2) read_counts(player.influence_chance);
    if (version >= 4) read_counts(player.suzerain_count);
    if (version >= 3) ReadWeights(in, player.order);
    if (version >= 5) ReadClaims(in, player.claims);
    return in;
}

} // namespace Simulation::Initialization
