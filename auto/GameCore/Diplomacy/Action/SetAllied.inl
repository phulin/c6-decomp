#pragma once
#include "GameCore/Diplomacy/Action/SetAllied.hpp"
namespace GameCore::Diplomacy::Action {
inline void SetAllied::Process() {}
}
namespace GameCore::Diplomacy::Action {
inline SetAllied::SetAllied(Types::Type eType)
    : Instance(eType), m_bState(false) {}
}
