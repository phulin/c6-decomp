#include "GameEffects/ArgumentDefinition.hpp"

#include <utility>

namespace GameEffects {

// Linux XP2 RVA 0x2325d50
ArgumentDefinition::ArgumentDefinition() = default;

// Linux XP2 RVA 0x2325d80
ArgumentDefinition::ArgumentDefinition(ArgumentString name, ArgumentString value)
    : Name(std::move(name)), Value(std::move(value)) {}

// Linux XP2 RVA 0x2325dd0
ArgumentDefinition::ArgumentDefinition(ArgumentString name, ArgumentString value,
                                       ArgumentString function, ArgumentString extra,
                                       ArgumentString secondExtra)
    : Name(std::move(name)), Value(std::move(value)), Function(std::move(function)),
      Extra(std::move(extra)), SecondExtra(std::move(secondExtra)) {}

// Linux XP2 RVA 0x2325e60
bool ArgumentDefinition::operator==(const ArgumentDefinition& rhs) const {
    return Name == rhs.Name && Value == rhs.Value && Function == rhs.Function &&
           Extra == rhs.Extra && SecondExtra == rhs.SecondExtra;
}

} // namespace GameEffects
