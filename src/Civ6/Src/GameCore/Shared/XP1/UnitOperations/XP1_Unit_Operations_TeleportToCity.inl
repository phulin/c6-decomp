#pragma once

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc1ff0
inline Types::TypeHash TeleportToCity::GetOperationHash() {
    return Types::TypeHash::TELEPORT_TO_CITY;
}

} // namespace GameCore::Unit::Operations::XP1
