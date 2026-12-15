#pragma once

#include "GameCore/Game/Gossip/GossipTypes.hpp"
#include "GameCore/Types/Functions.hpp"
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
    bool live = false;
};

namespace detail {
void RequireDefinitions();
int StrategyIndex(unsigned hash);
unsigned StrategyHash(int index);
}

inline constexpr int payloadVersion = 6;

struct Input {
    std::istream& in;
    const OccurrenceRules& rules;

    void Version();

    void operator()(GossipTypes& type);
    void operator()(auto& field) { Simulation::MessageStream::Read(in, field); }
    void operator()(std::string& text);

    template<class T>
    void operator()(T& field, Hashes rows) {
        std::uint32_t hash;
        Simulation::MessageStream::Read(in, hash);
        if (rules.live) {
            detail::RequireDefinitions();
            if constexpr (std::is_same_v<T, int>) field = detail::StrategyIndex(hash);
            else field = GameCore::Types::GetIndex(static_cast<T>(hash));
            return;
        }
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

    void Version();
    void operator()(const GossipTypes& type);
    void operator()(const auto& field) { Simulation::MessageStream::Write(out, field); }
    void operator()(const std::string& text);

    template<class T>
    void operator()(T field, Hashes rows) {
        auto hash = static_cast<std::uint32_t>(field);
        if (rules.live) {
            detail::RequireDefinitions();
            if constexpr (std::is_same_v<T, int>) hash = detail::StrategyHash(field);
            else hash = GameCore::Types::GetHash(field);
        } else if (hash < rows.size()) hash = rows[hash];
        else if (std::ranges::find(rows, hash) == rows.end()) hash = UINT32_MAX;
        Simulation::MessageStream::Write(out, hash);
    }
};

class Occurrence {
public:
    GossipTypes m_eType;
    int m_iGameTurn;
    PlayerTypes m_eViewedPlayer;

    explicit Occurrence(GossipTypes type);

    Occurrence(GossipTypes type, PlayerTypes player);

    virtual ~Occurrence() = default;
    virtual bool GetDescription(Localization::String&, const Player::Instance&, Localization::String&) const = 0;
    virtual void SendGossipToAi(Player::Instance&) const = 0;
    virtual PlayerTypes GetOtherPlayer() const = 0;

    GossipTypes GetType() const;

    virtual void Read(Input& in);

    virtual void Write(Output& out) const;

    std::string toString() const;
};

} // namespace GameCore::Game::Gossip

AutoVariableString& operator<<(AutoVariableString&, const GameCore::Game::Gossip::Occurrence&);
