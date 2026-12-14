#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Player/Religion.hpp"

#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace GameCore::Player {

struct Culture;

struct Governors;

} // namespace GameCore::Player

namespace Simulation::Relics {

using Int = std::int32_t;
using Hash = std::uint32_t;
inline constexpr Hash martyred_apostle = 0x6e490dd0, tribal_village = 0xb9d496f5,
    city_state = 0xe914de96, natural_wonder = 0x28c7ddf5, governor = 0xb8cd57a7;

struct Definition {
    Int object;
    Int required_governor = -1; // -1 for missing mode or unresolved governor.
    std::string governor_name{};
    std::optional<std::string> person{};
    Int era = -1;
    bool has_object_name = true;
};

struct SlotRule {
    Int type, count;
    Int tourism_multiplier = 0, yield_multiplier = 0;
    bool unique_person = false, unique_civs = false, same_object = false, same_eras = false;
};

struct Building {
    std::vector<SlotRule> rows{};
    bool wonder = false;
};

struct SubType {
    Int slot, object;
};

struct Rules {
    Int relic_object = -1;
    std::vector<Int> relic_buildings{}; // Object reference order, -1 for null.
    std::vector<Definition> definitions{}; // Great Work collection order.
    std::vector<SubType> valid{};
    std::vector<Building> buildings{};
};

}

namespace GameCore::Game {

struct GreatWork {
    Simulation::Relics::Int type, player, turn;
    std::string name;
    GreatWork();
    GreatWork(Simulation::Relics::Int type, Simulation::Relics::Int player, std::string name, Simulation::Relics::Int current_turn);

public:
    // XP2 declaration 0x29074c0
    static void Construct(const GameCore::Game::GreatWork &);
    // XP2 declaration 0x29074e0
    void Destruct();
    // XP2 declaration 0x2977600
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x297e890
    static void Construct(GameCore::Game::GreatWork &&);
    // XP2 declaration 0x297e9f0
    GameCore::Game::GreatWork & Assign(GameCore::Game::GreatWork &&);
    // XP2 declaration 0x297f030
    GameCore::Game::GreatWork & Assign(const GameCore::Game::GreatWork &);
};

} // namespace GameCore::Game

namespace Simulation::Relics {

struct Slot {
    Int type, work = -1; // Index into the game list, distinct from GreatWork::type.
    bool operator==(const Slot&) const = default;
};

}

namespace GameCore::City {

struct GreatWorkBuilding {
    GreatWorkBuilding(Simulation::Relics::Int building, std::vector<Simulation::Relics::Slot> slots = {});
    GreatWorkBuilding(const GreatWorkBuilding&);
    GreatWorkBuilding& operator=(const GreatWorkBuilding&) = default;

    Simulation::Relics::Int building;
    std::vector<Simulation::Relics::Slot> slots{};

public:
    // XP2 declaration 0x28634f0
    static void Construct();
    // XP2 declaration 0x2863560
    GameCore::City::GreatWorkBuilding & Assign(const GameCore::City::GreatWorkBuilding & rhs);
    // XP2 declaration 0x2868c30
    void Destruct();
};

} // namespace GameCore::City

namespace Simulation::Relics {

struct Extra {
    Int building, slot, count;
};

struct AutoTheme {
    Int building = -1;
    Int buildings_with_slots = std::numeric_limits<Int>::max();
    Int wonders_with_slots = std::numeric_limits<Int>::max();
};

struct Culture;

// Live city and building views, with the ordered Great Work records for this city.
struct Buildings {
    GameCore::City::CulturalIdentity& city;
    const GameCore::City::Buildings& buildings;
    std::vector<GameCore::City::GreatWorkBuilding> works{};
    std::vector<Extra> extra{};
    const GameCore::Player::Governors* governors = nullptr;
    const AutoTheme* auto_theme = nullptr;

