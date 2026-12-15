#include "GameEffects/Collections/AllCapitalCities.hpp"
#include "GameEffects/Collections/TeamCapitalCities.hpp"
#include "GameEffects/Collections/TeamCities.hpp"
#include "GameEffects/Collections/TeamDistricts.hpp"
#include "GameEffects/Collections/TeamUnits.hpp"
#include "GameEffects/Collections/OwnerPlayer.hpp"
#include "GameEffects/Collections/OwnerUnit.hpp"
#include "GameEffects/Collections/AllTeams.hpp"
#include "GameEffects/Collections/MajorOpposingTeams.hpp"
#include "GameEffects/Collections/AllCapturedCities.hpp"
#include "GameEffects/Collections/TeamCapturedCities.hpp"
#include "GameEffects/Collections/PlayerCapturedCities.hpp"
#include "GameEffects/Collections/Roster.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/ExternalTypes.hpp"

#include <algorithm>

namespace Simulation::Modifiers::Collections {
std::optional<Id> ResolvePlayerID(const Object& object) {
    const auto* interface = object ? dynamic_cast<const Events::PlayerInterface*>(object.get()) : nullptr;
    return interface ? std::optional<Id>{int(interface->GetPlayerId())} : std::nullopt;
}

namespace {
std::optional<WorkerCityID> ResolveCityID(const Object& object) {
    const auto* interface = object ? dynamic_cast<const Events::CityInterface*>(object.get()) : nullptr;
    if (!interface) return {};
    const auto component = interface->GetCityComponentId();
    if (!component.IsValid()) return {};
    return WorkerCityID{component.owner, component.id};
}

bool Ready(const District& district) {
    return district.complete && !district.marked_for_delete;
}
}

RosterCollection::~RosterCollection() { Disconnect(); }

void RosterCollection::Disconnect() {
    for (auto& off : handles_) {
        if (off) off();
        off = {};
    }
}

std::optional<Id> RosterCollection::OwnerPlayerID() const {
    return ResolvePlayerID(GetOwner());
}

const Player* RosterCollection::OwnerPlayer() const {
    return data_.OwnerPlayer(GetOwner());
}

const City* RosterCollection::LiveCity() const {
    return data_.LiveCity(GetOwner());
}

const Player* Roster::OwnerPlayer(const Object& owner) const {
    const auto id = ResolvePlayerID(owner);
    return id ? player(*id) : nullptr;
}

const City* Roster::LiveCity(const Object& owner) const {
    const auto id = ResolveCityID(owner);
    return id ? city(*id) : nullptr;
}

}

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233e7f0
std::string_view AllPlayers::GetTypeName() { return "COLLECTION_ALL_PLAYERS"; }

// Linux XP2 RVA 0x233e810
bool AllPlayers::GetItems(Simulation::Modifiers::Objects& out) {
    out.reserve(data_.alive.size());
    for (const auto* player : data_.alive)
        if (player->alive) out.push_back(player->object);
    return true;
}

// Linux XP2 RVA 0x233e9e0
bool AllPlayers::OnInitialize() {
    Disconnect();
    handles_[0] = data_.player_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fa150
        [this](const Simulation::Modifiers::Collections::Player& player) {
            RemoveItem(player.object);
        });
    // Linux XP2 RVA 0x23fa270
    auto add = [this](const Simulation::Modifiers::Collections::Player& player) { AddItem(player.object); };
    handles_[1] = data_.player_initialized.Subscribe(add);
    handles_[2] = data_.revived.Subscribe(add);
    return true;
}

// Linux XP2 RVA 0x233f3d0
std::string_view AllUnits::GetTypeName() { return "COLLECTION_ALL_UNITS"; }

// Linux XP2 RVA 0x233f3f0
bool AllUnits::GetItems(Simulation::Modifiers::Objects& out) {
    std::size_t count = 0;
    for (const auto* player : data_.alive) count += player->units.size();
    out.reserve(count);
    for (const auto* player : data_.alive) {
        for (const auto* row : player->units)
            if (!row->delayed_death) out.push_back(row->object);
    }
    return true;
}

