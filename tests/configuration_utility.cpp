#include "c6/configuration_utility.hpp"

#include <stdexcept>

int main() {
    using c6::initialization::ConfigurationUtility;
    c6::plot_yield::PropertyMap values;
    auto* slot = ConfigurationUtility::SetDefaultValue(values, 19, -7, false);
    if (slot != &values.at(19) || slot->type != 2 || slot->AsInt() != -7)
        throw std::runtime_error("missing key gets signed default");
    slot->Set("old");
    if (ConfigurationUtility::SetDefaultValue(values, 19, 5, false) != slot || slot->type != 5)
        throw std::runtime_error("existing value is retained regardless of type");
    if (ConfigurationUtility::SetDefaultValue(values, 19, 0, true) != slot ||
        slot->type != 2 || !slot->bytes.empty() || slot->AsInt() || values.size() != 1)
        throw std::runtime_error("forced default replaces the payload in place");
}

#if 0 // XP2 scaffold
// GameCore::Configuration::Utility
// XP2 test 0x28ec4c0
void test_0x28ec4c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28ec4c0";
}
// XP2 test 0x28ec520
void test_0x28ec520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28ec520";
}
#endif // XP2 scaffold
