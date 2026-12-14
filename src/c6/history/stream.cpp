#include "c6/history/stream.hpp"

#include "c6/initialization/initialization.hpp"
#include "c6/message_stream/message_stream.hpp"
#include "c6/message_stream/string_stream.hpp"

#include <algorithm>

namespace c6::history {
namespace {
using message_stream::Read;
using message_stream::Write;
constexpr Id moment_version = 8, manager_version = 2;
constexpr Hash other_player_era = 0x569de29b;
} // namespace

// Linux XP2 RVA 0x2d51730
Hash Archive::IndexToHash(Id era) const {
    const auto& rows = manager.GetParent()->config.eras;
    if (Hash(era) < rows.size()) return rows[era].type;
    return HashToIndex(Hash(era)) == -1 ? UINT32_MAX : Hash(era);
}

// Linux XP2 RVA 0x2d510b0
Id Archive::HashToIndex(Hash key) const {
    const auto& rows = manager.GetParent()->config.eras;
    if (key < rows.size()) return Id(key);
    const auto it = std::ranges::find(rows, key, &initialization::Era::type);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

// Linux XP2 RVA 0x2d51080
void Archive::WriteIndexToHash(std::ostream& out, Id era) const {
    Write(out, IndexToHash(era));
}

// Linux XP2 RVA 0x2d4eda0
std::ostream& Archive::WriteEra(std::ostream& out, Id era) const {
    WriteIndexToHash(out, era);
    return out;
}

// Linux XP2 RVA 0x2d4edd0
std::istream& Archive::ReadEra(std::istream& in, Id& era) const {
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
std::ostream& Archive::WriteMoment(std::ostream& out, const Moment& row) const {
    Write(out, moment_version);
    Write(out, row.type);
    Write(out, row.turn);
    Write(out, row.location);
    initialization::WritePlayerID(out, row.actor);
    Write(out, row.id);
    Write(out, row.commemorated);
    WriteEra(out, row.era);
    WriteExtra(out, row.extra);
    message_stream::WriteString(out, row.city_name);
    message_stream::WriteString(out, row.unit_citizen_name);
    message_stream::WriteString(out, row.other_city_name);
    return Write(out, row.era_score);
}

// Linux XP2 RVA 0x29df7b0
std::istream& Archive::ReadMoment(std::istream& in, Moment& row) const {
    Id version;
    Read(in, version);
    Read(in, row.type);
    Read(in, row.turn);
    Read(in, row.location);
    initialization::ReadPlayerID(in, row.actor);
    Id actor_era = -1, other = -1, other_era = -1;
    if (version < 4) {
        ReadEra(in, actor_era);
        initialization::ReadPlayerID(in, other);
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
        message_stream::ReadString(in, row.city_name);
        message_stream::ReadString(in, row.unit_citizen_name);
    }
    if (version >= 7) message_stream::ReadString(in, row.other_city_name);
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
std::ostream& Archive::WriteMoments(std::ostream& out, const std::vector<Moment>& moments) const {
    Write(out, Hash(moments.size()));
    for (const auto& row : moments) WriteMoment(out, row);
    return out;
}

// Linux XP2 RVA 0x29dc8a0
std::istream& Archive::ReadMoments(std::istream& in, std::vector<Moment>& moments) const {
    moments.clear();
    Hash count;
    Read(in, count);
    for (Hash i = 0; i < count; ++i) ReadMoment(in, moments.emplace_back());
    return in;
}

// Linux XP2 RVA 0x29d9e40
std::ostream& operator<<(std::ostream& out, const Manager& manager) {
    Write(out, manager_version);
    Archive{manager}.WriteMoments(out, manager.moments);
    return Write(out, manager.next_id);
}

// Linux XP2 RVA 0x29d9e90
std::istream& operator>>(std::istream& in, Manager& manager) {
    Id version;
    Read(in, version);
    Archive{manager}.ReadMoments(in, manager.moments);
    if (version >= 2) Read(in, manager.next_id);
    else manager.next_id = 0;
    return in;
}

} // namespace c6::history
