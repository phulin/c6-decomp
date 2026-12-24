#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x1fe4df0
inline int GameCore::Unit::Instance::GetBarbarianTribeIndex() const {
    return m_iBarbarianTribeIndex.get();
}
