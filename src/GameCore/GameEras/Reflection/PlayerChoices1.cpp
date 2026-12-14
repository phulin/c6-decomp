#include "GameCore/GameEras/Reflection/PlayerChoices1.hpp"

namespace GameCore::GameEras::Reflection {

// Linux XP2 RVA 0x274c610
bool PlayerChoices1::operator!=(const PlayerChoices1& rhs) const {
    return !(*this == rhs);
}

// Linux XP2 RVA 0x274c7a0
bool PlayerChoices1::operator==(const PlayerChoices1& rhs) const = default;

} // namespace GameCore::GameEras::Reflection
