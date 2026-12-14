#pragma once

#include "GameCore/Map/Plot/Yields.hpp"

namespace c6::plot_yield {

// XP2 accepts either a collection index or a type hash on yield queries.
[[nodiscard]] const Yield* FindYield(const Definitions&, Hash key);
[[nodiscard]] Index FindYieldIndex(const Definitions&, Hash key);

} // namespace c6::plot_yield
