#pragma once
#include "GameCore/Diplomacy/Action/SetPromise.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Diplomacy::Action {
inline SetPromise::SetPromise(Types::Type eType)
    : Instance(eType), m_ePromiseType(PromiseTypes::NO_PROMISE),
      m_iTurnPromiseMade(-1), m_bPromiseTurnedDown(false) {}
}