// Linux XP2 RVA 0x233f670
bool AllUnits::OnInitialize() {
    Disconnect();
    handles_[0] = data_.unit_created.Subscribe(
        // Linux XP2 RVA 0x23fa8b0
        [this](const Simulation::Modifiers::Collections::Unit& row, const Simulation::Modifiers::Collections::City*) {
            AddItem(row.object);
        });
    handles_[1] = data_.unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fa9d0
        [this](const Simulation::Modifiers::Collections::Unit& row) {
            RemoveItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x2340580
std::string_view MajorPlayers::GetTypeName() { return "COLLECTION_MAJOR_PLAYERS"; }

// Linux XP2 RVA 0x23405a0
bool MajorPlayers::GetItems(Simulation::Modifiers::Objects& out) {
    out.reserve(data_.majors.size());
    for (const auto* player : data_.majors)
        if (player->alive) out.push_back(player->object);
    return true;
}

// Linux XP2 RVA 0x2340690
bool MajorPlayers::OnInitialize() {
    Disconnect();
    m_OnPlayerRemovedFromGameEventHandle = data_.player_destroyed.SubscribeHandle(
        // Linux XP2 RVA 0x23fb210
        [this](const Simulation::Modifiers::Collections::Player& player) {
            if (player.major) RemoveItem(player.object);
        });
    // Linux XP2 RVA 0x23fb340
    auto add = [this](const Simulation::Modifiers::Collections::Player& player) { if (player.major) AddItem(player.object); };
    m_OnPlayerAddedToGameEventHandle = data_.player_initialized.SubscribeHandle(add);
    m_OnPlayerRevivedEventHandle = data_.revived.SubscribeHandle(add);
    return true;
}

// Linux XP2 RVA 0x233fd10
std::string_view MajorOpposingPlayers::GetTypeName() { return "COLLECTION_MAJOR_OPPOSING_PLAYERS"; }

// Linux XP2 RVA 0x233fd50
bool MajorOpposingPlayers::GetItems(Simulation::Modifiers::Objects& out) {
    out.reserve(data_.majors.size());
    for (const auto* player : data_.majors)
        if (player->alive && player->team != static_cast<int>(m_eTeam)) out.push_back(player->object);
    return true;
}

// Linux XP2 RVA 0x233fe40
bool MajorOpposingPlayers::OnInitialize() {
    const auto owner = GetOwner();
    const auto* team = dynamic_cast<const Simulation::Modifiers::Events::TeamInterface*>(owner.get());
    if (!team) return false;
    m_eTeam = static_cast<GameCore::TeamTypes>(team->GetTeam());
    Disconnect();
    m_OnPlayerRemovedFromGameEventHandle = data_.player_destroyed.SubscribeHandle(
        // Linux XP2 RVA 0x23fad10
        [this](const Simulation::Modifiers::Collections::Player& player) {
            if (player.major && player.team != static_cast<int>(m_eTeam)) RemoveItem(player.object);
        });
    // Linux XP2 RVA 0x23fae50
    auto add = [this](const Simulation::Modifiers::Collections::Player& player) {
        if (player.major && player.team != static_cast<int>(m_eTeam)) AddItem(player.object);
    };
    m_OnPlayerAddedToGameEventHandle = data_.player_initialized.SubscribeHandle(add);
    m_OnPlayerRevivedEventHandle = data_.revived.SubscribeHandle(add);
    return true;
}

// Linux XP2 RVA 0x2340910
std::string_view MajorTeams::GetTypeName() { return "COLLECTION_MAJOR_TEAMS"; }

// Linux XP2 RVA 0x2340930
bool MajorTeams::GetItems(Simulation::Modifiers::Objects& out) {
    if (!data_.team_objects) return false;
    out.reserve(data_.majors.size());
    for (const auto* player : data_.majors)
        if (player->alive) out.push_back(Simulation::Modifiers::Events::MakeObject(*data_.team_objects, player->team));
    std::sort(out.begin(), out.end());
    out.erase(std::unique(out.begin(), out.end()), out.end());
    return true;
}

// Linux XP2 RVA 0x2340a40
bool MajorTeams::OnInitialize() {
    Disconnect();
    // Linux XP2 RVA 0x23fb540
    auto changed = [this](const Simulation::Modifiers::Collections::Player& player) { OnPlayerRemovedFromOrAddedToGame(player); };
    m_OnPlayerRemovedFromGameEventHandle = data_.player_destroyed.SubscribeHandle(changed);
    m_OnPlayerAddedToGameEventHandle = data_.player_initialized.SubscribeHandle(changed);
    m_OnPlayerRevivedEventHandle = data_.revived.SubscribeHandle(changed);
    return true;
}

// Linux XP2 RVA 0x2340be0
void MajorTeams::OnPlayerRemovedFromOrAddedToGame(const Simulation::Modifiers::Collections::Player& player) {
    if (player.major) Invalidate();
}

// Linux XP2 RVA 0x2342c50
std::string_view TeamPlayers::GetTypeName() { return "COLLECTION_TEAM_PLAYERS"; }

// Linux XP2 RVA 0x2342c70
bool TeamPlayers::GetItems(Simulation::Modifiers::Objects& out) {
    const auto* team = dynamic_cast<const Simulation::Modifiers::Events::TeamInterface*>(GetOwner().get());
    if (!team) return true;
    const auto id = team->GetTeam();
    out.reserve(data_.alive.size());
    for (const auto* player : data_.alive)
        if (player->alive && player->team == id) out.push_back(player->object);
    return true;
}

// Linux XP2 RVA 0x2342d90
bool TeamPlayers::OnInitialize() {
    Disconnect();
    // Linux XP2 RVA 0x23fc720
    auto changed = [this](const Simulation::Modifiers::Collections::Player&) { OnPlayerRemovedFromOrAddedToGame(); };
    m_OnPlayerRemovedFromGameEventHandle = data_.player_destroyed.SubscribeHandle(changed);
    m_OnPlayerAddedToGameEventHandle = data_.player_initialized.SubscribeHandle(changed);
    m_OnPlayerRevivedEventHandle = data_.revived.SubscribeHandle(changed);
    return true;
}

// Linux XP2 RVA 0x2342f30
void TeamPlayers::OnPlayerRemovedFromOrAddedToGame() { Invalidate(); }

// Linux XP2 RVA 0x2340c00
std::string_view OwnerCity::GetTypeName() { return "COLLECTION_OWNER_CITY"; }

// Linux XP2 RVA 0x2340c30
bool OwnerCity::GetItems(Simulation::Modifiers::Objects& out) {
    if (!cached_) return false;
    out.reserve(1);
    out.push_back(cached_);
    return true;
}

// Linux XP2 RVA 0x2340c90
bool OwnerCity::OnInitialize() {
    Disconnect();
    const auto* city = LiveCity();
    if (!city) return false;
    cached_ = city->object;
    return bool(cached_);
}

// Linux XP2 RVA 0x2340ff0
std::string_view PlayerCapitalCity::GetTypeName() { return "COLLECTION_PLAYER_CAPITAL_CITY"; }

// Linux XP2 RVA 0x2341010
bool PlayerCapitalCity::GetItems(Simulation::Modifiers::Objects& out) {
    out.reserve(1);
    if (const auto* player = data_.OwnerPlayer(GetOwner())) {
        for (const auto* city : player->cities)
            if (city->capital && !city->delayed_death) out.push_back(city->object);
    }
    return true;
}

// Linux XP2 RVA 0x2341290
void PlayerCapitalCity::OnPlayerCapitalCityChanged(const Simulation::Modifiers::Collections::City& city) { if (Simulation::Modifiers::Collections::ResolvePlayerID(GetOwner()).value_or(-1) == city.key.owner) Invalidate(); }

// Linux XP2 RVA 0x23412e0
void PlayerCapitalCity::OnCityDestroyed(const Simulation::Modifiers::Collections::City& city) { if (Simulation::Modifiers::Collections::ResolvePlayerID(GetOwner()).value_or(-1) == city.key.owner) Invalidate(); }

// Linux XP2 RVA 0x2341150
bool PlayerCapitalCity::OnInitialize() {
    Disconnect();
    m_PlayerCapitalCityChangedEventHandle = data_.capital_changed.SubscribeHandle(
        // Linux XP2 RVA 0x23fb6f0
        [this](const Simulation::Modifiers::Collections::City& city) {
            OnPlayerCapitalCityChanged(city);
        });
    m_CityDestroyedEventHandle = data_.city_destroyed.SubscribeHandle(
        // Linux XP2 RVA 0x23fb7d0
        [this](const Simulation::Modifiers::Collections::City& city) {
            if (!city.transferring) OnCityDestroyed(city);
        });
    return true;
}

// Linux XP2 RVA 0x2342050
std::string_view PlayerUnits::GetTypeName() { return "COLLECTION_PLAYER_UNITS"; }

// Linux XP2 RVA 0x2342070
bool PlayerUnits::GetItems(Simulation::Modifiers::Objects& out) {
    if (const auto* player = data_.OwnerPlayer(GetOwner())) {
        for (const auto* row : player->units)
            if (!row->delayed_death) out.push_back(row->object);
    }
    return true;
}

// Linux XP2 RVA 0x23421b0
bool PlayerUnits::OnInitialize() {
    Disconnect();
    const auto id = Simulation::Modifiers::Collections::ResolvePlayerID(GetOwner());
    if (!id) return false;
    m_OnUnitCreatedEventHandle = data_.unit_created.SubscribeHandle(
        // Linux XP2 RVA 0x23fc1c0
        [this, owner = *id](const Simulation::Modifiers::Collections::Unit& row, const Simulation::Modifiers::Collections::City*) {
            if (row.owner == owner) AddItem(row.object);
        });
    m_OnUnitDestroyedEventHandle = data_.unit_destroyed.SubscribeHandle(
        // Linux XP2 RVA 0x23fc2f0
        [this, owner = *id](const Simulation::Modifiers::Collections::Unit& row) {
            if (row.owner == owner) RemoveItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x2398bf0
std::string_view AllCities::GetTypeName() { return "COLLECTION_ALL_CITIES"; }

// Linux XP2 RVA 0x2398c10
bool AllCities::GetItems(Simulation::Modifiers::Objects& out) {
    for (const auto* player : data_.alive) {
        for (const auto* row : player->cities)
            if (!row->delayed_death) out.push_back(row->object);
    }
    return true;
}

// Linux XP2 RVA 0x2398d60
bool AllCities::OnInitialize() {
    Disconnect();
    handles_[0] = data_.built.Subscribe(
        // Linux XP2 RVA 0x240ab80
        [this](const Simulation::Modifiers::Collections::City& row, bool) {
            AddItem(row.object);
        });
    handles_[1] = data_.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x240aca0
        [this](const Simulation::Modifiers::Collections::City& row) {
            RemoveItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x2398f30
std::string_view AllDistricts::GetTypeName() { return "COLLECTION_ALL_DISTRICTS"; }

// Linux XP2 RVA 0x2398f50
bool AllDistricts::GetItems(Simulation::Modifiers::Objects& out) {
    for (const auto* player : data_.alive) {
        for (const auto* row : player->districts)
            if (Simulation::Modifiers::Collections::Ready(*row)) out.push_back(row->object);
    }
    return true;
}

// Linux XP2 RVA 0x23990c0
bool AllDistricts::OnInitialize() {
    Disconnect();
    handles_[0] = data_.constructed.Subscribe(
        // Linux XP2 RVA 0x240adc0
        [this](const Simulation::Modifiers::Collections::District& row, bool) {
            if (Simulation::Modifiers::Collections::Ready(row)) AddItem(row.object);
        });
    handles_[1] = data_.district_destroyed.Subscribe(
        // Linux XP2 RVA 0x240af00
        [this](const Simulation::Modifiers::Collections::District& row) {
            RemoveItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x239b310
std::string_view CityDistricts::GetTypeName() { return "COLLECTION_CITY_DISTRICTS"; }

// Linux XP2 RVA 0x239b330
bool CityDistricts::GetItems(Simulation::Modifiers::Objects& out) {
    if (const auto* city = data_.LiveCity(GetOwner())) {
        for (const auto* row : city->districts)
            if (row && Simulation::Modifiers::Collections::Ready(*row)) out.push_back(row->object);
    }
    return true;
}

// Linux XP2 RVA 0x239b4a0
bool CityDistricts::OnInitialize() {
    Disconnect();
    const auto id = Simulation::Modifiers::Collections::ResolveCityID(GetOwner());
    if (!id) return false;
    m_OnDistrictBuiltEventHandle = data_.constructed.SubscribeHandle(
        // Linux XP2 RVA 0x240c080
        [this, owner = *id](const Simulation::Modifiers::Collections::District& row, bool) {
            if (row.city == owner && Simulation::Modifiers::Collections::Ready(row)) AddItem(row.object);
        });
    m_OnDistrictDestroyedEventHandle = data_.district_destroyed.SubscribeHandle(
        // Linux XP2 RVA 0x240c220
        [this, owner = *id](const Simulation::Modifiers::Collections::District& row) {
            if (row.city == owner) RemoveItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x239b770
std::string_view CityTrainedUnits::GetTypeName() { return "COLLECTION_CITY_TRAINED_UNITS"; }

// Linux XP2 RVA 0x239b790
bool CityTrainedUnits::IsStreamingCollection() const { return true; }

// Linux XP2 RVA 0x239b7a0
bool CityTrainedUnits::GetItems(Simulation::Modifiers::Objects&) { return false; }

// Linux XP2 RVA 0x239b7b0
bool CityTrainedUnits::OnInitialize() {
    Disconnect();
    if (!LiveCity()) return false;
    handles_[0] = data_.unit_initialized.Subscribe(
        // Linux XP2 RVA 0x240c370
        [this](const Simulation::Modifiers::Collections::Unit& unit, const Simulation::Modifiers::Collections::City* city) {
            if (city && LiveCity() == city) AddItem(unit.object);
        });
    return true;
}

// Linux XP2 RVA 0x239e550
std::string_view PlayerBuiltCities::GetTypeName() { return "COLLECTION_PLAYER_BUILT_CITIES"; }

// Linux XP2 RVA 0x239e570
bool PlayerBuiltCities::IsStreamingCollection() const { return true; }

// Linux XP2 RVA 0x239e580
bool PlayerBuiltCities::GetItems(Simulation::Modifiers::Objects&) { return false; }

// Linux XP2 RVA 0x239e670
void PlayerBuiltCities::OnCityCreated(const Simulation::Modifiers::Collections::City& city, bool transfer) { if (city.key.owner == owner_ && !transfer) AddItem(city.object); }

// Linux XP2 RVA 0x239e590
bool PlayerBuiltCities::OnInitialize() {
    Disconnect();
    if (auto id = Simulation::Modifiers::Collections::ResolvePlayerID(GetOwner())) owner_ = *id;
    handles_[0] = data_.built.Subscribe([this](const Simulation::Modifiers::Collections::City& city, bool transfer) { OnCityCreated(city, transfer); });
    return true;
}

// Linux XP2 RVA 0x239eb80
std::string_view PlayerCities::GetTypeName() { return "COLLECTION_PLAYER_CITIES"; }

// Linux XP2 RVA 0x239eba0
bool PlayerCities::GetItems(Simulation::Modifiers::Objects& out) {
    if (const auto* player = data_.OwnerPlayer(GetOwner())) {
        for (const auto* row : player->cities)
            if (!row->delayed_death) out.push_back(row->object);
    }
    return true;
}

// Linux XP2 RVA 0x239ece0
bool PlayerCities::OnInitialize() {
    Disconnect();
    const auto id = Simulation::Modifiers::Collections::ResolvePlayerID(GetOwner());
    if (!id) return false;
    m_OnCityBuiltEventHandle = data_.built.SubscribeHandle(
        // Linux XP2 RVA 0x240d970
        [this, owner = *id](const Simulation::Modifiers::Collections::City& row, bool) {
            if (row.key.owner == owner && !row.delayed_death) AddItem(row.object);
        });
    m_OnCityDestroyedEventHandle = data_.city_destroyed.SubscribeHandle(
        // Linux XP2 RVA 0x240dab0
        [this, owner = *id](const Simulation::Modifiers::Collections::City& row) {
            if (row.key.owner == owner) RemoveItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x239ef50
std::string_view PlayerCityStateUnits::GetTypeName() { return "COLLECTION_PLAYER_CITY_STATE_UNITS"; }

// Linux XP2 RVA 0x239ef70
bool PlayerCityStateUnits::GetItems(Simulation::Modifiers::Objects& out) {
    const auto* player = data_.OwnerPlayer(GetOwner());
    if (!player) return true;
    for (const auto* minor : data_.minors) {
        if (minor->suzerain != player->id) continue;
        for (const auto* unit : minor->units)
            if (!unit->delayed_death) out.push_back(unit->object);
    }
    return true;
}

// Linux XP2 RVA 0x239f120
bool PlayerCityStateUnits::OnInitialize() {
    Disconnect();
    const auto id = Simulation::Modifiers::Collections::ResolvePlayerID(GetOwner());
    if (!id) return false;
    m_OnUnitCreatedEventHandle = data_.unit_created.SubscribeHandle(
        // Linux XP2 RVA 0x240dbe0
        [this, owner = *id](const Simulation::Modifiers::Collections::Unit& unit, const Simulation::Modifiers::Collections::City*) {
            const auto* player = data_.player(unit.owner);
            if (player && player->suzerain == owner) AddItem(unit.object);
        });
    m_OnUnitDestroyedEventHandle = data_.unit_destroyed.SubscribeHandle(
        // Linux XP2 RVA 0x240dd40
        [this, owner = *id](const Simulation::Modifiers::Collections::Unit& unit) {
            const auto* player = data_.player(unit.owner);
            if (player && player->suzerain == owner) RemoveItem(unit.object);
        });
    m_OnInfluenceTokenEventHandle = data_.token.SubscribeHandle(
        // Linux XP2 RVA 0x240dea0
        [this, owner = *id](const Simulation::Modifiers::Collections::Player&, const Simulation::Modifiers::Collections::Player& minor, Simulation::Modifiers::Id, Simulation::Modifiers::Id previous, bool) {
            if (minor.suzerain == previous) return;
            if (previous != owner && minor.suzerain != owner) return;
            for (const auto* unit : minor.units) {
                if (unit->delayed_death) continue;
                if (previous == owner) RemoveItem(unit->object);
                else AddItem(unit->object);
            }
        });
    // Linux XP2 RVA 0x240e140
    auto changed = [this](const Simulation::Modifiers::Collections::Player& player) { if (player.minor) Invalidate(); };
    m_OnPlayerMurderedEventHandle = data_.player_destroyed.SubscribeHandle(changed);
    m_OnPlayerRevivedEventHandle = data_.revived.SubscribeHandle(changed);
    return true;
}

// Linux XP2 RVA 0x239f4c0
std::string_view PlayerDistricts::GetTypeName() { return "COLLECTION_PLAYER_DISTRICTS"; }

// Linux XP2 RVA 0x239f4e0
bool PlayerDistricts::GetItems(Simulation::Modifiers::Objects& out) {
    if (const auto* player = data_.OwnerPlayer(GetOwner())) {
        for (const auto* row : player->districts)
            if (Simulation::Modifiers::Collections::Ready(*row)) out.push_back(row->object);
    }
    return true;
}

// Linux XP2 RVA 0x239f610
bool PlayerDistricts::OnInitialize() {
    Disconnect();
    const auto id = Simulation::Modifiers::Collections::ResolvePlayerID(GetOwner());
    if (!id) return false;
    m_OnDistrictBuiltEventHandle = data_.constructed.SubscribeHandle(
        // Linux XP2 RVA 0x240e300
        [this, owner = *id](const Simulation::Modifiers::Collections::District& row, bool) {
            if (row.city.owner == owner && Simulation::Modifiers::Collections::Ready(row)) AddItem(row.object);
        });
    m_OnDistrictDestroyedEventHandle = data_.district_destroyed.SubscribeHandle(
        // Linux XP2 RVA 0x240e450
        [this, owner = *id](const Simulation::Modifiers::Collections::District& row) {
            if (row.city.owner == owner) RemoveItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x239f7f0
std::string_view PlayerGovernors::GetTypeName() { return "COLLECTION_PLAYER_GOVERNORS"; }

// Linux XP2 RVA 0x239f810
bool PlayerGovernors::GetItems(Simulation::Modifiers::Objects& out) {
    if (const auto* player = OwnerPlayer()) {
        for (const auto* row : player->governors)
            out.push_back(row->object);
    }
    return true;
}

// Linux XP2 RVA 0x239f970
bool PlayerGovernors::OnInitialize() {
    Disconnect();
    const auto id = Simulation::Modifiers::Collections::ResolvePlayerID(GetOwner());
    if (!id) return false;
    handles_[0] = data_.appointed.Subscribe(
        // Linux XP2 RVA 0x240e580
        [this, owner = *id](const Simulation::Modifiers::Collections::Governor& row) {
            if (row.owner == owner) AddItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x239fac0
std::string_view PlayerTrainedUnits::GetTypeName() { return "COLLECTION_PLAYER_TRAINED_UNITS"; }

// Linux XP2 RVA 0x239fae0
bool PlayerTrainedUnits::IsStreamingCollection() const { return true; }

// Linux XP2 RVA 0x239faf0
bool PlayerTrainedUnits::GetItems(Simulation::Modifiers::Objects&) { return false; }

// Linux XP2 RVA 0x239fb00
bool PlayerTrainedUnits::OnInitialize() {
    Disconnect();
    const auto id = Simulation::Modifiers::Collections::ResolvePlayerID(GetOwner());
    if (!id) return false;
    handles_[0] = data_.unit_initialized.Subscribe(
        // Linux XP2 RVA 0x240e6c0
        [this, owner = *id](const Simulation::Modifiers::Collections::Unit& unit, const Simulation::Modifiers::Collections::City* city) {
            if (city && city->key.owner == owner) AddItem(unit.object);
        });
    return true;
}

// Linux XP2 RVA 0x23a0640
std::string_view UnitNearestOwnerCity::GetTypeName() { return "COLLECTION_UNIT_NEAREST_OWNER_CITY"; }

bool UnitNearestOwnerCity::GetItems(Simulation::Modifiers::Objects& out) {
    if (auto city = data_.nearest_owner_city(GetOwner())) out.push_back(std::move(city));
    return true;
}

// Linux XP2 RVA 0x23a0850
bool UnitNearestOwnerCity::OnInitialize() {
    Disconnect();
    if (!GetOwner() || !Simulation::Modifiers::Collections::ResolvePlayerID(GetOwner())) return false;
    m_OnCityBuiltEventHandle = data_.built.SubscribeHandle(
        // Linux XP2 RVA 0x240eba0
        [this](const Simulation::Modifiers::Collections::City& city, bool) { OnCityBuiltOrDestroyed(city); });
    m_OnCityDestroyedEventHandle = data_.city_destroyed.SubscribeHandle(
        // Linux XP2 RVA 0x240ec80
        [this](const Simulation::Modifiers::Collections::City& city) { OnCityBuiltOrDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23a09a0
void UnitNearestOwnerCity::OnCityBuiltOrDestroyed(const Simulation::Modifiers::Collections::City& city) {
    if (Simulation::Modifiers::Collections::ResolvePlayerID(GetOwner()).value_or(-1) == city.key.owner) Invalidate();
}

} // namespace GameEffects::Collections

namespace Simulation::Modifiers::Collections {

namespace {
template<class T>
CollectionFactory MakeFactory(Roster& data, std::uint32_t type) {
    return {type, [&data](const Object& owner) -> std::shared_ptr<GameEffects::Collections::SimpleCollection> {
        auto collection = std::make_shared<T>(data);
        return collection->Initialize(owner) ? collection : nullptr;
    }};
}
}

std::optional<CollectionFactory> Roster::Factory(std::uint32_t type, std::string_view name) {
    if (team_objects) {
        if (name == GameEffects::Collections::AllCapitalCities::GetTypeName())
            return MakeFactory<GameEffects::Collections::AllCapitalCities>(*this, type);
        if (name == GameEffects::Collections::TeamCapitalCities::GetTypeName())
            return MakeFactory<GameEffects::Collections::TeamCapitalCities>(*this, type);
        if (name == GameEffects::Collections::TeamCities::GetTypeName())
            return MakeFactory<GameEffects::Collections::TeamCities>(*this, type);
        if (name == GameEffects::Collections::TeamDistricts::GetTypeName())
            return MakeFactory<GameEffects::Collections::TeamDistricts>(*this, type);
        if (name == GameEffects::Collections::TeamUnits::GetTypeName())
            return MakeFactory<GameEffects::Collections::TeamUnits>(*this, type);
        if (name == GameEffects::Collections::OwnerPlayer::GetTypeName())
            return MakeFactory<GameEffects::Collections::OwnerPlayer>(*this, type);
        if (name == GameEffects::Collections::OwnerUnit::GetTypeName())
            return MakeFactory<GameEffects::Collections::OwnerUnit>(*this, type);
        if (name == GameEffects::Collections::AllTeams::GetTypeName())
            return MakeFactory<GameEffects::Collections::AllTeams>(*this, type);
        if (name == GameEffects::Collections::MajorOpposingTeams::GetTypeName())
            return MakeFactory<GameEffects::Collections::MajorOpposingTeams>(*this, type);
        if (name == GameEffects::Collections::AllCapturedCities::GetTypeName())
            return MakeFactory<GameEffects::Collections::AllCapturedCities>(*this, type);
        if (name == GameEffects::Collections::TeamCapturedCities::GetTypeName())
            return MakeFactory<GameEffects::Collections::TeamCapturedCities>(*this, type);
        if (name == GameEffects::Collections::PlayerCapturedCities::GetTypeName())
            return MakeFactory<GameEffects::Collections::PlayerCapturedCities>(*this, type);
    }
    if (name == GameEffects::Collections::UnitNearestOwnerCity::GetTypeName() && nearest_owner_city)
        return MakeFactory<GameEffects::Collections::UnitNearestOwnerCity>(*this, type);
    if (name == GameEffects::Collections::AllPlayers::GetTypeName()) return MakeFactory<GameEffects::Collections::AllPlayers>(*this, type);
    if (name == GameEffects::Collections::AllUnits::GetTypeName()) return MakeFactory<GameEffects::Collections::AllUnits>(*this, type);
    if (name == GameEffects::Collections::MajorPlayers::GetTypeName()) return MakeFactory<GameEffects::Collections::MajorPlayers>(*this, type);
    if (name == GameEffects::Collections::MajorOpposingPlayers::GetTypeName()) return MakeFactory<GameEffects::Collections::MajorOpposingPlayers>(*this, type);
    if (name == GameEffects::Collections::MajorTeams::GetTypeName() && team_objects) return MakeFactory<GameEffects::Collections::MajorTeams>(*this, type);
    if (name == GameEffects::Collections::TeamPlayers::GetTypeName()) return MakeFactory<GameEffects::Collections::TeamPlayers>(*this, type);
    if (name == GameEffects::Collections::OwnerCity::GetTypeName()) return MakeFactory<GameEffects::Collections::OwnerCity>(*this, type);
    if (name == GameEffects::Collections::PlayerCapitalCity::GetTypeName()) return MakeFactory<GameEffects::Collections::PlayerCapitalCity>(*this, type);
    if (name == GameEffects::Collections::PlayerUnits::GetTypeName()) return MakeFactory<GameEffects::Collections::PlayerUnits>(*this, type);
    if (name == GameEffects::Collections::AllCities::GetTypeName()) return MakeFactory<GameEffects::Collections::AllCities>(*this, type);
    if (name == GameEffects::Collections::AllDistricts::GetTypeName()) return MakeFactory<GameEffects::Collections::AllDistricts>(*this, type);
    if (name == GameEffects::Collections::CityDistricts::GetTypeName()) return MakeFactory<GameEffects::Collections::CityDistricts>(*this, type);
    if (name == GameEffects::Collections::CityTrainedUnits::GetTypeName()) return MakeFactory<GameEffects::Collections::CityTrainedUnits>(*this, type);
    if (name == GameEffects::Collections::PlayerBuiltCities::GetTypeName()) return MakeFactory<GameEffects::Collections::PlayerBuiltCities>(*this, type);
    if (name == GameEffects::Collections::PlayerCities::GetTypeName()) return MakeFactory<GameEffects::Collections::PlayerCities>(*this, type);
    if (name == GameEffects::Collections::PlayerCityStateUnits::GetTypeName()) return MakeFactory<GameEffects::Collections::PlayerCityStateUnits>(*this, type);
    if (name == GameEffects::Collections::PlayerDistricts::GetTypeName()) return MakeFactory<GameEffects::Collections::PlayerDistricts>(*this, type);
    if (name == GameEffects::Collections::PlayerGovernors::GetTypeName()) return MakeFactory<GameEffects::Collections::PlayerGovernors>(*this, type);
    if (name == GameEffects::Collections::PlayerTrainedUnits::GetTypeName()) return MakeFactory<GameEffects::Collections::PlayerTrainedUnits>(*this, type);
    return {};
}

} // namespace Simulation::Modifiers::Collections

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2560a10
AllCities::AllCities(Simulation::Modifiers::Collections::Roster& roster) : Simulation::Modifiers::Collections::RosterCollection(roster) {}

// Linux XP2 RVA 0x2398b60
// Linux XP2 RVA 0x2398bd0
AllCities::~AllCities() = default;

// Linux XP2 RVA 0x2398c00
void AllCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25612e0
AllDistricts::AllDistricts(Simulation::Modifiers::Collections::Roster& roster) : Simulation::Modifiers::Collections::RosterCollection(roster) {}

// Linux XP2 RVA 0x2398ea0
// Linux XP2 RVA 0x2398f10
AllDistricts::~AllDistricts() = default;

// Linux XP2 RVA 0x2398f40
void AllDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2459290
AllPlayers::AllPlayers(Simulation::Modifiers::Collections::Roster& roster) : Simulation::Modifiers::Collections::RosterCollection(roster) {}

// Linux XP2 RVA 0x233e730
// Linux XP2 RVA 0x233e7d0
AllPlayers::~AllPlayers() = default;

// Linux XP2 RVA 0x233e800
void AllPlayers::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x245b970
AllUnits::AllUnits(Simulation::Modifiers::Collections::Roster& roster) : Simulation::Modifiers::Collections::RosterCollection(roster) {}

// Linux XP2 RVA 0x233f340
// Linux XP2 RVA 0x233f3b0
AllUnits::~AllUnits() = default;

// Linux XP2 RVA 0x233f3e0
void AllUnits::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2566090
CityDistricts::CityDistricts(Simulation::Modifiers::Collections::Roster& roster) : data_(roster) {}

// Linux XP2 RVA 0x239b280
// Linux XP2 RVA 0x239b2f0
CityDistricts::~CityDistricts() { Disconnect(); }

void CityDistricts::Disconnect() {
    m_OnDistrictBuiltEventHandle.Unsubscribe();
    m_OnDistrictDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239b320
void CityDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x239b6f0
// XP2 pending 0x239b750
void CityTrainedUnits::Destruct() {
    /* XP2 assembly
    0x239b6f0: push   r15
    0x239b6f2: push   r14
    0x239b6f4: push   rbx
    0x239b6f5: mov    rbx,rdi
    0x239b6f8: mov    rax,QWORD PTR [rip+0x1772cf9]        # 3b0e3f8 <vtable for GameEffects::Collections::CityTrainedUnits+0xdd7f8>
    0x239b6ff: add    rax,0x10
    0x239b703: mov    QWORD PTR [rbx],rax
    0x239b706: lea    r14,[rbx+0x58]
    0x239b70a: mov    rdi,r14
    0x239b70d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239b712: mov    rdi,r14
    0x239b715: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b71a: mov    rdi,rbx
    0x239b71d: pop    rbx
    0x239b71e: pop    r14
    0x239b720: pop    r15
    0x239b722: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239b727: mov    r15,rax
    0x239b72a: mov    rdi,r14
    0x239b72d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b732: mov    rdi,rbx
    0x239b735: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239b73a: mov    rdi,r15
    0x239b73d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239b750: push   rbx
    0x239b751: mov    rbx,rdi
    0x239b754: call   1e4c640 <GameEffects::Collections::CityTrainedUnits::~CityTrainedUnits()@plt>
    0x239b759: mov    rdi,rbx
    0x239b75c: pop    rbx
    0x239b75d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239b6f0);
}

// Linux XP2 RVA 0x239b780
void CityTrainedUnits::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2566960
void CityTrainedUnits::Construct() {
    /* XP2 assembly
    0x2566960: push   r14
    0x2566962: push   rbx
    0x2566963: push   rax
    0x2566964: mov    rbx,rdi
    0x2566967: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256696c: mov    rax,QWORD PTR [rip+0x15a7a85]        # 3b0e3f8 <vtable for GameEffects::Collections::CityTrainedUnits+0xdd7f8>
    0x2566973: add    rax,0x10
    0x2566977: mov    QWORD PTR [rbx],rax
    0x256697a: lea    rdi,[rbx+0x58]
    0x256697e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2566983: add    rsp,0x8
    0x2566987: pop    rbx
    0x2566988: pop    r14
    0x256698a: ret
    0x256698b: mov    r14,rax
    0x256698e: mov    rdi,rbx
    0x2566991: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2566996: mov    rdi,r14
    0x2566999: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2566960);
}

// Linux XP2 RVA 0x245d5d0
MajorOpposingPlayers::MajorOpposingPlayers(Simulation::Modifiers::Collections::Roster& roster) : data_(roster) {}

// Linux XP2 RVA 0x233fc50
// Linux XP2 RVA 0x233fcf0
MajorOpposingPlayers::~MajorOpposingPlayers() { Disconnect(); }

void MajorOpposingPlayers::Disconnect() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
    m_OnPlayerRevivedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x233fd20
void MajorOpposingPlayers::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("A collection of all major players EXCEPT those in the owner's team.");
    info.ContextInterface<GameEffects::ITeamInterface>();
    info.SubjectInterface<GameEffects::IPlayerInterface>();
}

// Linux XP2 RVA 0x245f410
MajorPlayers::MajorPlayers(Simulation::Modifiers::Collections::Roster& roster) : data_(roster) {}

// Linux XP2 RVA 0x23404c0
// Linux XP2 RVA 0x2340560
MajorPlayers::~MajorPlayers() { Disconnect(); }

void MajorPlayers::Disconnect() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
    m_OnPlayerRevivedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2340590
void MajorPlayers::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x245fd10
MajorTeams::MajorTeams(Simulation::Modifiers::Collections::Roster& roster) : data_(roster) {}

// Linux XP2 RVA 0x2340850
// Linux XP2 RVA 0x23408f0
MajorTeams::~MajorTeams() { Disconnect(); }

void MajorTeams::Disconnect() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
    m_OnPlayerRevivedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2340920
void MajorTeams::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2340c10
void OwnerCity::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("A city object that is inferred from the owner rather than the owner itself.  Useful when stacking limitations are necessary.");
    info.ContextInterface<GameEffects::ICityInterface>();
}

// XP2 pending 0x2430d20
// XP2 pending 0x2430d50
void OwnerCity::Destruct() {
    /* XP2 assembly
    0x2430d20: push   rbx
    0x2430d21: mov    rbx,rdi
    0x2430d24: mov    rax,QWORD PTR [rip+0x16eae8d]        # 3b1bbb8 <vtable for GameEffects::Collections::OwnerCity+0xe2710>
    0x2430d2b: add    rax,0x10
    0x2430d2f: mov    QWORD PTR [rbx],rax
    0x2430d32: lea    rdi,[rbx+0x58]
    0x2430d36: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2430d3b: mov    rdi,rbx
    0x2430d3e: pop    rbx
    0x2430d3f: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    */
    /* XP2 assembly
    0x2430d50: push   rbx
    0x2430d51: mov    rbx,rdi
    0x2430d54: call   1f05990 <GameEffects::Collections::OwnerCity::~OwnerCity()@plt>
    0x2430d59: mov    rdi,rbx
    0x2430d5c: pop    rbx
    0x2430d5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2430d20);
}

// XP2 pending 0x2460600
void OwnerCity::Construct() {
    /* XP2 assembly
    0x2460600: push   rbx
    0x2460601: mov    rbx,rdi
    0x2460604: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2460609: mov    rax,QWORD PTR [rip+0x16bb5a8]        # 3b1bbb8 <vtable for GameEffects::Collections::OwnerCity+0xe2710>
    0x2460610: add    rax,0x10
    0x2460614: mov    QWORD PTR [rbx],rax
    0x2460617: xorps  xmm0,xmm0
    0x246061a: movups XMMWORD PTR [rbx+0x58],xmm0
    0x246061e: pop    rbx
    0x246061f: ret
    */
    ::xp2::unimplemented(0x2460600);
}

// XP2 pending 0x239e4d0
// XP2 pending 0x239e530
void PlayerBuiltCities::Destruct() {
    /* XP2 assembly
    0x239e4d0: push   r15
    0x239e4d2: push   r14
    0x239e4d4: push   rbx
    0x239e4d5: mov    rbx,rdi
    0x239e4d8: mov    rax,QWORD PTR [rip+0x1769ab9]        # 3b07f98 <vtable for GameEffects::Collections::PlayerBuiltCities+0xd6e88>
    0x239e4df: add    rax,0x10
    0x239e4e3: mov    QWORD PTR [rbx],rax
    0x239e4e6: lea    r14,[rbx+0x60]
    0x239e4ea: mov    rdi,r14
    0x239e4ed: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239e4f2: mov    rdi,r14
    0x239e4f5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239e4fa: mov    rdi,rbx
    0x239e4fd: pop    rbx
    0x239e4fe: pop    r14
    0x239e500: pop    r15
    0x239e502: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239e507: mov    r15,rax
    0x239e50a: mov    rdi,r14
    0x239e50d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239e512: mov    rdi,rbx
    0x239e515: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239e51a: mov    rdi,r15
    0x239e51d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239e530: push   rbx
    0x239e531: mov    rbx,rdi
    0x239e534: call   1f698a0 <GameEffects::Collections::PlayerBuiltCities::~PlayerBuiltCities()@plt>
    0x239e539: mov    rdi,rbx
    0x239e53c: pop    rbx
    0x239e53d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239e4d0);
}

// Linux XP2 RVA 0x239e560
void PlayerBuiltCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x256b930
void PlayerBuiltCities::Construct() {
    /* XP2 assembly
    0x256b930: push   r14
    0x256b932: push   rbx
    0x256b933: push   rax
    0x256b934: mov    rbx,rdi
    0x256b937: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256b93c: mov    rax,QWORD PTR [rip+0x159c655]        # 3b07f98 <vtable for GameEffects::Collections::PlayerBuiltCities+0xd6e88>
    0x256b943: add    rax,0x10
    0x256b947: mov    QWORD PTR [rbx],rax
    0x256b94a: lea    rdi,[rbx+0x60]
    0x256b94e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256b953: add    rsp,0x8
    0x256b957: pop    rbx
    0x256b958: pop    r14
    0x256b95a: ret
    0x256b95b: mov    r14,rax
    0x256b95e: mov    rdi,rbx
    0x256b961: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256b966: mov    rdi,r14
    0x256b969: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x256b930);
}

// Linux XP2 RVA 0x2461fb0
PlayerCapitalCity::PlayerCapitalCity(Simulation::Modifiers::Collections::Roster& roster) : data_(roster) {}

// Linux XP2 RVA 0x2340f60
// Linux XP2 RVA 0x2340fd0
PlayerCapitalCity::~PlayerCapitalCity() { Disconnect(); }

void PlayerCapitalCity::Disconnect() {
    m_CityDestroyedEventHandle.Unsubscribe();
    m_PlayerCapitalCityChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2341000
void PlayerCapitalCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x256ccb0
PlayerCities::PlayerCities(Simulation::Modifiers::Collections::Roster& roster) : data_(roster) {}

// Linux XP2 RVA 0x239eaf0
// Linux XP2 RVA 0x239eb60
PlayerCities::~PlayerCities() { Disconnect(); }

void PlayerCities::Disconnect() {
    m_OnCityBuiltEventHandle.Unsubscribe();
    m_OnCityDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239eb90
void PlayerCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x256d5a0
PlayerCityStateUnits::PlayerCityStateUnits(Simulation::Modifiers::Collections::Roster& roster) : data_(roster) {}

// Linux XP2 RVA 0x239ee40
// Linux XP2 RVA 0x239ef30
PlayerCityStateUnits::~PlayerCityStateUnits() { Disconnect(); }

void PlayerCityStateUnits::Disconnect() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
    m_OnInfluenceTokenEventHandle.Unsubscribe();
    m_OnPlayerMurderedEventHandle.Unsubscribe();
    m_OnPlayerRevivedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239ef60
void PlayerCityStateUnits::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x256dee0
PlayerDistricts::PlayerDistricts(Simulation::Modifiers::Collections::Roster& roster) : data_(roster) {}

// Linux XP2 RVA 0x239f430
// Linux XP2 RVA 0x239f4a0
PlayerDistricts::~PlayerDistricts() { Disconnect(); }

void PlayerDistricts::Disconnect() {
    m_OnDistrictBuiltEventHandle.Unsubscribe();
    m_OnDistrictDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239f4d0
void PlayerDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x239f770
// XP2 pending 0x239f7d0
void PlayerGovernors::Destruct() {
    /* XP2 assembly
    0x239f770: push   r15
    0x239f772: push   r14
    0x239f774: push   rbx
    0x239f775: mov    rbx,rdi
    0x239f778: mov    rax,QWORD PTR [rip+0x1768689]        # 3b07e08 <vtable for GameEffects::Collections::PlayerGovernors+0xd6a28>
    0x239f77f: add    rax,0x10
    0x239f783: mov    QWORD PTR [rbx],rax
    0x239f786: lea    r14,[rbx+0x58]
    0x239f78a: mov    rdi,r14
    0x239f78d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239f792: mov    rdi,r14
    0x239f795: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239f79a: mov    rdi,rbx
    0x239f79d: pop    rbx
    0x239f79e: pop    r14
    0x239f7a0: pop    r15
    0x239f7a2: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239f7a7: mov    r15,rax
    0x239f7aa: mov    rdi,r14
    0x239f7ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239f7b2: mov    rdi,rbx
    0x239f7b5: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239f7ba: mov    rdi,r15
    0x239f7bd: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239f7d0: push   rbx
    0x239f7d1: mov    rbx,rdi
    0x239f7d4: call   1e70c10 <GameEffects::Collections::PlayerGovernors::~PlayerGovernors()@plt>
    0x239f7d9: mov    rdi,rbx
    0x239f7dc: pop    rbx
    0x239f7dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239f770);
}

// Linux XP2 RVA 0x239f800
void PlayerGovernors::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x256e7b0
void PlayerGovernors::Construct() {
    /* XP2 assembly
    0x256e7b0: push   r14
    0x256e7b2: push   rbx
    0x256e7b3: push   rax
    0x256e7b4: mov    rbx,rdi
    0x256e7b7: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256e7bc: mov    rax,QWORD PTR [rip+0x1599645]        # 3b07e08 <vtable for GameEffects::Collections::PlayerGovernors+0xd6a28>
    0x256e7c3: add    rax,0x10
    0x256e7c7: mov    QWORD PTR [rbx],rax
    0x256e7ca: lea    rdi,[rbx+0x58]
    0x256e7ce: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256e7d3: add    rsp,0x8
    0x256e7d7: pop    rbx
    0x256e7d8: pop    r14
    0x256e7da: ret
    0x256e7db: mov    r14,rax
    0x256e7de: mov    rdi,rbx
    0x256e7e1: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256e7e6: mov    rdi,r14
    0x256e7e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x256e7b0);
}

// XP2 pending 0x239fa40
// XP2 pending 0x239faa0
void PlayerTrainedUnits::Destruct() {
    /* XP2 assembly
    0x239fa40: push   r15
    0x239fa42: push   r14
    0x239fa44: push   rbx
    0x239fa45: mov    rbx,rdi
    0x239fa48: mov    rax,QWORD PTR [rip+0x177c051]        # 3b1baa0 <vtable for GameEffects::Collections::PlayerTrainedUnits+0xea630>
    0x239fa4f: add    rax,0x10
    0x239fa53: mov    QWORD PTR [rbx],rax
    0x239fa56: lea    r14,[rbx+0x58]
    0x239fa5a: mov    rdi,r14
    0x239fa5d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239fa62: mov    rdi,r14
    0x239fa65: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239fa6a: mov    rdi,rbx
    0x239fa6d: pop    rbx
    0x239fa6e: pop    r14
    0x239fa70: pop    r15
    0x239fa72: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239fa77: mov    r15,rax
    0x239fa7a: mov    rdi,r14
    0x239fa7d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239fa82: mov    rdi,rbx
    0x239fa85: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239fa8a: mov    rdi,r15
    0x239fa8d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239faa0: push   rbx
    0x239faa1: mov    rbx,rdi
    0x239faa4: call   1f56bd0 <GameEffects::Collections::PlayerTrainedUnits::~PlayerTrainedUnits()@plt>
    0x239faa9: mov    rdi,rbx
    0x239faac: pop    rbx
    0x239faad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239fa40);
}

// Linux XP2 RVA 0x239fad0
void PlayerTrainedUnits::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x256f270
void PlayerTrainedUnits::Construct() {
    /* XP2 assembly
    0x256f270: push   r14
    0x256f272: push   rbx
    0x256f273: push   rax
    0x256f274: mov    rbx,rdi
    0x256f277: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256f27c: mov    rax,QWORD PTR [rip+0x15ac81d]        # 3b1baa0 <vtable for GameEffects::Collections::PlayerTrainedUnits+0xea630>
    0x256f283: add    rax,0x10
    0x256f287: mov    QWORD PTR [rbx],rax
    0x256f28a: lea    rdi,[rbx+0x58]
    0x256f28e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256f293: add    rsp,0x8
    0x256f297: pop    rbx
    0x256f298: pop    r14
    0x256f29a: ret
    0x256f29b: mov    r14,rax
    0x256f29e: mov    rdi,rbx
    0x256f2a1: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256f2a6: mov    rdi,r14
    0x256f2a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x256f270);
}

// Linux XP2 RVA 0x2464970
PlayerUnits::PlayerUnits(Simulation::Modifiers::Collections::Roster& roster) : data_(roster) {}

// Linux XP2 RVA 0x2341fc0
// Linux XP2 RVA 0x2342030
PlayerUnits::~PlayerUnits() { Disconnect(); }

void PlayerUnits::Disconnect() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2342060
void PlayerUnits::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2466d90
TeamPlayers::TeamPlayers(Simulation::Modifiers::Collections::Roster& roster) : data_(roster) {}

// Linux XP2 RVA 0x2342b90
// Linux XP2 RVA 0x2342c30
TeamPlayers::~TeamPlayers() { Disconnect(); }

void TeamPlayers::Disconnect() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
    m_OnPlayerRevivedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2342c60
void TeamPlayers::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a0650
void UnitNearestOwnerCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2571660
UnitNearestOwnerCity::UnitNearestOwnerCity(Simulation::Modifiers::Collections::Roster& roster) : data_(roster) {}

// Linux XP2 RVA 0x23a0660
// Linux XP2 RVA 0x23a06d0
UnitNearestOwnerCity::~UnitNearestOwnerCity() { Disconnect(); }

void UnitNearestOwnerCity::Disconnect() {
    m_OnCityBuiltEventHandle.Unsubscribe();
    m_OnCityDestroyedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Collections
