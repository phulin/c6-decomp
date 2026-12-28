#pragma once
#include "GameCore/AI/BehaviorTree/Blackboard.hpp"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/BehaviorTree/Blackboard.inl"
#include "GameCore/AI/BehaviorTree/BuildingPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/CivicPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/DataEntry.hpp"
#include "GameCore/AI/BehaviorTree/DistrictPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/IdPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/ImprovementPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/TechPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/UnitPriorityList.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Serialization/Sequence.inl"
namespace GameCore::AI::BehaviorTree {
inline int Blackboard::AddJobs(::Platform::Job* jobs) {
    JobHolder entry;
    entry.JobNumber = m_jobIndex++;
    entry.Turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    entry.Jobs = jobs;
    m_jobs.push_back(entry);
    return entry.JobNumber;
}
}
namespace GameCore::AI::BehaviorTree {
inline ::Platform::Job * Blackboard::GetJobs(int jobNumber) {
    for (const auto& entry : m_jobs)
        if (entry.JobNumber == jobNumber) return entry.Jobs;
    return nullptr;
}
}
namespace GameCore::AI::BehaviorTree {
inline AutoVariableString Blackboard::toString() const {
    AutoVariableString result;
    result.reserve(0x40);
    return result;
}
}
