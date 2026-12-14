#include "c6/combat_collections.hpp"

namespace c6::modifiers::collections {
namespace {
const combat::ProposedCombat* info(const Object& object) {
    const auto* proposal = dynamic_cast<const combat::ProposalObject*>(object.get());
    return proposal ? &proposal->GetCombat() : nullptr;
}
}

// Linux XP2 RVA 0x23413b0
std::string_view PlayerCombat::GetTypeName() { return "COLLECTION_PLAYER_COMBAT"; }

// Linux XP2 RVA 0x23413d0
bool PlayerCombat::GetItems(Objects& out) {
    if (!proposals_) return true;
    const auto& objects = proposals_->GetCollection();
    out.reserve(objects.size());
    for (const auto& object : objects)
        if (object && ObjectRelevant(object)) out.push_back(object);
    return true;
}

// Linux XP2 RVA 0x2341490
bool PlayerCombat::ObjectRelevant(const Object& object) const {
    const auto* c = info(object);
    return c && c->HasPlayer(player_);
}

// Linux XP2 RVA 0x23414d0
bool PlayerCombat::OnInitialize() {
    Disconnect();
    proposals_ = nullptr;
    const auto player = data_.player_id(GetOwner());
    if (!player || *player == -1) return false;
    player_ = *player;
    proposals_ = &roster_.proposals;
    handles_[0] = proposals_->WhenPlayerCombatProposed(player_,
        // Linux XP2 RVA 0x23fb8d0
        [this](const Object& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x2341740
void PlayerCombat::OnCombatProposed(const Object& object) {
    AddItem(object);
}

// Linux XP2 RVA 0x23433c0
std::string_view UnitCombat::GetTypeName() { return "COLLECTION_UNIT_COMBAT"; }

// Linux XP2 RVA 0x23433e0
bool UnitCombat::GetItems(Objects& out) {
    if (!proposals_) return true;
    const auto& objects = proposals_->GetCollection();
    out.reserve(objects.size());
    for (const auto& object : objects)
        if (object && ObjectRelevant(object)) out.push_back(object);
    return true;
}

// Linux XP2 RVA 0x2343490
bool UnitCombat::ObjectRelevant(const Object& object) const {
    const auto* c = info(object);
    return c && c->HasUnit(unit_);
}

// Linux XP2 RVA 0x23434f0
bool UnitCombat::OnInitialize() {
    Disconnect();
    proposals_ = nullptr;
    const auto* unit = roster_.unit(GetOwner());
    if (!unit) return false;
    unit_ = {unit->owner, unit->id};
    proposals_ = &roster_.proposals;
    handles_[0] = proposals_->WhenUnitCombatProposed(unit_,
        // Linux XP2 RVA 0x23fca90
        [this](const Object& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x2343790
void UnitCombat::OnCombatProposed(const Object& object) {
    AddItem(object);
}

// Linux XP2 RVA 0x23997a0
std::string_view AllianceCombats::GetTypeName() { return "COLLECTION_ALLIANCE_COMBATS"; }

// Linux XP2 RVA 0x23998c0
bool AllianceCombats::GetItems(Objects& out) {
    if (!proposals_) return true;
    const auto& objects = proposals_->GetCollection();
    for (const auto& object : objects)
        if (object && ObjectRelevant(object)) out.push_back(object);
    return true;
}

// Linux XP2 RVA 0x2399950
bool AllianceCombats::ObjectRelevant(const Object& object) const {
    const auto* c = info(object);
    return c && ((pair_.first != -1 && c->HasPlayer(pair_.first)) ||
                 (pair_.second != -1 && c->HasPlayer(pair_.second)));
}

// Linux XP2 RVA 0x23997c0
bool AllianceCombats::OnInitialize() {
    Disconnect();
    proposals_ = nullptr;
    const auto pair = groups_.alliance(GetOwner());
    if (!pair) return false;
    pair_ = *pair;
    proposals_ = &roster_.proposals;
    handles_[0] = proposals_->GetCombatProposedEvent().Subscribe(
        // Linux XP2 RVA 0x240b220
        [this](const Object& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x23999b0
void AllianceCombats::OnCombatProposed(const Object& object) {
    if (ObjectRelevant(object)) AddItem(object);
}

// Linux XP2 RVA 0x239c2d0
std::string_view EmergencyCombats::GetTypeName() { return "COLLECTION_EMERGENCY_COMBATS"; }

// Linux XP2 RVA 0x239c3d0
bool EmergencyCombats::GetItems(Objects& out) {
    if (!proposals_) return true;
    const auto& objects = proposals_->GetCollection();
    for (const auto& object : objects)
        if (object && ObjectRelevant(object)) out.push_back(object);
    return true;
}

// Linux XP2 RVA 0x239c460
bool EmergencyCombats::ObjectRelevant(const Object& object) const {
    const auto* event = EditEvent();
    if (!event) return false;
    const auto* c = info(object);
    if (!c) return false;
    return (c->attacker && event->ContainsPlayerID(c->attacker->owner)) ||
           (c->attacking_district_owner && event->ContainsPlayerID(*c->attacking_district_owner)) ||
           (c->defender && event->ContainsPlayerID(c->defender->owner)) ||
           (c->defending_district_owner && event->ContainsPlayerID(*c->defending_district_owner));
}

// Linux XP2 RVA 0x239c2f0
bool EmergencyCombats::OnInitialize() {
    Disconnect();
    proposals_ = nullptr;
    if (!groups_.emergency(GetOwner())) return false;
    proposals_ = &roster_.proposals;
    handles_[0] = proposals_->GetCombatProposedEvent().Subscribe(
        // Linux XP2 RVA 0x240c870
        [this](const Object& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x239c540
void EmergencyCombats::OnCombatProposed(const Object& object) {
    if (ObjectRelevant(object)) AddItem(object);
}

namespace {
template<class T>
CollectionFactory MakeFactory(CombatRoster& data, std::uint32_t type) {
    return {type, [&data](const Object& owner) -> std::shared_ptr<SimpleCollection> {
        auto collection = std::make_shared<T>(data);
        return collection->Initialize(owner) ? collection : nullptr;
    }};
}
}

std::optional<CollectionFactory> CombatRoster::Factory(std::uint32_t type, std::string_view name) {
    if (name == PlayerCombat::GetTypeName()) return MakeFactory<PlayerCombat>(*this, type);
    if (name == UnitCombat::GetTypeName()) return MakeFactory<UnitCombat>(*this, type);
    if (name == AllianceCombats::GetTypeName()) return MakeFactory<AllianceCombats>(*this, type);
    if (name == EmergencyCombats::GetTypeName()) return MakeFactory<EmergencyCombats>(*this, type);
    return {};
}

} // namespace c6::modifiers::collections

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceCombats
// XP2 pending 0x25626c0
c6::modifiers::collections::AllianceCombats::AllianceCombats() {
    /* XP2 assembly
    0x25626c0: push   r15
    0x25626c2: push   r14
    0x25626c4: push   rbx
    0x25626c5: mov    rbx,rdi
    0x25626c8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x25626cd: mov    rax,QWORD PTR [rip+0x15b32fc]        # 3b159d0 <vtable for GameEffects::Collections::AllianceCombats+0xe51c0>
    0x25626d4: add    rax,0x10
    0x25626d8: mov    QWORD PTR [rbx],rax
    0x25626db: lea    r14,[rbx+0x68]
    0x25626df: mov    rdi,r14
    0x25626e2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25626e7: lea    rdi,[rbx+0x78]
    0x25626eb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25626f0: pop    rbx
    0x25626f1: pop    r14
    0x25626f3: pop    r15
    0x25626f5: ret
    0x25626f6: mov    r15,rax
    0x25626f9: mov    rdi,r14
    0x25626fc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2562701: jmp    2562706
    0x2562703: mov    r15,rax
    0x2562706: mov    rdi,rbx
    0x2562709: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256270e: mov    rdi,r15
    0x2562711: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25626c0";
}
// XP2 pending 0x2399710
c6::modifiers::collections::AllianceCombats::~AllianceCombats() {
    /* XP2 assembly
    0x2399710: push   r15
    0x2399712: push   r14
    0x2399714: push   rbx
    0x2399715: mov    r15,rdi
    0x2399718: mov    rax,QWORD PTR [rip+0x177c2b1]        # 3b159d0 <vtable for GameEffects::Collections::AllianceCombats+0xe51c0>
    0x239971f: add    rax,0x10
    0x2399723: mov    QWORD PTR [r15],rax
    0x2399726: lea    r14,[r15+0x68]
    0x239972a: mov    rdi,r14
    0x239972d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2399732: lea    rbx,[r15+0x78]
    0x2399736: mov    rdi,rbx
    0x2399739: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239973e: mov    rdi,rbx
    0x2399741: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399746: mov    rdi,r14
    0x2399749: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239974e: mov    rdi,r15
    0x2399751: pop    rbx
    0x2399752: pop    r14
    0x2399754: pop    r15
    0x2399756: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239975b: mov    rbx,rax
    0x239975e: lea    rdi,[r15+0x78]
    0x2399762: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399767: mov    rdi,r14
    0x239976a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239976f: mov    rdi,r15
    0x2399772: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2399777: mov    rdi,rbx
    0x239977a: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2399710";
}
// XP2 pending 0x2399780
c6::modifiers::collections::AllianceCombats::~AllianceCombats() {
    /* XP2 assembly
    0x2399780: push   rbx
    0x2399781: mov    rbx,rdi
    0x2399784: call   1e5bed0 <GameEffects::Collections::AllianceCombats::~AllianceCombats()@plt>
    0x2399789: mov    rdi,rbx
    0x239978c: pop    rbx
    0x239978d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2399780";
}
// XP2 pending 0x23997b0
void c6::modifiers::collections::AllianceCombats::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23997b0: ret
    */
    throw "TODO: reconstruct 0x23997b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyCombats
// XP2 pending 0x25683d0
c6::modifiers::collections::EmergencyCombats::EmergencyCombats() {
    /* XP2 assembly
    0x25683d0: push   r15
    0x25683d2: push   r14
    0x25683d4: push   rbx
    0x25683d5: mov    rbx,rdi
    0x25683d8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x25683dd: mov    rax,QWORD PTR [rip+0x15a6074]        # 3b0e458 <vtable for GameEffects::Collections::EmergencyCombats+0xdd6a8>
    0x25683e4: add    rax,0x10
    0x25683e8: mov    QWORD PTR [rbx],rax
    0x25683eb: lea    r14,[rbx+0x60]
    0x25683ef: mov    rdi,r14
    0x25683f2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25683f7: lea    rdi,[rbx+0x70]
    0x25683fb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2568400: pop    rbx
    0x2568401: pop    r14
    0x2568403: pop    r15
    0x2568405: ret
    0x2568406: mov    r15,rax
    0x2568409: mov    rdi,r14
    0x256840c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2568411: jmp    2568416
    0x2568413: mov    r15,rax
    0x2568416: mov    rdi,rbx
    0x2568419: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256841e: mov    rdi,r15
    0x2568421: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25683d0";
}
// XP2 pending 0x239c240
c6::modifiers::collections::EmergencyCombats::~EmergencyCombats() {
    /* XP2 assembly
    0x239c240: push   r15
    0x239c242: push   r14
    0x239c244: push   rbx
    0x239c245: mov    r15,rdi
    0x239c248: mov    rax,QWORD PTR [rip+0x1772209]        # 3b0e458 <vtable for GameEffects::Collections::EmergencyCombats+0xdd6a8>
    0x239c24f: add    rax,0x10
    0x239c253: mov    QWORD PTR [r15],rax
    0x239c256: lea    r14,[r15+0x60]
    0x239c25a: mov    rdi,r14
    0x239c25d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239c262: lea    rbx,[r15+0x70]
    0x239c266: mov    rdi,rbx
    0x239c269: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239c26e: mov    rdi,rbx
    0x239c271: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c276: mov    rdi,r14
    0x239c279: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c27e: mov    rdi,r15
    0x239c281: pop    rbx
    0x239c282: pop    r14
    0x239c284: pop    r15
    0x239c286: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239c28b: mov    rbx,rax
    0x239c28e: lea    rdi,[r15+0x70]
    0x239c292: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c297: mov    rdi,r14
    0x239c29a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c29f: mov    rdi,r15
    0x239c2a2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239c2a7: mov    rdi,rbx
    0x239c2aa: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x239c240";
}
// XP2 pending 0x239c2b0
c6::modifiers::collections::EmergencyCombats::~EmergencyCombats() {
    /* XP2 assembly
    0x239c2b0: push   rbx
    0x239c2b1: mov    rbx,rdi
    0x239c2b4: call   1eb5350 <GameEffects::Collections::EmergencyCombats::~EmergencyCombats()@plt>
    0x239c2b9: mov    rdi,rbx
    0x239c2bc: pop    rbx
    0x239c2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x239c2b0";
}
// XP2 pending 0x239c2e0
void c6::modifiers::collections::EmergencyCombats::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239c2e0: ret
    */
    throw "TODO: reconstruct 0x239c2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerCombat
// XP2 pending 0x2462890
c6::modifiers::collections::PlayerCombat::PlayerCombat() {
    /* XP2 assembly
    0x2462890: push   r14
    0x2462892: push   rbx
    0x2462893: push   rax
    0x2462894: mov    rbx,rdi
    0x2462897: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x246289c: mov    rax,QWORD PTR [rip+0x16a9f0d]        # 3b0c7b0 <vtable for GameEffects::Collections::PlayerCombat+0xe3318>
    0x24628a3: add    rax,0x10
    0x24628a7: mov    QWORD PTR [rbx],rax
    0x24628aa: lea    rdi,[rbx+0x68]
    0x24628ae: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24628b3: add    rsp,0x8
    0x24628b7: pop    rbx
    0x24628b8: pop    r14
    0x24628ba: ret
    0x24628bb: mov    r14,rax
    0x24628be: mov    rdi,rbx
    0x24628c1: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x24628c6: mov    rdi,r14
    0x24628c9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2462890";
}
// XP2 pending 0x2341330
c6::modifiers::collections::PlayerCombat::~PlayerCombat() {
    /* XP2 assembly
    0x2341330: push   r15
    0x2341332: push   r14
    0x2341334: push   rbx
    0x2341335: mov    rbx,rdi
    0x2341338: mov    rax,QWORD PTR [rip+0x17cb471]        # 3b0c7b0 <vtable for GameEffects::Collections::PlayerCombat+0xe3318>
    0x234133f: add    rax,0x10
    0x2341343: mov    QWORD PTR [rbx],rax
    0x2341346: lea    r14,[rbx+0x68]
    0x234134a: mov    rdi,r14
    0x234134d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2341352: mov    rdi,r14
    0x2341355: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234135a: mov    rdi,rbx
    0x234135d: pop    rbx
    0x234135e: pop    r14
    0x2341360: pop    r15
    0x2341362: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2341367: mov    r15,rax
    0x234136a: mov    rdi,r14
    0x234136d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341372: mov    rdi,rbx
    0x2341375: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x234137a: mov    rdi,r15
    0x234137d: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2341330";
}
// XP2 pending 0x2341390
c6::modifiers::collections::PlayerCombat::~PlayerCombat() {
    /* XP2 assembly
    0x2341390: push   rbx
    0x2341391: mov    rbx,rdi
    0x2341394: call   1e54960 <GameEffects::Collections::PlayerCombat::~PlayerCombat()@plt>
    0x2341399: mov    rdi,rbx
    0x234139c: pop    rbx
    0x234139d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2341390";
}
// XP2 pending 0x23413c0
void c6::modifiers::collections::PlayerCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23413c0: ret
    */
    throw "TODO: reconstruct 0x23413c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::UnitCombat
// XP2 pending 0x2343340
c6::modifiers::collections::UnitCombat::~UnitCombat() {
    /* XP2 assembly
    0x2343340: push   r15
    0x2343342: push   r14
    0x2343344: push   rbx
    0x2343345: mov    rbx,rdi
    0x2343348: mov    rax,QWORD PTR [rip+0x17dea09]        # 3b21d58 <vtable for GameEffects::Collections::UnitCombat+0xf83b0>
    0x234334f: add    rax,0x10
    0x2343353: mov    QWORD PTR [rbx],rax
    0x2343356: lea    r14,[rbx+0x68]
    0x234335a: mov    rdi,r14
    0x234335d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2343362: mov    rdi,r14
    0x2343365: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234336a: mov    rdi,rbx
    0x234336d: pop    rbx
    0x234336e: pop    r14
    0x2343370: pop    r15
    0x2343372: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2343377: mov    r15,rax
    0x234337a: mov    rdi,r14
    0x234337d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2343382: mov    rdi,rbx
    0x2343385: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x234338a: mov    rdi,r15
    0x234338d: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2343340";
}
// XP2 pending 0x23433a0
c6::modifiers::collections::UnitCombat::~UnitCombat() {
    /* XP2 assembly
    0x23433a0: push   rbx
    0x23433a1: mov    rbx,rdi
    0x23433a4: call   1e7aef0 <GameEffects::Collections::UnitCombat::~UnitCombat()@plt>
    0x23433a9: mov    rdi,rbx
    0x23433ac: pop    rbx
    0x23433ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23433a0";
}
// XP2 pending 0x23433d0
void c6::modifiers::collections::UnitCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23433d0: ret
    */
    throw "TODO: reconstruct 0x23433d0";
}
#endif // XP2 scaffold
