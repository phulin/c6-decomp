#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Control {

enum class ContractType : int { CreateUnit = 0, ResearchTech = 1, ResearchCivic = 2, PurchasePlot = 3, DiplomaticAction = 4, };

} // namespace GameCore::AI::Control
