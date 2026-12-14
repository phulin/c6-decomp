#pragma once

#include "c6/plot_yield/plot_yield.hpp"

namespace c6::initialization {

struct ConfigurationUtility {
    static plot_yield::Property* SetDefaultValue(plot_yield::PropertyMap&, std::uint32_t key,
                                                 std::int32_t value, bool force);
};

} // namespace c6::initialization
