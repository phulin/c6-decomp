#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"

namespace Simulation::Modifiers::Collections {

bool AllianceReference::Contains(Id id) const { return id == first || id == second; }

DiplomaticCollection::DiplomaticCollection(DiplomaticRoster& groups)
    : RosterCollection(groups.roster), groups_(groups) {}

namespace {
template<class Apply>
void ForParticipants(const Roster& data, const GameCore::Emergency::Instance& event, Apply apply) {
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

void DiplomaticRoster::OnRelationSignal(Diplomacy::RelationSignal signal, Id first, Id second, Id value) {
    using enum Simulation::Diplomacy::RelationSignal;
    if (signal != alliance_started && signal != alliance_ended) return;
    const auto* a = roster.player(first);
    const auto* b = roster.player(second);
    if (!a || !b) return;
    (signal == alliance_started ? declared : ended).Emit(*a, *b, value);
}

std::optional<AllianceReference> DiplomaticRoster::AllianceFor(const Object& object) const {
    const auto* interface = object ? object->QueryInterface<GameEffects::IAllianceInterface>() : nullptr;
    if (!interface) return std::nullopt;
    const auto [first, second, type] = interface->GetAlliance();
    return AllianceReference{int(first), int(second), int(type)};
}

std::optional<Congress::EmergencyStore::Key> DiplomaticRoster::EmergencyFor(const Object& object) const {
    const auto* interface = object ? object->QueryInterface<GameEffects::IEmergencyInterface>() : nullptr;
    if (!interface) return std::nullopt;
    const auto [target, type, start] = interface->GetEmergency();
    return Congress::EmergencyStore::Key{int(target), int(type), start};
}

const GameCore::Emergency::Instance* DiplomaticRoster::Event(const Object& owner) const {
    const auto key = EmergencyFor(owner);
    return key ? emergencies.GetEmergency(*key) : nullptr;
}

GameCore::Emergency::Instance* DiplomaticRoster::EditEvent(const Object& owner) const {
    const auto key = EmergencyFor(owner);
    return key ? emergencies.EditEmergency(*key) : nullptr;
}

std::array<const Player*, 2> DiplomaticCollection::Allies() const {
    const auto pair = groups_.AllianceFor(GetOwner());
    if (!pair) return {};
    return {data_.player(pair->first), data_.player(pair->second)};
}

}

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2399290
std::string_view AllianceCities::GetTypeName() { return "COLLECTION_ALLIANCE_CITIES"; }

// Linux XP2 RVA 0x23992b0
bool AllianceCities::GetItems(Simulation::Modifiers::Objects& out) {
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
        [this](const Simulation::Modifiers::Collections::City& c, bool) { if (!c.transferring) OnCityBuildOrDestroyed(c); });
    handles_[1] = data_.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x240b120
        [this](const Simulation::Modifiers::Collections::City& c) { if (!c.transferring) OnCityBuildOrDestroyed(c); });
    return true;
}

// Linux XP2 RVA 0x23996b0
void AllianceCities::OnCityBuildOrDestroyed(const Simulation::Modifiers::Collections::City& city) {
    const auto pair = groups_.AllianceFor(GetOwner());
    if (pair && pair->Contains(city.key.owner)) Invalidate();
}

// Linux XP2 RVA 0x2399ab0
std::string_view AllianceDistricts::GetTypeName() { return "COLLECTION_ALLIANCE_DISTRICTS"; }

// Linux XP2 RVA 0x2399ad0
bool AllianceDistricts::GetItems(Simulation::Modifiers::Objects& out) {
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
        [this](const Simulation::Modifiers::Collections::District& d, bool) { OnDistrictBuiltOrDestroyed(d); });
    handles_[1] = data_.district_destroyed.Subscribe(
        // Linux XP2 RVA 0x240b3e0
        [this](const Simulation::Modifiers::Collections::District& d) { OnDistrictBuiltOrDestroyed(d); });
    return true;
}

// Linux XP2 RVA 0x2399e50
void AllianceDistricts::OnDistrictBuiltOrDestroyed(const Simulation::Modifiers::Collections::District& d) {
    const auto pair = groups_.AllianceFor(GetOwner());
    if (pair && pair->Contains(d.city.owner)) Invalidate();
}

