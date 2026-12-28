#pragma once
#include "GameCore/Diplomacy/Action/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Statement/RenewAlliance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Diplomacy::Action {
inline RenewAlliance::RenewAlliance(Types::Type eType)
    : Instance(eType), m_bState(false) {}
}
