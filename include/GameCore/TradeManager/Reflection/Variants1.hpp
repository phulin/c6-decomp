#pragma once

namespace GameCore::TradeManager::Reflection {

struct Variants1 {
    bool operator==(const Variants1&) const;
};

static_assert(sizeof(Variants1) == 1);

} // namespace GameCore::TradeManager::Reflection
