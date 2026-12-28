#pragma once
#include "GameCore/Unit/Operations/ProcessingData.hpp"
namespace GameCore::Unit::Operations {
inline ProcessingData::ProcessingData()
    : iSteps(0), iETA(0), kLastValidLocation(), bDone(false), bSegmentDone(false), bAction(false),
      bTeleported(false) {}
}
