#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct CitySiteEvaluation; }
namespace GameCore::AI { struct PlotEvaluation; }
namespace GameCore::Player { class Instance; }

#include "FixedPointT.hpp"

namespace GameCore::AI::SiteEvaluators {

using EvalFunc = std::function<FixedPointT<8> (const GameCore::AI::CitySiteEvaluation &, const GameCore::AI::PlotEvaluation &, const GameCore::Player::Instance &)>;

} // namespace GameCore::AI::SiteEvaluators
