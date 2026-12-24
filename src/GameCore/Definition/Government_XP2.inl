#pragma once

#include "GameCore/Definition/Government_XP2.hpp"

// Linux XP2 RVA 0x21d5bf0
inline int32 GameCore::Definition::Government_XP2::GetFavor() const {
    return m_Favor;
}
