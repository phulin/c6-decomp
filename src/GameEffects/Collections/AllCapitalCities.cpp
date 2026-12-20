#include "GameEffects/Collections/AllCapitalCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ExternalTypes.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2457d30
AllCapitalCities::AllCapitalCities(Simulation::Modifiers::Collections::Roster& data)
    : RosterCollection(data) {}

// Linux XP2 RVA 0x233e120
// Linux XP2 RVA 0x233e190
AllCapitalCities::~AllCapitalCities() {
    Disconnect();
}

// Linux XP2 RVA 0x233e1b0
const char* AllCapitalCities::GetTypeName() { return "COLLECTION_ALL_CAPITAL_CITIES"; }

// Linux XP2 RVA 0x233e1c0
void AllCapitalCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x233e1d0
bool AllCapitalCities::GetItems(Simulation::Modifiers::Objects& items) {
    if (!data_.team_objects) return false;
    auto& objects = *data_.team_objects;
    auto& game = objects.world.grants.game;
    const auto& players = game.GetAlive();
    for (const auto id : players) {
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

// Linux XP2 RVA 0x233e400
bool AllCapitalCities::OnInitialize() {
    if (!data_.team_objects) return false;
    auto& signals = data_.team_objects->world.grants.game.GetSignals();
    Disconnect();
    handles_[0] = signals.capital_city_changed.Subscribe(
        // Linux XP2 RVA 0x23f9f90
        [this](const auto*) { OnPlayerCapitalCityChanged(); });
    handles_[1] = signals.player_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fa070
        [this](Simulation::Modifiers::Id) { OnPlayerRemovedFromGame(); });
    return true;
}

// Linux XP2 RVA 0x233e540
void AllCapitalCities::OnPlayerCapitalCityChanged() {
    Invalidate();
}

// Linux XP2 RVA 0x233e550
void AllCapitalCities::OnPlayerRemovedFromGame() {
    Invalidate();
}

} // namespace GameEffects::Collections
