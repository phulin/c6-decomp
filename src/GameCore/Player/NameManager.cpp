#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "Serialization/ArrayStream.hpp"

#include <cstring>
#include <stdexcept>

namespace GameCore::Player {

// Linux XP2 RVA 0x2b550f0
NameManager::NameManager(Simulation::Initialization::StartingGrants& grants, Simulation::Initialization::Id owner, std::span<const std::string> keys)
    : grants(grants), owner(owner), keys(keys) {
    grants.State(owner).name_counts.clear();
}

// Linux XP2 RVA 0x2b551b0
void NameManager::Initialize() {
    archive_id = ComponentID{GameCore::PlayerTypes(owner), 0, ComponentID::PLAYER_CITYNAMEMANAGER}.GetBits();
    grants.State(owner).name_counts.clear();
    PadNameUsageCount();
}

// Linux XP2 RVA 0x2b55210
void NameManager::Uninitialize() { archive_id = Simulation::Initialization::none; }

// Linux XP2 RVA 0x2b55040
void NameManager::PadNameUsageCount() {
    const auto& config = grants.game.GetConfiguration(owner);
    if (config.civilization == Simulation::Initialization::none || !config.IsMajor()) return;
    auto& state = grants.State(owner);
    if (state.name_counts.size() < state.names.size())
        state.name_counts.resize(state.names.size());
}

// Linux XP2 RVA 0x2b55510
const char* NameManager::GetNextCitizenName(Simulation::Initialization::Id source) {
    const auto index = grants.GetNextCitizenNameIndex(owner, source);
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
    const auto& values = names.grants.State(names.owner).name_counts;
    if (values.size() > INT32_MAX) throw std::length_error("too many citizen name counters");
    Simulation::MessageStream::Write(out, Simulation::Initialization::Id{2});
    Simulation::MessageStream::Write(out, Simulation::Initialization::Hash(values.size()));
    Simulation::MessageStream::WriteArray(out, values);
    return out;
}

// Linux XP2 RVA 0x2b54f20
std::istream& operator>>(std::istream& in, NameManager& names) {
    auto& values = names.grants.State(names.owner).name_counts;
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

// XP2 pending 0x2b33f50
void NameManager::Destruct() {
    /* XP2 assembly
    0x2b33f50: push   rbx
    0x2b33f51: mov    rbx,rdi
    0x2b33f54: lea    rdi,[rbx+0xa0]
    0x2b33f5b: call   1f12ec0 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::NameManager>::~FAutoVariable()@plt>
    0x2b33f60: mov    rdi,rbx
    0x2b33f63: pop    rbx
    0x2b33f64: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    ::xp2::unimplemented(0x2b33f50);
}

} // namespace GameCore::Player
