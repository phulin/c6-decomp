#include "GameCore/City/Districts/Production.hpp"
#include "GameEffects/Collections/TeamDistricts.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ExternalTypes.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2570d90
TeamDistricts::TeamDistricts(Simulation::Modifiers::Collections::Roster& data)
    : RosterCollection(data) {}

// Linux XP2 RVA 0x23a0230
// Linux XP2 RVA 0x23a02a0
TeamDistricts::~TeamDistricts() {
    Disconnect();
}

// Linux XP2 RVA 0x23a02c0
const char* TeamDistricts::GetTypeName() { return "COLLECTION_TEAM_DISTRICTS"; }

// Linux XP2 RVA 0x23a02d0
void TeamDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a02e0
bool TeamDistricts::GetItems(Simulation::Modifiers::Objects& items) {
    if (!data_.team_objects) return false;
    auto& objects = *data_.team_objects;
    auto& game = objects.world.grants.game;
    const auto& players = game.GetAlive();
    IModifierObject* object = GetOwner().get();
    const auto* owner = object ? object->QueryInterface<ITeamInterface>() : nullptr;
    if (!owner) return true;
    const auto team = int(owner->GetTeam());
    std::size_t count = 0;
    for (const auto id : players) {
        if (!game.turn_state(id).IsAlive() || game.GetTeam(id) != team) continue;
        const auto* player = game.GetPlayer(id);
        const auto* manager = player ? player->GetDistricts() : nullptr;
        if (!manager) continue;
        count += manager->GetCount();
    }
    items.reserve(count);
    for (const auto id : players) {
        if (!game.turn_state(id).IsAlive() || game.GetTeam(id) != team) continue;
        const auto* player = game.GetPlayer(id);
        if (!player) continue;
        (void)player->GetUnits();
        const auto* manager = player->GetDistricts();
        if (!manager) continue;
        for (auto it = manager->Begin(); it != manager->End(); ++it) {
            const auto* district = it->second;
            if (district->IsComplete() && !district->IsMarkedForDelete() && district->native)
                items.push_back(objects.MakeObject(district->native));
        }
    }
    return true;
}

// Linux XP2 RVA 0x23a04f0
bool TeamDistricts::OnInitialize() {
    if (!data_.team_objects) return false;
    auto& signals = data_.team_objects->world.grants.game.GetSignals();
    Disconnect();
    handles_[0] = signals.district_constructed.Subscribe(
        // Linux XP2 RVA 0x240e9e0
        [this](const auto*, bool) { OnDistrictConstructedOrDestroyed(); });
    handles_[1] = signals.district_destroyed.Subscribe(
        // Linux XP2 RVA 0x240eac0
        [this](const auto*) { OnDistrictConstructedOrDestroyed(); });
    return true;
}

// Linux XP2 RVA 0x23a0630
void TeamDistricts::OnDistrictConstructedOrDestroyed() {
    Invalidate();
}

} // namespace GameEffects::Collections
