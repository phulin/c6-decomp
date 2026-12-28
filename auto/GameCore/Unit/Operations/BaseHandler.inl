#pragma once
#include "GameCore/Unit/Operations/BaseHandler.hpp"
#include "GameCore/Unit/Operations/BaseHandler.inl"
namespace GameCore::Unit::Operations {
inline BaseHandler::BaseHandler() noexcept = default;
}
namespace GameCore::Unit::Operations {
}
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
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
