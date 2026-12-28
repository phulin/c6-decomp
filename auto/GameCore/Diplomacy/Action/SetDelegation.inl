#pragma once
#include "GameCore/Diplomacy/Action/SetDelegation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
namespace GameCore::Diplomacy::Action {
inline SetDelegation::SetDelegation(Types::Type eType)
    : Instance(eType), m_bState(false) {}
}
