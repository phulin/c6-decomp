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
#include "c6/modifiers/collections/roster.hpp"
#include "GameEffects/type_info.hpp"
#include "c6/modifiers/events/external_types.hpp"

#include <algorithm>

namespace c6::modifiers::collections {
namespace {
std::optional<Id> ResolvePlayerID(const Object& object) {
    const auto* interface = object ? dynamic_cast<const events::PlayerInterface*>(object.get()) : nullptr;
    return interface ? std::optional<Id>{interface->GetPlayerId()} : std::nullopt;
}

std::optional<WorkerCityID> ResolveCityID(const Object& object) {
    const auto* interface = object ? dynamic_cast<const events::CityInterface*>(object.get()) : nullptr;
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
    const auto id = OwnerPlayerID();
    return id ? data_.player(*id) : nullptr;
}

const City* RosterCollection::LiveCity() const {
    const auto id = ResolveCityID(GetOwner());
    return id ? data_.city(*id) : nullptr;
}

// Linux XP2 RVA 0x233e7f0
std::string_view AllPlayers::GetTypeName() { return "COLLECTION_ALL_PLAYERS"; }

// Linux XP2 RVA 0x233e810
bool AllPlayers::GetItems(Objects& out) {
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
        [this](const Player& player) {
            RemoveItem(player.object);
        });
    // Linux XP2 RVA 0x23fa270
    auto add = [this](const Player& player) { AddItem(player.object); };
    handles_[1] = data_.player_initialized.Subscribe(add);
    handles_[2] = data_.revived.Subscribe(add);
    return true;
}

// Linux XP2 RVA 0x233f3d0
std::string_view AllUnits::GetTypeName() { return "COLLECTION_ALL_UNITS"; }

// Linux XP2 RVA 0x233f3f0
bool AllUnits::GetItems(Objects& out) {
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
        [this](const Unit& row, const City*) {
            AddItem(row.object);
        });
    handles_[1] = data_.unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fa9d0
        [this](const Unit& row) {
            RemoveItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x2340580
std::string_view MajorPlayers::GetTypeName() { return "COLLECTION_MAJOR_PLAYERS"; }

// Linux XP2 RVA 0x23405a0
bool MajorPlayers::GetItems(Objects& out) {
    out.reserve(data_.majors.size());
    for (const auto* player : data_.majors)
        if (player->alive) out.push_back(player->object);
    return true;
}

// Linux XP2 RVA 0x2340690
bool MajorPlayers::OnInitialize() {
    Disconnect();
    handles_[0] = data_.player_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fb210
        [this](const Player& player) {
            if (player.major) RemoveItem(player.object);
        });
    // Linux XP2 RVA 0x23fb340
    auto add = [this](const Player& player) { if (player.major) AddItem(player.object); };
    handles_[1] = data_.player_initialized.Subscribe(add);
    handles_[2] = data_.revived.Subscribe(add);
    return true;
}

// Linux XP2 RVA 0x233fd10
std::string_view MajorOpposingPlayers::GetTypeName() { return "COLLECTION_MAJOR_OPPOSING_PLAYERS"; }

// Linux XP2 RVA 0x233fd50
bool MajorOpposingPlayers::GetItems(Objects& out) {
    out.reserve(data_.majors.size());
    for (const auto* player : data_.majors)
        if (player->alive && player->team != team_) out.push_back(player->object);
    return true;
}

// Linux XP2 RVA 0x233fe40
bool MajorOpposingPlayers::OnInitialize() {
    const auto owner = GetOwner();
    const auto* team = dynamic_cast<const events::TeamInterface*>(owner.get());
    if (!team) return false;
    team_ = team->GetTeam();
    Disconnect();
    handles_[0] = data_.player_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fad10
        [this](const Player& player) {
            if (player.major && player.team != team_) RemoveItem(player.object);
        });
    // Linux XP2 RVA 0x23fae50
    auto add = [this](const Player& player) {
        if (player.major && player.team != team_) AddItem(player.object);
    };
    handles_[1] = data_.player_initialized.Subscribe(add);
    handles_[2] = data_.revived.Subscribe(add);
    return true;
}

// Linux XP2 RVA 0x2340910
std::string_view MajorTeams::GetTypeName() { return "COLLECTION_MAJOR_TEAMS"; }

// Linux XP2 RVA 0x2340930
bool MajorTeams::GetItems(Objects& out) {
    if (!data_.team_objects) return false;
    out.reserve(data_.majors.size());
    for (const auto* player : data_.majors)
        if (player->alive) out.push_back(events::MakeObject(*data_.team_objects, player->team));
    std::sort(out.begin(), out.end());
    out.erase(std::unique(out.begin(), out.end()), out.end());
    return true;
}

