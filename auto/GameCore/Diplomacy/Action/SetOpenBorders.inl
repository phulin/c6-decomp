#pragma once
#include "GameCore/Diplomacy/Action/SetOpenBorders.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
namespace GameCore::Diplomacy::Action {
inline SetOpenBorders::SetOpenBorders(Types::Type eType)
    : Instance(eType), m_bState(false) {}
}
