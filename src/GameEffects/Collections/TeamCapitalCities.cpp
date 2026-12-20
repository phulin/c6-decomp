#include "GameEffects/Collections/TeamCapitalCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ExternalTypes.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2465b10
TeamCapitalCities::TeamCapitalCities(Simulation::Modifiers::Collections::Roster& data)
    : RosterCollection(data) {}

// Linux XP2 RVA 0x23425a0
// Linux XP2 RVA 0x2342610
TeamCapitalCities::~TeamCapitalCities() {
    Disconnect();
}

// Linux XP2 RVA 0x2342630
const char* TeamCapitalCities::GetTypeName() { return "COLLECTION_TEAM_CAPITAL_CITIES"; }

// Linux XP2 RVA 0x2342640
void TeamCapitalCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2342650
bool TeamCapitalCities::GetItems(Simulation::Modifiers::Objects& items) {
    if (!data_.team_objects) return false;
    auto& objects = *data_.team_objects;
    auto& game = objects.world.grants.game;
    const auto& players = game.GetAlive();
    IModifierObject* object = GetOwner().get();
    const auto* owner = object ? object->QueryInterface<ITeamInterface>() : nullptr;
    if (!owner) return true;
    const auto team = int(owner->GetTeam());
    items.reserve(players.size());
    for (const auto id : players) {
        if (!game.turn_state(id).IsAlive() || game.GetTeam(id) != team) continue;
        const auto row = objects.world.players.find(id);
        if (row == objects.world.players.end()) continue;
        const auto* manager = &row->second;
        for (auto it = manager->Begin(); it != manager->End(); ++it) {
            const auto& city = it->second;
            if (city.IsCapital() && !city.IsDelayedDeath()) items.push_back(objects.MakeObject(&city));
        }
    }
    return true;
}

// Linux XP2 RVA 0x2342830
bool TeamCapitalCities::OnInitialize() {
    if (!data_.team_objects) return false;
    auto& signals = data_.team_objects->world.grants.game.GetSignals();
    Disconnect();
    handles_[0] = signals.capital_city_changed.Subscribe(
        // Linux XP2 RVA 0x23fc560
        [this](const auto*) { OnPlayerCapitalCityChanged(); });
    handles_[1] = signals.player_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fc640
        [this](Simulation::Modifiers::Id) { OnPlayerRemovedFromGame(); });
    return true;
}

// Linux XP2 RVA 0x2342970
void TeamCapitalCities::OnPlayerCapitalCityChanged() {
    Invalidate();
}

// Linux XP2 RVA 0x2342980
void TeamCapitalCities::OnPlayerRemovedFromGame() {
    Invalidate();
}

} // namespace GameEffects::Collections
