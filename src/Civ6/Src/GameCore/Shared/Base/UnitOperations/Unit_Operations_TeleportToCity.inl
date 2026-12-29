#pragma once

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db8d60
inline Types::TypeHash TeleportToCity::GetOperationHash() {
    return Types::TypeHash::TELEPORT_TO_CITY;
}

} // namespace GameCore::Unit::Operations
