#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetPromise.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Diplomacy::Action {
inline SetPromise::SetPromise(Types::Type eType)
    : Instance(eType), m_ePromiseType(PromiseTypes::NO_PROMISE),
      m_iTurnPromiseMade(-1), m_bPromiseTurnedDown(false) {}
}
