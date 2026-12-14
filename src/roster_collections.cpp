#include "c6/roster_collections.hpp"
#include "c6/game_effects_external_types.hpp"

#include <algorithm>

namespace c6::modifiers::collections {
namespace {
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

const Player* RosterCollection::OwnerPlayer() const {
    const auto id = data_.player_id(GetOwner());
    return id ? data_.player(*id) : nullptr;
}

const City* RosterCollection::LiveCity() const {
    const auto id = data_.city_id(GetOwner());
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
void PlayerCapitalCity::OnPlayerCapitalCityChanged(const City& city) { if (data_.player_id(GetOwner()).value_or(-1) == city.key.owner) Invalidate(); }

// Linux XP2 RVA 0x23412e0
void PlayerCapitalCity::OnCityDestroyed(const City& city) { if (data_.player_id(GetOwner()).value_or(-1) == city.key.owner) Invalidate(); }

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
    const auto id = data_.player_id(GetOwner());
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
    const auto id = data_.city_id(GetOwner());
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
    if (auto id = data_.player_id(GetOwner())) owner_ = *id;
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
    const auto id = data_.player_id(GetOwner());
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
    const auto id = data_.player_id(GetOwner());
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
    const auto id = data_.player_id(GetOwner());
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
    const auto id = data_.player_id(GetOwner());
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
    const auto id = data_.player_id(GetOwner());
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
    if (!GetOwner() || !data_.player_id(GetOwner())) return false;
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
    if (data_.player_id(GetOwner()).value_or(-1) == city.key.owner) Invalidate();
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

#if 0 // XP2 scaffold
// GameEffects::Collections::AllCities
// XP2 pending 0x2560a10
c6::modifiers::collections::AllCities::AllCities() {
    throw "TODO: reconstruct 0x2560a10";
}
// XP2 pending 0x2398b60
c6::modifiers::collections::AllCities::~AllCities() {
    throw "TODO: reconstruct 0x2398b60";
}
// XP2 pending 0x2398bd0
c6::modifiers::collections::AllCities::~AllCities() {
    throw "TODO: reconstruct 0x2398bd0";
}
// XP2 pending 0x2398c00
void c6::modifiers::collections::AllCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2398c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllDistricts
// XP2 pending 0x25612e0
c6::modifiers::collections::AllDistricts::AllDistricts() {
    throw "TODO: reconstruct 0x25612e0";
}
// XP2 pending 0x2398ea0
c6::modifiers::collections::AllDistricts::~AllDistricts() {
    throw "TODO: reconstruct 0x2398ea0";
}
// XP2 pending 0x2398f10
c6::modifiers::collections::AllDistricts::~AllDistricts() {
    throw "TODO: reconstruct 0x2398f10";
}
// XP2 pending 0x2398f40
void c6::modifiers::collections::AllDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2398f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllPlayers
// XP2 pending 0x2459290
c6::modifiers::collections::AllPlayers::AllPlayers() {
    throw "TODO: reconstruct 0x2459290";
}
// XP2 pending 0x233e730
c6::modifiers::collections::AllPlayers::~AllPlayers() {
    throw "TODO: reconstruct 0x233e730";
}
// XP2 pending 0x233e7d0
c6::modifiers::collections::AllPlayers::~AllPlayers() {
    throw "TODO: reconstruct 0x233e7d0";
}
// XP2 pending 0x233e800
void c6::modifiers::collections::AllPlayers::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x233e800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllUnits
// XP2 pending 0x245b970
c6::modifiers::collections::AllUnits::AllUnits() {
    throw "TODO: reconstruct 0x245b970";
}
// XP2 pending 0x233f340
c6::modifiers::collections::AllUnits::~AllUnits() {
    throw "TODO: reconstruct 0x233f340";
}
// XP2 pending 0x233f3b0
c6::modifiers::collections::AllUnits::~AllUnits() {
    throw "TODO: reconstruct 0x233f3b0";
}
// XP2 pending 0x233f3e0
void c6::modifiers::collections::AllUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x233f3e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::CityDistricts
// XP2 pending 0x2566090
c6::modifiers::collections::CityDistricts::CityDistricts() {
    throw "TODO: reconstruct 0x2566090";
}
// XP2 pending 0x239b280
c6::modifiers::collections::CityDistricts::~CityDistricts() {
    throw "TODO: reconstruct 0x239b280";
}
// XP2 pending 0x239b2f0
c6::modifiers::collections::CityDistricts::~CityDistricts() {
    throw "TODO: reconstruct 0x239b2f0";
}
// XP2 pending 0x239b320
void c6::modifiers::collections::CityDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239b320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::CityTrainedUnits
// XP2 pending 0x2566960
c6::modifiers::collections::CityTrainedUnits::CityTrainedUnits() {
    throw "TODO: reconstruct 0x2566960";
}
// XP2 pending 0x239b6f0
c6::modifiers::collections::CityTrainedUnits::~CityTrainedUnits() {
    throw "TODO: reconstruct 0x239b6f0";
}
// XP2 pending 0x239b750
c6::modifiers::collections::CityTrainedUnits::~CityTrainedUnits() {
    throw "TODO: reconstruct 0x239b750";
}
// XP2 pending 0x239b780
void c6::modifiers::collections::CityTrainedUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239b780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::MajorPlayers
// XP2 pending 0x245f410
c6::modifiers::collections::MajorPlayers::MajorPlayers() {
    throw "TODO: reconstruct 0x245f410";
}
// XP2 pending 0x23404c0
c6::modifiers::collections::MajorPlayers::~MajorPlayers() {
    throw "TODO: reconstruct 0x23404c0";
}
// XP2 pending 0x2340560
c6::modifiers::collections::MajorPlayers::~MajorPlayers() {
    throw "TODO: reconstruct 0x2340560";
}
// XP2 pending 0x2340590
void c6::modifiers::collections::MajorPlayers::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2340590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::OwnerCity
// XP2 pending 0x2430d20
c6::modifiers::collections::OwnerCity::~OwnerCity() {
    throw "TODO: reconstruct 0x2430d20";
}
// XP2 pending 0x2430d50
c6::modifiers::collections::OwnerCity::~OwnerCity() {
    throw "TODO: reconstruct 0x2430d50";
}
// XP2 pending 0x2460600
c6::modifiers::collections::OwnerCity::OwnerCity() {
    throw "TODO: reconstruct 0x2460600";
}
// XP2 pending 0x2340c10
void c6::modifiers::collections::OwnerCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2340c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerBuiltCities
// XP2 pending 0x256b930
c6::modifiers::collections::PlayerBuiltCities::PlayerBuiltCities() {
    throw "TODO: reconstruct 0x256b930";
}
// XP2 pending 0x239e4d0
c6::modifiers::collections::PlayerBuiltCities::~PlayerBuiltCities() {
    throw "TODO: reconstruct 0x239e4d0";
}
// XP2 pending 0x239e530
c6::modifiers::collections::PlayerBuiltCities::~PlayerBuiltCities() {
    throw "TODO: reconstruct 0x239e530";
}
// XP2 pending 0x239e560
void c6::modifiers::collections::PlayerBuiltCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239e560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerCapitalCity
// XP2 pending 0x2461fb0
c6::modifiers::collections::PlayerCapitalCity::PlayerCapitalCity() {
    throw "TODO: reconstruct 0x2461fb0";
}
// XP2 pending 0x2340f60
c6::modifiers::collections::PlayerCapitalCity::~PlayerCapitalCity() {
    throw "TODO: reconstruct 0x2340f60";
}
// XP2 pending 0x2340fd0
c6::modifiers::collections::PlayerCapitalCity::~PlayerCapitalCity() {
    throw "TODO: reconstruct 0x2340fd0";
}
// XP2 pending 0x2341000
void c6::modifiers::collections::PlayerCapitalCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2341000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerCities
// XP2 pending 0x256ccb0
c6::modifiers::collections::PlayerCities::PlayerCities() {
    throw "TODO: reconstruct 0x256ccb0";
}
// XP2 pending 0x239eaf0
c6::modifiers::collections::PlayerCities::~PlayerCities() {
    throw "TODO: reconstruct 0x239eaf0";
}
// XP2 pending 0x239eb60
c6::modifiers::collections::PlayerCities::~PlayerCities() {
    throw "TODO: reconstruct 0x239eb60";
}
// XP2 pending 0x239eb90
void c6::modifiers::collections::PlayerCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239eb90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerCityStateUnits
// XP2 pending 0x256d5a0
c6::modifiers::collections::PlayerCityStateUnits::PlayerCityStateUnits() {
    throw "TODO: reconstruct 0x256d5a0";
}
// XP2 pending 0x239ee40
c6::modifiers::collections::PlayerCityStateUnits::~PlayerCityStateUnits() {
    throw "TODO: reconstruct 0x239ee40";
}
// XP2 pending 0x239ef30
c6::modifiers::collections::PlayerCityStateUnits::~PlayerCityStateUnits() {
    throw "TODO: reconstruct 0x239ef30";
}
// XP2 pending 0x239ef60
void c6::modifiers::collections::PlayerCityStateUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239ef60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerDistricts
// XP2 pending 0x256dee0
c6::modifiers::collections::PlayerDistricts::PlayerDistricts() {
    throw "TODO: reconstruct 0x256dee0";
}
// XP2 pending 0x239f430
c6::modifiers::collections::PlayerDistricts::~PlayerDistricts() {
    throw "TODO: reconstruct 0x239f430";
}
// XP2 pending 0x239f4a0
c6::modifiers::collections::PlayerDistricts::~PlayerDistricts() {
    throw "TODO: reconstruct 0x239f4a0";
}
// XP2 pending 0x239f4d0
void c6::modifiers::collections::PlayerDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239f4d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerGovernors
// XP2 pending 0x256e7b0
c6::modifiers::collections::PlayerGovernors::PlayerGovernors() {
    throw "TODO: reconstruct 0x256e7b0";
}
// XP2 pending 0x239f770
c6::modifiers::collections::PlayerGovernors::~PlayerGovernors() {
    throw "TODO: reconstruct 0x239f770";
}
// XP2 pending 0x239f7d0
c6::modifiers::collections::PlayerGovernors::~PlayerGovernors() {
    throw "TODO: reconstruct 0x239f7d0";
}
// XP2 pending 0x239f800
void c6::modifiers::collections::PlayerGovernors::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239f800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerTrainedUnits
// XP2 pending 0x256f270
c6::modifiers::collections::PlayerTrainedUnits::PlayerTrainedUnits() {
    throw "TODO: reconstruct 0x256f270";
}
// XP2 pending 0x239fa40
c6::modifiers::collections::PlayerTrainedUnits::~PlayerTrainedUnits() {
    throw "TODO: reconstruct 0x239fa40";
}
// XP2 pending 0x239faa0
c6::modifiers::collections::PlayerTrainedUnits::~PlayerTrainedUnits() {
    throw "TODO: reconstruct 0x239faa0";
}
// XP2 pending 0x239fad0
void c6::modifiers::collections::PlayerTrainedUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239fad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerUnits
// XP2 pending 0x2464970
c6::modifiers::collections::PlayerUnits::PlayerUnits() {
    throw "TODO: reconstruct 0x2464970";
}
// XP2 pending 0x2341fc0
c6::modifiers::collections::PlayerUnits::~PlayerUnits() {
    throw "TODO: reconstruct 0x2341fc0";
}
// XP2 pending 0x2342030
c6::modifiers::collections::PlayerUnits::~PlayerUnits() {
    throw "TODO: reconstruct 0x2342030";
}
// XP2 pending 0x2342060
void c6::modifiers::collections::PlayerUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2342060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::UnitNearestOwnerCity
// XP2 pending 0x2571660
c6::modifiers::collections::UnitNearestOwnerCity::UnitNearestOwnerCity() {
    throw "TODO: reconstruct 0x2571660";
}
// XP2 pending 0x23a0660
c6::modifiers::collections::UnitNearestOwnerCity::~UnitNearestOwnerCity() {
    throw "TODO: reconstruct 0x23a0660";
}
// XP2 pending 0x23a06d0
c6::modifiers::collections::UnitNearestOwnerCity::~UnitNearestOwnerCity() {
    throw "TODO: reconstruct 0x23a06d0";
}
// XP2 pending 0x23a0650
void c6::modifiers::collections::UnitNearestOwnerCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a0650";
}
#endif // XP2 scaffold
