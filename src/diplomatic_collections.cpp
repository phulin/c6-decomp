#include "c6/diplomatic_collections.hpp"
#include "c6/relations.hpp"

namespace c6::modifiers::collections {
namespace {
template<class Apply>
void ForParticipants(const Roster& data, const congress::Emergency& event, Apply apply) {
    if (event.target != -1) {
        if (auto* player = data.player(event.target)) apply(*player);
    }
    for (auto id : event.members)
        if (auto* player = data.player(id)) apply(*player);
}
}

// Linux XP2 RVA 0x239e340
AllianceReference MakeAllianceReference(const Player& a, const Player& b, Id type) {
    return {a.id, b.id, type};
}

void DiplomaticRoster::OnRelationSignal(diplomacy::RelationSignal signal, Id first, Id second, Id value) {
    using enum diplomacy::RelationSignal;
    if (signal != alliance_started && signal != alliance_ended) return;
    const auto* a = roster.player(first);
    const auto* b = roster.player(second);
    if (!a || !b) return;
    (signal == alliance_started ? declared : ended).Emit(*a, *b, value);
}

const congress::Emergency* DiplomaticCollection::Event() const {
    const auto key = groups_.emergency(GetOwner());
    return key ? groups_.emergencies.GetEmergency(*key) : nullptr;
}

congress::Emergency* DiplomaticCollection::EditEvent() const {
    const auto key = groups_.emergency(GetOwner());
    return key ? groups_.emergencies.EditEmergency(*key) : nullptr;
}

std::array<const Player*, 2> DiplomaticCollection::Allies() const {
    const auto pair = groups_.alliance(GetOwner());
    if (!pair) return {};
    return {data_.player(pair->first), data_.player(pair->second)};
}

// Linux XP2 RVA 0x2399290
std::string_view AllianceCities::GetTypeName() { return "COLLECTION_ALLIANCE_CITIES"; }

// Linux XP2 RVA 0x23992b0
bool AllianceCities::GetItems(Objects& out) {
    const auto players = Allies();
    std::size_t count = 0;
    for (const auto* p : players)
        if (p && p->alive) count += p->cities.size();
    out.reserve(count);
    for (const auto* p : players) {
        if (!p || !p->alive) continue;
        for (const auto* city : p->cities)
            if (!city->delayed_death) out.push_back(city->object);
    }
    return true;
}

// Linux XP2 RVA 0x2399570
bool AllianceCities::OnInitialize() {
    Disconnect();
    handles_[0] = data_.built.Subscribe(
        // Linux XP2 RVA 0x240b020
        [this](const City& c, bool) { if (!c.transferring) OnCityBuildOrDestroyed(c); });
    handles_[1] = data_.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x240b120
        [this](const City& c) { if (!c.transferring) OnCityBuildOrDestroyed(c); });
    return true;
}

// Linux XP2 RVA 0x23996b0
void AllianceCities::OnCityBuildOrDestroyed(const City& city) {
    const auto pair = groups_.alliance(GetOwner());
    if (pair && pair->Contains(city.key.owner)) Invalidate();
}

// Linux XP2 RVA 0x2399ab0
std::string_view AllianceDistricts::GetTypeName() { return "COLLECTION_ALLIANCE_DISTRICTS"; }

// Linux XP2 RVA 0x2399ad0
bool AllianceDistricts::GetItems(Objects& out) {
    for (const auto* p : Allies()) {
        if (!p) continue;
        for (const auto* d : p->districts)
            if (d->complete && !d->marked_for_delete) out.push_back(d->object);
    }
    return true;
}

// Linux XP2 RVA 0x2399d10
bool AllianceDistricts::OnInitialize() {
    Disconnect();
    handles_[0] = data_.constructed.Subscribe(
        // Linux XP2 RVA 0x240b300
        [this](const District& d, bool) { OnDistrictBuiltOrDestroyed(d); });
    handles_[1] = data_.district_destroyed.Subscribe(
        // Linux XP2 RVA 0x240b3e0
        [this](const District& d) { OnDistrictBuiltOrDestroyed(d); });
    return true;
}

// Linux XP2 RVA 0x2399e50
void AllianceDistricts::OnDistrictBuiltOrDestroyed(const District& d) {
    const auto pair = groups_.alliance(GetOwner());
    if (pair && pair->Contains(d.city.owner)) Invalidate();
}

