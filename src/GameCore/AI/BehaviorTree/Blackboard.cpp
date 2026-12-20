#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/AIRecordStream.hpp"
#include "Serialization/Stream.hpp"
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

namespace {
struct BoardCatalogs {
    std::array<std::vector<unsigned>, dataTypeCount> hashes;
    Blackboard::Catalogs lists{};

    BoardCatalogs() {
        using namespace Definitions;
        using enum DataTypes;
        if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
            throw std::invalid_argument("missing XP2 blackboard definitions");
        auto add = [&](DataTypes type, const auto& definitions) {
            auto& keys = hashes[unsigned(type)];
            for (const auto& row : definitions) keys.push_back(row->GetTypeHash());
            lists[unsigned(type)] = keys;
        };
        add(UNIT_LIST, GetUnitDefinitions());
        add(TECH_LIST, GetTechnologyDefinitions());
        add(BUILDING_LIST, GetBuildingDefinitions());
        add(IMPROVEMENT_LIST, GetImprovementDefinitions());
        add(DISTRICT_LIST, GetDistrictDefinitions());
        add(CIVICS_LIST, GetCivicDefinitions());
    }
};
} // namespace

// Linux XP2 RVA 0x26c38f0
void Blackboard::Write(Serialization::OStream& stream) const {
    auto& out = stream.bytes;
    board_stream::Write(out, 3u);
    stream << m_dataStringTable;
    BoardCatalogs catalogs;
    std::apply([&](const auto&... list) {
        int i = 0;
        (list.Serialize(out, list, catalogs.lists[i++]), ...);
    }, lists(*this));
    board_stream::Write(out, m_jobIndex);
}

// Linux XP2 RVA 0x26c3a00
void Blackboard::Read(Serialization::IStream& stream) {
    auto& in = stream.bytes;
    unsigned version;
    board_stream::Read(in, version);
    stream >> m_dataStringTable;
    if (version <= 2) throw std::runtime_error("unsupported legacy blackboard");
    BoardCatalogs catalogs;
    std::apply([&](auto&... list) {
        int i = 0;
        (list.Deserialize(in, list, catalogs.lists[i++]), ...);
    }, lists(*this));
    board_stream::Read(in, m_jobIndex);
}

// Linux XP2 RVA 0x26c5190
Blackboard::JobHolder::JobHolder() : Jobs(nullptr) {}

} // namespace GameCore::AI::BehaviorTree

namespace Serialization {

// Linux XP2 RVA 0x26c38d0
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::Blackboard& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26c39e0
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::Blackboard& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization
