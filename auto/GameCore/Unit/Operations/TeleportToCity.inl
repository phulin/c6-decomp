#pragma once
#include "GameCore/Unit/Operations/TeleportToCity.hpp"
namespace GameCore::Unit::Operations {
inline TeleportToCity::TeleportToCity() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
