#pragma once

#include "c6/diplomacy.hpp"
#include "c6/found_city.hpp"
#include "c6/npc.hpp"

namespace c6::eras { struct GameEras; }

namespace c6::city_transfer {

using Int = std::int32_t;
using Hash = std::uint32_t;
using found_city::Record;

inline constexpr Hash cultural = 0xd3fb88ac, rejected = 0x9368ee51;
inline constexpr Hash combat = 0xba0d34de, liberation = 0x1586d03c;

struct Rules {
    Int start = 100, by_culture = 100, liberated = 100;
    Int conquered = 50, original = 50, before_occupation = 50;
};

struct Diplomacy {
    const diplomacy::PlayerDiplomacy* relations = nullptr;
    std::array<bool, 64> permanent{}, occupying{};
    bool no_penalties = false;

    [[nodiscard]] bool IsNoOccupationPenalties() const;
    [[nodiscard]] bool IsOccupyingOriginalCity(Int other) const;
    [[nodiscard]] Int DisposeOfRebelledCity(const ActivationCity&) const;
};

struct State {
    ActivationCity activation{-1, -1};
    Int martial_law_target = -1;
    Int garrison_damage = 0, outer_damage = 0;

    [[nodiscard]] Int GetMartialLawTarget() const;
    [[nodiscard]] bool IsMartialLaw() const;
    void BeginMartialLaw(const initialization::Initializer&, Int previous);
    void EndMartialLaw();
};

enum class Step {
    losing, transferring, remove_governor, destroying, plot_yields, valid_domains,
    building, expel, spies, city_ai, monopolies, properties, rebelled, kept, command
};

struct Effects {
    // Synchronous subscribers. The integer is the player, plot or definition
    // index for this step. No callback may invalidate the city.
    std::function<void(Step, Record&, Int)> signal{};
    std::function<void(Hash type, const Record&, Int previous)> report{};
    std::function<void(Int player, Hash type, const Record&)> notify{};
    std::function<bool(Int player, PlotCoord)> revealed{};
    std::function<void(Int player)> update_blocking{};
    std::function<FreeCityTransfer(const Record&)> free_city{};
    std::function<bool(Int improvement, Int owner)> can_build{};
    std::function<bool(initialization::Occupant)> dominant{};
    std::function<void(WorkerCityID, Int reason)> placement{};
};

struct World {
    found_city::World& cities;
    eras::GameEras* eras = nullptr;
    FreeCitiesManager* free_cities = nullptr;
    Rules rules{};
    bool paused = false;
    Effects effects{};
    std::array<Diplomacy, 64> diplomacy{};
    std::array<std::map<Hash, State>, 64> states{};
    identity::Context pressure{};
    std::vector<identity::Player> loyalty{};
    std::vector<const identity::CulturalIdentity*> identities{};
    std::vector<religion::CityReligion*> alive{}, ever_alive{};

    // This object owns the borrowed views used by the bound managers. Keep
    // its address stable. Refresh after external changes to the rosters.
    void RefreshViews();
    Record* Find(WorkerCityID) const;
    State& state(const Record&);
    ActivationCity* FindCity(Int owner, Hash id);
    void Signal(Step, Record&, Int value = -1) const;

    [[nodiscard]] bool IsOccupied(const Record&, bool raw) const;
    void SetOccupied(Record&, bool);
    void CheckIfOccupyingCities(Int player, Int other);
    void FindandMovetoNewCapital(Int player);
    Hash GetPurchasedPlots(WorkerCityID, std::vector<Int>& result) const;
    void SetPurchasedPlots(WorkerCityID, std::span<const Int> plots);
    void DoCityTransferred(Record&, const std::vector<identity::Presence>& previous,
                           Int from, Hash type, Int previous_loyalty_q8);
    void Destroy(Record* city);
    Record* Transfer(Record&, Int target, Hash type);
};

[[nodiscard]] Int GetOwnerBeforeOccupation(const Record&);
void SetOwnerBeforeOccupation(Record&, Int);
[[nodiscard]] Hash GetLastTransferType(const Record&);
void SetLastTransferType(Record&, Hash);
[[nodiscard]] Int GetTurnCityFounded(const Record&);

// The registered XP1 Destroy handler supplies both decisions in XP2.
struct Destroy {
    World& world;
    std::optional<Int> handler = 0; // Resolved type index of command 0x7b72d9ea.
    struct Request {
        Int type = -1;
        std::optional<Int> directive{};
    };
    bool MakeRequest(Int directive, Request&) const;
    [[nodiscard]] bool CanStart(const ActivationCity*, const Request&) const;
    [[nodiscard]] static bool UpdatesEndTurnBlockingState();
    void Start(Record&, const Request&) const;
};

struct Player {
    World& world;
    Int owner;
    void TransferCityByCulturalIdentity(Hash id, Int target);
};

} // namespace c6::city_transfer