    [[nodiscard]] const std::vector<GameCore::City::GreatWorkBuilding>& GetGreatWorkBuildings() const;
    [[nodiscard]] Int GetExtraGreatWorkSlotsAnyType(Int building) const;
    [[nodiscard]] Int GetExtraGreatWorkSlots(Int building, Int slot) const;
    void AddGreatWorkSlots(Int building, const Rules&);
    void RemoveGreatWorkSlots(Int building);
    void ChangeExtraGreatWorkSlots(Int building, Int slot, Int delta, const Rules&);

    [[nodiscard]] Int GetNumGreatWorkSlots(Int building) const;
    [[nodiscard]] Int GetGreatWorkInSlot(Int building, Int slot) const;
    [[nodiscard]] Int GetGreatWorkSlotType(Int building, Int slot) const;
    [[nodiscard]] Int GetFreeSlot(Int building) const;
    [[nodiscard]] Int GetFreeSlotOfType(Int building, Int type) const;
    [[nodiscard]] Int GetNumFreeSlots(Int type) const;
    [[nodiscard]] Int GetNumGreatWorks(const Culture&, Int object = -1) const;
    void GetGreatWorks(const Culture&, std::vector<Int>& output, Int object = -1) const;
    [[nodiscard]] bool IsBuildingThemedCorrectly(Int building, const Culture&,
        const GameCore::Player::Culture* player = nullptr) const;
    void CheckForThemedBuilding(Int building, const Culture&) const;
    // DWARF: bool CanTradeGreatWorks(GameCore::GreatWorkListIndex iExistingWork, GameCore::GreatWorkListIndex iTradedWork) const;
    [[nodiscard]] bool CanTradeGreatWorks(Int existing, Int traded, const Culture&) const;
    [[nodiscard]] bool CanAddGreatWork(Int work, const Culture&, Int* building = nullptr) const;
    void AddGreatWork(Int work, const Culture&);
    void AddGreatWorkToSlot(Int work, Int building, Int slot, const Culture&);
};

struct Notice {
    static constexpr Hash type = 0xae278cfa;
    Int player;
    PlotCoord city;
    Int building, work;
};

struct Report {
    static constexpr Hash type = 0x1a71e9f0;
    Int player;
    std::uint32_t unit;
    PlotCoord city;
    Int building, work;
};

struct Culture {
    GameCore::Random& gameplay;
    const Rules& rules;
    Int current_turn = 0;
    std::vector<GameCore::Game::GreatWork> works{};
    std::function<void(const Buildings&, Int building)> themed{};
    std::function<void(Int player, Int type)> created{};
    std::function<void(Notice)> notify{};
    std::function<void(Report)> report{};

    // Resolved per game, in place of the native process-wide indices.
    struct Slots {
        Int art, artifact, cathedral, music, palace, relic, writing, hero, product;
    };
    struct Objects {
        Int sculpture, portrait, landscape, religious, artifact, writing, music, relic, hero, product;
    };
    std::optional<Slots> slots{};
    std::optional<Objects> objects{};
    [[nodiscard]] Int RelicObject() const { return objects ? objects->relic : rules.relic_object; }

    Int FindOrAddGreatWork(Int type);
    [[nodiscard]] bool HasGreatWorkBeenCreated(Int type) const;
    [[nodiscard]] bool IsValidObjectForSlot(Int slot, Int object) const;
    Int AddRelic(Buildings&, Int building, Int slot, Hash source);
};

[[nodiscard]] Int ChooseAtRandom(std::span<const Int> candidates, GameCore::Random& gameplay);

struct Player {
    const GameCore::Player::Religion& owner;
    const GameCore::Map::IInstance& map;
    Culture& culture;
    std::span<Buildings> cities; // Player manager order.

    void AddGreatWork(Int work) const;
    [[nodiscard]] Buildings* GetNearestRelicSlot(PlotCoord, Int& building, Int& slot) const;
    void CreateRelic(PlotCoord, Hash source) const;
};

} // namespace Simulation::Relics
