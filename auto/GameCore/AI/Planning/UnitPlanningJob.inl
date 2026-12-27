#pragma once
#include "GameCore/AI/Planning/UnitPlanningJob.hpp"
#include "GameCore/AI/Planning/UnitPlanningJob.inl"
namespace GameCore::AI::Planning {
inline UnitPlanningJob::UnitPlanningJob() : m_planners(nullptr), m_availablePlanners(nullptr) {}
}
