#pragma once
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"
namespace GameCore::Unit::Commands {
inline HeroBaseHandler::HeroBaseHandler()
    : m_bRequiresFullMovement(false), m_bRequiresAnyMovement(true), m_bEndsTurn(true),
      m_bOneUsePerTurn(false), m_iChargesRequired(1), m_iMovesCost(0), m_iGrievances(0),
      m_eProgressionModel(CostProgressionModels::NO_COST_PROGRESSION) {}
}
