#include "c6/initialization.hpp"
#include "c6/game_components.hpp"

#include <algorithm>

namespace c6 {

// Linux XP2 RVA 0x2003cb0
bool PlayerTurn::IsAlive() const noexcept {
    return alive;
}

// The influence-map component belongs to the external AI provider.
// Linux XP2 RVA 0x2b31a80
void PlayerTurnManager::UpdateInfluenceMap() {
    effects.Run(ActivationStep::update_influence_map);
}

} // namespace c6

namespace c6::initialization {

PlayerTurn& Initializer::turn_state(Id id) {
    return id == scratch_id ? scratch_turn : processor.players.at(id);
}

const PlayerTurn& Initializer::turn_state(Id id) const {
    return id == scratch_id ? scratch_turn : processor.players.at(id);
}

// The valid bit represents an occupied pointer slot, independent of life state.
// Linux XP2 RVA 0x1fcc1b0
Player* Initializer::GetPlayer(Id id) {
    if (!turn_state(id).valid) return nullptr;
    return id == scratch_id ? &scratch_player : &players[id];
}

// Linux XP2 RVA 0x256d6a0
const Player* Initializer::GetPlayer(Id id) const {
    if (!turn_state(id).valid) return nullptr;
    return id == scratch_id ? &scratch_player : &players[id];
}

// Linux XP2 RVA 0x2103ff0
bool Player::WasEverAlive() const noexcept {
    return ever_alive;
}

// Linux XP2 RVA 0x21e3b40
bool Player::IsScratch() const noexcept {
    return scratch;
}

// Linux XP2 RVA 0x28e4ea0
const Slot& Configuration::GetPlayerConfiguration(Hash index) const noexcept {
    return index < slots.size() ? slots[index] : fallback;
}

// Linux XP2 RVA 0x28ebce0
Id Slot::GetTeam() const noexcept {
    return team; // Decoded signed variant, -1 for an absent key.
}

// Linux XP2 RVA 0x2b315e0
const Slot& Initializer::GetConfiguration(Id id) const noexcept {
    return config.GetPlayerConfiguration(static_cast<Hash>(id));
}

// Linux XP2 RVA 0x2b31af0
Id Initializer::GetTeam(Id id) const noexcept {
    return GetConfiguration(id).GetTeam();
}

// Linux XP2 RVA 0x206d900
const std::vector<Id>& Initializer::GetAlive() const noexcept {
    return lists.alive;
}

// Linux XP2 RVA 0x206deb0
const std::vector<Id>& Initializer::GetAliveMajors() const noexcept {
    return lists.majors;
}

// Linux XP2 RVA 0x206e200
Hash Initializer::GetAliveMajorsCount() const noexcept {
    return static_cast<Hash>(lists.majors.size());
}

// Linux XP2 RVA 0x2b529e0
Player* Initializer::GetScratchPlayer(bool refresh) {
    if (!GetPlayer(scratch_id) || refresh) ManagerInitializePlayer(scratch_id, -1);
    return GetPlayer(scratch_id);
}

// Linux XP2 RVA 0x2b52a40
void Initializer::ReleaseScratchPlayer() {
    if (GetPlayer(scratch_id)) UninitializePlayer(scratch_id);
}

// Linux XP2 RVA 0x2b51910
void Initializer::DeallocateInstance(Id id, Player* instance) {
    if (id == -1 || !instance) return;
    const auto it = std::ranges::find(allocation, id);
    if (it != allocation.end()) {
        *it = -1;
        if (auto* manager = components ? components->ActiveManager() : nullptr) {
            manager->roster.at(id) = {};
            if (id < scratch_id) --manager->allocated;
        }
    }
    *instance = {};
    turn_state(id) = {};
}

// Linux XP2 RVA 0x2b51ec0
void Initializer::UninitializePlayer(Id id) {
    if (id == -1) return;
    auto* instance = GetPlayer(id);
    if (!instance) return;
    effects.Run(Step::uninitialize_player, id);
    DeallocateInstance(id, instance);
    InitializeLists();
    effects.Run(Step::player_removed, id);
}

// Linux XP2 RVA 0x2b51840
void Initializer::UninitializePlayerManager() {
    if (!manager_initialized) return;
    manager_initialized = false;
    for (Id id : allocation) {
        if (id == -1) continue;
        auto* instance = GetPlayer(id);
        if (!instance) continue;
        effects.Run(Step::uninitialize_player, id);
        DeallocateInstance(id, instance);
    }
    allocation.clear();
    processor.local_player = local_observer = -1;
    ClearLists();
}

} // namespace c6::initialization
