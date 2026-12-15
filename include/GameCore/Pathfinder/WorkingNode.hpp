#pragma once

#include "GameCore/PlotCoord.hpp"

#include <cstdint>
#include <vector>

namespace GameCore::Pathfinder {

struct PackedCoord {
    std::uint16_t value;

    PackedCoord(std::uint32_t x, std::uint32_t y);
    [[nodiscard]] std::int32_t GetX() const;
    [[nodiscard]] std::int32_t GetY() const;
    [[nodiscard]] Simulation::PlotCoord GetCoord() const;
    bool operator==(const PackedCoord&) const = default;

};

// One pathfinder search owns the nodes. Parent links and the last edge's
// identities must stay valid for the duration of the search.
struct WorkingNode {
    std::int16_t x, y;
    const WorkingNode* parent = nullptr;
    std::int32_t remaining_q8 = 0;
    std::int32_t turn = 0;
    std::int32_t exit_q8 = 0;

    struct Cache {
        bool initialized = false;
        bool visible = false;
        bool mountain = false;
        bool impassable = false;  // excludes mountains
        bool water = false;
        bool remembered_water = false;
        bool valid_location = false;
        bool valid_stop = false;
        bool revealed = false;
        bool foreign_city = false;
        bool enemy_city = false;
        bool foreign_district = false;
        bool enemy_district = false;
        bool enemy_unit = false;
        bool enemy_obstructs = false;
        bool full = false;
        bool feature_blocks = false;
        std::uint16_t friendly = 0;

        void SetNumFriendlyUnitsOfType(std::uint32_t);
        [[nodiscard]] std::uint32_t GetNumFriendlyUnitsOfType() const;
    } cache{};

    enum class Status : std::int16_t { unseen = -1, open, closed };
    Status status = Status::unseen;
    std::int32_t total_q8 = 0, known_q8 = 0, heuristic = 0;
    std::vector<PackedCoord> children{};

    [[nodiscard]] static WorkingNode MakeWorkingNode();

    void Clear();
    void PushChild(const WorkingNode& child);
    [[nodiscard]] Simulation::PlotCoord location() const;

public:
    // XP2 declaration 0x2a545d0
    void Destruct();
};

} // namespace GameCore::Pathfinder