// Linux XP2 RVA 0x2399f40
std::string_view AlliancePlayers::GetTypeName() { return "COLLECTION_ALLIANCE_PLAYERS"; }

// Linux XP2 RVA 0x2399f60
bool AlliancePlayers::GetItems(Objects& out) {
    out.reserve(2);
    for (const auto* p : Allies())
        if (p && p->alive) out.push_back(p->object);
    return true;
}

// Linux XP2 RVA 0x239a0a0
bool AlliancePlayers::OnInitialize() {
    Disconnect();
    // Linux XP2 RVA 0x240b4c0
    auto changed = [this](const Player& p) { OnPlayerRemovedFromOrAddedToGame(p); };
    handles_[0] = data_.player_destroyed.Subscribe(changed);
    handles_[1] = data_.player_initialized.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x239a1b0
void AlliancePlayers::OnPlayerRemovedFromOrAddedToGame(const Player& player) {
    const auto pair = groups_.alliance(GetOwner());
    if (!pair || pair->Contains(player.id)) Invalidate();
}

// Linux XP2 RVA 0x239ac50
std::string_view AllianceTrainedUnits::GetTypeName() { return "COLLECTION_ALLIANCE_TRAINED_UNITS"; }

// Linux XP2 RVA 0x239ac70
bool AllianceTrainedUnits::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x239ac80
bool AllianceTrainedUnits::OnInitialize() {
    Disconnect();
    if (const auto pair = groups_.alliance(GetOwner())) pair_ = *pair;
    handles_[0] = data_.unit_created.Subscribe(
        [this](const Unit& u, const City*) { OnUnitCreated(u); });
    return true;
}

// Linux XP2 RVA 0x239ad60
void AllianceTrainedUnits::OnUnitCreated(const Unit& unit) {
    if (pair_.Contains(unit.owner)) AddItem(unit.object);
}

// Linux XP2 RVA 0x239add0
bool AllianceTrainedUnits::GetItems(Objects&) {
    return false;
}

// Linux XP2 RVA 0x239ae70
std::string_view AllianceUnits::GetTypeName() { return "COLLECTION_ALLIANCE_UNITS"; }

// Linux XP2 RVA 0x239ae90
bool AllianceUnits::GetItems(Objects& out) {
    const auto players = Allies();
    if (!players[0] || !players[1]) return true;
    std::size_t count = 0;
    for (const auto* p : players)
        if (p->alive) count += p->units.size();
    out.reserve(count);
    for (const auto* p : players) {
        if (!p->alive) continue;
        for (const auto* unit : p->units)
            if (!unit->delayed_death) out.push_back(unit->object);
    }
    return true;
}

// Linux XP2 RVA 0x239b130
bool AllianceUnits::OnInitialize() {
    Disconnect();
    handles_[0] = data_.unit_created.Subscribe(
        // Linux XP2 RVA 0x240be90
        [this](const Unit&, const City*) { OnUnitCreatedOrDestroyed(); });
    handles_[1] = data_.unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x240bf70
        [this](const Unit&) { OnUnitCreatedOrDestroyed(); });
    return true;
}

// Linux XP2 RVA 0x239b270
void AllianceUnits::OnUnitCreatedOrDestroyed() {
    Invalidate();
}

// Linux XP2 RVA 0x239b920
std::string_view EmergencyCapitalCities::GetTypeName() { return "COLLECTION_EMERGENCY_CAPITAL_CITIES"; }

// Linux XP2 RVA 0x239b940
bool EmergencyCapitalCities::GetItems(Objects& out) {
    if (const auto* event = EditEvent()) {
        ForParticipants(data_, *event, [&](const Player& p) {
            for (const auto* city : p.cities) {
                if (!city->capital) continue;
                out.push_back(city->object);
                break;
            }
        });
    }
    return true;
}

// Linux XP2 RVA 0x239bae0
bool EmergencyCapitalCities::OnInitialize() {
    Disconnect();
    handles_[0] = data_.capital_changed.Subscribe(
        // Linux XP2 RVA 0x240c4b0
        [this](const City&) { OnPlayerCapitalCityChanged(); });
    handles_[1] = data_.player_destroyed.Subscribe(
        // Linux XP2 RVA 0x240c590
        [this](const Player&) { OnPlayerRemovedFromGame(); });
    return true;
}

