#include "c6/initialization/configuration_utility.hpp"

namespace c6::initialization {

// Linux XP2 RVA 0x28ec460
plot_yield::Property* ConfigurationUtility::SetDefaultValue(plot_yield::PropertyMap& values,
                                                          std::uint32_t key, std::int32_t value,
                                                          bool force) {
    auto [it, inserted] = values.try_emplace(key);
    if (inserted || force) it->second.Set(value);
    return &it->second;
}

} // namespace c6::initialization