// Linux XP2 RVA 0x2399f40
std::string_view AlliancePlayers::GetTypeName() { return "COLLECTION_ALLIANCE_PLAYERS"; }

// Linux XP2 RVA 0x2399f60
bool AlliancePlayers::GetItems(Simulation::Modifiers::Objects& out) {
    out.reserve(2);
    for (const auto* p : Allies())
        if (p && p->alive) out.push_back(p->object);
    return true;
}

// Linux XP2 RVA 0x239a0a0
bool AlliancePlayers::OnInitialize() {
    Disconnect();
    // Linux XP2 RVA 0x240b4c0
    auto changed = [this](const Simulation::Modifiers::Collections::Player& p) { OnPlayerRemovedFromOrAddedToGame(p); };
    handles_[0] = data_.player_destroyed.Subscribe(changed);
    handles_[1] = data_.player_initialized.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x239a1b0
void AlliancePlayers::OnPlayerRemovedFromOrAddedToGame(const Simulation::Modifiers::Collections::Player& player) {
    const auto pair = groups_.AllianceFor(GetOwner());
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
    if (const auto pair = groups_.AllianceFor(GetOwner())) pair_ = *pair;
    handles_[0] = data_.unit_created.Subscribe(
        [this](const Simulation::Modifiers::Collections::Unit& u, const Simulation::Modifiers::Collections::City*) { OnUnitCreated(u); });
    return true;
}

// Linux XP2 RVA 0x239ad60
void AllianceTrainedUnits::OnUnitCreated(const Simulation::Modifiers::Collections::Unit& unit) {
    if (pair_.Contains(unit.owner)) AddItem(unit.object);
}

// Linux XP2 RVA 0x239add0
bool AllianceTrainedUnits::GetItems(Simulation::Modifiers::Objects&) {
    return false;
}

// Linux XP2 RVA 0x239ae70
std::string_view AllianceUnits::GetTypeName() { return "COLLECTION_ALLIANCE_UNITS"; }

// Linux XP2 RVA 0x239ae90
bool AllianceUnits::GetItems(Simulation::Modifiers::Objects& out) {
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
        [this](const Simulation::Modifiers::Collections::Unit&, const Simulation::Modifiers::Collections::City*) { OnUnitCreatedOrDestroyed(); });
    handles_[1] = data_.unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x240bf70
        [this](const Simulation::Modifiers::Collections::Unit&) { OnUnitCreatedOrDestroyed(); });
    return true;
}

// Linux XP2 RVA 0x239b270
void AllianceUnits::OnUnitCreatedOrDestroyed() {
    Invalidate();
}

// Linux XP2 RVA 0x239b920
std::string_view EmergencyCapitalCities::GetTypeName() { return "COLLECTION_EMERGENCY_CAPITAL_CITIES"; }

