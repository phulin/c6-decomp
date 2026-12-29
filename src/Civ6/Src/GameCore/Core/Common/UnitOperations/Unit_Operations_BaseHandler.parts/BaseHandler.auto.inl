#pragma once
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
namespace GameCore::Unit::Operations {
inline BaseHandler::BaseHandler() noexcept = default;
}
namespace GameCore::Unit::Operations {
}
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
namespace GameCore::Unit::Operations {
inline uint BaseHandler::GetHash() const {
    return m_uiOperationTypeHash;
}
}
namespace GameCore::Unit::Operations {
inline bool BaseHandler::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = true;
    return false;
}
}
namespace GameCore::Unit::Operations {
inline void BaseHandler::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {}
}
namespace GameCore::Unit::Operations {
inline int BaseHandler::CalculateTimer(Unit::Instance * pkUnit, const Node & kNode, int iBaseTime, int iSteps) {
    return iBaseTime;
}
}
namespace GameCore::Unit::Operations {
inline SharedParameters::Instance * BaseHandler::EditParameters(SharedParameters::Instance * pkParameters) const {
    return pkParameters;
}
}
namespace GameCore::Unit::Operations {
inline const SharedParameters::Instance * BaseHandler::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return pkParameters;
}
}
namespace GameCore::Unit::Operations {
inline bool BaseHandler::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    return false;
}
}
