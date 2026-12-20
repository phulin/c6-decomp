#include "GameCore/AI/BehaviorTree/Blackboard.inl"
#include "GameCore/AI/BehaviorTree/DataEntry.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c5190
Blackboard::JobHolder::JobHolder() : Jobs(nullptr) {}

// Linux XP2 RVA 0x26c48b0
Blackboard::JobHolder::~JobHolder() = default;

// Linux XP2 RVA 0x26c4460
Blackboard::Blackboard() : m_jobIndex(1) {
    m_indexer[0] = &m_unitsData;
    m_indexer[1] = &m_techsData;
    m_indexer[2] = &m_buildingData;
    m_indexer[3] = &m_intData;
    m_indexer[4] = &m_boolData;
    m_indexer[5] = &m_plotData;
    m_indexer[6] = &m_stringData;
    m_indexer[7] = &m_improvementsData;
    m_indexer[8] = &m_idData;
    m_indexer[9] = &m_fixedPointData;
    m_indexer[10] = &m_districtsData;
    m_indexer[11] = &m_civicsData;
}

// Linux XP2 RVA 0x26c46a0
Blackboard::~Blackboard() = default;

// Linux XP2 RVA 0x26c4810
void Blackboard::Clear() {
    m_unitsData.clear();
    m_techsData.clear();
    m_buildingData.clear();
    m_intData.clear();
    m_boolData.clear();
    m_plotData.clear();
    m_stringData.clear();
    m_improvementsData.clear();
    m_idData.clear();
    m_fixedPointData.clear();
    m_districtsData.clear();
    m_civicsData.clear();
    m_dataStringTable.Clear();
    m_jobs.clear();
}

// Linux XP2 RVA 0x26c4990
::Platform::Job * Blackboard::GetJobs(int jobNumber) {
    for (const auto& entry : m_jobs)
        if (entry.JobNumber == jobNumber) return entry.Jobs;
    return nullptr;
}

} // namespace GameCore::AI::BehaviorTree
