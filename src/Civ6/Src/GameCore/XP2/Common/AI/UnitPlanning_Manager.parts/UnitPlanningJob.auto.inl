#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/UnitPlanningJob.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/UnitPlanningJob.inl"
namespace GameCore::AI::Planning {
inline UnitPlanningJob::UnitPlanningJob() : m_planners(nullptr), m_availablePlanners(nullptr) {}
}
