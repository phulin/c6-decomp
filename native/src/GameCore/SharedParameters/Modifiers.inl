#pragma once

#include "GameCore/SharedParameters/Instance.hpp"

// Linux XP2 RVA 0x21a3950
inline void GameCore::SharedParameters::Instance::SetModifiers(uint uiValue) {
    this->uiModifiers = uiValue;
}
