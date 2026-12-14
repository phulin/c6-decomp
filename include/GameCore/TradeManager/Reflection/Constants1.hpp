#pragma once

namespace GameCore::TradeManager::Reflection {

struct Constants1 {
    bool operator==(const Constants1&) const;
};

static_assert(sizeof(Constants1) == 1);

} // namespace GameCore::TradeManager::Reflection
