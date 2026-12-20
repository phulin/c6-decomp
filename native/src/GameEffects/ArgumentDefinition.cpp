#include "GameEffects/ArgumentDefinition.hpp"

#include <utility>

namespace GameEffects {

// Linux XP2 RVA 0x2325d80
ArgumentDefinition::ArgumentDefinition(ArgumentString name, ArgumentString value)
    : Name(std::move(name)), Value(std::move(value)) {}

} // namespace GameEffects
