#include "GameEffects/Collections/TeamCapturedCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ExternalTypes.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x24663e0
TeamCapturedCities::TeamCapturedCities(Simulation::Modifiers::Collections::Roster& roster)
    : RosterCollection(roster) {}

// Linux XP2 RVA 0x2342990
// Linux XP2 RVA 0x23429f0
TeamCapturedCities::~TeamCapturedCities() {
    Disconnect();
}

// Linux XP2 RVA 0x2342a10
const char* TeamCapturedCities::GetTypeName() { return "COLLECTION_TEAM_CAPTURED_CITIES"; }

// Linux XP2 RVA 0x2342a20
void TeamCapturedCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2342a30
bool TeamCapturedCities::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x2342b80
bool TeamCapturedCities::GetItems(Simulation::Modifiers::Objects&) {
    return false;
}

// Linux XP2 RVA 0x2342a40
bool TeamCapturedCities::OnInitialize() {
    if (!data_.team_objects) return false;
    auto& signals = data_.team_objects->world.grants.game.GetSignals();
    Disconnect();
    handles_[0] = signals.city_conquered.Subscribe(
        [this](auto previous, const auto* city) { OnCityConquered(previous, city); });
    return true;
}

// Linux XP2 RVA 0x2342b00
void TeamCapturedCities::OnCityConquered(Simulation::Modifiers::Id, const GameCore::City::Instance* city) {
    auto& game = data_.team_objects->world.grants.game;
    // allocate_shared zeroes m_TeamId and neither native initialization path overwrites it.
    const auto owner = city->GetOwner();
    if (!game.EditValidPlayer(owner) || game.GetTeam(owner) != team_) return;
    AddItem(data_.team_objects->MakeObject(city));
}

} // namespace GameEffects::Collections