// Linux XP2 RVA 0x239b940
bool EmergencyCapitalCities::GetItems(Simulation::Modifiers::Objects& out) {
    if (const auto* event = groups_.EditEvent(GetOwner())) {
        Simulation::Modifiers::Collections::ForParticipants(groups_.roster, *event, [&](const Simulation::Modifiers::Collections::Player& p) {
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
    m_PlayerCapitalCityChangedEventHandle = groups_.roster.capital_changed.SubscribeHandle(
        // Linux XP2 RVA 0x240c4b0
        [this](const Simulation::Modifiers::Collections::City&) { OnPlayerCapitalCityChanged(); });
    m_PlayerRemovedFromGameEventHandle = groups_.roster.player_destroyed.SubscribeHandle(
        // Linux XP2 RVA 0x240c590
        [this](const Simulation::Modifiers::Collections::Player&) { OnPlayerRemovedFromGame(); });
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
bool EmergencyCities::GetItems(Simulation::Modifiers::Objects& out) {
    if (const auto* event = groups_.EditEvent(GetOwner())) {
        Simulation::Modifiers::Collections::ForParticipants(groups_.roster, *event, [&](const Simulation::Modifiers::Collections::Player& p) {
            for (const auto* row : p.cities)
                if (!row->delayed_death) out.push_back(row->object);
        });
    }
    return true;
}

// Linux XP2 RVA 0x239bfb0
bool EmergencyCities::OnInitialize() {
    Disconnect();
    m_OnCityBuiltEventHandle = groups_.roster.built.SubscribeHandle(
        // Linux XP2 RVA 0x240c670
        [this](const Simulation::Modifiers::Collections::City& row, bool) { if (!row.transferring) OnCityBuilt(&row); });
    m_OnCityDestroyedEventHandle = groups_.roster.city_destroyed.SubscribeHandle(
        // Linux XP2 RVA 0x240c770
        [this](const Simulation::Modifiers::Collections::City& row) { if (!row.transferring) OnCityDestroyed(&row); });
    return true;
}

// Linux XP2 RVA 0x239c0f0
void EmergencyCities::OnCityBuilt(const Simulation::Modifiers::Collections::City* row) {
    if (row && !row->delayed_death && ObjectRelevant(row))
        AddItem(row->object);
}

// Linux XP2 RVA 0x239c160
bool EmergencyCities::ObjectRelevant(const Simulation::Modifiers::Collections::City* row) const {
    if (!row) return false;
    const auto* event = groups_.Event(GetOwner());
    return event && event->ContainsPlayerID(row->key.owner);
}

// Linux XP2 RVA 0x239c1d0
void EmergencyCities::OnCityDestroyed(const Simulation::Modifiers::Collections::City* row) {
    if (row && ObjectRelevant(row)) RemoveItem(row->object);
}

// Linux XP2 RVA 0x239c640
std::string_view EmergencyDistricts::GetTypeName() { return "COLLECTION_EMERGENCY_DISTRICTS"; }

// Linux XP2 RVA 0x239c660
bool EmergencyDistricts::GetItems(Simulation::Modifiers::Objects& out) {
    if (const auto* event = groups_.EditEvent(GetOwner())) {
        Simulation::Modifiers::Collections::ForParticipants(groups_.roster, *event, [&](const Simulation::Modifiers::Collections::Player& p) {
            for (const auto* row : p.districts)
                if (!row->marked_for_delete && row->complete) out.push_back(row->object);
        });
    }
    return true;
}

// Linux XP2 RVA 0x239c920
bool EmergencyDistricts::OnInitialize() {
    Disconnect();
    m_OnDistrictBuiltEventHandle = groups_.roster.constructed.SubscribeHandle(
        // Linux XP2 RVA 0x240c950
        [this](const Simulation::Modifiers::Collections::District& row, bool) { OnDistrictBuilt(&row); });
    m_OnDistrictDestroyedEventHandle = groups_.roster.district_destroyed.SubscribeHandle(
        // Linux XP2 RVA 0x240ca30
        [this](const Simulation::Modifiers::Collections::District& row) { OnDistrictDestroyed(&row); });
    return true;
}

// Linux XP2 RVA 0x239ca60
void EmergencyDistricts::OnDistrictBuilt(const Simulation::Modifiers::Collections::District* row) {
    if (row && !row->marked_for_delete && row->complete && ObjectRelevant(row))
        AddItem(row->object);
}

// Linux XP2 RVA 0x239cae0
bool EmergencyDistricts::ObjectRelevant(const Simulation::Modifiers::Collections::District* row) const {
    if (!row) return false;
    const auto* event = groups_.Event(GetOwner());
    return event && event->ContainsPlayerID(row->city.owner);
}

// Linux XP2 RVA 0x239cb50
void EmergencyDistricts::OnDistrictDestroyed(const Simulation::Modifiers::Collections::District* row) {
    if (row && ObjectRelevant(row)) RemoveItem(row->object);
}

// Linux XP2 RVA 0x239cc50
std::string_view EmergencyPlayers::GetTypeName() { return "COLLECTION_EMERGENCY_PLAYERS"; }

// Linux XP2 RVA 0x239cc70
bool EmergencyPlayers::GetItems(Simulation::Modifiers::Objects& out) {
    if (const auto* event = groups_.EditEvent(GetOwner())) {
        out.reserve(event->GetNumMembers() + 1);
        Simulation::Modifiers::Collections::ForParticipants(groups_.roster, *event, [&](const Simulation::Modifiers::Collections::Player& p) { out.push_back(p.object); });
    }
    return true;
}

// Linux XP2 RVA 0x239ce00
bool EmergencyPlayers::OnInitialize() {
    Disconnect();
    // Linux XP2 RVA 0x240cb10
    auto changed = [this](const Simulation::Modifiers::Collections::Player& p) { OnPlayerRemovedFromOrAddedToGame(p); };
    m_OnPlayerRemovedFromGameEventHandle = groups_.roster.player_destroyed.SubscribeHandle(changed);
    m_OnPlayerAddedToGameEventHandle = groups_.roster.player_initialized.SubscribeHandle(changed);
    return true;
}

// Linux XP2 RVA 0x239cf10
void EmergencyPlayers::OnPlayerRemovedFromOrAddedToGame(const Simulation::Modifiers::Collections::Player& player) {
    const auto key = groups_.EmergencyFor(GetOwner());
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
bool EmergencyUnits::GetItems(Simulation::Modifiers::Objects& out) {
    const auto* event = groups_.EditEvent(GetOwner());
    if (!event) return true;
    const auto* target = groups_.roster.player(event->target);
    std::size_t count = target && target->alive ? target->units.size() : 0;
    for (auto id : event->members) {
        const auto* p = groups_.roster.player(id);
        if (p && p->alive) count += p->units.size();
    }
    out.reserve(count);
    auto append = [&](const Simulation::Modifiers::Collections::Player* p) {
        if (!p || !p->alive) return;
        for (const auto* u : p->units)
            if (!u->delayed_death) out.push_back(u->object);
    };
    append(target);
    for (auto id : event->members) append(groups_.roster.player(id));
    return true;
}

// Linux XP2 RVA 0x239de50
bool EmergencyUnits::OnInitialize() {
    Disconnect();
    m_OnUnitCreatedEventHandle = groups_.roster.unit_created.SubscribeHandle(
        // Linux XP2 RVA 0x240d4c0
        [this](const Simulation::Modifiers::Collections::Unit& u, const Simulation::Modifiers::Collections::City*) { OnUnitCreated(u); });
    m_OnUnitDestroyedEventHandle = groups_.roster.unit_destroyed.SubscribeHandle(
        // Linux XP2 RVA 0x240d5a0
        [this](const Simulation::Modifiers::Collections::Unit& u) { OnUnitDestroyed(u); });
    return true;
}

// Linux XP2 RVA 0x239df90
void EmergencyUnits::OnUnitCreated(const Simulation::Modifiers::Collections::Unit& u) {
    const auto* event = groups_.EditEvent(GetOwner());
    if (event && event->ContainsPlayerID(u.owner)) AddItem(u.object);
}

// Linux XP2 RVA 0x239e030
void EmergencyUnits::OnUnitDestroyed(const Simulation::Modifiers::Collections::Unit& u) {
    const auto* event = groups_.EditEvent(GetOwner());
    if (event && event->ContainsPlayerID(u.owner)) RemoveItem(u.object);
}

// Linux XP2 RVA 0x239e160
std::string_view PlayerAlliances::GetTypeName() { return "COLLECTION_PLAYER_ALLIANCES"; }

// Linux XP2 RVA 0x239e180
bool PlayerAlliances::GetItems(Simulation::Modifiers::Objects& out) {
    const auto* player = groups_.roster.OwnerPlayer(GetOwner());
    if (!player) return false;
    for (const auto* other : groups_.roster.majors) {
        if (!other || !groups_.relations.IsAllied(player->id, other->id)) continue;
        const auto type = groups_.relations.GetAllianceType(player->id, other->id);
        out.push_back(groups_.alliance_object(Simulation::Modifiers::Collections::MakeAllianceReference(*player, *other, type)));
    }
    return true;
}

// Linux XP2 RVA 0x239e370
bool PlayerAlliances::OnInitialize() {
    Disconnect();
    const auto id = Simulation::Modifiers::Collections::ResolvePlayerID(GetOwner());
    if (!id) return false;
    OnAllianceDeclaredHandle = groups_.declared.SubscribeHandle(
        // Linux XP2 RVA 0x240d680
        [this, owner = *id](const Simulation::Modifiers::Collections::Player& a, const Simulation::Modifiers::Collections::Player& b, Simulation::Modifiers::Id type) {
            if ((a.id == owner || b.id == owner) && type != -1)
                AddItem(groups_.alliance_object(Simulation::Modifiers::Collections::MakeAllianceReference(a, b, type)));
        });
    OnAllianceEndedHandle = groups_.ended.SubscribeHandle(
        // Linux XP2 RVA 0x240d800
        [this, owner = *id](const Simulation::Modifiers::Collections::Player& a, const Simulation::Modifiers::Collections::Player& b, Simulation::Modifiers::Id type) {
            if (a.id == owner || b.id == owner)
                RemoveItem(groups_.alliance_object(Simulation::Modifiers::Collections::MakeAllianceReference(a, b, type)));
        });
    return true;
}

} // namespace GameEffects::Collections

namespace Simulation::Modifiers::Collections {

namespace {
template<class T>
CollectionFactory MakeFactory(DiplomaticRoster& data, std::uint32_t type) {
    return {type, [&data](const Object& owner) -> std::shared_ptr<GameEffects::Collections::SimpleCollection> {
        auto collection = std::make_shared<T>(data);
        return collection->Initialize(owner) ? collection : nullptr;
    }};
}
}

std::optional<CollectionFactory> DiplomaticRoster::Factory(std::uint32_t type, std::string_view name) {
    if (name == GameEffects::Collections::AllianceCities::GetTypeName()) return MakeFactory<GameEffects::Collections::AllianceCities>(*this, type);
    if (name == GameEffects::Collections::AllianceDistricts::GetTypeName()) return MakeFactory<GameEffects::Collections::AllianceDistricts>(*this, type);
    if (name == GameEffects::Collections::AlliancePlayers::GetTypeName()) return MakeFactory<GameEffects::Collections::AlliancePlayers>(*this, type);
    if (name == GameEffects::Collections::AllianceTrainedUnits::GetTypeName()) return MakeFactory<GameEffects::Collections::AllianceTrainedUnits>(*this, type);
    if (name == GameEffects::Collections::AllianceUnits::GetTypeName()) return MakeFactory<GameEffects::Collections::AllianceUnits>(*this, type);
    if (name == GameEffects::Collections::EmergencyCapitalCities::GetTypeName()) return MakeFactory<GameEffects::Collections::EmergencyCapitalCities>(*this, type);
    if (name == GameEffects::Collections::EmergencyCities::GetTypeName()) return MakeFactory<GameEffects::Collections::EmergencyCities>(*this, type);
    if (name == GameEffects::Collections::EmergencyDistricts::GetTypeName()) return MakeFactory<GameEffects::Collections::EmergencyDistricts>(*this, type);
    if (name == GameEffects::Collections::EmergencyPlayers::GetTypeName()) return MakeFactory<GameEffects::Collections::EmergencyPlayers>(*this, type);
    if (name == GameEffects::Collections::EmergencyUnits::GetTypeName()) return MakeFactory<GameEffects::Collections::EmergencyUnits>(*this, type);
    if (name == GameEffects::Collections::PlayerAlliances::GetTypeName()) return MakeFactory<GameEffects::Collections::PlayerAlliances>(*this, type);
    return {};
}

} // namespace Simulation::Modifiers::Collections

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2561dc0
AllianceCities::AllianceCities(Simulation::Modifiers::Collections::DiplomaticRoster& roster) : Simulation::Modifiers::Collections::DiplomaticCollection(roster) {}

// Linux XP2 RVA 0x2399200
// Linux XP2 RVA 0x2399270
AllianceCities::~AllianceCities() = default;

// Linux XP2 RVA 0x23992a0
void AllianceCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2563120
AllianceDistricts::AllianceDistricts(Simulation::Modifiers::Collections::DiplomaticRoster& roster) : Simulation::Modifiers::Collections::DiplomaticCollection(roster) {}

// Linux XP2 RVA 0x2399a20
// Linux XP2 RVA 0x2399a90
AllianceDistricts::~AllianceDistricts() = default;

// Linux XP2 RVA 0x2399ac0
void AllianceDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25639f0
AlliancePlayers::AlliancePlayers(Simulation::Modifiers::Collections::DiplomaticRoster& roster) : Simulation::Modifiers::Collections::DiplomaticCollection(roster) {}

// Linux XP2 RVA 0x2399eb0
// Linux XP2 RVA 0x2399f20
AlliancePlayers::~AlliancePlayers() = default;

// Linux XP2 RVA 0x2399f50
void AlliancePlayers::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2564e20
AllianceTrainedUnits::AllianceTrainedUnits(Simulation::Modifiers::Collections::DiplomaticRoster& roster) : Simulation::Modifiers::Collections::DiplomaticCollection(roster) {}

// Linux XP2 RVA 0x239abd0
// Linux XP2 RVA 0x239ac30
AllianceTrainedUnits::~AllianceTrainedUnits() = default;

// Linux XP2 RVA 0x239ac60
void AllianceTrainedUnits::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25657c0
AllianceUnits::AllianceUnits(Simulation::Modifiers::Collections::DiplomaticRoster& roster) : Simulation::Modifiers::Collections::DiplomaticCollection(roster) {}

// Linux XP2 RVA 0x239ade0
// Linux XP2 RVA 0x239ae50
AllianceUnits::~AllianceUnits() = default;

// Linux XP2 RVA 0x239ae80
void AllianceUnits::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2567210
EmergencyCapitalCities::EmergencyCapitalCities(Simulation::Modifiers::Collections::DiplomaticRoster& roster) : groups_(roster) {}

// Linux XP2 RVA 0x239b890
// Linux XP2 RVA 0x239b900
EmergencyCapitalCities::~EmergencyCapitalCities() { Disconnect(); }

void EmergencyCapitalCities::Disconnect() {
    m_PlayerCapitalCityChangedEventHandle.Unsubscribe();
    m_PlayerRemovedFromGameEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239b930
void EmergencyCapitalCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2567b00
EmergencyCities::EmergencyCities(Simulation::Modifiers::Collections::DiplomaticRoster& roster) : groups_(roster) {}

// Linux XP2 RVA 0x239bc40
// Linux XP2 RVA 0x239bcb0
EmergencyCities::~EmergencyCities() { Disconnect(); }

void EmergencyCities::Disconnect() {
    m_OnCityBuiltEventHandle.Unsubscribe();
    m_OnCityDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239bce0
void EmergencyCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2568ca0
EmergencyDistricts::EmergencyDistricts(Simulation::Modifiers::Collections::DiplomaticRoster& roster) : groups_(roster) {}

// Linux XP2 RVA 0x239c5b0
// Linux XP2 RVA 0x239c620
EmergencyDistricts::~EmergencyDistricts() { Disconnect(); }

void EmergencyDistricts::Disconnect() {
    m_OnDistrictBuiltEventHandle.Unsubscribe();
    m_OnDistrictDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239c650
void EmergencyDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2569570
EmergencyPlayers::EmergencyPlayers(Simulation::Modifiers::Collections::DiplomaticRoster& roster) : groups_(roster) {}

// Linux XP2 RVA 0x239cbc0
// Linux XP2 RVA 0x239cc30
EmergencyPlayers::~EmergencyPlayers() { Disconnect(); }

void EmergencyPlayers::Disconnect() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239cc60
void EmergencyPlayers::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x256a790
EmergencyUnits::EmergencyUnits(Simulation::Modifiers::Collections::DiplomaticRoster& roster) : groups_(roster) {}

// Linux XP2 RVA 0x239da40
// Linux XP2 RVA 0x239dab0
EmergencyUnits::~EmergencyUnits() { Disconnect(); }

void EmergencyUnits::Disconnect() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239dae0
void EmergencyUnits::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x256b060
PlayerAlliances::PlayerAlliances(Simulation::Modifiers::Collections::DiplomaticRoster& roster) : groups_(roster) {}

// Linux XP2 RVA 0x239e0d0
// Linux XP2 RVA 0x239e140
PlayerAlliances::~PlayerAlliances() { Disconnect(); }

void PlayerAlliances::Disconnect() {
    OnAllianceDeclaredHandle.Unsubscribe();
    OnAllianceEndedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239e170
void PlayerAlliances::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Collections
