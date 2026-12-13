#pragma once

#include "c6/city_operation_requests.hpp"
#include "c6/initialization.hpp"

namespace c6::initialization {

// Only the portion preceding the formation manager is reconstructed. Use the
// version returned by ReadPrefix when decoding the remainder of a player.
struct PlayerStream {
    const Configuration& config;
    city_operations::Types<ProductionKind::district> districts{};
    city_operations::Types<ProductionKind::project> projects{};
    std::function<void(Player&)> initialize_influence_map{};

    [[nodiscard]] Hash DifficultyHash(Id) const;
    [[nodiscard]] Id DifficultyIndex(Hash) const;
    std::ostream& WriteDifficulty(std::ostream&, Id) const;
    std::istream& ReadDifficulty(std::istream&, Id&) const;
    static std::ostream& WriteBlocking(std::ostream&, Id);
    static std::istream& ReadBlocking(std::istream&, Id&);

    std::ostream& WritePrefix(std::ostream&, const Player&) const;
    Id ReadPrefix(std::istream&, Player&) const;
};

} // namespace c6::initialization
