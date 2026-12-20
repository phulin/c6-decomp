#include "GameEffects/Collections/TeamCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ExternalTypes.hpp"
#include "GameCore/City/Transfer.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x25704c0
TeamCities::TeamCities(Simulation::Modifiers::Collections::Roster& data)
    : RosterCollection(data) {}

// Linux XP2 RVA 0x239fe30
// Linux XP2 RVA 0x239fea0
TeamCities::~TeamCities() {
    Disconnect();
}

// Linux XP2 RVA 0x239fec0
const char* TeamCities::GetTypeName() { return "COLLECTION_TEAM_CITIES"; }

// Linux XP2 RVA 0x239fed0
void TeamCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x239fee0
bool TeamCities::GetItems(Simulation::Modifiers::Objects& items) {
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
        const auto row = objects.world.players.find(id);
        if (row == objects.world.players.end()) continue;
        const auto* manager = &row->second;
        count += manager->Size();
    }
    items.reserve(count);
    for (const auto id : players) {
        if (!game.turn_state(id).IsAlive() || game.GetTeam(id) != team) continue;
        const auto row = objects.world.players.find(id);
        if (row == objects.world.players.end()) continue;
        const auto* manager = &row->second;
        for (auto it = manager->Begin(); it != manager->End(); ++it) {
            const auto& city = it->second;
            if (!city.IsDelayedDeath()) items.push_back(objects.MakeObject(&city));
        }
    }
    return true;
}

namespace {
bool Transferring(const GameCore::City::Placement& world, const GameCore::City::Instance& city) {
    if (!world.transfers) return false;
    const auto& states = world.transfers->states.at(city.key.owner);
    const auto it = states.find(city.key.id);
    return it != states.end() && it->second.IsTransferring();
}
} // namespace

// Linux XP2 RVA 0x23a00e0
bool TeamCities::OnInitialize() {
    if (!data_.team_objects) return false;
    auto& signals = data_.team_objects->world.grants.game.GetSignals();
    Disconnect();
    handles_[0] = signals.city_built.Subscribe(
        // Linux XP2 RVA 0x240e800
        [this](const auto* city, bool) {
            if (!Transferring(data_.team_objects->world, *city)) OnCityBuiltOrDestroyed();
        });
    handles_[1] = signals.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x240e8f0
        [this](const auto* city) {
            if (!Transferring(data_.team_objects->world, *city)) OnCityBuiltOrDestroyed();
        });
    return true;
}

// Linux XP2 RVA 0x23a0220
void TeamCities::OnCityBuiltOrDestroyed() {
    Invalidate();
}

} // namespace GameEffects::Collections
