#include "GameCore/Game/History/Stream.hpp"
#include "Serialization/PlayerID.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/StringStream.hpp"

#include <algorithm>

namespace Simulation::History {
namespace {
using MessageStream::Read;
using MessageStream::Write;
constexpr Id moment_version = 8, manager_version = 2;
constexpr Hash other_player_era = 0x569de29b;
} // namespace

Archive::Archive(const GameCore::Game::History::Manager& owner)
    : EraArchive{*owner.GetParent()}, manager(owner) {}

// Linux XP2 RVA 0x2d51730
Hash EraArchive::IndexToHash(Id era) const {
    const auto& rows = game.config.eras;
    if (Hash(era) < rows.size()) return rows[era].type;
    return HashToIndex(Hash(era)) == -1 ? UINT32_MAX : Hash(era);
}

// Linux XP2 RVA 0x2d510b0
Id EraArchive::HashToIndex(Hash key) const {
    const auto& rows = game.config.eras;
    if (key < rows.size()) return Id(key);
    const auto it = std::ranges::find(rows, key, &Initialization::Era::type);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

// Linux XP2 RVA 0x2d51080
void EraArchive::WriteIndexToHash(std::ostream& out, Id era) const {
    Write(out, IndexToHash(era));
}

// Linux XP2 RVA 0x2d4eda0
std::ostream& EraArchive::WriteEra(std::ostream& out, Id era) const {
    WriteIndexToHash(out, era);
    return out;
}

// Linux XP2 RVA 0x2d4edd0
std::istream& EraArchive::ReadEra(std::istream& in, Id& era) const {
    Hash key;
    Read(in, key);
    era = HashToIndex(key);
    return in;
}

// Linux XP2 RVA 0x29e1150
std::ostream& Archive::WriteExtra(std::ostream& out, const std::vector<std::pair<Hash, Id>>& data) const {
    Write(out, Hash(data.size()));
    for (const auto& [type, value] : data) {
        Write(out, type);
        Write(out, value);
    }
    return out;
}

// Linux XP2 RVA 0x29e13e0
std::istream& Archive::ReadExtra(std::istream& in, std::vector<std::pair<Hash, Id>>& data) const {
    data.clear();
    Hash count;
    Read(in, count);
    for (Hash i = 0; i < count; ++i) {
        auto& [key, value] = data.emplace_back();
        Read(in, key);
        Read(in, value);
    }
    return in;
}

// Linux XP2 RVA 0x29df6f0
std::ostream& Archive::WriteMoment(std::ostream& out, const GameCore::Game::History::Moment& row) const {
    Write(out, moment_version);
    Write(out, row.type);
    Write(out, row.turn);
    Write(out, row.location);
    Initialization::WritePlayerID(out, row.actor);
    Write(out, row.id);
    Write(out, row.commemorated);
    WriteEra(out, row.era);
    WriteExtra(out, row.extra);
    MessageStream::WriteString(out, row.city_name);
    MessageStream::WriteString(out, row.unit_citizen_name);
    MessageStream::WriteString(out, row.other_city_name);
    return Write(out, row.era_score);
}

// Linux XP2 RVA 0x29df7b0
std::istream& Archive::ReadMoment(std::istream& in, GameCore::Game::History::Moment& row) const {
    Id version;
    Read(in, version);
    Read(in, row.type);
    Read(in, row.turn);
    Read(in, row.location);
    Initialization::ReadPlayerID(in, row.actor);
    Id actor_era = -1, other = -1, other_era = -1;
    if (version < 4) {
        ReadEra(in, actor_era);
        Initialization::ReadPlayerID(in, other);
        ReadEra(in, other_era);
    }
    if (version >= 2) Read(in, row.id);
    else row.id = -1;
    if (version >= 5) Read(in, row.commemorated);
    else row.commemorated = false;
    if (version >= 3) ReadEra(in, row.era);
    else row.era = -1;
    // The pre-version defaults for these fields are the destination fields themselves.
    if (version >= 4) ReadExtra(in, row.extra);
    if (version >= 6) {
        MessageStream::ReadString(in, row.city_name);
        MessageStream::ReadString(in, row.unit_citizen_name);
    }
    if (version >= 7) MessageStream::ReadString(in, row.other_city_name);
    if (version >= 8) Read(in, row.era_score);
    else row.era_score = 0;

    if (actor_era != -1) row.SetExtraData(player_era, actor_era);
    if (other != -1) row.SetExtraData(other_player, other);
    if (other_era != -1) row.SetExtraData(other_player_era, other_era);
    if (version < 8) {
        const auto it = manager.definitions.find(row.type);
        if (it != manager.definitions.end() && it->second.era_score)
            row.era_score = *it->second.era_score;
    }
    return in;
}

// Linux XP2 RVA 0x29dcf30
std::ostream& Archive::WriteMoments(std::ostream& out, const std::vector<GameCore::Game::History::Moment>& moments) const {
    Write(out, Hash(moments.size()));
    for (const auto& row : moments) WriteMoment(out, row);
    return out;
}

// Linux XP2 RVA 0x29dc8a0
std::istream& Archive::ReadMoments(std::istream& in, std::vector<GameCore::Game::History::Moment>& moments) const {
    moments.clear();
    Hash count;
    Read(in, count);
    for (Hash i = 0; i < count; ++i) ReadMoment(in, moments.emplace_back());
    return in;
}

} // namespace Simulation::History

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29d9e40
std::ostream& operator<<(std::ostream& out, const Manager& manager) {
    Simulation::MessageStream::Write(out, Simulation::History::manager_version);
    Simulation::History::Archive{manager}.WriteMoments(out, manager.moments);
    return Simulation::MessageStream::Write(out, manager.next_id);
}

// Linux XP2 RVA 0x29d9e90
std::istream& operator>>(std::istream& in, Manager& manager) {
    Simulation::History::Id version;
    Simulation::MessageStream::Read(in, version);
    Simulation::History::Archive{manager}.ReadMoments(in, manager.moments);
    if (version >= 2) Simulation::MessageStream::Read(in, manager.next_id);
    else manager.next_id = 0;
    return in;
}

} // namespace GameCore::Game::History
