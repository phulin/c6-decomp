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
    /* XP2 assembly
    0x2561dc0: push   r15
    0x2561dc2: push   r14
    0x2561dc4: push   rbx
    0x2561dc5: mov    rbx,rdi
    0x2561dc8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2561dcd: mov    rax,QWORD PTR [rip+0x15acb94]        # 3b0e968 <vtable for GameEffects::Collections::AllianceCities+0xde1e8>
    0x2561dd4: add    rax,0x10
    0x2561dd8: mov    QWORD PTR [rbx],rax
    0x2561ddb: lea    r14,[rbx+0x58]
    0x2561ddf: mov    rdi,r14
    0x2561de2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2561de7: lea    rdi,[rbx+0x68]
    0x2561deb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2561df0: pop    rbx
    0x2561df1: pop    r14
    0x2561df3: pop    r15
    0x2561df5: ret
    0x2561df6: mov    r15,rax
    0x2561df9: mov    rdi,r14
    0x2561dfc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2561e01: jmp    2561e06
    0x2561e03: mov    r15,rax
    0x2561e06: mov    rdi,rbx
    0x2561e09: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2561e0e: mov    rdi,r15
    0x2561e11: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2561dc0";
}
// XP2 pending 0x2399200
c6::modifiers::collections::AllianceCities::~AllianceCities() {
    /* XP2 assembly
    0x2399200: push   r15
    0x2399202: push   r14
    0x2399204: push   rbx
    0x2399205: mov    r15,rdi
    0x2399208: mov    rax,QWORD PTR [rip+0x1775759]        # 3b0e968 <vtable for GameEffects::Collections::AllianceCities+0xde1e8>
    0x239920f: add    rax,0x10
    0x2399213: mov    QWORD PTR [r15],rax
    0x2399216: lea    r14,[r15+0x58]
    0x239921a: mov    rdi,r14
    0x239921d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2399222: lea    rbx,[r15+0x68]
    0x2399226: mov    rdi,rbx
    0x2399229: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239922e: mov    rdi,rbx
    0x2399231: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399236: mov    rdi,r14
    0x2399239: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239923e: mov    rdi,r15
    0x2399241: pop    rbx
    0x2399242: pop    r14
    0x2399244: pop    r15
    0x2399246: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239924b: mov    rbx,rax
    0x239924e: lea    rdi,[r15+0x68]
    0x2399252: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399257: mov    rdi,r14
    0x239925a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239925f: mov    rdi,r15
    0x2399262: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2399267: mov    rdi,rbx
    0x239926a: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2399200";
}
// XP2 pending 0x2399270
c6::modifiers::collections::AllianceCities::~AllianceCities() {
    /* XP2 assembly
    0x2399270: push   rbx
    0x2399271: mov    rbx,rdi
    0x2399274: call   1eb0c50 <GameEffects::Collections::AllianceCities::~AllianceCities()@plt>
    0x2399279: mov    rdi,rbx
    0x239927c: pop    rbx
    0x239927d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2399270";
}
// XP2 pending 0x23992a0
void c6::modifiers::collections::AllianceCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23992a0: ret
    */
    throw "TODO: reconstruct 0x23992a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceDistricts
// XP2 pending 0x2563120
c6::modifiers::collections::AllianceDistricts::AllianceDistricts() {
    /* XP2 assembly
    0x2563120: push   r15
    0x2563122: push   r14
    0x2563124: push   rbx
    0x2563125: mov    rbx,rdi
    0x2563128: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256312d: mov    rax,QWORD PTR [rip+0x15b3c44]        # 3b16d78 <vtable for GameEffects::Collections::AllianceDistricts+0xe64d8>
    0x2563134: add    rax,0x10
    0x2563138: mov    QWORD PTR [rbx],rax
    0x256313b: lea    r14,[rbx+0x58]
    0x256313f: mov    rdi,r14
    0x2563142: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2563147: lea    rdi,[rbx+0x68]
    0x256314b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2563150: pop    rbx
    0x2563151: pop    r14
    0x2563153: pop    r15
    0x2563155: ret
    0x2563156: mov    r15,rax
    0x2563159: mov    rdi,r14
    0x256315c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2563161: jmp    2563166
    0x2563163: mov    r15,rax
    0x2563166: mov    rdi,rbx
    0x2563169: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256316e: mov    rdi,r15
    0x2563171: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2563120";
}
// XP2 pending 0x2399a20
c6::modifiers::collections::AllianceDistricts::~AllianceDistricts() {
    /* XP2 assembly
    0x2399a20: push   r15
    0x2399a22: push   r14
    0x2399a24: push   rbx
    0x2399a25: mov    r15,rdi
    0x2399a28: mov    rax,QWORD PTR [rip+0x177d349]        # 3b16d78 <vtable for GameEffects::Collections::AllianceDistricts+0xe64d8>
    0x2399a2f: add    rax,0x10
    0x2399a33: mov    QWORD PTR [r15],rax
    0x2399a36: lea    r14,[r15+0x58]
    0x2399a3a: mov    rdi,r14
    0x2399a3d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2399a42: lea    rbx,[r15+0x68]
    0x2399a46: mov    rdi,rbx
    0x2399a49: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2399a4e: mov    rdi,rbx
    0x2399a51: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399a56: mov    rdi,r14
    0x2399a59: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399a5e: mov    rdi,r15
    0x2399a61: pop    rbx
    0x2399a62: pop    r14
    0x2399a64: pop    r15
    0x2399a66: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2399a6b: mov    rbx,rax
    0x2399a6e: lea    rdi,[r15+0x68]
    0x2399a72: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399a77: mov    rdi,r14
    0x2399a7a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399a7f: mov    rdi,r15
    0x2399a82: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2399a87: mov    rdi,rbx
    0x2399a8a: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2399a20";
}
// XP2 pending 0x2399a90
c6::modifiers::collections::AllianceDistricts::~AllianceDistricts() {
    /* XP2 assembly
    0x2399a90: push   rbx
    0x2399a91: mov    rbx,rdi
    0x2399a94: call   1f9da90 <GameEffects::Collections::AllianceDistricts::~AllianceDistricts()@plt>
    0x2399a99: mov    rdi,rbx
    0x2399a9c: pop    rbx
    0x2399a9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2399a90";
}
// XP2 pending 0x2399ac0
void c6::modifiers::collections::AllianceDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2399ac0: ret
    */
    throw "TODO: reconstruct 0x2399ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AlliancePlayers
// XP2 pending 0x25639f0
c6::modifiers::collections::AlliancePlayers::AlliancePlayers() {
    /* XP2 assembly
    0x25639f0: push   r15
    0x25639f2: push   r14
    0x25639f4: push   rbx
    0x25639f5: mov    rbx,rdi
    0x25639f8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x25639fd: mov    rax,QWORD PTR [rip+0x15b4e84]        # 3b18888 <vtable for GameEffects::Collections::AlliancePlayers+0xe7f58>
    0x2563a04: add    rax,0x10
    0x2563a08: mov    QWORD PTR [rbx],rax
    0x2563a0b: lea    r14,[rbx+0x58]
    0x2563a0f: mov    rdi,r14
    0x2563a12: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2563a17: lea    rdi,[rbx+0x68]
    0x2563a1b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2563a20: pop    rbx
    0x2563a21: pop    r14
    0x2563a23: pop    r15
    0x2563a25: ret
    0x2563a26: mov    r15,rax
    0x2563a29: mov    rdi,r14
    0x2563a2c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2563a31: jmp    2563a36
    0x2563a33: mov    r15,rax
    0x2563a36: mov    rdi,rbx
    0x2563a39: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2563a3e: mov    rdi,r15
    0x2563a41: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25639f0";
}
// XP2 pending 0x2399eb0
c6::modifiers::collections::AlliancePlayers::~AlliancePlayers() {
    /* XP2 assembly
    0x2399eb0: push   r15
    0x2399eb2: push   r14
    0x2399eb4: push   rbx
    0x2399eb5: mov    r15,rdi
    0x2399eb8: mov    rax,QWORD PTR [rip+0x177e9c9]        # 3b18888 <vtable for GameEffects::Collections::AlliancePlayers+0xe7f58>
    0x2399ebf: add    rax,0x10
    0x2399ec3: mov    QWORD PTR [r15],rax
    0x2399ec6: lea    r14,[r15+0x68]
    0x2399eca: mov    rdi,r14
    0x2399ecd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2399ed2: lea    rbx,[r15+0x58]
    0x2399ed6: mov    rdi,rbx
    0x2399ed9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2399ede: mov    rdi,r14
    0x2399ee1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399ee6: mov    rdi,rbx
    0x2399ee9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399eee: mov    rdi,r15
    0x2399ef1: pop    rbx
    0x2399ef2: pop    r14
    0x2399ef4: pop    r15
    0x2399ef6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2399efb: mov    rbx,rax
    0x2399efe: mov    rdi,r14
    0x2399f01: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399f06: lea    rdi,[r15+0x58]
    0x2399f0a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399f0f: mov    rdi,r15
    0x2399f12: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2399f17: mov    rdi,rbx
    0x2399f1a: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2399eb0";
}
// XP2 pending 0x2399f20
c6::modifiers::collections::AlliancePlayers::~AlliancePlayers() {
    /* XP2 assembly
    0x2399f20: push   rbx
    0x2399f21: mov    rbx,rdi
    0x2399f24: call   1f5fe80 <GameEffects::Collections::AlliancePlayers::~AlliancePlayers()@plt>
    0x2399f29: mov    rdi,rbx
    0x2399f2c: pop    rbx
    0x2399f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2399f20";
}
// XP2 pending 0x2399f50
void c6::modifiers::collections::AlliancePlayers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2399f50: ret
    */
    throw "TODO: reconstruct 0x2399f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceTrainedUnits
// XP2 pending 0x2564e20
c6::modifiers::collections::AllianceTrainedUnits::AllianceTrainedUnits() {
    /* XP2 assembly
    0x2564e20: push   r14
    0x2564e22: push   rbx
    0x2564e23: push   rax
    0x2564e24: mov    rbx,rdi
    0x2564e27: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2564e2c: mov    rax,QWORD PTR [rip+0x15b2c25]        # 3b17a58 <vtable for GameEffects::Collections::AllianceTrainedUnits+0xe7008>
    0x2564e33: add    rax,0x10
    0x2564e37: mov    QWORD PTR [rbx],rax
    0x2564e3a: mov    QWORD PTR [rbx+0x58],0x0
    0x2564e42: mov    DWORD PTR [rbx+0x60],0x0
    0x2564e49: lea    rdi,[rbx+0x68]
    0x2564e4d: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2564e52: add    rsp,0x8
    0x2564e56: pop    rbx
    0x2564e57: pop    r14
    0x2564e59: ret
    0x2564e5a: mov    r14,rax
    0x2564e5d: mov    rdi,rbx
    0x2564e60: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2564e65: mov    rdi,r14
    0x2564e68: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2564e20";
}
// XP2 pending 0x239abd0
c6::modifiers::collections::AllianceTrainedUnits::~AllianceTrainedUnits() {
    /* XP2 assembly
    0x239abd0: push   r15
    0x239abd2: push   r14
    0x239abd4: push   rbx
    0x239abd5: mov    rbx,rdi
    0x239abd8: mov    rax,QWORD PTR [rip+0x177ce79]        # 3b17a58 <vtable for GameEffects::Collections::AllianceTrainedUnits+0xe7008>
    0x239abdf: add    rax,0x10
    0x239abe3: mov    QWORD PTR [rbx],rax
    0x239abe6: lea    r14,[rbx+0x68]
    0x239abea: mov    rdi,r14
    0x239abed: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239abf2: mov    rdi,r14
    0x239abf5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239abfa: mov    rdi,rbx
    0x239abfd: pop    rbx
    0x239abfe: pop    r14
    0x239ac00: pop    r15
    0x239ac02: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239ac07: mov    r15,rax
    0x239ac0a: mov    rdi,r14
    0x239ac0d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ac12: mov    rdi,rbx
    0x239ac15: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239ac1a: mov    rdi,r15
    0x239ac1d: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x239abd0";
}
// XP2 pending 0x239ac30
c6::modifiers::collections::AllianceTrainedUnits::~AllianceTrainedUnits() {
    /* XP2 assembly
    0x239ac30: push   rbx
    0x239ac31: mov    rbx,rdi
    0x239ac34: call   1e8e250 <GameEffects::Collections::AllianceTrainedUnits::~AllianceTrainedUnits()@plt>
    0x239ac39: mov    rdi,rbx
    0x239ac3c: pop    rbx
    0x239ac3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x239ac30";
}
// XP2 pending 0x239ac60
void c6::modifiers::collections::AllianceTrainedUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239ac60: ret
    */
    throw "TODO: reconstruct 0x239ac60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceUnits
// XP2 pending 0x25657c0
c6::modifiers::collections::AllianceUnits::AllianceUnits() {
    /* XP2 assembly
    0x25657c0: push   r15
    0x25657c2: push   r14
    0x25657c4: push   rbx
    0x25657c5: mov    rbx,rdi
    0x25657c8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x25657cd: mov    rax,QWORD PTR [rip+0x15a1dac]        # 3b07580 <vtable for GameEffects::Collections::AllianceUnits+0xd6aa0>
    0x25657d4: add    rax,0x10
    0x25657d8: mov    QWORD PTR [rbx],rax
    0x25657db: lea    r14,[rbx+0x58]
    0x25657df: mov    rdi,r14
    0x25657e2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25657e7: lea    rdi,[rbx+0x68]
    0x25657eb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25657f0: pop    rbx
    0x25657f1: pop    r14
    0x25657f3: pop    r15
    0x25657f5: ret
    0x25657f6: mov    r15,rax
    0x25657f9: mov    rdi,r14
    0x25657fc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2565801: jmp    2565806
    0x2565803: mov    r15,rax
    0x2565806: mov    rdi,rbx
    0x2565809: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256580e: mov    rdi,r15
    0x2565811: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25657c0";
}
// XP2 pending 0x239ade0
c6::modifiers::collections::AllianceUnits::~AllianceUnits() {
    /* XP2 assembly
    0x239ade0: push   r15
    0x239ade2: push   r14
    0x239ade4: push   rbx
    0x239ade5: mov    r15,rdi
    0x239ade8: mov    rax,QWORD PTR [rip+0x176c791]        # 3b07580 <vtable for GameEffects::Collections::AllianceUnits+0xd6aa0>
    0x239adef: add    rax,0x10
    0x239adf3: mov    QWORD PTR [r15],rax
    0x239adf6: lea    r14,[r15+0x58]
    0x239adfa: mov    rdi,r14
    0x239adfd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239ae02: lea    rbx,[r15+0x68]
    0x239ae06: mov    rdi,rbx
    0x239ae09: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239ae0e: mov    rdi,rbx
    0x239ae11: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ae16: mov    rdi,r14
    0x239ae19: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ae1e: mov    rdi,r15
    0x239ae21: pop    rbx
    0x239ae22: pop    r14
    0x239ae24: pop    r15
    0x239ae26: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239ae2b: mov    rbx,rax
    0x239ae2e: lea    rdi,[r15+0x68]
    0x239ae32: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ae37: mov    rdi,r14
    0x239ae3a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ae3f: mov    rdi,r15
    0x239ae42: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239ae47: mov    rdi,rbx
    0x239ae4a: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x239ade0";
}
// XP2 pending 0x239ae50
c6::modifiers::collections::AllianceUnits::~AllianceUnits() {
    /* XP2 assembly
    0x239ae50: push   rbx
    0x239ae51: mov    rbx,rdi
    0x239ae54: call   1ea6f60 <GameEffects::Collections::AllianceUnits::~AllianceUnits()@plt>
    0x239ae59: mov    rdi,rbx
    0x239ae5c: pop    rbx
    0x239ae5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x239ae50";
}
// XP2 pending 0x239ae80
void c6::modifiers::collections::AllianceUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239ae80: ret
    */
    throw "TODO: reconstruct 0x239ae80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyCapitalCities
// XP2 pending 0x2567210
c6::modifiers::collections::EmergencyCapitalCities::EmergencyCapitalCities() {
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
    throw "TODO: reconstruct 0x2567210";
}
// XP2 pending 0x239b930
void c6::modifiers::collections::EmergencyCapitalCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239b930: ret
    */
    throw "TODO: reconstruct 0x239b930";
}
// XP2 pending 0x239b890
c6::modifiers::collections::EmergencyCapitalCities::~EmergencyCapitalCities() {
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
    throw "TODO: reconstruct 0x239b890";
}
// XP2 pending 0x239b900
c6::modifiers::collections::EmergencyCapitalCities::~EmergencyCapitalCities() {
    /* XP2 assembly
    0x239b900: push   rbx
    0x239b901: mov    rbx,rdi
    0x239b904: call   1e04250 <GameEffects::Collections::EmergencyCapitalCities::~EmergencyCapitalCities()@plt>
    0x239b909: mov    rdi,rbx
    0x239b90c: pop    rbx
    0x239b90d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x239b900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyCities
// XP2 pending 0x2567b00
c6::modifiers::collections::EmergencyCities::EmergencyCities() {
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
    throw "TODO: reconstruct 0x2567b00";
}
// XP2 pending 0x239bc40
c6::modifiers::collections::EmergencyCities::~EmergencyCities() {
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
    throw "TODO: reconstruct 0x239bc40";
}
// XP2 pending 0x239bcb0
c6::modifiers::collections::EmergencyCities::~EmergencyCities() {
    /* XP2 assembly
    0x239bcb0: push   rbx
    0x239bcb1: mov    rbx,rdi
    0x239bcb4: call   1ed3b70 <GameEffects::Collections::EmergencyCities::~EmergencyCities()@plt>
    0x239bcb9: mov    rdi,rbx
    0x239bcbc: pop    rbx
    0x239bcbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x239bcb0";
}
// XP2 pending 0x239bce0
void c6::modifiers::collections::EmergencyCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239bce0: ret
    */
    throw "TODO: reconstruct 0x239bce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyDistricts
// XP2 pending 0x2568ca0
c6::modifiers::collections::EmergencyDistricts::EmergencyDistricts() {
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
    throw "TODO: reconstruct 0x2568ca0";
}
// XP2 pending 0x239c5b0
c6::modifiers::collections::EmergencyDistricts::~EmergencyDistricts() {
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
    throw "TODO: reconstruct 0x239c5b0";
}
// XP2 pending 0x239c620
c6::modifiers::collections::EmergencyDistricts::~EmergencyDistricts() {
    /* XP2 assembly
    0x239c620: push   rbx
    0x239c621: mov    rbx,rdi
    0x239c624: call   1e3d050 <GameEffects::Collections::EmergencyDistricts::~EmergencyDistricts()@plt>
    0x239c629: mov    rdi,rbx
    0x239c62c: pop    rbx
    0x239c62d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x239c620";
}
// XP2 pending 0x239c650
void c6::modifiers::collections::EmergencyDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239c650: ret
    */
    throw "TODO: reconstruct 0x239c650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyPlayers
// XP2 pending 0x2569570
c6::modifiers::collections::EmergencyPlayers::EmergencyPlayers() {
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
    throw "TODO: reconstruct 0x2569570";
}
// XP2 pending 0x239cbc0
c6::modifiers::collections::EmergencyPlayers::~EmergencyPlayers() {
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
    throw "TODO: reconstruct 0x239cbc0";
}
// XP2 pending 0x239cc30
c6::modifiers::collections::EmergencyPlayers::~EmergencyPlayers() {
    /* XP2 assembly
    0x239cc30: push   rbx
    0x239cc31: mov    rbx,rdi
    0x239cc34: call   1f36b40 <GameEffects::Collections::EmergencyPlayers::~EmergencyPlayers()@plt>
    0x239cc39: mov    rdi,rbx
    0x239cc3c: pop    rbx
    0x239cc3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x239cc30";
}
// XP2 pending 0x239cc60
void c6::modifiers::collections::EmergencyPlayers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239cc60: ret
    */
    throw "TODO: reconstruct 0x239cc60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyUnits
// XP2 pending 0x256a790
c6::modifiers::collections::EmergencyUnits::EmergencyUnits() {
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
    throw "TODO: reconstruct 0x256a790";
}
// XP2 pending 0x239da40
c6::modifiers::collections::EmergencyUnits::~EmergencyUnits() {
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
    throw "TODO: reconstruct 0x239da40";
}
// XP2 pending 0x239dab0
c6::modifiers::collections::EmergencyUnits::~EmergencyUnits() {
    /* XP2 assembly
    0x239dab0: push   rbx
    0x239dab1: mov    rbx,rdi
    0x239dab4: call   1eccb80 <GameEffects::Collections::EmergencyUnits::~EmergencyUnits()@plt>
    0x239dab9: mov    rdi,rbx
    0x239dabc: pop    rbx
    0x239dabd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x239dab0";
}
// XP2 pending 0x239dae0
void c6::modifiers::collections::EmergencyUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239dae0: ret
    */
    throw "TODO: reconstruct 0x239dae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerAlliances
// XP2 pending 0x256b060
c6::modifiers::collections::PlayerAlliances::PlayerAlliances() {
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
    throw "TODO: reconstruct 0x256b060";
}
// XP2 pending 0x239e0d0
c6::modifiers::collections::PlayerAlliances::~PlayerAlliances() {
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
    throw "TODO: reconstruct 0x239e0d0";
}
// XP2 pending 0x239e140
c6::modifiers::collections::PlayerAlliances::~PlayerAlliances() {
    /* XP2 assembly
    0x239e140: push   rbx
    0x239e141: mov    rbx,rdi
    0x239e144: call   1ebbf50 <GameEffects::Collections::PlayerAlliances::~PlayerAlliances()@plt>
    0x239e149: mov    rdi,rbx
    0x239e14c: pop    rbx
    0x239e14d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x239e140";
}
// XP2 pending 0x239e170
void c6::modifiers::collections::PlayerAlliances::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239e170: ret
    */
    throw "TODO: reconstruct 0x239e170";
}
#endif // XP2 scaffold