// Linux XP2 RVA 0x239bc20
void EmergencyCapitalCities::OnPlayerCapitalCityChanged() {
    Invalidate();
}

// Linux XP2 RVA 0x239bc30
void EmergencyCapitalCities::OnPlayerRemovedFromGame() {
    Invalidate();
}

// Linux XP2 RVA 0x239bcd0
std::string_view EmergencyCities::GetTypeName() { return "COLLECTION_EMERGENCY_CITIES"; }

// Linux XP2 RVA 0x239bcf0
bool EmergencyCities::GetItems(Objects& out) {
    if (const auto* event = EditEvent()) {
        ForParticipants(data_, *event, [&](const Player& p) {
            for (const auto* row : p.cities)
                if (!row->delayed_death) out.push_back(row->object);
        });
    }
    return true;
}

// Linux XP2 RVA 0x239bfb0
bool EmergencyCities::OnInitialize() {
    Disconnect();
    handles_[0] = data_.built.Subscribe(
        // Linux XP2 RVA 0x240c670
        [this](const City& row, bool) { if (!row.transferring) OnCityBuilt(&row); });
    handles_[1] = data_.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x240c770
        [this](const City& row) { if (!row.transferring) OnCityDestroyed(&row); });
    return true;
}

// Linux XP2 RVA 0x239c0f0
void EmergencyCities::OnCityBuilt(const City* row) {
    if (row && !row->delayed_death && ObjectRelevant(row))
        AddItem(row->object);
}

// Linux XP2 RVA 0x239c160
bool EmergencyCities::ObjectRelevant(const City* row) const {
    if (!row) return false;
    const auto* event = Event();
    return event && event->ContainsPlayerID(row->key.owner);
}

// Linux XP2 RVA 0x239c1d0
void EmergencyCities::OnCityDestroyed(const City* row) {
    if (row && ObjectRelevant(row)) RemoveItem(row->object);
}

// Linux XP2 RVA 0x239c640
std::string_view EmergencyDistricts::GetTypeName() { return "COLLECTION_EMERGENCY_DISTRICTS"; }

// Linux XP2 RVA 0x239c660
bool EmergencyDistricts::GetItems(Objects& out) {
    if (const auto* event = EditEvent()) {
        ForParticipants(data_, *event, [&](const Player& p) {
            for (const auto* row : p.districts)
                if (!row->marked_for_delete && row->complete) out.push_back(row->object);
        });
    }
    return true;
}

// Linux XP2 RVA 0x239c920
bool EmergencyDistricts::OnInitialize() {
    Disconnect();
    handles_[0] = data_.constructed.Subscribe(
        // Linux XP2 RVA 0x240c950
        [this](const District& row, bool) { OnDistrictBuilt(&row); });
    handles_[1] = data_.district_destroyed.Subscribe(
        // Linux XP2 RVA 0x240ca30
        [this](const District& row) { OnDistrictDestroyed(&row); });
    return true;
}

// Linux XP2 RVA 0x239ca60
void EmergencyDistricts::OnDistrictBuilt(const District* row) {
    if (row && !row->marked_for_delete && row->complete && ObjectRelevant(row))
        AddItem(row->object);
}

// Linux XP2 RVA 0x239cae0
bool EmergencyDistricts::ObjectRelevant(const District* row) const {
    if (!row) return false;
    const auto* event = Event();
    return event && event->ContainsPlayerID(row->city.owner);
}

// Linux XP2 RVA 0x239cb50
void EmergencyDistricts::OnDistrictDestroyed(const District* row) {
    if (row && ObjectRelevant(row)) RemoveItem(row->object);
}

// Linux XP2 RVA 0x239cc50
std::string_view EmergencyPlayers::GetTypeName() { return "COLLECTION_EMERGENCY_PLAYERS"; }

// Linux XP2 RVA 0x239cc70
bool EmergencyPlayers::GetItems(Objects& out) {
    if (const auto* event = EditEvent()) {
        out.reserve(event->GetNumMembers() + 1);
        ForParticipants(data_, *event, [&](const Player& p) { out.push_back(p.object); });
    }
    return true;
}

