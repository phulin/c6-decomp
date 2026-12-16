#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "Serialization/ArrayStream.hpp"

#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace GameCore::Player {

// Linux XP2 RVA 0x2b550f0
NameManager::NameManager(Simulation::Initialization::StartingGrants& source, Simulation::Initialization::Id player,
                         Instance* parent, Simulation::ArchiveSync* sync)
    : m_syncArchive(*this, "PlayerNameManager", sync), m_pPlayer(parent), grants(source), owner(player) {}

// Linux XP2 RVA 0x2b33f50
NameManager::~NameManager() = default;

const NameManager::Counts& NameManager::UsageCounts() const { return m_aiCitizenNameUsageCount.m_value; }
NameManager::Counts& NameManager::EditUsageCounts() { return m_aiCitizenNameUsageCount.edit(); }

// Linux XP2 RVA 0x2b551b0
void NameManager::Initialize() {
    m_syncArchive.SetID(ComponentID{GameCore::PlayerTypes(m_pPlayer->GetID()), 0, ComponentID::PLAYER_CITYNAMEMANAGER}.GetBits());
    EditUsageCounts().clear();
    PadNameUsageCount();
}

// Linux XP2 RVA 0x2b55210
void NameManager::Uninitialize() { m_syncArchive.SetID(Simulation::Initialization::none); }

// Linux XP2 RVA 0x2b55040
void NameManager::PadNameUsageCount() {
    const auto& config = grants.game.GetConfiguration(owner);
    if (config.civilization == Simulation::Initialization::none || !config.IsMajor()) return;
    auto& state = grants.State(owner);
    if (UsageCounts().size() < state.names.size())
        EditUsageCounts().resize(state.names.size());
}

// Linux XP2 RVA 0x2b55220
Simulation::Initialization::Id NameManager::GetNextCitizenNameIndex(Simulation::Initialization::Id source) {
    using Simulation::Initialization::Id;
    using Simulation::Initialization::WeightedChoice;
    const auto& state = grants.State(owner);
    if (state.names.empty()) return -1;
    const auto count = std::min<std::size_t>(state.names.size(), UsageCounts().size());
    std::vector<WeightedChoice> pool;
    Id minimum = INT32_MAX;
    // Equivalent to trying successive use counts from zero, preserving row order.
    for (std::size_t i = 0; i < count; ++i) {
        const auto [female, modern] = state.names[i];
        const bool eligible = source == 0 || (source == 1 && female) || (source == 2 && !female) ||
            (source == 3 && female && !modern) || (source == 4 && !female && !modern) ||
            (source == 5 && female && modern) || (source == 6 && !female && modern);
        const Id uses = UsageCounts()[i];
        if (!eligible || uses < 0 || uses > minimum) continue;
        if (uses < minimum) {
            pool.clear();
            minimum = uses;
        }
        pool.push_back({static_cast<Id>(i), 1});
    }
    if (pool.empty()) throw std::invalid_argument("no eligible citizen names");
    const Id index = grants.ChooseByWeight(pool);
    EditUsageCounts()[index] = static_cast<std::int16_t>(UsageCounts()[index] + 1);
    return index;
}

// Linux XP2 RVA 0x2b55510
const char* NameManager::GetNextCitizenName(Simulation::Initialization::Id source) {
    const auto index = GetNextCitizenNameIndex(source);
    return index < 0 ? "" : GetCitizenNameFromIndex(index);
}

// Linux XP2 RVA 0x2b55540
const char* NameManager::GetCitizenNameFromIndex(Simulation::Initialization::Id index) const {
    return Simulation::Initialization::Hash(index) < keys.size() ? keys[index].c_str() : "";
}

// Linux XP2 RVA 0x2b555d0
Simulation::Initialization::Id NameManager::GetIndexFromCitizenName(const char* key) const {
    if (!key) throw std::invalid_argument("missing citizen name key");
    for (std::size_t i = 0; i < keys.size(); ++i)
        if (!std::strcmp(key, keys[i].c_str())) return Simulation::Initialization::Id(i);
    return -1;
}

// Linux XP2 RVA 0x2b54eb0
std::ostream& operator<<(std::ostream& out, const NameManager& names) {
    const auto& values = names.UsageCounts();
    if (values.size() > INT32_MAX) throw std::length_error("too many citizen name counters");
    Simulation::MessageStream::Write(out, Simulation::Initialization::Id{2});
    Simulation::MessageStream::Write(out, Simulation::Initialization::Hash(values.size()));
    Simulation::MessageStream::WriteArray(out, values);
    return out;
}

// Linux XP2 RVA 0x2b54f20
std::istream& operator>>(std::istream& in, NameManager& names) {
    auto& values = names.EditUsageCounts();
    values.clear();
    Simulation::Initialization::Id version;
    Simulation::MessageStream::Read(in, version);
    Simulation::Initialization::Id count;
    if (version == 1) {
        // XP2 consumes the old short array into temporary storage and discards it.
        Simulation::MessageStream::Read(in, count);
        if (count < 0) throw std::invalid_argument("negative legacy name count");
        Simulation::MessageStream::ReadArray(in, std::span<std::int16_t>{});
    }
    Simulation::MessageStream::Read(in, count);
    if (count < 0) throw std::invalid_argument("negative citizen name count");
    values.resize(count);
    Simulation::MessageStream::ReadArray(in, values);
    names.PadNameUsageCount();
    return in;
}

} // namespace GameCore::Player
