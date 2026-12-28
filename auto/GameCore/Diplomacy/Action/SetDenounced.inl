#pragma once
#include "GameCore/Diplomacy/Action/SetDenounced.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Diplomacy::Action {
inline SetDenounced::SetDenounced(Types::Type eType)
    : Instance(eType), m_bState(false) {}
}
