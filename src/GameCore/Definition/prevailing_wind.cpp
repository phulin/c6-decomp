#include "GameCore/Definition/prevailing_wind.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205c70
void PrevailingWind::SetDirectionType(const char* directionType) {
    m_DirectionType = directionType ? directionType : "";
}

// Linux XP2 RVA 0x2241f40
PrevailingWind::PrevailingWind() = default;

// Linux XP2 RVA 0x227ea40
// Linux XP2 RVA 0x227ea70
PrevailingWind::~PrevailingWind() = default;

// Linux XP2 RVA 0x231d550
void PrevailingWind::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
