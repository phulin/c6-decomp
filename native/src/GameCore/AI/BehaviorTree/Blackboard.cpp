#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/BehaviorTree/Blackboard.inl"
#include "GameCore/AI/BehaviorTree/DataEntry.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Serialization/Sequence.inl"
#include <stdexcept>

namespace Serialization {

template<class T>
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::BlackboardData<T>& entry) {
    GameCore::AI::BehaviorTree::BlackboardData<T>::Serialize(stream, entry);
    return stream;
}

template<class T>
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::BlackboardVector<T>& entries) {
    GameCore::AI::BehaviorTree::BlackboardVector<T>::Serialize(stream, entries);
    return stream;
}

template<class T>
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::BlackboardData<T>& entry) {
    GameCore::AI::BehaviorTree::BlackboardData<T>::Deserialize(stream, entry);
    return stream;
}

template<class T>
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::BlackboardVector<T>& entries) {
    GameCore::AI::BehaviorTree::BlackboardVector<T>::Deserialize(stream, entries);
    return stream;
}

} // namespace Serialization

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

// Linux XP2 RVA 0x26c4740
void Blackboard::Initialize() {
    m_unitsData.reserve(20);
    m_techsData.reserve(20);
    m_buildingData.reserve(20);
    m_intData.reserve(20);
    m_boolData.reserve(20);
    m_plotData.reserve(20);
    m_stringData.reserve(20);
    m_improvementsData.reserve(20);
    m_idData.reserve(20);
    m_fixedPointData.reserve(20);
    m_districtsData.reserve(20);
    m_civicsData.reserve(20);
}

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

// Linux XP2 RVA 0x26c48c0
void Blackboard::CleanJobs() {
    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    for (auto job = m_jobs.begin(); job != m_jobs.end(); ++job) {
        if (job->Turn < turn)
            job = m_jobs.erase(job) - 1;
    }
}

// Linux XP2 RVA 0x26c4920
int Blackboard::AddJobs(::Platform::Job* jobs) {
    JobHolder entry;
    entry.JobNumber = m_jobIndex++;
    entry.Turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    entry.Jobs = jobs;
    m_jobs.push_back(entry);
    return entry.JobNumber;
}

// Linux XP2 RVA 0x26c4990
::Platform::Job * Blackboard::GetJobs(int jobNumber) {
    for (const auto& entry : m_jobs)
        if (entry.JobNumber == jobNumber) return entry.Jobs;
    return nullptr;
}

// Linux XP2 RVA 0x26c4270
AutoVariableString Blackboard::toString() const {
    AutoVariableString result;
    result.reserve(0x40);
    return result;
}

// Linux XP2 RVA 0x26c38f0
void Blackboard::Write(Serialization::OStream& stream) const {
    stream << 3u;
    stream << m_dataStringTable;
    stream << m_unitsData;
    stream << m_techsData;
    stream << m_buildingData;
    stream << m_intData;
    stream << m_boolData;
    stream << m_plotData;
    stream << m_stringData;
    stream << m_improvementsData;
    stream << m_idData;
    stream << m_fixedPointData;
    stream << m_districtsData;
    stream << m_civicsData;
    stream << m_jobIndex;
}

// Linux XP2 RVA 0x26c3a00
void Blackboard::Read(Serialization::IStream& stream) {
    uint version;
    stream >> version;
    if (version != 3) throw std::runtime_error("Unsupported behavior tree blackboard version");
    stream >> m_dataStringTable;
    stream >> m_unitsData;
    stream >> m_techsData;
    stream >> m_buildingData;
    stream >> m_intData;
    stream >> m_boolData;
    stream >> m_plotData;
    stream >> m_stringData;
    stream >> m_improvementsData;
    stream >> m_idData;
    stream >> m_fixedPointData;
    stream >> m_districtsData;
    stream >> m_civicsData;
    stream >> m_jobIndex;
}

} // namespace GameCore::AI::BehaviorTree
