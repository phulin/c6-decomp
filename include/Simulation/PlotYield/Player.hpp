#pragma once

#include "GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.hpp"
#include "Simulation/PlotYield/Types.hpp"
#include "Types/Vector.hpp"
#include <EASTL/vector.h>
#include <array>
#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

namespace GameCore::Player { struct Techs; struct Culture; }

namespace Simulation::PlotYield {

using ResourceModifiers = eastl::vector<GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType>;

struct ResourceModifier {
    Index yield, person_class, resource, amount;
};

// Standalone plot queries have local visibility. A live resource account
// lends its own vector to every viewer bound to that player.
class ResourceVisibility {
    using List = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>;
    List local;
    std::weak_ptr<List> source;
    List& values();
    const List& values() const;
public:
    void Bind(const std::shared_ptr<List>&);
    void assign(unsigned, bool);
    void resize(unsigned, bool value = false);
    void clear();
    unsigned size() const;
    bool& operator[](std::size_t);
    bool operator[](std::size_t) const;
    bool at(std::size_t) const;
    ResourceVisibility& operator=(const std::vector<bool>&);
    bool operator==(const std::vector<bool>&) const;
};

struct Player {
    const GameCore::Player::Techs* techs = nullptr;
    const GameCore::Player::Culture* culture = nullptr;
    Index suzerain = -1;
    ResourceVisibility unlocked{};
    std::vector<Index> terrain_work{};
    // Null means no resource layer. The layer stores unsigned short counts.
    std::optional<std::vector<std::uint16_t>> revealed{};
    // Null means the configured definition did not resolve.
    std::optional<std::vector<Index>> civilization_traits{}, leader_traits{};
    std::vector<ResourceModifier> resource_modifiers{}; // Standalone plots.
    std::weak_ptr<ResourceModifiers> resource_source{};
    // Optional live player vector. The roster owns the storage.
    const std::vector<Index>* terrain_work_source = nullptr;

    [[nodiscard]] Index GetRevealedResourceType(Index plot) const;
    [[nodiscard]] bool GetTerrainWorkImpassable(Index terrain) const;
    void ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(
        Index yield, Index person_class, Index resource, Index amount);
    [[nodiscard]] Index GetYieldChangePerEarnedGreatPersonClassOnResource(
        Index yield, Index person_class, Index resource) const;
};

struct PlayerSlot {
    Index mapping = -1;
    const Player* player = nullptr;
};

struct Players {
    std::array<PlayerSlot, 65> slots{};
    [[nodiscard]] bool IsValidRange(Index id) const;
    [[nodiscard]] bool IsValid(Index id) const;
    [[nodiscard]] const Player* GetValidPlayer(Index id) const;
};

} // namespace Simulation::PlotYield
