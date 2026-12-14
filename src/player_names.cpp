#include "c6/player_names.hpp"

#include "c6/array_stream.hpp"

#include <cstring>
#include <stdexcept>

namespace c6::initialization {

// Linux XP2 RVA 0x2b550f0
NameManager::NameManager(StartingGrants& grants, Id owner, std::span<const std::string> keys)
    : grants(grants), owner(owner), keys(keys) {
    grants.State(owner).name_counts.clear();
}

// Linux XP2 RVA 0x2b551b0
void NameManager::Initialize() {
    archive_id = NotificationTarget{std::int16_t(owner), 0x16, 0}.GetBits();
    grants.State(owner).name_counts.clear();
    PadNameUsageCount();
}

// Linux XP2 RVA 0x2b55210
void NameManager::Uninitialize() { archive_id = none; }

// Linux XP2 RVA 0x2b55040
void NameManager::PadNameUsageCount() {
    const auto& config = grants.game.GetConfiguration(owner);
    if (config.civilization == none || !config.IsMajor()) return;
    auto& state = grants.State(owner);
    if (state.name_counts.size() < state.names.size())
        state.name_counts.resize(state.names.size());
}

// Linux XP2 RVA 0x2b55510
const char* NameManager::GetNextCitizenName(Id source) {
    const auto index = grants.GetNextCitizenNameIndex(owner, source);
    return index < 0 ? "" : GetCitizenNameFromIndex(index);
}

// Linux XP2 RVA 0x2b55540
const char* NameManager::GetCitizenNameFromIndex(Id index) const {
    return Hash(index) < keys.size() ? keys[index].c_str() : "";
}

// Linux XP2 RVA 0x2b555d0
Id NameManager::GetIndexFromCitizenName(const char* key) const {
    if (!key) throw std::invalid_argument("missing citizen name key");
    for (std::size_t i = 0; i < keys.size(); ++i)
        if (!std::strcmp(key, keys[i].c_str())) return Id(i);
    return -1;
}

// Linux XP2 RVA 0x2b54eb0
std::ostream& operator<<(std::ostream& out, const NameManager& names) {
    const auto& values = names.grants.State(names.owner).name_counts;
    if (values.size() > INT32_MAX) throw std::length_error("too many citizen name counters");
    message_stream::Write(out, Id{2});
    message_stream::Write(out, Hash(values.size()));
    message_stream::WriteArray(out, values);
    return out;
}

// Linux XP2 RVA 0x2b54f20
std::istream& operator>>(std::istream& in, NameManager& names) {
    auto& values = names.grants.State(names.owner).name_counts;
    values.clear();
    Id version;
    message_stream::Read(in, version);
    Id count;
    if (version == 1) {
        // XP2 consumes the old short array into temporary storage and discards it.
        message_stream::Read(in, count);
        if (count < 0) throw std::invalid_argument("negative legacy name count");
        message_stream::ReadArray(in, std::span<std::int16_t>{});
    }
    message_stream::Read(in, count);
    if (count < 0) throw std::invalid_argument("negative citizen name count");
    values.resize(count);
    message_stream::ReadArray(in, values);
    names.PadNameUsageCount();
    return in;
}

} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Player::NameManager
// XP2 pending 0x2b33f50
c6::initialization::NameManager::~NameManager() {
    /* XP2 assembly
    0x2b33f50: push   rbx
    0x2b33f51: mov    rbx,rdi
    0x2b33f54: lea    rdi,[rbx+0xa0]
    0x2b33f5b: call   1f12ec0 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::NameManager>::~FAutoVariable()@plt>
    0x2b33f60: mov    rdi,rbx
    0x2b33f63: pop    rbx
    0x2b33f64: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x2b33f50";
}
#endif // XP2 scaffold
