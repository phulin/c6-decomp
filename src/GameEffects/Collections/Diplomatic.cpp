#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"

namespace Simulation::Modifiers::Collections {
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
    const auto* interface = object ? dynamic_cast<const Events::AllianceInterface*>(object.get()) : nullptr;
    return interface ? std::optional<AllianceReference>{interface->GetAlliance()} : std::nullopt;
}

std::optional<Congress::EmergencyStore::Key> DiplomaticRoster::EmergencyFor(const Object& object) const {
    const auto* interface = object ? dynamic_cast<const Events::EmergencyInterface*>(object.get()) : nullptr;
    return interface ? std::optional<Congress::EmergencyStore::Key>{interface->GetEmergency()} : std::nullopt;
}

const GameCore::Emergency::Instance* DiplomaticCollection::Event() const {
    const auto key = groups_.EmergencyFor(GetOwner());
    return key ? groups_.emergencies.GetEmergency(*key) : nullptr;
}

GameCore::Emergency::Instance* DiplomaticCollection::EditEvent() const {
    const auto key = groups_.EmergencyFor(GetOwner());
    return key ? groups_.emergencies.EditEmergency(*key) : nullptr;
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
    if (const auto* event = EditEvent()) {
        Simulation::Modifiers::Collections::ForParticipants(data_, *event, [&](const Simulation::Modifiers::Collections::Player& p) {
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
        [this](const Simulation::Modifiers::Collections::City&) { OnPlayerCapitalCityChanged(); });
    handles_[1] = data_.player_destroyed.Subscribe(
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
    if (const auto* event = EditEvent()) {
        Simulation::Modifiers::Collections::ForParticipants(data_, *event, [&](const Simulation::Modifiers::Collections::Player& p) {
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
        [this](const Simulation::Modifiers::Collections::City& row, bool) { if (!row.transferring) OnCityBuilt(&row); });
    handles_[1] = data_.city_destroyed.Subscribe(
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
    const auto* event = Event();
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
    if (const auto* event = EditEvent()) {
        Simulation::Modifiers::Collections::ForParticipants(data_, *event, [&](const Simulation::Modifiers::Collections::Player& p) {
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
        [this](const Simulation::Modifiers::Collections::District& row, bool) { OnDistrictBuilt(&row); });
    handles_[1] = data_.district_destroyed.Subscribe(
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
    const auto* event = Event();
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
    if (const auto* event = EditEvent()) {
        out.reserve(event->GetNumMembers() + 1);
        Simulation::Modifiers::Collections::ForParticipants(data_, *event, [&](const Simulation::Modifiers::Collections::Player& p) { out.push_back(p.object); });
    }
    return true;
}

// Linux XP2 RVA 0x239ce00
bool EmergencyPlayers::OnInitialize() {
    Disconnect();
    // Linux XP2 RVA 0x240cb10
    auto changed = [this](const Simulation::Modifiers::Collections::Player& p) { OnPlayerRemovedFromOrAddedToGame(p); };
    handles_[0] = data_.player_destroyed.Subscribe(changed);
    handles_[1] = data_.player_initialized.Subscribe(changed);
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
    const auto* event = EditEvent();
    if (!event) return true;
    const auto* target = data_.player(event->target);
    std::size_t count = target && target->alive ? target->units.size() : 0;
    for (auto id : event->members) {
        const auto* p = data_.player(id);
        if (p && p->alive) count += p->units.size();
    }
    out.reserve(count);
    auto append = [&](const Simulation::Modifiers::Collections::Player* p) {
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
        [this](const Simulation::Modifiers::Collections::Unit& u, const Simulation::Modifiers::Collections::City*) { OnUnitCreated(u); });
    handles_[1] = data_.unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x240d5a0
        [this](const Simulation::Modifiers::Collections::Unit& u) { OnUnitDestroyed(u); });
    return true;
}

// Linux XP2 RVA 0x239df90
void EmergencyUnits::OnUnitCreated(const Simulation::Modifiers::Collections::Unit& u) {
    const auto* event = EditEvent();
    if (event && event->ContainsPlayerID(u.owner)) AddItem(u.object);
}

// Linux XP2 RVA 0x239e030
void EmergencyUnits::OnUnitDestroyed(const Simulation::Modifiers::Collections::Unit& u) {
    const auto* event = EditEvent();
    if (event && event->ContainsPlayerID(u.owner)) RemoveItem(u.object);
}

// Linux XP2 RVA 0x239e160
std::string_view PlayerAlliances::GetTypeName() { return "COLLECTION_PLAYER_ALLIANCES"; }

// Linux XP2 RVA 0x239e180
bool PlayerAlliances::GetItems(Simulation::Modifiers::Objects& out) {
    const auto* player = OwnerPlayer();
    if (!player) return false;
    for (const auto* other : data_.majors) {
        if (!other || !groups_.relations.IsAllied(player->id, other->id)) continue;
        const auto type = groups_.relations.GetAllianceType(player->id, other->id);
        out.push_back(groups_.alliance_object(Simulation::Modifiers::Collections::MakeAllianceReference(*player, *other, type)));
    }
    return true;
}

// Linux XP2 RVA 0x239e370
bool PlayerAlliances::OnInitialize() {
    Disconnect();
    const auto id = OwnerPlayerID();
    if (!id) return false;
    handles_[0] = groups_.declared.Subscribe(
        // Linux XP2 RVA 0x240d680
        [this, owner = *id](const Simulation::Modifiers::Collections::Player& a, const Simulation::Modifiers::Collections::Player& b, Simulation::Modifiers::Id type) {
            if ((a.id == owner || b.id == owner) && type != -1)
                AddItem(groups_.alliance_object(Simulation::Modifiers::Collections::MakeAllianceReference(a, b, type)));
        });
    handles_[1] = groups_.ended.Subscribe(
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

// XP2 pending 0x239b890
// XP2 pending 0x239b900
void EmergencyCapitalCities::Destruct() {
    /* XP2 assembly
    0x239b890: push   r15
    0x239b892: push   r14
    0x239b894: push   rbx
    0x239b895: mov    r15,rdi
    0x239b898: mov    rax,QWORD PTR [rip+0x177d1f9]        # 3b18a98 <vtable for GameEffects::Collections::EmergencyCapitalCities+0xe7e08>
    0x239b89f: add    rax,0x10
    0x239b8a3: mov    QWORD PTR [r15],rax
    0x239b8a6: lea    r14,[r15+0x58]
    0x239b8aa: mov    rdi,r14
    0x239b8ad: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239b8b2: lea    rbx,[r15+0x68]
    0x239b8b6: mov    rdi,rbx
    0x239b8b9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239b8be: mov    rdi,rbx
    0x239b8c1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b8c6: mov    rdi,r14
    0x239b8c9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b8ce: mov    rdi,r15
    0x239b8d1: pop    rbx
    0x239b8d2: pop    r14
    0x239b8d4: pop    r15
    0x239b8d6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239b8db: mov    rbx,rax
    0x239b8de: lea    rdi,[r15+0x68]
    0x239b8e2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b8e7: mov    rdi,r14
    0x239b8ea: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b8ef: mov    rdi,r15
    0x239b8f2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239b8f7: mov    rdi,rbx
    0x239b8fa: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239b900: push   rbx
    0x239b901: mov    rbx,rdi
    0x239b904: call   1e04250 <GameEffects::Collections::EmergencyCapitalCities::~EmergencyCapitalCities()@plt>
    0x239b909: mov    rdi,rbx
    0x239b90c: pop    rbx
    0x239b90d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239b890);
}

// Linux XP2 RVA 0x239b930
void EmergencyCapitalCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2567210
void EmergencyCapitalCities::Construct() {
    /* XP2 assembly
    0x2567210: push   r15
    0x2567212: push   r14
    0x2567214: push   rbx
    0x2567215: mov    rbx,rdi
    0x2567218: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256721d: mov    rax,QWORD PTR [rip+0x15b1874]        # 3b18a98 <vtable for GameEffects::Collections::EmergencyCapitalCities+0xe7e08>
    0x2567224: add    rax,0x10
    0x2567228: mov    QWORD PTR [rbx],rax
    0x256722b: lea    r14,[rbx+0x58]
    0x256722f: mov    rdi,r14
    0x2567232: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2567237: lea    rdi,[rbx+0x68]
    0x256723b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2567240: pop    rbx
    0x2567241: pop    r14
    0x2567243: pop    r15
    0x2567245: ret
    0x2567246: mov    r15,rax
    0x2567249: mov    rdi,r14
    0x256724c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2567251: jmp    2567256
    0x2567253: mov    r15,rax
    0x2567256: mov    rdi,rbx
    0x2567259: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256725e: mov    rdi,r15
    0x2567261: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2567210);
}

// XP2 pending 0x239bc40
// XP2 pending 0x239bcb0
void EmergencyCities::Destruct() {
    /* XP2 assembly
    0x239bc40: push   r15
    0x239bc42: push   r14
    0x239bc44: push   rbx
    0x239bc45: mov    r15,rdi
    0x239bc48: mov    rax,QWORD PTR [rip+0x1775b99]        # 3b117e8 <vtable for GameEffects::Collections::EmergencyCities+0xe0ac8>
    0x239bc4f: add    rax,0x10
    0x239bc53: mov    QWORD PTR [r15],rax
    0x239bc56: lea    r14,[r15+0x58]
    0x239bc5a: mov    rdi,r14
    0x239bc5d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239bc62: lea    rbx,[r15+0x68]
    0x239bc66: mov    rdi,rbx
    0x239bc69: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239bc6e: mov    rdi,rbx
    0x239bc71: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239bc76: mov    rdi,r14
    0x239bc79: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239bc7e: mov    rdi,r15
    0x239bc81: pop    rbx
    0x239bc82: pop    r14
    0x239bc84: pop    r15
    0x239bc86: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239bc8b: mov    rbx,rax
    0x239bc8e: lea    rdi,[r15+0x68]
    0x239bc92: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239bc97: mov    rdi,r14
    0x239bc9a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239bc9f: mov    rdi,r15
    0x239bca2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239bca7: mov    rdi,rbx
    0x239bcaa: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239bcb0: push   rbx
    0x239bcb1: mov    rbx,rdi
    0x239bcb4: call   1ed3b70 <GameEffects::Collections::EmergencyCities::~EmergencyCities()@plt>
    0x239bcb9: mov    rdi,rbx
    0x239bcbc: pop    rbx
    0x239bcbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239bc40);
}

// Linux XP2 RVA 0x239bce0
void EmergencyCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2567b00
void EmergencyCities::Construct() {
    /* XP2 assembly
    0x2567b00: push   r15
    0x2567b02: push   r14
    0x2567b04: push   rbx
    0x2567b05: mov    rbx,rdi
    0x2567b08: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2567b0d: mov    rax,QWORD PTR [rip+0x15a9cd4]        # 3b117e8 <vtable for GameEffects::Collections::EmergencyCities+0xe0ac8>
    0x2567b14: add    rax,0x10
    0x2567b18: mov    QWORD PTR [rbx],rax
    0x2567b1b: lea    r14,[rbx+0x58]
    0x2567b1f: mov    rdi,r14
    0x2567b22: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2567b27: lea    rdi,[rbx+0x68]
    0x2567b2b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2567b30: pop    rbx
    0x2567b31: pop    r14
    0x2567b33: pop    r15
    0x2567b35: ret
    0x2567b36: mov    r15,rax
    0x2567b39: mov    rdi,r14
    0x2567b3c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2567b41: jmp    2567b46
    0x2567b43: mov    r15,rax
    0x2567b46: mov    rdi,rbx
    0x2567b49: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2567b4e: mov    rdi,r15
    0x2567b51: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2567b00);
}

// XP2 pending 0x239c5b0
// XP2 pending 0x239c620
void EmergencyDistricts::Destruct() {
    /* XP2 assembly
    0x239c5b0: push   r15
    0x239c5b2: push   r14
    0x239c5b4: push   rbx
    0x239c5b5: mov    r15,rdi
    0x239c5b8: mov    rax,QWORD PTR [rip+0x176d251]        # 3b09810 <vtable for GameEffects::Collections::EmergencyDistricts+0xd89d0>
    0x239c5bf: add    rax,0x10
    0x239c5c3: mov    QWORD PTR [r15],rax
    0x239c5c6: lea    r14,[r15+0x58]
    0x239c5ca: mov    rdi,r14
    0x239c5cd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239c5d2: lea    rbx,[r15+0x68]
    0x239c5d6: mov    rdi,rbx
    0x239c5d9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239c5de: mov    rdi,rbx
    0x239c5e1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c5e6: mov    rdi,r14
    0x239c5e9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c5ee: mov    rdi,r15
    0x239c5f1: pop    rbx
    0x239c5f2: pop    r14
    0x239c5f4: pop    r15
    0x239c5f6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239c5fb: mov    rbx,rax
    0x239c5fe: lea    rdi,[r15+0x68]
    0x239c602: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c607: mov    rdi,r14
    0x239c60a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c60f: mov    rdi,r15
    0x239c612: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239c617: mov    rdi,rbx
    0x239c61a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239c620: push   rbx
    0x239c621: mov    rbx,rdi
    0x239c624: call   1e3d050 <GameEffects::Collections::EmergencyDistricts::~EmergencyDistricts()@plt>
    0x239c629: mov    rdi,rbx
    0x239c62c: pop    rbx
    0x239c62d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239c5b0);
}

// Linux XP2 RVA 0x239c650
void EmergencyDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2568ca0
void EmergencyDistricts::Construct() {
    /* XP2 assembly
    0x2568ca0: push   r15
    0x2568ca2: push   r14
    0x2568ca4: push   rbx
    0x2568ca5: mov    rbx,rdi
    0x2568ca8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2568cad: mov    rax,QWORD PTR [rip+0x15a0b5c]        # 3b09810 <vtable for GameEffects::Collections::EmergencyDistricts+0xd89d0>
    0x2568cb4: add    rax,0x10
    0x2568cb8: mov    QWORD PTR [rbx],rax
    0x2568cbb: lea    r14,[rbx+0x58]
    0x2568cbf: mov    rdi,r14
    0x2568cc2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2568cc7: lea    rdi,[rbx+0x68]
    0x2568ccb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2568cd0: pop    rbx
    0x2568cd1: pop    r14
    0x2568cd3: pop    r15
    0x2568cd5: ret
    0x2568cd6: mov    r15,rax
    0x2568cd9: mov    rdi,r14
    0x2568cdc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2568ce1: jmp    2568ce6
    0x2568ce3: mov    r15,rax
    0x2568ce6: mov    rdi,rbx
    0x2568ce9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2568cee: mov    rdi,r15
    0x2568cf1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2568ca0);
}

// XP2 pending 0x239cbc0
// XP2 pending 0x239cc30
void EmergencyPlayers::Destruct() {
    /* XP2 assembly
    0x239cbc0: push   r15
    0x239cbc2: push   r14
    0x239cbc4: push   rbx
    0x239cbc5: mov    r15,rdi
    0x239cbc8: mov    rax,QWORD PTR [rip+0x1771851]        # 3b0e420 <vtable for GameEffects::Collections::EmergencyPlayers+0xdd550>
    0x239cbcf: add    rax,0x10
    0x239cbd3: mov    QWORD PTR [r15],rax
    0x239cbd6: lea    r14,[r15+0x68]
    0x239cbda: mov    rdi,r14
    0x239cbdd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239cbe2: lea    rbx,[r15+0x58]
    0x239cbe6: mov    rdi,rbx
    0x239cbe9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239cbee: mov    rdi,r14
    0x239cbf1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239cbf6: mov    rdi,rbx
    0x239cbf9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239cbfe: mov    rdi,r15
    0x239cc01: pop    rbx
    0x239cc02: pop    r14
    0x239cc04: pop    r15
    0x239cc06: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239cc0b: mov    rbx,rax
    0x239cc0e: mov    rdi,r14
    0x239cc11: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239cc16: lea    rdi,[r15+0x58]
    0x239cc1a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239cc1f: mov    rdi,r15
    0x239cc22: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239cc27: mov    rdi,rbx
    0x239cc2a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239cc30: push   rbx
    0x239cc31: mov    rbx,rdi
    0x239cc34: call   1f36b40 <GameEffects::Collections::EmergencyPlayers::~EmergencyPlayers()@plt>
    0x239cc39: mov    rdi,rbx
    0x239cc3c: pop    rbx
    0x239cc3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239cbc0);
}

// Linux XP2 RVA 0x239cc60
void EmergencyPlayers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2569570
void EmergencyPlayers::Construct() {
    /* XP2 assembly
    0x2569570: push   r15
    0x2569572: push   r14
    0x2569574: push   rbx
    0x2569575: mov    rbx,rdi
    0x2569578: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256957d: mov    rax,QWORD PTR [rip+0x15a4e9c]        # 3b0e420 <vtable for GameEffects::Collections::EmergencyPlayers+0xdd550>
    0x2569584: add    rax,0x10
    0x2569588: mov    QWORD PTR [rbx],rax
    0x256958b: lea    r14,[rbx+0x58]
    0x256958f: mov    rdi,r14
    0x2569592: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2569597: lea    rdi,[rbx+0x68]
    0x256959b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25695a0: pop    rbx
    0x25695a1: pop    r14
    0x25695a3: pop    r15
    0x25695a5: ret
    0x25695a6: mov    r15,rax
    0x25695a9: mov    rdi,r14
    0x25695ac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x25695b1: jmp    25695b6
    0x25695b3: mov    r15,rax
    0x25695b6: mov    rdi,rbx
    0x25695b9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x25695be: mov    rdi,r15
    0x25695c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2569570);
}

// XP2 pending 0x239da40
// XP2 pending 0x239dab0
void EmergencyUnits::Destruct() {
    /* XP2 assembly
    0x239da40: push   r15
    0x239da42: push   r14
    0x239da44: push   rbx
    0x239da45: mov    r15,rdi
    0x239da48: mov    rax,QWORD PTR [rip+0x1771211]        # 3b0ec60 <vtable for GameEffects::Collections::EmergencyUnits+0xddc70>
    0x239da4f: add    rax,0x10
    0x239da53: mov    QWORD PTR [r15],rax
    0x239da56: lea    r14,[r15+0x58]
    0x239da5a: mov    rdi,r14
    0x239da5d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239da62: lea    rbx,[r15+0x68]
    0x239da66: mov    rdi,rbx
    0x239da69: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239da6e: mov    rdi,rbx
    0x239da71: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239da76: mov    rdi,r14
    0x239da79: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239da7e: mov    rdi,r15
    0x239da81: pop    rbx
    0x239da82: pop    r14
    0x239da84: pop    r15
    0x239da86: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239da8b: mov    rbx,rax
    0x239da8e: lea    rdi,[r15+0x68]
    0x239da92: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239da97: mov    rdi,r14
    0x239da9a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239da9f: mov    rdi,r15
    0x239daa2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239daa7: mov    rdi,rbx
    0x239daaa: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239dab0: push   rbx
    0x239dab1: mov    rbx,rdi
    0x239dab4: call   1eccb80 <GameEffects::Collections::EmergencyUnits::~EmergencyUnits()@plt>
    0x239dab9: mov    rdi,rbx
    0x239dabc: pop    rbx
    0x239dabd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239da40);
}

// Linux XP2 RVA 0x239dae0
void EmergencyUnits::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x256a790
void EmergencyUnits::Construct() {
    /* XP2 assembly
    0x256a790: push   r15
    0x256a792: push   r14
    0x256a794: push   rbx
    0x256a795: mov    rbx,rdi
    0x256a798: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256a79d: mov    rax,QWORD PTR [rip+0x15a44bc]        # 3b0ec60 <vtable for GameEffects::Collections::EmergencyUnits+0xddc70>
    0x256a7a4: add    rax,0x10
    0x256a7a8: mov    QWORD PTR [rbx],rax
    0x256a7ab: lea    r14,[rbx+0x58]
    0x256a7af: mov    rdi,r14
    0x256a7b2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256a7b7: lea    rdi,[rbx+0x68]
    0x256a7bb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256a7c0: pop    rbx
    0x256a7c1: pop    r14
    0x256a7c3: pop    r15
    0x256a7c5: ret
    0x256a7c6: mov    r15,rax
    0x256a7c9: mov    rdi,r14
    0x256a7cc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256a7d1: jmp    256a7d6
    0x256a7d3: mov    r15,rax
    0x256a7d6: mov    rdi,rbx
    0x256a7d9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256a7de: mov    rdi,r15
    0x256a7e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x256a790);
}

// XP2 pending 0x239e0d0
// XP2 pending 0x239e140
void PlayerAlliances::Destruct() {
    /* XP2 assembly
    0x239e0d0: push   r15
    0x239e0d2: push   r14
    0x239e0d4: push   rbx
    0x239e0d5: mov    r15,rdi
    0x239e0d8: mov    rax,QWORD PTR [rip+0x177f381]        # 3b1d460 <vtable for GameEffects::Collections::PlayerAlliances+0xec3e0>
    0x239e0df: add    rax,0x10
    0x239e0e3: mov    QWORD PTR [r15],rax
    0x239e0e6: lea    r14,[r15+0x58]
    0x239e0ea: mov    rdi,r14
    0x239e0ed: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239e0f2: lea    rbx,[r15+0x68]
    0x239e0f6: mov    rdi,rbx
    0x239e0f9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239e0fe: mov    rdi,rbx
    0x239e101: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239e106: mov    rdi,r14
    0x239e109: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239e10e: mov    rdi,r15
    0x239e111: pop    rbx
    0x239e112: pop    r14
    0x239e114: pop    r15
    0x239e116: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239e11b: mov    rbx,rax
    0x239e11e: lea    rdi,[r15+0x68]
    0x239e122: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239e127: mov    rdi,r14
    0x239e12a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239e12f: mov    rdi,r15
    0x239e132: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239e137: mov    rdi,rbx
    0x239e13a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239e140: push   rbx
    0x239e141: mov    rbx,rdi
    0x239e144: call   1ebbf50 <GameEffects::Collections::PlayerAlliances::~PlayerAlliances()@plt>
    0x239e149: mov    rdi,rbx
    0x239e14c: pop    rbx
    0x239e14d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239e0d0);
}

// Linux XP2 RVA 0x239e170
void PlayerAlliances::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x256b060
void PlayerAlliances::Construct() {
    /* XP2 assembly
    0x256b060: push   r15
    0x256b062: push   r14
    0x256b064: push   rbx
    0x256b065: mov    rbx,rdi
    0x256b068: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256b06d: mov    rax,QWORD PTR [rip+0x15b23ec]        # 3b1d460 <vtable for GameEffects::Collections::PlayerAlliances+0xec3e0>
    0x256b074: add    rax,0x10
    0x256b078: mov    QWORD PTR [rbx],rax
    0x256b07b: lea    r14,[rbx+0x58]
    0x256b07f: mov    rdi,r14
    0x256b082: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256b087: lea    rdi,[rbx+0x68]
    0x256b08b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256b090: pop    rbx
    0x256b091: pop    r14
    0x256b093: pop    r15
    0x256b095: ret
    0x256b096: mov    r15,rax
    0x256b099: mov    rdi,r14
    0x256b09c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256b0a1: jmp    256b0a6
    0x256b0a3: mov    r15,rax
    0x256b0a6: mov    rdi,rbx
    0x256b0a9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256b0ae: mov    rdi,r15
    0x256b0b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x256b060);
}

} // namespace GameEffects::Collections
