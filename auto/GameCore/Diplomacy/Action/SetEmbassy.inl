#pragma once
#include "GameCore/Diplomacy/Action/SetEmbassy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
namespace GameCore::Diplomacy::Action {
inline SetEmbassy::SetEmbassy(Types::Type eType)
    : Instance(eType), m_bState(false) {}
}