// Linux XP2 RVA 0x239ce00
bool EmergencyPlayers::OnInitialize() {
    Disconnect();
    // Linux XP2 RVA 0x240cb10
    auto changed = [this](const Player& p) { OnPlayerRemovedFromOrAddedToGame(p); };
    handles_[0] = data_.player_destroyed.Subscribe(changed);
    handles_[1] = data_.player_initialized.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x239cf10
void EmergencyPlayers::OnPlayerRemovedFromOrAddedToGame(const Player& player) {
    const auto key = groups_.emergency(GetOwner());
    if (!key) {
        Invalidate();
        return;
    }
    const auto* event = groups_.emergencies.GetEmergency(*key);
    if (event && event->ContainsPlayerID(player.id)) Invalidate();
}

// Linux XP2 RVA 0x239dad0
std::string_view EmergencyUnits::GetTypeName() { return "COLLECTION_EMERGENCY_UNITS"; }

// Linux XP2 RVA 0x239daf0
bool EmergencyUnits::GetItems(Objects& out) {
    const auto* event = EditEvent();
    if (!event) return true;
    const auto* target = data_.player(event->target);
    std::size_t count = target && target->alive ? target->units.size() : 0;
    for (auto id : event->members) {
        const auto* p = data_.player(id);
        if (p && p->alive) count += p->units.size();
    }
    out.reserve(count);
    auto append = [&](const Player* p) {
        if (!p || !p->alive) return;
        for (const auto* u : p->units)
            if (!u->delayed_death) out.push_back(u->object);
    };
    append(target);
    for (auto id : event->members) append(data_.player(id));
    return true;
}

// Linux XP2 RVA 0x239de50
bool EmergencyUnits::OnInitialize() {
    Disconnect();
    handles_[0] = data_.unit_created.Subscribe(
        // Linux XP2 RVA 0x240d4c0
        [this](const Unit& u, const City*) { OnUnitCreated(u); });
    handles_[1] = data_.unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x240d5a0
        [this](const Unit& u) { OnUnitDestroyed(u); });
    return true;
}

// Linux XP2 RVA 0x239df90
void EmergencyUnits::OnUnitCreated(const Unit& u) {
    const auto* event = EditEvent();
    if (event && event->ContainsPlayerID(u.owner)) AddItem(u.object);
}

// Linux XP2 RVA 0x239e030
void EmergencyUnits::OnUnitDestroyed(const Unit& u) {
    const auto* event = EditEvent();
    if (event && event->ContainsPlayerID(u.owner)) RemoveItem(u.object);
}

// Linux XP2 RVA 0x239e160
std::string_view PlayerAlliances::GetTypeName() { return "COLLECTION_PLAYER_ALLIANCES"; }

// Linux XP2 RVA 0x239e180
bool PlayerAlliances::GetItems(Objects& out) {
    const auto* player = OwnerPlayer();
    if (!player) return false;
    for (const auto* other : data_.majors) {
        if (!other || !groups_.relations.IsAllied(player->id, other->id)) continue;
        const auto type = groups_.relations.GetAllianceType(player->id, other->id);
        out.push_back(groups_.alliance_object(MakeAllianceReference(*player, *other, type)));
    }
    return true;
}

// Linux XP2 RVA 0x239e370
bool PlayerAlliances::OnInitialize() {
    Disconnect();
    const auto id = data_.player_id(GetOwner());
    if (!id) return false;
    handles_[0] = groups_.declared.Subscribe(
        // Linux XP2 RVA 0x240d680
        [this, owner = *id](const Player& a, const Player& b, Id type) {
            if ((a.id == owner || b.id == owner) && type != -1)
                AddItem(groups_.alliance_object(MakeAllianceReference(a, b, type)));
        });
    handles_[1] = groups_.ended.Subscribe(
        // Linux XP2 RVA 0x240d800
        [this, owner = *id](const Player& a, const Player& b, Id type) {
            if (a.id == owner || b.id == owner)
                RemoveItem(groups_.alliance_object(MakeAllianceReference(a, b, type)));
        });
    return true;
}

namespace {
template<class T>
CollectionFactory MakeFactory(DiplomaticRoster& data, std::uint32_t type) {
    return {type, [&data](const Object& owner) -> std::shared_ptr<SimpleCollection> {
        auto collection = std::make_shared<T>(data);
        return collection->Initialize(owner) ? collection : nullptr;
    }};
}
}

