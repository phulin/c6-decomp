#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { struct CitySiteEvaluation; }
namespace GameCore::AI { struct PlotEvaluation; }
namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

namespace GameCore::AI::SiteEvaluators {

using EvalFunc = std::function<FixedPointT<8> (const GameCore::AI::CitySiteEvaluation &, const GameCore::AI::PlotEvaluation &, const GameCore::Player::Instance &)>;

} // namespace GameCore::AI::SiteEvaluators
