#pragma once

#include "GameCore/Game/Gossip/GossipTypes.hpp"
#include "Serialization/Enums.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/StringStream.hpp"

#include <algorithm>
#include <span>

namespace Localization { class String; }

namespace GameCore::Game::Gossip {

// Each span holds type hashes in the order of the game's definition collection.
using Hashes = std::span<const std::uint32_t>;
struct OccurrenceRules {
    Hashes governments, greatWorks, buildings, districts, units, greatPersonClasses;
    Hashes greatPeople, beliefs, civics, eras, features, religions, technologies;
    Hashes policies, projects, events, rockResults, strategies, improvements, promotions;
};

inline constexpr int payloadVersion = 6;

struct Input {
    std::istream& in;
    const OccurrenceRules& rules;

    void Version() {
        int version;
        Simulation::MessageStream::Read(in, version);
        if (version != payloadVersion) throw std::runtime_error("unsupported gossip version");
    }

    void operator()(GossipTypes& type) { Serialization::operator>>(in, type); }
    void operator()(auto& field) { Simulation::MessageStream::Read(in, field); }
    void operator()(std::string& text) { Simulation::MessageStream::ReadString(in, text); }

    template<class T>
    void operator()(T& field, Hashes rows) {
        std::uint32_t hash;
        Simulation::MessageStream::Read(in, hash);
        if (hash < rows.size()) {
            field = static_cast<T>(hash);
            return;
        }
        const auto it = std::ranges::find(rows, hash);
        field = static_cast<T>(hash == UINT32_MAX || it == rows.end() ? -1 : it - rows.begin());
    }
};

struct Output {
    std::ostream& out;
    const OccurrenceRules& rules;

    void Version() { Simulation::MessageStream::Write(out, payloadVersion); }
    void operator()(const GossipTypes& type) { Serialization::operator<<(out, type); }
    void operator()(const auto& field) { Simulation::MessageStream::Write(out, field); }
    void operator()(const std::string& text) { Simulation::MessageStream::WriteString(out, text); }

    template<class T>
    void operator()(T field, Hashes rows) {
        auto hash = static_cast<std::uint32_t>(field);
        if (hash < rows.size()) hash = rows[hash];
        else if (std::ranges::find(rows, hash) == rows.end()) hash = UINT32_MAX;
        Simulation::MessageStream::Write(out, hash);
    }
};

class Occurrence {
public:
    GossipTypes m_eType;
    int m_iGameTurn;
    PlayerTypes m_eViewedPlayer;

    // Linux XP2 RVA 0x29c8030
    explicit Occurrence(GossipTypes type)
        : m_eType(type), m_iGameTurn(-1), m_eViewedPlayer{-1} {}

    // Linux XP2 RVA 0x29c7e20
    Occurrence(GossipTypes type, PlayerTypes player)
        : m_eType(type), m_iGameTurn(-1), m_eViewedPlayer(player) {}

    virtual ~Occurrence() = default;
    virtual bool GetDescription(Localization::String&, const Player::Instance&, Localization::String&) const = 0;
    virtual void SendGossipToAi(Player::Instance&) const = 0;
    virtual PlayerTypes GetOtherPlayer() const = 0;

    // Linux XP2 RVA 0x29c3a80
    GossipTypes GetType() const { return m_eType; }

    // Linux XP2 RVA 0x29b6df0
    virtual void Read(Input& in) {
        in(m_eType);
        in(m_iGameTurn);
        in(m_eViewedPlayer);
    }

    // Linux XP2 RVA 0x29b6e30
    virtual void Write(Output& out) const {
        out(m_eType);
        out(m_iGameTurn);
        out(m_eViewedPlayer);
    }

    std::string toString() const;
};

} // namespace GameCore::Game::Gossip

AutoVariableString& operator<<(AutoVariableString&, const GameCore::Game::Gossip::Occurrence&);
