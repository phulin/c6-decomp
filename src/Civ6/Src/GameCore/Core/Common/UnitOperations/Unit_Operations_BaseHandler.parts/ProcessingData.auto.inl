#pragma once
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
namespace GameCore::Unit::Operations {
inline ProcessingData::ProcessingData()
    : iSteps(0), iETA(0), kLastValidLocation(), bDone(false), bSegmentDone(false), bAction(false),
      bTeleported(false) {}
}
