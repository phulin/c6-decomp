#include "GameEffects/ArgumentDefinition.hpp"
#include "au/GameEffects/ArgumentDefinition.cpp.h"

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



} // namespace GameEffects