// Linux XP2 RVA 0x2340a40
bool MajorTeams::OnInitialize() {
    Disconnect();
    // Linux XP2 RVA 0x23fb540
    auto changed = [this](const Player& player) { OnPlayerRemovedFromOrAddedToGame(player); };
    handles_[0] = data_.player_destroyed.Subscribe(changed);
    handles_[1] = data_.player_initialized.Subscribe(changed);
    handles_[2] = data_.revived.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2340be0
void MajorTeams::OnPlayerRemovedFromOrAddedToGame(const Player& player) {
    if (player.major) Invalidate();
}

// Linux XP2 RVA 0x2342c50
std::string_view TeamPlayers::GetTypeName() { return "COLLECTION_TEAM_PLAYERS"; }

// Linux XP2 RVA 0x2342c70
bool TeamPlayers::GetItems(Objects& out) {
    const auto* team = dynamic_cast<const events::TeamInterface*>(GetOwner().get());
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
    auto changed = [this](const Player&) { OnPlayerRemovedFromOrAddedToGame(); };
    handles_[0] = data_.player_destroyed.Subscribe(changed);
    handles_[1] = data_.player_initialized.Subscribe(changed);
    handles_[2] = data_.revived.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2342f30
void TeamPlayers::OnPlayerRemovedFromOrAddedToGame() { Invalidate(); }

// Linux XP2 RVA 0x2340c00
std::string_view OwnerCity::GetTypeName() { return "COLLECTION_OWNER_CITY"; }

// Linux XP2 RVA 0x2340c30
bool OwnerCity::GetItems(Objects& out) {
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
bool PlayerCapitalCity::GetItems(Objects& out) {
    out.reserve(1);
    if (const auto* player = OwnerPlayer()) {
        for (const auto* city : player->cities)
            if (city->capital && !city->delayed_death) out.push_back(city->object);
    }
    return true;
}

// Linux XP2 RVA 0x2341290
void PlayerCapitalCity::OnPlayerCapitalCityChanged(const City& city) { if (ResolvePlayerID(GetOwner()).value_or(-1) == city.key.owner) Invalidate(); }

// Linux XP2 RVA 0x23412e0
void PlayerCapitalCity::OnCityDestroyed(const City& city) { if (ResolvePlayerID(GetOwner()).value_or(-1) == city.key.owner) Invalidate(); }

// Linux XP2 RVA 0x2341150
bool PlayerCapitalCity::OnInitialize() {
    Disconnect();
    handles_[0] = data_.capital_changed.Subscribe(
        // Linux XP2 RVA 0x23fb6f0
        [this](const City& city) {
            OnPlayerCapitalCityChanged(city);
        });
    handles_[1] = data_.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fb7d0
        [this](const City& city) {
            if (!city.transferring) OnCityDestroyed(city);
        });
    return true;
}

// Linux XP2 RVA 0x2342050
std::string_view PlayerUnits::GetTypeName() { return "COLLECTION_PLAYER_UNITS"; }

// Linux XP2 RVA 0x2342070
bool PlayerUnits::GetItems(Objects& out) {
    if (const auto* player = OwnerPlayer()) {
        for (const auto* row : player->units)
            if (!row->delayed_death) out.push_back(row->object);
    }
    return true;
}

// Linux XP2 RVA 0x23421b0
bool PlayerUnits::OnInitialize() {
    Disconnect();
    const auto id = ResolvePlayerID(GetOwner());
    if (!id) return false;
    handles_[0] = data_.unit_created.Subscribe(
        // Linux XP2 RVA 0x23fc1c0
        [this, owner = *id](const Unit& row, const City*) {
            if (row.owner == owner) AddItem(row.object);
        });
    handles_[1] = data_.unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fc2f0
        [this, owner = *id](const Unit& row) {
            if (row.owner == owner) RemoveItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x2398bf0
std::string_view AllCities::GetTypeName() { return "COLLECTION_ALL_CITIES"; }

// Linux XP2 RVA 0x2398c10
bool AllCities::GetItems(Objects& out) {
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
        [this](const City& row, bool) {
            AddItem(row.object);
        });
    handles_[1] = data_.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x240aca0
        [this](const City& row) {
            RemoveItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x2398f30
std::string_view AllDistricts::GetTypeName() { return "COLLECTION_ALL_DISTRICTS"; }

// Linux XP2 RVA 0x2398f50
bool AllDistricts::GetItems(Objects& out) {
    for (const auto* player : data_.alive) {
        for (const auto* row : player->districts)
            if (Ready(*row)) out.push_back(row->object);
    }
    return true;
}

// Linux XP2 RVA 0x23990c0
bool AllDistricts::OnInitialize() {
    Disconnect();
    handles_[0] = data_.constructed.Subscribe(
        // Linux XP2 RVA 0x240adc0
        [this](const District& row, bool) {
            if (Ready(row)) AddItem(row.object);
        });
    handles_[1] = data_.district_destroyed.Subscribe(
        // Linux XP2 RVA 0x240af00
        [this](const District& row) {
            RemoveItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x239b310
std::string_view CityDistricts::GetTypeName() { return "COLLECTION_CITY_DISTRICTS"; }

// Linux XP2 RVA 0x239b330
bool CityDistricts::GetItems(Objects& out) {
    if (const auto* city = LiveCity()) {
        for (const auto* row : city->districts)
            if (row && Ready(*row)) out.push_back(row->object);
    }
    return true;
}

// Linux XP2 RVA 0x239b4a0
bool CityDistricts::OnInitialize() {
    Disconnect();
    const auto id = ResolveCityID(GetOwner());
    if (!id) return false;
    handles_[0] = data_.constructed.Subscribe(
        // Linux XP2 RVA 0x240c080
        [this, owner = *id](const District& row, bool) {
            if (row.city == owner && Ready(row)) AddItem(row.object);
        });
    handles_[1] = data_.district_destroyed.Subscribe(
        // Linux XP2 RVA 0x240c220
        [this, owner = *id](const District& row) {
            if (row.city == owner) RemoveItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x239b770
std::string_view CityTrainedUnits::GetTypeName() { return "COLLECTION_CITY_TRAINED_UNITS"; }

// Linux XP2 RVA 0x239b790
bool CityTrainedUnits::IsStreamingCollection() const { return true; }

// Linux XP2 RVA 0x239b7a0
bool CityTrainedUnits::GetItems(Objects&) { return false; }

// Linux XP2 RVA 0x239b7b0
bool CityTrainedUnits::OnInitialize() {
    Disconnect();
    if (!LiveCity()) return false;
    handles_[0] = data_.unit_initialized.Subscribe(
        // Linux XP2 RVA 0x240c370
        [this](const Unit& unit, const City* city) {
            if (city && LiveCity() == city) AddItem(unit.object);
        });
    return true;
}

// Linux XP2 RVA 0x239e550
std::string_view PlayerBuiltCities::GetTypeName() { return "COLLECTION_PLAYER_BUILT_CITIES"; }

// Linux XP2 RVA 0x239e570
bool PlayerBuiltCities::IsStreamingCollection() const { return true; }

// Linux XP2 RVA 0x239e580
bool PlayerBuiltCities::GetItems(Objects&) { return false; }

// Linux XP2 RVA 0x239e670
void PlayerBuiltCities::OnCityCreated(const City& city, bool transfer) { if (city.key.owner == owner_ && !transfer) AddItem(city.object); }

// Linux XP2 RVA 0x239e590
bool PlayerBuiltCities::OnInitialize() {
    Disconnect();
    if (auto id = ResolvePlayerID(GetOwner())) owner_ = *id;
    handles_[0] = data_.built.Subscribe([this](const City& city, bool transfer) { OnCityCreated(city, transfer); });
    return true;
}

// Linux XP2 RVA 0x239eb80
std::string_view PlayerCities::GetTypeName() { return "COLLECTION_PLAYER_CITIES"; }

// Linux XP2 RVA 0x239eba0
bool PlayerCities::GetItems(Objects& out) {
    if (const auto* player = OwnerPlayer()) {
        for (const auto* row : player->cities)
            if (!row->delayed_death) out.push_back(row->object);
    }
    return true;
}

// Linux XP2 RVA 0x239ece0
bool PlayerCities::OnInitialize() {
    Disconnect();
    const auto id = ResolvePlayerID(GetOwner());
    if (!id) return false;
    handles_[0] = data_.built.Subscribe(
        // Linux XP2 RVA 0x240d970
        [this, owner = *id](const City& row, bool) {
            if (row.key.owner == owner && !row.delayed_death) AddItem(row.object);
        });
    handles_[1] = data_.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x240dab0
        [this, owner = *id](const City& row) {
            if (row.key.owner == owner) RemoveItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x239ef50
std::string_view PlayerCityStateUnits::GetTypeName() { return "COLLECTION_PLAYER_CITY_STATE_UNITS"; }

// Linux XP2 RVA 0x239ef70
bool PlayerCityStateUnits::GetItems(Objects& out) {
    const auto* player = OwnerPlayer();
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
    const auto id = ResolvePlayerID(GetOwner());
    if (!id) return false;
    handles_[0] = data_.unit_created.Subscribe(
        // Linux XP2 RVA 0x240dbe0
        [this, owner = *id](const Unit& unit, const City*) {
            const auto* player = data_.player(unit.owner);
            if (player && player->suzerain == owner) AddItem(unit.object);
        });
    handles_[1] = data_.unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x240dd40
        [this, owner = *id](const Unit& unit) {
            const auto* player = data_.player(unit.owner);
            if (player && player->suzerain == owner) RemoveItem(unit.object);
        });
    handles_[2] = data_.token.Subscribe(
        // Linux XP2 RVA 0x240dea0
        [this, owner = *id](const Player&, const Player& minor, Id, Id previous, bool) {
            if (minor.suzerain == previous) return;
            if (previous != owner && minor.suzerain != owner) return;
            for (const auto* unit : minor.units) {
                if (unit->delayed_death) continue;
                if (previous == owner) RemoveItem(unit->object);
                else AddItem(unit->object);
            }
        });
    // Linux XP2 RVA 0x240e140
    auto changed = [this](const Player& player) { if (player.minor) Invalidate(); };
    handles_[3] = data_.player_destroyed.Subscribe(changed);
    handles_[4] = data_.revived.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x239f4c0
std::string_view PlayerDistricts::GetTypeName() { return "COLLECTION_PLAYER_DISTRICTS"; }

// Linux XP2 RVA 0x239f4e0
bool PlayerDistricts::GetItems(Objects& out) {
    if (const auto* player = OwnerPlayer()) {
        for (const auto* row : player->districts)
            if (Ready(*row)) out.push_back(row->object);
    }
    return true;
}

// Linux XP2 RVA 0x239f610
bool PlayerDistricts::OnInitialize() {
    Disconnect();
    const auto id = ResolvePlayerID(GetOwner());
    if (!id) return false;
    handles_[0] = data_.constructed.Subscribe(
        // Linux XP2 RVA 0x240e300
        [this, owner = *id](const District& row, bool) {
            if (row.city.owner == owner && Ready(row)) AddItem(row.object);
        });
    handles_[1] = data_.district_destroyed.Subscribe(
        // Linux XP2 RVA 0x240e450
        [this, owner = *id](const District& row) {
            if (row.city.owner == owner) RemoveItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x239f7f0
std::string_view PlayerGovernors::GetTypeName() { return "COLLECTION_PLAYER_GOVERNORS"; }

// Linux XP2 RVA 0x239f810
bool PlayerGovernors::GetItems(Objects& out) {
    if (const auto* player = OwnerPlayer()) {
        for (const auto* row : player->governors)
            out.push_back(row->object);
    }
    return true;
}

// Linux XP2 RVA 0x239f970
bool PlayerGovernors::OnInitialize() {
    Disconnect();
    const auto id = ResolvePlayerID(GetOwner());
    if (!id) return false;
    handles_[0] = data_.appointed.Subscribe(
        // Linux XP2 RVA 0x240e580
        [this, owner = *id](const Governor& row) {
            if (row.owner == owner) AddItem(row.object);
        });
    return true;
}

// Linux XP2 RVA 0x239fac0
std::string_view PlayerTrainedUnits::GetTypeName() { return "COLLECTION_PLAYER_TRAINED_UNITS"; }

// Linux XP2 RVA 0x239fae0
bool PlayerTrainedUnits::IsStreamingCollection() const { return true; }

// Linux XP2 RVA 0x239faf0
bool PlayerTrainedUnits::GetItems(Objects&) { return false; }

// Linux XP2 RVA 0x239fb00
bool PlayerTrainedUnits::OnInitialize() {
    Disconnect();
    const auto id = ResolvePlayerID(GetOwner());
    if (!id) return false;
    handles_[0] = data_.unit_initialized.Subscribe(
        // Linux XP2 RVA 0x240e6c0
        [this, owner = *id](const Unit& unit, const City* city) {
            if (city && city->key.owner == owner) AddItem(unit.object);
        });
    return true;
}

// Linux XP2 RVA 0x23a0640
std::string_view UnitNearestOwnerCity::GetTypeName() { return "COLLECTION_UNIT_NEAREST_OWNER_CITY"; }

bool UnitNearestOwnerCity::GetItems(Objects& out) {
    if (auto city = data_.nearest_owner_city(GetOwner())) out.push_back(std::move(city));
    return true;
}

// Linux XP2 RVA 0x23a0850
bool UnitNearestOwnerCity::OnInitialize() {
    Disconnect();
    if (!GetOwner() || !ResolvePlayerID(GetOwner())) return false;
    handles_[0] = data_.built.Subscribe(
        // Linux XP2 RVA 0x240eba0
        [this](const City& city, bool) { OnCityBuiltOrDestroyed(city); });
    handles_[1] = data_.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x240ec80
        [this](const City& city) { OnCityBuiltOrDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23a09a0
void UnitNearestOwnerCity::OnCityBuiltOrDestroyed(const City& city) {
    if (ResolvePlayerID(GetOwner()).value_or(-1) == city.key.owner) Invalidate();
}

namespace {
template<class T>
CollectionFactory MakeFactory(Roster& data, std::uint32_t type) {
    return {type, [&data](const Object& owner) -> std::shared_ptr<SimpleCollection> {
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
    if (name == UnitNearestOwnerCity::GetTypeName() && nearest_owner_city)
        return MakeFactory<UnitNearestOwnerCity>(*this, type);
    if (name == AllPlayers::GetTypeName()) return MakeFactory<AllPlayers>(*this, type);
    if (name == AllUnits::GetTypeName()) return MakeFactory<AllUnits>(*this, type);
    if (name == MajorPlayers::GetTypeName()) return MakeFactory<MajorPlayers>(*this, type);
    if (name == MajorOpposingPlayers::GetTypeName()) return MakeFactory<MajorOpposingPlayers>(*this, type);
    if (name == MajorTeams::GetTypeName() && team_objects) return MakeFactory<MajorTeams>(*this, type);
    if (name == TeamPlayers::GetTypeName()) return MakeFactory<TeamPlayers>(*this, type);
    if (name == OwnerCity::GetTypeName()) return MakeFactory<OwnerCity>(*this, type);
    if (name == PlayerCapitalCity::GetTypeName()) return MakeFactory<PlayerCapitalCity>(*this, type);
    if (name == PlayerUnits::GetTypeName()) return MakeFactory<PlayerUnits>(*this, type);
    if (name == AllCities::GetTypeName()) return MakeFactory<AllCities>(*this, type);
    if (name == AllDistricts::GetTypeName()) return MakeFactory<AllDistricts>(*this, type);
    if (name == CityDistricts::GetTypeName()) return MakeFactory<CityDistricts>(*this, type);
    if (name == CityTrainedUnits::GetTypeName()) return MakeFactory<CityTrainedUnits>(*this, type);
    if (name == PlayerBuiltCities::GetTypeName()) return MakeFactory<PlayerBuiltCities>(*this, type);
    if (name == PlayerCities::GetTypeName()) return MakeFactory<PlayerCities>(*this, type);
    if (name == PlayerCityStateUnits::GetTypeName()) return MakeFactory<PlayerCityStateUnits>(*this, type);
    if (name == PlayerDistricts::GetTypeName()) return MakeFactory<PlayerDistricts>(*this, type);
    if (name == PlayerGovernors::GetTypeName()) return MakeFactory<PlayerGovernors>(*this, type);
    if (name == PlayerTrainedUnits::GetTypeName()) return MakeFactory<PlayerTrainedUnits>(*this, type);
    return {};
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// XP2 pending 0x2398b60
// XP2 pending 0x2398bd0
void AllCities::Destruct() {
    /* XP2 assembly
    0x2398b60: push   r15
    0x2398b62: push   r14
    0x2398b64: push   rbx
    0x2398b65: mov    r15,rdi
    0x2398b68: mov    rax,QWORD PTR [rip+0x1777f79]        # 3b10ae8 <vtable for GameEffects::Collections::AllCities+0xe0488>
    0x2398b6f: add    rax,0x10
    0x2398b73: mov    QWORD PTR [r15],rax
    0x2398b76: lea    r14,[r15+0x58]
    0x2398b7a: mov    rdi,r14
    0x2398b7d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2398b82: lea    rbx,[r15+0x68]
    0x2398b86: mov    rdi,rbx
    0x2398b89: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2398b8e: mov    rdi,rbx
    0x2398b91: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398b96: mov    rdi,r14
    0x2398b99: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398b9e: mov    rdi,r15
    0x2398ba1: pop    rbx
    0x2398ba2: pop    r14
    0x2398ba4: pop    r15
    0x2398ba6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2398bab: mov    rbx,rax
    0x2398bae: lea    rdi,[r15+0x68]
    0x2398bb2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398bb7: mov    rdi,r14
    0x2398bba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398bbf: mov    rdi,r15
    0x2398bc2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2398bc7: mov    rdi,rbx
    0x2398bca: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2398bd0: push   rbx
    0x2398bd1: mov    rbx,rdi
    0x2398bd4: call   1e9ab90 <GameEffects::Collections::AllCities::~AllCities()@plt>
    0x2398bd9: mov    rdi,rbx
    0x2398bdc: pop    rbx
    0x2398bdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2398b60);
}

// Linux XP2 RVA 0x2398c00
void AllCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2560a10
void AllCities::Construct() {
    /* XP2 assembly
    0x2560a10: push   r15
    0x2560a12: push   r14
    0x2560a14: push   rbx
    0x2560a15: mov    rbx,rdi
    0x2560a18: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2560a1d: mov    rax,QWORD PTR [rip+0x15b00c4]        # 3b10ae8 <vtable for GameEffects::Collections::AllCities+0xe0488>
    0x2560a24: add    rax,0x10
    0x2560a28: mov    QWORD PTR [rbx],rax
    0x2560a2b: lea    r14,[rbx+0x58]
    0x2560a2f: mov    rdi,r14
    0x2560a32: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2560a37: lea    rdi,[rbx+0x68]
    0x2560a3b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2560a40: pop    rbx
    0x2560a41: pop    r14
    0x2560a43: pop    r15
    0x2560a45: ret
    0x2560a46: mov    r15,rax
    0x2560a49: mov    rdi,r14
    0x2560a4c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2560a51: jmp    2560a56
    0x2560a53: mov    r15,rax
    0x2560a56: mov    rdi,rbx
    0x2560a59: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2560a5e: mov    rdi,r15
    0x2560a61: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2560a10);
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// XP2 pending 0x2398ea0
// XP2 pending 0x2398f10
void AllDistricts::Destruct() {
    /* XP2 assembly
    0x2398ea0: push   r15
    0x2398ea2: push   r14
    0x2398ea4: push   rbx
    0x2398ea5: mov    r15,rdi
    0x2398ea8: mov    rax,QWORD PTR [rip+0x1772cb9]        # 3b0bb68 <vtable for GameEffects::Collections::AllDistricts+0xdb478>
    0x2398eaf: add    rax,0x10
    0x2398eb3: mov    QWORD PTR [r15],rax
    0x2398eb6: lea    r14,[r15+0x58]
    0x2398eba: mov    rdi,r14
    0x2398ebd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2398ec2: lea    rbx,[r15+0x68]
    0x2398ec6: mov    rdi,rbx
    0x2398ec9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2398ece: mov    rdi,rbx
    0x2398ed1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398ed6: mov    rdi,r14
    0x2398ed9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398ede: mov    rdi,r15
    0x2398ee1: pop    rbx
    0x2398ee2: pop    r14
    0x2398ee4: pop    r15
    0x2398ee6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2398eeb: mov    rbx,rax
    0x2398eee: lea    rdi,[r15+0x68]
    0x2398ef2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398ef7: mov    rdi,r14
    0x2398efa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398eff: mov    rdi,r15
    0x2398f02: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2398f07: mov    rdi,rbx
    0x2398f0a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2398f10: push   rbx
    0x2398f11: mov    rbx,rdi
    0x2398f14: call   1e251d0 <GameEffects::Collections::AllDistricts::~AllDistricts()@plt>
    0x2398f19: mov    rdi,rbx
    0x2398f1c: pop    rbx
    0x2398f1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2398ea0);
}

// Linux XP2 RVA 0x2398f40
void AllDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25612e0
void AllDistricts::Construct() {
    /* XP2 assembly
    0x25612e0: push   r15
    0x25612e2: push   r14
    0x25612e4: push   rbx
    0x25612e5: mov    rbx,rdi
    0x25612e8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x25612ed: mov    rax,QWORD PTR [rip+0x15aa874]        # 3b0bb68 <vtable for GameEffects::Collections::AllDistricts+0xdb478>
    0x25612f4: add    rax,0x10
    0x25612f8: mov    QWORD PTR [rbx],rax
    0x25612fb: lea    r14,[rbx+0x58]
    0x25612ff: mov    rdi,r14
    0x2561302: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2561307: lea    rdi,[rbx+0x68]
    0x256130b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2561310: pop    rbx
    0x2561311: pop    r14
    0x2561313: pop    r15
    0x2561315: ret
    0x2561316: mov    r15,rax
    0x2561319: mov    rdi,r14
    0x256131c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2561321: jmp    2561326
    0x2561323: mov    r15,rax
    0x2561326: mov    rdi,rbx
    0x2561329: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256132e: mov    rdi,r15
    0x2561331: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x25612e0);
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// XP2 pending 0x233e730
// XP2 pending 0x233e7d0
void AllPlayers::Destruct() {
    /* XP2 assembly
    0x233e730: push   r15
    0x233e732: push   r14
    0x233e734: push   r12
    0x233e736: push   rbx
    0x233e737: push   rax
    0x233e738: mov    r12,rdi
    0x233e73b: mov    rax,QWORD PTR [rip+0x17e152e]        # 3b1fc70 <vtable for GameEffects::Collections::AllPlayers+0xf6e98>
    0x233e742: add    rax,0x10
    0x233e746: mov    QWORD PTR [r12],rax
    0x233e74a: lea    r14,[r12+0x68]
    0x233e74f: mov    rdi,r14
    0x233e752: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233e757: lea    r15,[r12+0x58]
    0x233e75c: mov    rdi,r15
    0x233e75f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233e764: lea    rbx,[r12+0x78]
    0x233e769: mov    rdi,rbx
    0x233e76c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233e771: mov    rdi,rbx
    0x233e774: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e779: mov    rdi,r14
    0x233e77c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e781: mov    rdi,r15
    0x233e784: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e789: mov    rdi,r12
    0x233e78c: add    rsp,0x8
    0x233e790: pop    rbx
    0x233e791: pop    r12
    0x233e793: pop    r14
    0x233e795: pop    r15
    0x233e797: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233e79c: mov    rbx,rax
    0x233e79f: lea    rdi,[r12+0x78]
    0x233e7a4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e7a9: mov    rdi,r14
    0x233e7ac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e7b1: lea    rdi,[r12+0x58]
    0x233e7b6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e7bb: mov    rdi,r12
    0x233e7be: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233e7c3: mov    rdi,rbx
    0x233e7c6: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x233e7d0: push   rbx
    0x233e7d1: mov    rbx,rdi
    0x233e7d4: call   1f32b70 <GameEffects::Collections::AllPlayers::~AllPlayers()@plt>
    0x233e7d9: mov    rdi,rbx
    0x233e7dc: pop    rbx
    0x233e7dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x233e730);
}

// Linux XP2 RVA 0x233e800
void AllPlayers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2459290
void AllPlayers::Construct() {
    /* XP2 assembly
    0x2459290: push   r15
    0x2459292: push   r14
    0x2459294: push   r12
    0x2459296: push   rbx
    0x2459297: push   rax
    0x2459298: mov    rbx,rdi
    0x245929b: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x24592a0: mov    rax,QWORD PTR [rip+0x16c69c9]        # 3b1fc70 <vtable for GameEffects::Collections::AllPlayers+0xf6e98>
    0x24592a7: add    rax,0x10
    0x24592ab: mov    QWORD PTR [rbx],rax
    0x24592ae: lea    r14,[rbx+0x58]
    0x24592b2: mov    rdi,r14
    0x24592b5: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24592ba: lea    r12,[rbx+0x68]
    0x24592be: mov    rdi,r12
    0x24592c1: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24592c6: lea    rdi,[rbx+0x78]
    0x24592ca: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24592cf: add    rsp,0x8
    0x24592d3: pop    rbx
    0x24592d4: pop    r12
    0x24592d6: pop    r14
    0x24592d8: pop    r15
    0x24592da: ret
    0x24592db: mov    r15,rax
    0x24592de: mov    rdi,r12
    0x24592e1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x24592e6: jmp    24592eb
    0x24592e8: mov    r15,rax
    0x24592eb: mov    rdi,r14
    0x24592ee: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x24592f3: jmp    24592f8
    0x24592f5: mov    r15,rax
    0x24592f8: mov    rdi,rbx
    0x24592fb: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2459300: mov    rdi,r15
    0x2459303: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2459290);
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// XP2 pending 0x233f340
// XP2 pending 0x233f3b0
void AllUnits::Destruct() {
    /* XP2 assembly
    0x233f340: push   r15
    0x233f342: push   r14
    0x233f344: push   rbx
    0x233f345: mov    r15,rdi
    0x233f348: mov    rax,QWORD PTR [rip+0x17d0679]        # 3b0f9c8 <vtable for GameEffects::Collections::AllUnits+0xe69b0>
    0x233f34f: add    rax,0x10
    0x233f353: mov    QWORD PTR [r15],rax
    0x233f356: lea    r14,[r15+0x58]
    0x233f35a: mov    rdi,r14
    0x233f35d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233f362: lea    rbx,[r15+0x68]
    0x233f366: mov    rdi,rbx
    0x233f369: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233f36e: mov    rdi,rbx
    0x233f371: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f376: mov    rdi,r14
    0x233f379: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f37e: mov    rdi,r15
    0x233f381: pop    rbx
    0x233f382: pop    r14
    0x233f384: pop    r15
    0x233f386: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233f38b: mov    rbx,rax
    0x233f38e: lea    rdi,[r15+0x68]
    0x233f392: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f397: mov    rdi,r14
    0x233f39a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f39f: mov    rdi,r15
    0x233f3a2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233f3a7: mov    rdi,rbx
    0x233f3aa: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x233f3b0: push   rbx
    0x233f3b1: mov    rbx,rdi
    0x233f3b4: call   1ef8640 <GameEffects::Collections::AllUnits::~AllUnits()@plt>
    0x233f3b9: mov    rdi,rbx
    0x233f3bc: pop    rbx
    0x233f3bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x233f340);
}

// Linux XP2 RVA 0x233f3e0
void AllUnits::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x245b970
void AllUnits::Construct() {
    /* XP2 assembly
    0x245b970: push   r15
    0x245b972: push   r14
    0x245b974: push   rbx
    0x245b975: mov    rbx,rdi
    0x245b978: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x245b97d: mov    rax,QWORD PTR [rip+0x16b4044]        # 3b0f9c8 <vtable for GameEffects::Collections::AllUnits+0xe69b0>
    0x245b984: add    rax,0x10
    0x245b988: mov    QWORD PTR [rbx],rax
    0x245b98b: lea    r14,[rbx+0x58]
    0x245b98f: mov    rdi,r14
    0x245b992: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245b997: lea    rdi,[rbx+0x68]
    0x245b99b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245b9a0: pop    rbx
    0x245b9a1: pop    r14
    0x245b9a3: pop    r15
    0x245b9a5: ret
    0x245b9a6: mov    r15,rax
    0x245b9a9: mov    rdi,r14
    0x245b9ac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x245b9b1: jmp    245b9b6
    0x245b9b3: mov    r15,rax
    0x245b9b6: mov    rdi,rbx
    0x245b9b9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x245b9be: mov    rdi,r15
    0x245b9c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x245b970);
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// XP2 pending 0x239b280
// XP2 pending 0x239b2f0
void CityDistricts::Destruct() {
    /* XP2 assembly
    0x239b280: push   r15
    0x239b282: push   r14
    0x239b284: push   rbx
    0x239b285: mov    r15,rdi
    0x239b288: mov    rax,QWORD PTR [rip+0x17732c1]        # 3b0e550 <vtable for GameEffects::Collections::CityDistricts+0xdd9e0>
    0x239b28f: add    rax,0x10
    0x239b293: mov    QWORD PTR [r15],rax
    0x239b296: lea    r14,[r15+0x58]
    0x239b29a: mov    rdi,r14
    0x239b29d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239b2a2: lea    rbx,[r15+0x68]
    0x239b2a6: mov    rdi,rbx
    0x239b2a9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239b2ae: mov    rdi,rbx
    0x239b2b1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b2b6: mov    rdi,r14
    0x239b2b9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b2be: mov    rdi,r15
    0x239b2c1: pop    rbx
    0x239b2c2: pop    r14
    0x239b2c4: pop    r15
    0x239b2c6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239b2cb: mov    rbx,rax
    0x239b2ce: lea    rdi,[r15+0x68]
    0x239b2d2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b2d7: mov    rdi,r14
    0x239b2da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b2df: mov    rdi,r15
    0x239b2e2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239b2e7: mov    rdi,rbx
    0x239b2ea: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239b2f0: push   rbx
    0x239b2f1: mov    rbx,rdi
    0x239b2f4: call   1eae940 <GameEffects::Collections::CityDistricts::~CityDistricts()@plt>
    0x239b2f9: mov    rdi,rbx
    0x239b2fc: pop    rbx
    0x239b2fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239b280);
}

// Linux XP2 RVA 0x239b320
void CityDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2566090
void CityDistricts::Construct() {
    /* XP2 assembly
    0x2566090: push   r15
    0x2566092: push   r14
    0x2566094: push   rbx
    0x2566095: mov    rbx,rdi
    0x2566098: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256609d: mov    rax,QWORD PTR [rip+0x15a84ac]        # 3b0e550 <vtable for GameEffects::Collections::CityDistricts+0xdd9e0>
    0x25660a4: add    rax,0x10
    0x25660a8: mov    QWORD PTR [rbx],rax
    0x25660ab: lea    r14,[rbx+0x58]
    0x25660af: mov    rdi,r14
    0x25660b2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25660b7: lea    rdi,[rbx+0x68]
    0x25660bb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25660c0: pop    rbx
    0x25660c1: pop    r14
    0x25660c3: pop    r15
    0x25660c5: ret
    0x25660c6: mov    r15,rax
    0x25660c9: mov    rdi,r14
    0x25660cc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x25660d1: jmp    25660d6
    0x25660d3: mov    r15,rax
    0x25660d6: mov    rdi,rbx
    0x25660d9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x25660de: mov    rdi,r15
    0x25660e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2566090);
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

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

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// XP2 pending 0x233fc50
// XP2 pending 0x233fcf0
void MajorOpposingPlayers::Destruct() {
    /* XP2 assembly
    0x233fc50: push   r15
    0x233fc52: push   r14
    0x233fc54: push   r12
    0x233fc56: push   rbx
    0x233fc57: push   rax
    0x233fc58: mov    r12,rdi
    0x233fc5b: mov    rax,QWORD PTR [rip+0x17e0406]        # 3b20068 <vtable for GameEffects::Collections::MajorOpposingPlayers+0xf6ea0>
    0x233fc62: add    rax,0x10
    0x233fc66: mov    QWORD PTR [r12],rax
    0x233fc6a: lea    r14,[r12+0x70]
    0x233fc6f: mov    rdi,r14
    0x233fc72: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233fc77: lea    r15,[r12+0x60]
    0x233fc7c: mov    rdi,r15
    0x233fc7f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233fc84: mov    rbx,r12
    0x233fc87: sub    rbx,0xffffffffffffff80
    0x233fc8b: mov    rdi,rbx
    0x233fc8e: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233fc93: mov    rdi,rbx
    0x233fc96: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233fc9b: mov    rdi,r14
    0x233fc9e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233fca3: mov    rdi,r15
    0x233fca6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233fcab: mov    rdi,r12
    0x233fcae: add    rsp,0x8
    0x233fcb2: pop    rbx
    0x233fcb3: pop    r12
    0x233fcb5: pop    r14
    0x233fcb7: pop    r15
    0x233fcb9: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233fcbe: mov    rbx,rax
    0x233fcc1: mov    rdi,r12
    0x233fcc4: sub    rdi,0xffffffffffffff80
    0x233fcc8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233fccd: mov    rdi,r14
    0x233fcd0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233fcd5: lea    rdi,[r12+0x60]
    0x233fcda: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233fcdf: mov    rdi,r12
    0x233fce2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233fce7: mov    rdi,rbx
    0x233fcea: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x233fcf0: push   rbx
    0x233fcf1: mov    rbx,rdi
    0x233fcf4: call   1e578b0 <GameEffects::Collections::MajorOpposingPlayers::~MajorOpposingPlayers()@plt>
    0x233fcf9: mov    rdi,rbx
    0x233fcfc: pop    rbx
    0x233fcfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x233fc50);
}

// Linux XP2 RVA 0x233fd20
void MajorOpposingPlayers::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("A collection of all major players EXCEPT those in the owner's team.");
    info.ContextInterface<GameEffects::ITeamInterface>();
    info.SubjectInterface<GameEffects::IPlayerInterface>();
}

// XP2 pending 0x245d5d0
void MajorOpposingPlayers::Construct() {
    /* XP2 assembly
    0x245d5d0: push   r15
    0x245d5d2: push   r14
    0x245d5d4: push   r12
    0x245d5d6: push   rbx
    0x245d5d7: push   rax
    0x245d5d8: mov    rbx,rdi
    0x245d5db: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x245d5e0: mov    rax,QWORD PTR [rip+0x16c2a81]        # 3b20068 <vtable for GameEffects::Collections::MajorOpposingPlayers+0xf6ea0>
    0x245d5e7: add    rax,0x10
    0x245d5eb: mov    QWORD PTR [rbx],rax
    0x245d5ee: lea    r14,[rbx+0x60]
    0x245d5f2: mov    rdi,r14
    0x245d5f5: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245d5fa: lea    r12,[rbx+0x70]
    0x245d5fe: mov    rdi,r12
    0x245d601: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245d606: mov    rdi,rbx
    0x245d609: sub    rdi,0xffffffffffffff80
    0x245d60d: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245d612: add    rsp,0x8
    0x245d616: pop    rbx
    0x245d617: pop    r12
    0x245d619: pop    r14
    0x245d61b: pop    r15
    0x245d61d: ret
    0x245d61e: mov    r15,rax
    0x245d621: mov    rdi,r12
    0x245d624: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x245d629: jmp    245d62e
    0x245d62b: mov    r15,rax
    0x245d62e: mov    rdi,r14
    0x245d631: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x245d636: jmp    245d63b
    0x245d638: mov    r15,rax
    0x245d63b: mov    rdi,rbx
    0x245d63e: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x245d643: mov    rdi,r15
    0x245d646: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x245d5d0);
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// XP2 pending 0x23404c0
// XP2 pending 0x2340560
void MajorPlayers::Destruct() {
    /* XP2 assembly
    0x23404c0: push   r15
    0x23404c2: push   r14
    0x23404c4: push   r12
    0x23404c6: push   rbx
    0x23404c7: push   rax
    0x23404c8: mov    r12,rdi
    0x23404cb: mov    rax,QWORD PTR [rip+0x17df7d6]        # 3b1fca8 <vtable for GameEffects::Collections::MajorPlayers+0xf69c0>
    0x23404d2: add    rax,0x10
    0x23404d6: mov    QWORD PTR [r12],rax
    0x23404da: lea    r14,[r12+0x68]
    0x23404df: mov    rdi,r14
    0x23404e2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23404e7: lea    r15,[r12+0x58]
    0x23404ec: mov    rdi,r15
    0x23404ef: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23404f4: lea    rbx,[r12+0x78]
    0x23404f9: mov    rdi,rbx
    0x23404fc: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2340501: mov    rdi,rbx
    0x2340504: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340509: mov    rdi,r14
    0x234050c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340511: mov    rdi,r15
    0x2340514: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340519: mov    rdi,r12
    0x234051c: add    rsp,0x8
    0x2340520: pop    rbx
    0x2340521: pop    r12
    0x2340523: pop    r14
    0x2340525: pop    r15
    0x2340527: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x234052c: mov    rbx,rax
    0x234052f: lea    rdi,[r12+0x78]
    0x2340534: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340539: mov    rdi,r14
    0x234053c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340541: lea    rdi,[r12+0x58]
    0x2340546: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234054b: mov    rdi,r12
    0x234054e: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2340553: mov    rdi,rbx
    0x2340556: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2340560: push   rbx
    0x2340561: mov    rbx,rdi
    0x2340564: call   1e72b40 <GameEffects::Collections::MajorPlayers::~MajorPlayers()@plt>
    0x2340569: mov    rdi,rbx
    0x234056c: pop    rbx
    0x234056d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23404c0);
}

// Linux XP2 RVA 0x2340590
void MajorPlayers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x245f410
void MajorPlayers::Construct() {
    /* XP2 assembly
    0x245f410: push   r15
    0x245f412: push   r14
    0x245f414: push   r12
    0x245f416: push   rbx
    0x245f417: push   rax
    0x245f418: mov    rbx,rdi
    0x245f41b: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x245f420: mov    rax,QWORD PTR [rip+0x16c0881]        # 3b1fca8 <vtable for GameEffects::Collections::MajorPlayers+0xf69c0>
    0x245f427: add    rax,0x10
    0x245f42b: mov    QWORD PTR [rbx],rax
    0x245f42e: lea    r14,[rbx+0x58]
    0x245f432: mov    rdi,r14
    0x245f435: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245f43a: lea    r12,[rbx+0x68]
    0x245f43e: mov    rdi,r12
    0x245f441: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245f446: lea    rdi,[rbx+0x78]
    0x245f44a: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245f44f: add    rsp,0x8
    0x245f453: pop    rbx
    0x245f454: pop    r12
    0x245f456: pop    r14
    0x245f458: pop    r15
    0x245f45a: ret
    0x245f45b: mov    r15,rax
    0x245f45e: mov    rdi,r12
    0x245f461: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x245f466: jmp    245f46b
    0x245f468: mov    r15,rax
    0x245f46b: mov    rdi,r14
    0x245f46e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x245f473: jmp    245f478
    0x245f475: mov    r15,rax
    0x245f478: mov    rdi,rbx
    0x245f47b: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x245f480: mov    rdi,r15
    0x245f483: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x245f410);
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// XP2 pending 0x2340850
// XP2 pending 0x23408f0
void MajorTeams::Destruct() {
    /* XP2 assembly
    0x2340850: push   r15
    0x2340852: push   r14
    0x2340854: push   r12
    0x2340856: push   rbx
    0x2340857: push   rax
    0x2340858: mov    r12,rdi
    0x234085b: mov    rax,QWORD PTR [rip+0x17d3f6e]        # 3b147d0 <vtable for GameEffects::Collections::MajorTeams+0xeb458>
    0x2340862: add    rax,0x10
    0x2340866: mov    QWORD PTR [r12],rax
    0x234086a: lea    r14,[r12+0x68]
    0x234086f: mov    rdi,r14
    0x2340872: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2340877: lea    r15,[r12+0x58]
    0x234087c: mov    rdi,r15
    0x234087f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2340884: lea    rbx,[r12+0x78]
    0x2340889: mov    rdi,rbx
    0x234088c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2340891: mov    rdi,rbx
    0x2340894: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340899: mov    rdi,r14
    0x234089c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23408a1: mov    rdi,r15
    0x23408a4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23408a9: mov    rdi,r12
    0x23408ac: add    rsp,0x8
    0x23408b0: pop    rbx
    0x23408b1: pop    r12
    0x23408b3: pop    r14
    0x23408b5: pop    r15
    0x23408b7: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x23408bc: mov    rbx,rax
    0x23408bf: lea    rdi,[r12+0x78]
    0x23408c4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23408c9: mov    rdi,r14
    0x23408cc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23408d1: lea    rdi,[r12+0x58]
    0x23408d6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23408db: mov    rdi,r12
    0x23408de: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x23408e3: mov    rdi,rbx
    0x23408e6: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23408f0: push   rbx
    0x23408f1: mov    rbx,rdi
    0x23408f4: call   1f9b710 <GameEffects::Collections::MajorTeams::~MajorTeams()@plt>
    0x23408f9: mov    rdi,rbx
    0x23408fc: pop    rbx
    0x23408fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2340850);
}

// Linux XP2 RVA 0x2340920
void MajorTeams::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x245fd10
void MajorTeams::Construct() {
    /* XP2 assembly
    0x245fd10: push   r15
    0x245fd12: push   r14
    0x245fd14: push   r12
    0x245fd16: push   rbx
    0x245fd17: push   rax
    0x245fd18: mov    rbx,rdi
    0x245fd1b: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x245fd20: mov    rax,QWORD PTR [rip+0x16b4aa9]        # 3b147d0 <vtable for GameEffects::Collections::MajorTeams+0xeb458>
    0x245fd27: add    rax,0x10
    0x245fd2b: mov    QWORD PTR [rbx],rax
    0x245fd2e: lea    r14,[rbx+0x58]
    0x245fd32: mov    rdi,r14
    0x245fd35: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245fd3a: lea    r12,[rbx+0x68]
    0x245fd3e: mov    rdi,r12
    0x245fd41: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245fd46: lea    rdi,[rbx+0x78]
    0x245fd4a: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245fd4f: add    rsp,0x8
    0x245fd53: pop    rbx
    0x245fd54: pop    r12
    0x245fd56: pop    r14
    0x245fd58: pop    r15
    0x245fd5a: ret
    0x245fd5b: mov    r15,rax
    0x245fd5e: mov    rdi,r12
    0x245fd61: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x245fd66: jmp    245fd6b
    0x245fd68: mov    r15,rax
    0x245fd6b: mov    rdi,r14
    0x245fd6e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x245fd73: jmp    245fd78
    0x245fd75: mov    r15,rax
    0x245fd78: mov    rdi,rbx
    0x245fd7b: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x245fd80: mov    rdi,r15
    0x245fd83: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x245fd10);
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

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

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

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

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// XP2 pending 0x2340f60
// XP2 pending 0x2340fd0
void PlayerCapitalCity::Destruct() {
    /* XP2 assembly
    0x2340f60: push   r15
    0x2340f62: push   r14
    0x2340f64: push   rbx
    0x2340f65: mov    r15,rdi
    0x2340f68: mov    rax,QWORD PTR [rip+0x17ce231]        # 3b0f1a0 <vtable for GameEffects::Collections::PlayerCapitalCity+0xe5d98>
    0x2340f6f: add    rax,0x10
    0x2340f73: mov    QWORD PTR [r15],rax
    0x2340f76: lea    r14,[r15+0x58]
    0x2340f7a: mov    rdi,r14
    0x2340f7d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2340f82: lea    rbx,[r15+0x68]
    0x2340f86: mov    rdi,rbx
    0x2340f89: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2340f8e: mov    rdi,rbx
    0x2340f91: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340f96: mov    rdi,r14
    0x2340f99: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340f9e: mov    rdi,r15
    0x2340fa1: pop    rbx
    0x2340fa2: pop    r14
    0x2340fa4: pop    r15
    0x2340fa6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2340fab: mov    rbx,rax
    0x2340fae: lea    rdi,[r15+0x68]
    0x2340fb2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340fb7: mov    rdi,r14
    0x2340fba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340fbf: mov    rdi,r15
    0x2340fc2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2340fc7: mov    rdi,rbx
    0x2340fca: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2340fd0: push   rbx
    0x2340fd1: mov    rbx,rdi
    0x2340fd4: call   1e55500 <GameEffects::Collections::PlayerCapitalCity::~PlayerCapitalCity()@plt>
    0x2340fd9: mov    rdi,rbx
    0x2340fdc: pop    rbx
    0x2340fdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2340f60);
}

// Linux XP2 RVA 0x2341000
void PlayerCapitalCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2461fb0
void PlayerCapitalCity::Construct() {
    /* XP2 assembly
    0x2461fb0: push   r15
    0x2461fb2: push   r14
    0x2461fb4: push   rbx
    0x2461fb5: mov    rbx,rdi
    0x2461fb8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2461fbd: mov    rax,QWORD PTR [rip+0x16ad1dc]        # 3b0f1a0 <vtable for GameEffects::Collections::PlayerCapitalCity+0xe5d98>
    0x2461fc4: add    rax,0x10
    0x2461fc8: mov    QWORD PTR [rbx],rax
    0x2461fcb: lea    r14,[rbx+0x58]
    0x2461fcf: mov    rdi,r14
    0x2461fd2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2461fd7: lea    rdi,[rbx+0x68]
    0x2461fdb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2461fe0: pop    rbx
    0x2461fe1: pop    r14
    0x2461fe3: pop    r15
    0x2461fe5: ret
    0x2461fe6: mov    r15,rax
    0x2461fe9: mov    rdi,r14
    0x2461fec: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2461ff1: jmp    2461ff6
    0x2461ff3: mov    r15,rax
    0x2461ff6: mov    rdi,rbx
    0x2461ff9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2461ffe: mov    rdi,r15
    0x2462001: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2461fb0);
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// XP2 pending 0x239eaf0
// XP2 pending 0x239eb60
void PlayerCities::Destruct() {
    /* XP2 assembly
    0x239eaf0: push   r15
    0x239eaf2: push   r14
    0x239eaf4: push   rbx
    0x239eaf5: mov    r15,rdi
    0x239eaf8: mov    rax,QWORD PTR [rip+0x1776bc1]        # 3b156c0 <vtable for GameEffects::Collections::PlayerCities+0xe4490>
    0x239eaff: add    rax,0x10
    0x239eb03: mov    QWORD PTR [r15],rax
    0x239eb06: lea    r14,[r15+0x58]
    0x239eb0a: mov    rdi,r14
    0x239eb0d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239eb12: lea    rbx,[r15+0x68]
    0x239eb16: mov    rdi,rbx
    0x239eb19: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239eb1e: mov    rdi,rbx
    0x239eb21: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eb26: mov    rdi,r14
    0x239eb29: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eb2e: mov    rdi,r15
    0x239eb31: pop    rbx
    0x239eb32: pop    r14
    0x239eb34: pop    r15
    0x239eb36: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239eb3b: mov    rbx,rax
    0x239eb3e: lea    rdi,[r15+0x68]
    0x239eb42: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eb47: mov    rdi,r14
    0x239eb4a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eb4f: mov    rdi,r15
    0x239eb52: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239eb57: mov    rdi,rbx
    0x239eb5a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239eb60: push   rbx
    0x239eb61: mov    rbx,rdi
    0x239eb64: call   1f2eaf0 <GameEffects::Collections::PlayerCities::~PlayerCities()@plt>
    0x239eb69: mov    rdi,rbx
    0x239eb6c: pop    rbx
    0x239eb6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239eaf0);
}

// Linux XP2 RVA 0x239eb90
void PlayerCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x256ccb0
void PlayerCities::Construct() {
    /* XP2 assembly
    0x256ccb0: push   r15
    0x256ccb2: push   r14
    0x256ccb4: push   rbx
    0x256ccb5: mov    rbx,rdi
    0x256ccb8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256ccbd: mov    rax,QWORD PTR [rip+0x15a89fc]        # 3b156c0 <vtable for GameEffects::Collections::PlayerCities+0xe4490>
    0x256ccc4: add    rax,0x10
    0x256ccc8: mov    QWORD PTR [rbx],rax
    0x256cccb: lea    r14,[rbx+0x58]
    0x256cccf: mov    rdi,r14
    0x256ccd2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256ccd7: lea    rdi,[rbx+0x68]
    0x256ccdb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256cce0: pop    rbx
    0x256cce1: pop    r14
    0x256cce3: pop    r15
    0x256cce5: ret
    0x256cce6: mov    r15,rax
    0x256cce9: mov    rdi,r14
    0x256ccec: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256ccf1: jmp    256ccf6
    0x256ccf3: mov    r15,rax
    0x256ccf6: mov    rdi,rbx
    0x256ccf9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256ccfe: mov    rdi,r15
    0x256cd01: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x256ccb0);
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// XP2 pending 0x239ee40
// XP2 pending 0x239ef30
void PlayerCityStateUnits::Destruct() {
    /* XP2 assembly
    0x239ee40: push   rbp
    0x239ee41: push   r15
    0x239ee43: push   r14
    0x239ee45: push   r13
    0x239ee47: push   r12
    0x239ee49: push   rbx
    0x239ee4a: push   rax
    0x239ee4b: mov    rbx,rdi
    0x239ee4e: mov    rax,QWORD PTR [rip+0x1767eeb]        # 3b06d40 <vtable for GameEffects::Collections::PlayerCityStateUnits+0xd5a80>
    0x239ee55: add    rax,0x10
    0x239ee59: mov    QWORD PTR [rbx],rax
    0x239ee5c: lea    r14,[rbx+0x58]
    0x239ee60: mov    rdi,r14
    0x239ee63: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239ee68: lea    r15,[rbx+0x68]
    0x239ee6c: mov    rdi,r15
    0x239ee6f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239ee74: lea    r12,[rbx+0x78]
    0x239ee78: mov    rdi,r12
    0x239ee7b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239ee80: lea    r13,[rbx+0x88]
    0x239ee87: mov    rdi,r13
    0x239ee8a: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239ee8f: lea    rbp,[rbx+0x98]
    0x239ee96: mov    rdi,rbp
    0x239ee99: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239ee9e: mov    rdi,rbp
    0x239eea1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eea6: mov    rdi,r13
    0x239eea9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eeae: mov    rdi,r12
    0x239eeb1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eeb6: mov    rdi,r15
    0x239eeb9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eebe: mov    rdi,r14
    0x239eec1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eec6: mov    rdi,rbx
    0x239eec9: add    rsp,0x8
    0x239eecd: pop    rbx
    0x239eece: pop    r12
    0x239eed0: pop    r13
    0x239eed2: pop    r14
    0x239eed4: pop    r15
    0x239eed6: pop    rbp
    0x239eed7: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239eedc: mov    rbp,rax
    0x239eedf: lea    rdi,[rbx+0x98]
    0x239eee6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eeeb: lea    rdi,[rbx+0x88]
    0x239eef2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eef7: lea    rdi,[rbx+0x78]
    0x239eefb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ef00: lea    rdi,[rbx+0x68]
    0x239ef04: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ef09: mov    rdi,r14
    0x239ef0c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ef11: mov    rdi,rbx
    0x239ef14: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239ef19: mov    rdi,rbp
    0x239ef1c: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239ef30: push   rbx
    0x239ef31: mov    rbx,rdi
    0x239ef34: call   1e3f1e0 <GameEffects::Collections::PlayerCityStateUnits::~PlayerCityStateUnits()@plt>
    0x239ef39: mov    rdi,rbx
    0x239ef3c: pop    rbx
    0x239ef3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239ee40);
}

// Linux XP2 RVA 0x239ef60
void PlayerCityStateUnits::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x256d5a0
void PlayerCityStateUnits::Construct() {
    /* XP2 assembly
    0x256d5a0: push   rbp
    0x256d5a1: push   r15
    0x256d5a3: push   r14
    0x256d5a5: push   r13
    0x256d5a7: push   r12
    0x256d5a9: push   rbx
    0x256d5aa: push   rax
    0x256d5ab: mov    rbx,rdi
    0x256d5ae: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256d5b3: mov    rax,QWORD PTR [rip+0x1599786]        # 3b06d40 <vtable for GameEffects::Collections::PlayerCityStateUnits+0xd5a80>
    0x256d5ba: add    rax,0x10
    0x256d5be: mov    QWORD PTR [rbx],rax
    0x256d5c1: lea    r14,[rbx+0x58]
    0x256d5c5: mov    rdi,r14
    0x256d5c8: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256d5cd: lea    r15,[rbx+0x68]
    0x256d5d1: mov    rdi,r15
    0x256d5d4: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256d5d9: lea    r13,[rbx+0x78]
    0x256d5dd: mov    rdi,r13
    0x256d5e0: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256d5e5: lea    rbp,[rbx+0x88]
    0x256d5ec: mov    rdi,rbp
    0x256d5ef: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256d5f4: lea    rdi,[rbx+0x98]
    0x256d5fb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256d600: add    rsp,0x8
    0x256d604: pop    rbx
    0x256d605: pop    r12
    0x256d607: pop    r13
    0x256d609: pop    r14
    0x256d60b: pop    r15
    0x256d60d: pop    rbp
    0x256d60e: ret
    0x256d60f: mov    r12,rax
    0x256d612: mov    rdi,rbp
    0x256d615: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256d61a: jmp    256d61f
    0x256d61c: mov    r12,rax
    0x256d61f: mov    rdi,r13
    0x256d622: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256d627: jmp    256d62c
    0x256d629: mov    r12,rax
    0x256d62c: mov    rdi,r15
    0x256d62f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256d634: jmp    256d639
    0x256d636: mov    r12,rax
    0x256d639: mov    rdi,r14
    0x256d63c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256d641: jmp    256d646
    0x256d643: mov    r12,rax
    0x256d646: mov    rdi,rbx
    0x256d649: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256d64e: mov    rdi,r12
    0x256d651: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x256d5a0);
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// XP2 pending 0x239f430
// XP2 pending 0x239f4a0
void PlayerDistricts::Destruct() {
    /* XP2 assembly
    0x239f430: push   r15
    0x239f432: push   r14
    0x239f434: push   rbx
    0x239f435: mov    r15,rdi
    0x239f438: mov    rax,QWORD PTR [rip+0x177c6c9]        # 3b1bb08 <vtable for GameEffects::Collections::PlayerDistricts+0xea7b8>
    0x239f43f: add    rax,0x10
    0x239f443: mov    QWORD PTR [r15],rax
    0x239f446: lea    r14,[r15+0x58]
    0x239f44a: mov    rdi,r14
    0x239f44d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239f452: lea    rbx,[r15+0x68]
    0x239f456: mov    rdi,rbx
    0x239f459: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239f45e: mov    rdi,rbx
    0x239f461: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239f466: mov    rdi,r14
    0x239f469: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239f46e: mov    rdi,r15
    0x239f471: pop    rbx
    0x239f472: pop    r14
    0x239f474: pop    r15
    0x239f476: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239f47b: mov    rbx,rax
    0x239f47e: lea    rdi,[r15+0x68]
    0x239f482: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239f487: mov    rdi,r14
    0x239f48a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239f48f: mov    rdi,r15
    0x239f492: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239f497: mov    rdi,rbx
    0x239f49a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239f4a0: push   rbx
    0x239f4a1: mov    rbx,rdi
    0x239f4a4: call   1f22ae0 <GameEffects::Collections::PlayerDistricts::~PlayerDistricts()@plt>
    0x239f4a9: mov    rdi,rbx
    0x239f4ac: pop    rbx
    0x239f4ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239f430);
}

// Linux XP2 RVA 0x239f4d0
void PlayerDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x256dee0
void PlayerDistricts::Construct() {
    /* XP2 assembly
    0x256dee0: push   r15
    0x256dee2: push   r14
    0x256dee4: push   rbx
    0x256dee5: mov    rbx,rdi
    0x256dee8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256deed: mov    rax,QWORD PTR [rip+0x15adc14]        # 3b1bb08 <vtable for GameEffects::Collections::PlayerDistricts+0xea7b8>
    0x256def4: add    rax,0x10
    0x256def8: mov    QWORD PTR [rbx],rax
    0x256defb: lea    r14,[rbx+0x58]
    0x256deff: mov    rdi,r14
    0x256df02: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256df07: lea    rdi,[rbx+0x68]
    0x256df0b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256df10: pop    rbx
    0x256df11: pop    r14
    0x256df13: pop    r15
    0x256df15: ret
    0x256df16: mov    r15,rax
    0x256df19: mov    rdi,r14
    0x256df1c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256df21: jmp    256df26
    0x256df23: mov    r15,rax
    0x256df26: mov    rdi,rbx
    0x256df29: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256df2e: mov    rdi,r15
    0x256df31: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x256dee0);
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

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

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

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

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// XP2 pending 0x2341fc0
// XP2 pending 0x2342030
void PlayerUnits::Destruct() {
    /* XP2 assembly
    0x2341fc0: push   r15
    0x2341fc2: push   r14
    0x2341fc4: push   rbx
    0x2341fc5: mov    r15,rdi
    0x2341fc8: mov    rax,QWORD PTR [rip+0x17d0f79]        # 3b12f48 <vtable for GameEffects::Collections::PlayerUnits+0xe9900>
    0x2341fcf: add    rax,0x10
    0x2341fd3: mov    QWORD PTR [r15],rax
    0x2341fd6: lea    r14,[r15+0x58]
    0x2341fda: mov    rdi,r14
    0x2341fdd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2341fe2: lea    rbx,[r15+0x68]
    0x2341fe6: mov    rdi,rbx
    0x2341fe9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2341fee: mov    rdi,rbx
    0x2341ff1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341ff6: mov    rdi,r14
    0x2341ff9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341ffe: mov    rdi,r15
    0x2342001: pop    rbx
    0x2342002: pop    r14
    0x2342004: pop    r15
    0x2342006: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x234200b: mov    rbx,rax
    0x234200e: lea    rdi,[r15+0x68]
    0x2342012: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342017: mov    rdi,r14
    0x234201a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234201f: mov    rdi,r15
    0x2342022: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2342027: mov    rdi,rbx
    0x234202a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2342030: push   rbx
    0x2342031: mov    rbx,rdi
    0x2342034: call   1e2b3e0 <GameEffects::Collections::PlayerUnits::~PlayerUnits()@plt>
    0x2342039: mov    rdi,rbx
    0x234203c: pop    rbx
    0x234203d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2341fc0);
}

// Linux XP2 RVA 0x2342060
void PlayerUnits::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2464970
void PlayerUnits::Construct() {
    /* XP2 assembly
    0x2464970: push   r15
    0x2464972: push   r14
    0x2464974: push   rbx
    0x2464975: mov    rbx,rdi
    0x2464978: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x246497d: mov    rax,QWORD PTR [rip+0x16ae5c4]        # 3b12f48 <vtable for GameEffects::Collections::PlayerUnits+0xe9900>
    0x2464984: add    rax,0x10
    0x2464988: mov    QWORD PTR [rbx],rax
    0x246498b: lea    r14,[rbx+0x58]
    0x246498f: mov    rdi,r14
    0x2464992: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2464997: lea    rdi,[rbx+0x68]
    0x246499b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24649a0: pop    rbx
    0x24649a1: pop    r14
    0x24649a3: pop    r15
    0x24649a5: ret
    0x24649a6: mov    r15,rax
    0x24649a9: mov    rdi,r14
    0x24649ac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x24649b1: jmp    24649b6
    0x24649b3: mov    r15,rax
    0x24649b6: mov    rdi,rbx
    0x24649b9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x24649be: mov    rdi,r15
    0x24649c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2464970);
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// XP2 pending 0x2342b90
// XP2 pending 0x2342c30
void TeamPlayers::Destruct() {
    /* XP2 assembly
    0x2342b90: push   r15
    0x2342b92: push   r14
    0x2342b94: push   r12
    0x2342b96: push   rbx
    0x2342b97: push   rax
    0x2342b98: mov    r12,rdi
    0x2342b9b: mov    rax,QWORD PTR [rip+0x17d6a3e]        # 3b195e0 <vtable for GameEffects::Collections::TeamPlayers+0xefd58>
    0x2342ba2: add    rax,0x10
    0x2342ba6: mov    QWORD PTR [r12],rax
    0x2342baa: lea    r14,[r12+0x68]
    0x2342baf: mov    rdi,r14
    0x2342bb2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2342bb7: lea    r15,[r12+0x58]
    0x2342bbc: mov    rdi,r15
    0x2342bbf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2342bc4: lea    rbx,[r12+0x78]
    0x2342bc9: mov    rdi,rbx
    0x2342bcc: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2342bd1: mov    rdi,rbx
    0x2342bd4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342bd9: mov    rdi,r14
    0x2342bdc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342be1: mov    rdi,r15
    0x2342be4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342be9: mov    rdi,r12
    0x2342bec: add    rsp,0x8
    0x2342bf0: pop    rbx
    0x2342bf1: pop    r12
    0x2342bf3: pop    r14
    0x2342bf5: pop    r15
    0x2342bf7: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2342bfc: mov    rbx,rax
    0x2342bff: lea    rdi,[r12+0x78]
    0x2342c04: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342c09: mov    rdi,r14
    0x2342c0c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342c11: lea    rdi,[r12+0x58]
    0x2342c16: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342c1b: mov    rdi,r12
    0x2342c1e: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2342c23: mov    rdi,rbx
    0x2342c26: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2342c30: push   rbx
    0x2342c31: mov    rbx,rdi
    0x2342c34: call   1f2b2d0 <GameEffects::Collections::TeamPlayers::~TeamPlayers()@plt>
    0x2342c39: mov    rdi,rbx
    0x2342c3c: pop    rbx
    0x2342c3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2342b90);
}

// Linux XP2 RVA 0x2342c60
void TeamPlayers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2466d90
void TeamPlayers::Construct() {
    /* XP2 assembly
    0x2466d90: push   r15
    0x2466d92: push   r14
    0x2466d94: push   r12
    0x2466d96: push   rbx
    0x2466d97: push   rax
    0x2466d98: mov    rbx,rdi
    0x2466d9b: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2466da0: mov    rax,QWORD PTR [rip+0x16b2839]        # 3b195e0 <vtable for GameEffects::Collections::TeamPlayers+0xefd58>
    0x2466da7: add    rax,0x10
    0x2466dab: mov    QWORD PTR [rbx],rax
    0x2466dae: lea    r14,[rbx+0x58]
    0x2466db2: mov    rdi,r14
    0x2466db5: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2466dba: lea    r12,[rbx+0x68]
    0x2466dbe: mov    rdi,r12
    0x2466dc1: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2466dc6: lea    rdi,[rbx+0x78]
    0x2466dca: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2466dcf: add    rsp,0x8
    0x2466dd3: pop    rbx
    0x2466dd4: pop    r12
    0x2466dd6: pop    r14
    0x2466dd8: pop    r15
    0x2466dda: ret
    0x2466ddb: mov    r15,rax
    0x2466dde: mov    rdi,r12
    0x2466de1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2466de6: jmp    2466deb
    0x2466de8: mov    r15,rax
    0x2466deb: mov    rdi,r14
    0x2466dee: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2466df3: jmp    2466df8
    0x2466df5: mov    r15,rax
    0x2466df8: mov    rdi,rbx
    0x2466dfb: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2466e00: mov    rdi,r15
    0x2466e03: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2466d90);
}

} // namespace c6::modifiers::collections

namespace c6::modifiers::collections {

// Linux XP2 RVA 0x23a0650
void UnitNearestOwnerCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23a0660
// XP2 pending 0x23a06d0
void UnitNearestOwnerCity::Destruct() {
    /* XP2 assembly
    0x23a0660: push   r15
    0x23a0662: push   r14
    0x23a0664: push   rbx
    0x23a0665: mov    r15,rdi
    0x23a0668: mov    rax,QWORD PTR [rip+0x1769d99]        # 3b0a408 <vtable for GameEffects::Collections::UnitNearestOwnerCity+0xd8d58>
    0x23a066f: add    rax,0x10
    0x23a0673: mov    QWORD PTR [r15],rax
    0x23a0676: lea    r14,[r15+0x58]
    0x23a067a: mov    rdi,r14
    0x23a067d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23a0682: lea    rbx,[r15+0x68]
    0x23a0686: mov    rdi,rbx
    0x23a0689: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23a068e: mov    rdi,rbx
    0x23a0691: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a0696: mov    rdi,r14
    0x23a0699: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a069e: mov    rdi,r15
    0x23a06a1: pop    rbx
    0x23a06a2: pop    r14
    0x23a06a4: pop    r15
    0x23a06a6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x23a06ab: mov    rbx,rax
    0x23a06ae: lea    rdi,[r15+0x68]
    0x23a06b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a06b7: mov    rdi,r14
    0x23a06ba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a06bf: mov    rdi,r15
    0x23a06c2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x23a06c7: mov    rdi,rbx
    0x23a06ca: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23a06d0: push   rbx
    0x23a06d1: mov    rbx,rdi
    0x23a06d4: call   1f7f4a0 <GameEffects::Collections::UnitNearestOwnerCity::~UnitNearestOwnerCity()@plt>
    0x23a06d9: mov    rdi,rbx
    0x23a06dc: pop    rbx
    0x23a06dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23a0660);
}

// XP2 pending 0x2571660
void UnitNearestOwnerCity::Construct() {
    /* XP2 assembly
    0x2571660: push   r15
    0x2571662: push   r14
    0x2571664: push   rbx
    0x2571665: mov    rbx,rdi
    0x2571668: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x257166d: mov    rax,QWORD PTR [rip+0x1598d94]        # 3b0a408 <vtable for GameEffects::Collections::UnitNearestOwnerCity+0xd8d58>
    0x2571674: add    rax,0x10
    0x2571678: mov    QWORD PTR [rbx],rax
    0x257167b: lea    r14,[rbx+0x58]
    0x257167f: mov    rdi,r14
    0x2571682: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2571687: lea    rdi,[rbx+0x68]
    0x257168b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2571690: pop    rbx
    0x2571691: pop    r14
    0x2571693: pop    r15
    0x2571695: ret
    0x2571696: mov    r15,rax
    0x2571699: mov    rdi,r14
    0x257169c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x25716a1: jmp    25716a6
    0x25716a3: mov    r15,rax
    0x25716a6: mov    rdi,rbx
    0x25716a9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x25716ae: mov    rdi,r15
    0x25716b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2571660);
}

} // namespace c6::modifiers::collections
