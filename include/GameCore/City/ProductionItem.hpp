#pragma once

#include <cstdint>

namespace Simulation {

enum class PurchaseYield : std::int32_t { none = -1, production = 1, gold = 2, faith = 5 };

enum class ProductionKind : std::int32_t { unit, building, district, project };

struct ProductionItem {
    ProductionKind kind;
    std::int32_t index;
    bool operator==(const ProductionItem&) const = default;
};

enum class BuildInsertMode : std::int32_t {
    replace_all = 1, front = 2, back = 3, insert_at = 4, remove_front = 5,
    remove_back = 6, remove_at = 7, swap = 9, move = 10, replace_at = 11
};

} // namespace Simulation
