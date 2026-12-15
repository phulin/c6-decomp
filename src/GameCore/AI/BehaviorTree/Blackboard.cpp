#include "GameCore/AI/BehaviorTree/Blackboard.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c48b0
Blackboard::JobHolder::~JobHolder() = default;

// Linux XP2 RVA 0x26c4460
Blackboard::Blackboard() : m_jobIndex(1) {
    std::apply([this](auto&... list) {
        int i = 0;
        ((m_indexer[i++] = &list), ...);
    }, lists(*this));
}

// Linux XP2 RVA 0x26c4740
void Blackboard::Initialize() {
    std::apply([](auto&... list) { (list.reserve(20), ...); }, lists(*this));
}

// Linux XP2 RVA 0x26c4810
void Blackboard::Clear() {
    std::apply([](auto&... list) { (list.clear(), ...); }, lists(*this));
    m_dataStringTable.Clear();
    m_jobs.clear();
}

// Linux XP2 RVA 0x26c48c0
void Blackboard::CleanJobs(int currentTurn) {
    std::erase_if(m_jobs, [currentTurn](const JobHolder& job) { return job.Turn < currentTurn; });
}

// Linux XP2 RVA 0x26c4920
int Blackboard::AddJobs(Platform::Job* jobs, int currentTurn) {
    JobHolder entry;
    entry.JobNumber = m_jobIndex;
    m_jobIndex = static_cast<int>(static_cast<unsigned>(m_jobIndex) + 1);
    entry.Turn = currentTurn;
    entry.Jobs = jobs;
    m_jobs.push_back(entry);
    return entry.JobNumber;
}

// Linux XP2 RVA 0x26c4990
Platform::Job* Blackboard::GetJobs(int jobNumber) {
    for (const auto& entry : m_jobs)
        if (entry.JobNumber == jobNumber) return entry.Jobs;
    return nullptr;
}

// Linux XP2 RVA 0x26c4270
std::string Blackboard::toString() const {
    std::string result;
    result.reserve(64);
    return result;
}

// Linux XP2 RVA 0x26c38f0
void Blackboard::Write(std::ostream& out, const Catalogs& catalogs) const {
    board_stream::Write(out, 3u);
    m_dataStringTable.Write(out);
    std::apply([&](const auto&... list) {
        int i = 0;
        (list.Serialize(out, list, catalogs[i++]), ...);
    }, lists(*this));
    board_stream::Write(out, m_jobIndex);
}

// Linux XP2 RVA 0x26c3a00
void Blackboard::Read(std::istream& in, const Catalogs& catalogs) {
    unsigned version;
    board_stream::Read(in, version);
    m_dataStringTable.Read(in);
    if (version <= 2) throw std::runtime_error("unsupported legacy blackboard");
    std::apply([&](auto&... list) {
        int i = 0;
        (list.Deserialize(in, list, catalogs[i++]), ...);
    }, lists(*this));
    board_stream::Read(in, m_jobIndex);
}

// Linux XP2 RVA 0x26c5190
Blackboard::JobHolder::JobHolder() : Jobs(nullptr) {}

} // namespace GameCore::AI::BehaviorTree