std::optional<CollectionFactory> DiplomaticRoster::Factory(std::uint32_t type, std::string_view name) {
    if (name == AllianceCities::GetTypeName()) return MakeFactory<AllianceCities>(*this, type);
    if (name == AllianceDistricts::GetTypeName()) return MakeFactory<AllianceDistricts>(*this, type);
    if (name == AlliancePlayers::GetTypeName()) return MakeFactory<AlliancePlayers>(*this, type);
    if (name == AllianceTrainedUnits::GetTypeName()) return MakeFactory<AllianceTrainedUnits>(*this, type);
    if (name == AllianceUnits::GetTypeName()) return MakeFactory<AllianceUnits>(*this, type);
    if (name == EmergencyCapitalCities::GetTypeName()) return MakeFactory<EmergencyCapitalCities>(*this, type);
    if (name == EmergencyCities::GetTypeName()) return MakeFactory<EmergencyCities>(*this, type);
    if (name == EmergencyDistricts::GetTypeName()) return MakeFactory<EmergencyDistricts>(*this, type);
    if (name == EmergencyPlayers::GetTypeName()) return MakeFactory<EmergencyPlayers>(*this, type);
    if (name == EmergencyUnits::GetTypeName()) return MakeFactory<EmergencyUnits>(*this, type);
    if (name == PlayerAlliances::GetTypeName()) return MakeFactory<PlayerAlliances>(*this, type);
    return {};
}

} // namespace c6::modifiers::collections

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceCities
// XP2 pending 0x2561dc0
c6::modifiers::collections::AllianceCities::AllianceCities() {
    throw "TODO: reconstruct 0x2561dc0";
}
// XP2 pending 0x2399200
c6::modifiers::collections::AllianceCities::~AllianceCities() {
    throw "TODO: reconstruct 0x2399200";
}
// XP2 pending 0x2399270
c6::modifiers::collections::AllianceCities::~AllianceCities() {
    throw "TODO: reconstruct 0x2399270";
}
// XP2 pending 0x23992a0
void c6::modifiers::collections::AllianceCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23992a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceDistricts
// XP2 pending 0x2563120
c6::modifiers::collections::AllianceDistricts::AllianceDistricts() {
    throw "TODO: reconstruct 0x2563120";
}
// XP2 pending 0x2399a20
c6::modifiers::collections::AllianceDistricts::~AllianceDistricts() {
    throw "TODO: reconstruct 0x2399a20";
}
// XP2 pending 0x2399a90
c6::modifiers::collections::AllianceDistricts::~AllianceDistricts() {
    throw "TODO: reconstruct 0x2399a90";
}
// XP2 pending 0x2399ac0
void c6::modifiers::collections::AllianceDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2399ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AlliancePlayers
// XP2 pending 0x25639f0
c6::modifiers::collections::AlliancePlayers::AlliancePlayers() {
    throw "TODO: reconstruct 0x25639f0";
}
// XP2 pending 0x2399eb0
c6::modifiers::collections::AlliancePlayers::~AlliancePlayers() {
    throw "TODO: reconstruct 0x2399eb0";
}
// XP2 pending 0x2399f20
c6::modifiers::collections::AlliancePlayers::~AlliancePlayers() {
    throw "TODO: reconstruct 0x2399f20";
}
// XP2 pending 0x2399f50
void c6::modifiers::collections::AlliancePlayers::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2399f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceTrainedUnits
// XP2 pending 0x2564e20
c6::modifiers::collections::AllianceTrainedUnits::AllianceTrainedUnits() {
    throw "TODO: reconstruct 0x2564e20";
}
// XP2 pending 0x239abd0
c6::modifiers::collections::AllianceTrainedUnits::~AllianceTrainedUnits() {
    throw "TODO: reconstruct 0x239abd0";
}
// XP2 pending 0x239ac30
c6::modifiers::collections::AllianceTrainedUnits::~AllianceTrainedUnits() {
    throw "TODO: reconstruct 0x239ac30";
}
// XP2 pending 0x239ac60
void c6::modifiers::collections::AllianceTrainedUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239ac60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceUnits
// XP2 pending 0x25657c0
c6::modifiers::collections::AllianceUnits::AllianceUnits() {
    throw "TODO: reconstruct 0x25657c0";
}
// XP2 pending 0x239ade0
c6::modifiers::collections::AllianceUnits::~AllianceUnits() {
    throw "TODO: reconstruct 0x239ade0";
}
// XP2 pending 0x239ae50
c6::modifiers::collections::AllianceUnits::~AllianceUnits() {
    throw "TODO: reconstruct 0x239ae50";
}
// XP2 pending 0x239ae80
void c6::modifiers::collections::AllianceUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239ae80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyCapitalCities
// XP2 pending 0x2567210
c6::modifiers::collections::EmergencyCapitalCities::EmergencyCapitalCities() {
    throw "TODO: reconstruct 0x2567210";
}
// XP2 pending 0x239b930
void c6::modifiers::collections::EmergencyCapitalCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239b930";
}
// XP2 pending 0x239b890
c6::modifiers::collections::EmergencyCapitalCities::~EmergencyCapitalCities() {
    throw "TODO: reconstruct 0x239b890";
}
// XP2 pending 0x239b900
c6::modifiers::collections::EmergencyCapitalCities::~EmergencyCapitalCities() {
    throw "TODO: reconstruct 0x239b900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyCities
// XP2 pending 0x2567b00
c6::modifiers::collections::EmergencyCities::EmergencyCities() {
    throw "TODO: reconstruct 0x2567b00";
}
// XP2 pending 0x239bc40
c6::modifiers::collections::EmergencyCities::~EmergencyCities() {
    throw "TODO: reconstruct 0x239bc40";
}
// XP2 pending 0x239bcb0
c6::modifiers::collections::EmergencyCities::~EmergencyCities() {
    throw "TODO: reconstruct 0x239bcb0";
}
// XP2 pending 0x239bce0
void c6::modifiers::collections::EmergencyCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239bce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyDistricts
// XP2 pending 0x2568ca0
c6::modifiers::collections::EmergencyDistricts::EmergencyDistricts() {
    throw "TODO: reconstruct 0x2568ca0";
}
// XP2 pending 0x239c5b0
c6::modifiers::collections::EmergencyDistricts::~EmergencyDistricts() {
    throw "TODO: reconstruct 0x239c5b0";
}
// XP2 pending 0x239c620
c6::modifiers::collections::EmergencyDistricts::~EmergencyDistricts() {
    throw "TODO: reconstruct 0x239c620";
}
// XP2 pending 0x239c650
void c6::modifiers::collections::EmergencyDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239c650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyPlayers
// XP2 pending 0x2569570
c6::modifiers::collections::EmergencyPlayers::EmergencyPlayers() {
    throw "TODO: reconstruct 0x2569570";
}
// XP2 pending 0x239cbc0
c6::modifiers::collections::EmergencyPlayers::~EmergencyPlayers() {
    throw "TODO: reconstruct 0x239cbc0";
}
// XP2 pending 0x239cc30
c6::modifiers::collections::EmergencyPlayers::~EmergencyPlayers() {
    throw "TODO: reconstruct 0x239cc30";
}
// XP2 pending 0x239cc60
void c6::modifiers::collections::EmergencyPlayers::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239cc60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyUnits
// XP2 pending 0x256a790
c6::modifiers::collections::EmergencyUnits::EmergencyUnits() {
    throw "TODO: reconstruct 0x256a790";
}
// XP2 pending 0x239da40
c6::modifiers::collections::EmergencyUnits::~EmergencyUnits() {
    throw "TODO: reconstruct 0x239da40";
}
// XP2 pending 0x239dab0
c6::modifiers::collections::EmergencyUnits::~EmergencyUnits() {
    throw "TODO: reconstruct 0x239dab0";
}
// XP2 pending 0x239dae0
void c6::modifiers::collections::EmergencyUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239dae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerAlliances
// XP2 pending 0x256b060
c6::modifiers::collections::PlayerAlliances::PlayerAlliances() {
    throw "TODO: reconstruct 0x256b060";
}
// XP2 pending 0x239e0d0
c6::modifiers::collections::PlayerAlliances::~PlayerAlliances() {
    throw "TODO: reconstruct 0x239e0d0";
}
// XP2 pending 0x239e140
c6::modifiers::collections::PlayerAlliances::~PlayerAlliances() {
    throw "TODO: reconstruct 0x239e140";
}
// XP2 pending 0x239e170
void c6::modifiers::collections::PlayerAlliances::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239e170";
}
#endif // XP2 scaffold
