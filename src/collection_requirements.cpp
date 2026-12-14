#include "c6/collection_requirements.hpp"

#include "c6/player_effects.hpp"
#include "c6/starting_grants.hpp"

#include <bit>

namespace c6::requirements {

// Linux XP2 RVA 0x2338cc0
bool AlwaysMetRequirement::OnInitialize(const Parameters&) {
    SetState(AlwaysMet);
    return true;
}

// Linux XP2 RVA 0x233aa90
bool NeverMetRequirement::OnInitialize(const Parameters&) {
    SetState(NeverMet);
    return true;
}

CollectionRequirement::~CollectionRequirement() { Disconnect(); }

void CollectionRequirement::Disconnect() {
    if (changed_) changed_();
    if (membership_) membership_();
    for (auto& entry : items_) if (entry.disconnect) entry.disconnect();
    items_.clear();
    collection_.reset();
}

// Linux XP2 RVA 0x2338e40
const std::vector<CollectionRequirement::Item>& CollectionRequirement::GetRequirements() const {
    return items_;
}

// Linux XP2 RVA 0x2339550
std::vector<std::shared_ptr<RequirementSet>> CollectionRequirement::GetInnerRequirementSets() const {
    std::vector<std::shared_ptr<RequirementSet>> sets;
    sets.reserve(items_.size());
    for (const auto& item : items_) if (item.set) sets.push_back(item.set);
    return sets;
}

// Linux XP2 RVA 0x2339660
bool CollectionRequirement::References(const Object& object) const {
    if (SimpleRequirement::References(object)) return true;
    if (!object) return false;
    for (const auto& item : items_) {
        if (item.object && item.object->GetInstanceId() == object->instance_id) return true;
        if (item.set && item.set->References(object)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x23397d0
bool CollectionRequirement::CollectionRequirement_OnInitialize(const Parameters&) { return true; }

// Linux XP2 RVA 0x23397e0
bool CollectionRequirement::OnInitialize(const Parameters& params) {
    Disconnect();
    args_ = rules_.arguments ? rules_.arguments(params) : CollectionArguments{};
    const auto type = initialization::MakeHash(args_.collection_type.c_str());
    const auto factory = std::ranges::find_if(rules_.factories,
        // Linux XP2 RVA 0x23f99b0
        [type](const modifiers::CollectionFactory& f) { return f.type == type; });
    if (factory == rules_.factories.end() || !factory->create || !rules_.object) return false;
    subject_ = rules_.object(GetSubject());
    collection_ = factory->create(subject_);
    if (!collection_) return false;
    changed_ = collection_->GetOnChanged().Subscribe(
        // Linux XP2 RVA 0x23f9aa0
        [this] { OnCollectionUpdated(); });
    membership_ = collection_->GetOnItemsAddedOrRemoved().Subscribe(
        // Linux XP2 RVA 0x23f9b80
        [this](const modifiers::Object&, bool) { OnCollectionUpdated(); });
    UpdateRequirements();
    return CollectionRequirement_OnInitialize(params);
}

// Linux XP2 RVA 0x2339bc0
void CollectionRequirement::UpdateRequirements() {
    modifiers::Objects pending;
    if (!collection_ || !collection_->Items(pending)) return;

    // Retain in old order. Each surviving binding consumes just one occurrence.
    for (auto& entry : items_) {
        const auto it = std::ranges::find(pending, entry.object);
        if (it != pending.end()) {
            pending.erase(it);
        } else {
            if (entry.disconnect) entry.disconnect();
            entry = {};
        }
    }
    std::erase_if(items_,
        // Linux XP2 RVA 0x23f9b90
        [](const Item& entry) { return !entry.object; });

    std::vector<Item> additions;
    additions.reserve(pending.size());
    const std::weak_ptr<SimpleRequirement> weak = weak_from_this();
    for (const auto& object : pending) {
        if (args_.requirement_set.empty()) {
            additions.push_back({object, {}, {}});
            continue;
        }
        auto set = rules_.system.GetRequirementSet(subject_, object, args_.requirement_set);
        if (!set) continue;
        auto handle = set->Subscribe(
            // Linux XP2 RVA 0x23f9cf0
            [weak](const RequirementSet*) {
                if (auto self = weak.lock())
                    static_cast<CollectionRequirement&>(*self).OnRequirementStateChanged();
            });
        additions.push_back({object, std::move(set), std::move(handle)});
    }
    items_.insert(items_.end(), std::make_move_iterator(additions.begin()), std::make_move_iterator(additions.end()));
}

// Linux XP2 RVA 0x233a270
void CollectionRequirement::OnCollectionUpdated() {
    UpdateRequirements();
    Invalidate();
}

// Linux XP2 RVA 0x233a2a0
void CollectionRequirement::OnRequirementStateChanged() { Invalidate(); }

// Linux XP2 RVA 0x2338e50
bool CollectionAllMet::CollectionRequirement_OnInitialize(const Parameters&) {
    minimum_ = static_cast<std::uint32_t>(player_effects::AsInt(args_.minimum_count_q8));
    return true;
}

// Linux XP2 RVA 0x2338ee0
State CollectionAllMet::Test() {
    std::uint32_t count = 0;
    for (const auto& item : GetRequirements()) {
        if (!item.set) continue;
        const auto state = item.set->GetState();
        if (state == NotMet || state == NeverMet) return NotMet;
        ++count;
    }
    return count >= minimum_ ? Met : NotMet;
}

namespace {
void Add(std::int32_t& out, std::int32_t value) {
    out = std::bit_cast<std::int32_t>(std::uint32_t(out) + std::uint32_t(value));
}
}

// Linux XP2 RVA 0x2338d20
bool CollectionAllMet::GetProgress(Int& current, Int& total) const {
    const auto& items = GetRequirements();
    if (items.empty()) {
        current = total = 1;
        return true;
    }
    // Nonempty collections accumulate into the incoming total.
    current = 0;
    for (const auto& item : items) {
        auto set = item.set;
        if (!set) continue;
        Int value = 0, maximum = 0;
        if (set->GetProgress(value, maximum)) {
            Add(current, value);
            Add(total, maximum);
        } else {
            Add(total, 1);
            if (set->IsMet()) Add(current, 1);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23390c0
State CollectionAnyMet::Test() {
    for (const auto& item : GetRequirements()) if (!item.set || item.set->IsMet()) return Met;
    return NotMet;
}

// Linux XP2 RVA 0x2338f70
bool CollectionAnyMet::GetProgress(Int& current, Int& total) const {
    const auto& items = GetRequirements();
    if (items.empty()) {
        current = total = 1;
        return true;
    }
    current = total = 0;
    double best = -1.0;
    for (const auto& item : items) {
        auto set = item.set;
        if (!set) continue;
        Int value = 0, maximum = 0;
        if (!set->GetProgress(value, maximum)) {
            maximum = 1;
            if (set->IsMet()) value = 1;
        }
        if (maximum <= 0) continue;
        const double ratio = double(value) / maximum;
        if (ratio > best) {
            current = value;
            total = maximum;
            best = ratio;
        }
    }
    return true;
}

std::int32_t CollectionRequirement::CountMet() const {
    Int count = 0;
    for (const auto& item : GetRequirements()) {
        auto set = item.set;
        if (!set || set->IsMet()) Add(count, 1);
    }
    return count;
}

// Linux XP2 RVA 0x2339130
bool CollectionCountAtLeast::CollectionRequirement_OnInitialize(const Parameters&) {
    count_ = player_effects::AsInt(args_.count_q8);
    return true;
}

// Linux XP2 RVA 0x23391c0
State CollectionCountAtLeast::Test() { return CountMet() >= count_ ? Met : NotMet; }

// Linux XP2 RVA 0x2339290
bool CollectionCountEquals::CollectionRequirement_OnInitialize(const Parameters&) {
    count_ = player_effects::AsInt(args_.count_q8);
    return true;
}

// Linux XP2 RVA 0x2339320
State CollectionCountEquals::Test() { return CountMet() == count_ ? Met : NotMet; }

// Linux XP2 RVA 0x23393d0
bool CollectionCountEquals::GetProgress(Int&, Int&) const { return false; }

// Linux XP2 RVA 0x2339400
bool CollectionCountGreaterThan::CollectionRequirement_OnInitialize(const Parameters&) {
    count_ = player_effects::AsInt(args_.count_q8);
    return true;
}

// Linux XP2 RVA 0x2339490
State CollectionCountGreaterThan::Test() { return CountMet() > count_ ? Met : NotMet; }

// Linux XP2 RVA 0x2338c90
std::string_view AlwaysMetRequirement::GetTypeName() { return "REQUIREMENT_ALWAYS_MET"; }

// Linux XP2 RVA 0x233aa60
std::string_view NeverMetRequirement::GetTypeName() { return "REQUIREMENT_NEVER_MET"; }

// Linux XP2 RVA 0x2338d00
std::string_view CollectionAllMet::GetTypeName() { return "REQUIREMENT_COLLECTION_ALL_MET"; }

// Linux XP2 RVA 0x2338f50
std::string_view CollectionAnyMet::GetTypeName() { return "REQUIREMENT_COLLECTION_ANY_MET"; }

// Linux XP2 RVA 0x2339110
std::string_view CollectionCountAtLeast::GetTypeName() { return "REQUIREMENT_COLLECTION_COUNT_ATLEAST"; }

// Linux XP2 RVA 0x2339270
std::string_view CollectionCountEquals::GetTypeName() { return "REQUIREMENT_COLLECTION_COUNT_EQUALS"; }

// Linux XP2 RVA 0x23393e0
std::string_view CollectionCountGreaterThan::GetTypeName() { return "REQUIREMENT_COLLECTION_COUNT_GREATERTHAN"; }

// Linux XP2 RVA 0x23911d0
std::string_view RequirementSetIsMet::GetTypeName() { return "REQUIREMENT_REQUIREMENTSET_IS_MET"; }

RequirementSetIsMet::~RequirementSetIsMet() {
    if (disconnect_) disconnect_();
}

// Linux XP2 RVA 0x23911f0
bool RequirementSetIsMet::OnInitialize(const Parameters& p) {
    if (disconnect_) disconnect_();
    const auto args = rules_.arguments ? rules_.arguments(p) : CollectionArguments{};
    set_ = rules_.object ? rules_.system.GetRequirementSet(
        rules_.object(GetContext()), rules_.object(GetSubject()), args.requirement_set) : nullptr;
    if (!set_) return false;
    disconnect_ = set_->GetOnStateChanged().Subscribe(
        // Linux XP2 RVA 0x2407c80
        [this](const SimpleRequirementSet*, State, State next) {
            if (next == MetOnce || next != GetState()) Invalidate();
        });
    return true;
}

// Linux XP2 RVA 0x2391450
State RequirementSetIsMet::Test() {
    return set_ ? static_cast<State>(set_->GetState()) : NeverMet;
}

// Linux XP2 RVA 0x2391470
bool RequirementSetIsMet::References(const Object& object) const {
    return SimpleRequirement::References(object) || (set_ && set_->References(object));
}

bool CollectionRules::Register(std::uint32_t type, std::string_view name) {
    modifiers::RequirementSystem::Factory factory;
    if (name == AlwaysMetRequirement::GetTypeName())
        factory.create = [] { return std::make_shared<AlwaysMetRequirement>(); };
    else if (name == NeverMetRequirement::GetTypeName())
        factory.create = [] { return std::make_shared<NeverMetRequirement>(); };
    else if (name == RequirementSetIsMet::GetTypeName())
        factory.create = [this] { return std::make_shared<RequirementSetIsMet>(*this); };
    else if (name == CollectionAllMet::GetTypeName())
        factory.create = [this] { return std::make_shared<CollectionAllMet>(*this); };
    else if (name == CollectionAnyMet::GetTypeName())
        factory.create = [this] { return std::make_shared<CollectionAnyMet>(*this); };
    else if (name == CollectionCountAtLeast::GetTypeName())
        factory.create = [this] { return std::make_shared<CollectionCountAtLeast>(*this); };
    else if (name == CollectionCountEquals::GetTypeName())
        factory.create = [this] { return std::make_shared<CollectionCountEquals>(*this); };
    else if (name == CollectionCountGreaterThan::GetTypeName())
        factory.create = [this] { return std::make_shared<CollectionCountGreaterThan>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::AlwaysMet
// XP2 pending 0x2430ae0
c6::requirements::AlwaysMetRequirement::~AlwaysMetRequirement() {
    /* XP2 assembly
    0x2430ae0: push   rbx
    0x2430ae1: mov    rbx,rdi
    0x2430ae4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2430ae9: mov    rdi,rbx
    0x2430aec: pop    rbx
    0x2430aed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430ae0";
}
// XP2 pending 0x2450830
c6::requirements::AlwaysMetRequirement::AlwaysMetRequirement() {
    /* XP2 assembly
    0x2450830: push   rbx
    0x2450831: mov    rbx,rdi
    0x2450834: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2450839: mov    rax,QWORD PTR [rip+0x16bfd00]        # 3b10540 <vtable for GameEffects::Requirements::AlwaysMet+0xd7b48>
    0x2450840: add    rax,0x10
    0x2450844: mov    QWORD PTR [rbx],rax
    0x2450847: pop    rbx
    0x2450848: ret
    */
    throw "TODO: reconstruct 0x2450830";
}
// XP2 pending 0x2338ca0
void c6::requirements::AlwaysMetRequirement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2338ca0: push   rbx
    0x2338ca1: mov    rbx,rdi
    0x2338ca4: lea    rsi,[rip+0xb5d710]        # 2e963bb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc8b>
    0x2338cab: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x2338cb0: lea    rsi,[rip+0xb5d70f]        # 2e963c6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc96>
    0x2338cb7: mov    rdi,rbx
    0x2338cba: pop    rbx
    0x2338cbb: jmp    1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    */
    throw "TODO: reconstruct 0x2338ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionAllMet
// XP2 pending 0x2430b00
c6::requirements::CollectionAllMet::~CollectionAllMet() {
    /* XP2 assembly
    0x2430b00: push   rbx
    0x2430b01: mov    rbx,rdi
    0x2430b04: call   1e30e80 <GameEffects::Requirements::CollectionRequirement::~CollectionRequirement()@plt>
    0x2430b09: mov    rdi,rbx
    0x2430b0c: pop    rbx
    0x2430b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430b00";
}
// XP2 pending 0x2451030
c6::requirements::CollectionAllMet::CollectionAllMet() {
    /* XP2 assembly
    0x2451030: push   rbx
    0x2451031: mov    rbx,rdi
    0x2451034: call   1f67b60 <GameEffects::Requirements::CollectionRequirement::CollectionRequirement()@plt>
    0x2451039: mov    rax,QWORD PTR [rip+0x16c75e8]        # 3b18628 <vtable for GameEffects::Requirements::CollectionAllMet+0xdfb30>
    0x2451040: add    rax,0x10
    0x2451044: mov    QWORD PTR [rbx],rax
    0x2451047: pop    rbx
    0x2451048: ret
    */
    throw "TODO: reconstruct 0x2451030";
}
// XP2 pending 0x2338d10
void c6::requirements::CollectionAllMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2338d10: ret
    */
    throw "TODO: reconstruct 0x2338d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionAnyMet
// XP2 pending 0x2430b20
c6::requirements::CollectionAnyMet::~CollectionAnyMet() {
    /* XP2 assembly
    0x2430b20: push   rbx
    0x2430b21: mov    rbx,rdi
    0x2430b24: call   1e30e80 <GameEffects::Requirements::CollectionRequirement::~CollectionRequirement()@plt>
    0x2430b29: mov    rdi,rbx
    0x2430b2c: pop    rbx
    0x2430b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430b20";
}
// XP2 pending 0x24518d0
c6::requirements::CollectionAnyMet::CollectionAnyMet() {
    /* XP2 assembly
    0x24518d0: push   rbx
    0x24518d1: mov    rbx,rdi
    0x24518d4: call   1f67b60 <GameEffects::Requirements::CollectionRequirement::CollectionRequirement()@plt>
    0x24518d9: mov    rax,QWORD PTR [rip+0x16be5c8]        # 3b0fea8 <vtable for GameEffects::Requirements::CollectionAnyMet+0xd7280>
    0x24518e0: add    rax,0x10
    0x24518e4: mov    QWORD PTR [rbx],rax
    0x24518e7: pop    rbx
    0x24518e8: ret
    */
    throw "TODO: reconstruct 0x24518d0";
}
// XP2 pending 0x2338f60
void c6::requirements::CollectionAnyMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2338f60: ret
    */
    throw "TODO: reconstruct 0x2338f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionCountAtLeast
// XP2 pending 0x2430b40
c6::requirements::CollectionCountAtLeast::~CollectionCountAtLeast() {
    /* XP2 assembly
    0x2430b40: push   rbx
    0x2430b41: mov    rbx,rdi
    0x2430b44: call   1e30e80 <GameEffects::Requirements::CollectionRequirement::~CollectionRequirement()@plt>
    0x2430b49: mov    rdi,rbx
    0x2430b4c: pop    rbx
    0x2430b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430b40";
}
// XP2 pending 0x24520d0
c6::requirements::CollectionCountAtLeast::CollectionCountAtLeast() {
    /* XP2 assembly
    0x24520d0: push   rbx
    0x24520d1: mov    rbx,rdi
    0x24520d4: call   1f67b60 <GameEffects::Requirements::CollectionRequirement::CollectionRequirement()@plt>
    0x24520d9: mov    rax,QWORD PTR [rip+0x16bd220]        # 3b0f300 <vtable for GameEffects::Requirements::CollectionCountAtLeast+0xd65e8>
    0x24520e0: add    rax,0x10
    0x24520e4: mov    QWORD PTR [rbx],rax
    0x24520e7: pop    rbx
    0x24520e8: ret
    */
    throw "TODO: reconstruct 0x24520d0";
}
// XP2 pending 0x2339120
void c6::requirements::CollectionCountAtLeast::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2339120: ret
    */
    throw "TODO: reconstruct 0x2339120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionCountEquals
// XP2 pending 0x2430b60
c6::requirements::CollectionCountEquals::~CollectionCountEquals() {
    /* XP2 assembly
    0x2430b60: push   rbx
    0x2430b61: mov    rbx,rdi
    0x2430b64: call   1e30e80 <GameEffects::Requirements::CollectionRequirement::~CollectionRequirement()@plt>
    0x2430b69: mov    rdi,rbx
    0x2430b6c: pop    rbx
    0x2430b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430b60";
}
// XP2 pending 0x24528d0
c6::requirements::CollectionCountEquals::CollectionCountEquals() {
    /* XP2 assembly
    0x24528d0: push   rbx
    0x24528d1: mov    rbx,rdi
    0x24528d4: call   1f67b60 <GameEffects::Requirements::CollectionRequirement::CollectionRequirement()@plt>
    0x24528d9: mov    rax,QWORD PTR [rip+0x16b6988]        # 3b09268 <vtable for GameEffects::Requirements::CollectionCountEquals+0xd0460>
    0x24528e0: add    rax,0x10
    0x24528e4: mov    QWORD PTR [rbx],rax
    0x24528e7: pop    rbx
    0x24528e8: ret
    */
    throw "TODO: reconstruct 0x24528d0";
}
// XP2 pending 0x2339280
void c6::requirements::CollectionCountEquals::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2339280: ret
    */
    throw "TODO: reconstruct 0x2339280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionCountGreaterThan
// XP2 pending 0x2430b80
c6::requirements::CollectionCountGreaterThan::~CollectionCountGreaterThan() {
    /* XP2 assembly
    0x2430b80: push   rbx
    0x2430b81: mov    rbx,rdi
    0x2430b84: call   1e30e80 <GameEffects::Requirements::CollectionRequirement::~CollectionRequirement()@plt>
    0x2430b89: mov    rdi,rbx
    0x2430b8c: pop    rbx
    0x2430b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430b80";
}
// XP2 pending 0x24530d0
c6::requirements::CollectionCountGreaterThan::CollectionCountGreaterThan() {
    /* XP2 assembly
    0x24530d0: push   rbx
    0x24530d1: mov    rbx,rdi
    0x24530d4: call   1f67b60 <GameEffects::Requirements::CollectionRequirement::CollectionRequirement()@plt>
    0x24530d9: mov    rax,QWORD PTR [rip+0x16b6f98]        # 3b0a078 <vtable for GameEffects::Requirements::CollectionCountGreaterThan+0xd1180>
    0x24530e0: add    rax,0x10
    0x24530e4: mov    QWORD PTR [rbx],rax
    0x24530e7: pop    rbx
    0x24530e8: ret
    */
    throw "TODO: reconstruct 0x24530d0";
}
// XP2 pending 0x23393f0
void c6::requirements::CollectionCountGreaterThan::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23393f0: ret
    */
    throw "TODO: reconstruct 0x23393f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionRequirement
// XP2 pending 0x2339540
c6::requirements::CollectionRequirement::~CollectionRequirement() {
    /* XP2 assembly
    0x2339540: ud2
    */
    throw "TODO: reconstruct 0x2339540";
}
// XP2 pending 0x23f8980
c6::requirements::CollectionRequirement::~CollectionRequirement() {
    /* XP2 assembly
    0x23f8980: push   r15
    0x23f8982: push   r14
    0x23f8984: push   r12
    0x23f8986: push   rbx
    0x23f8987: push   rax
    0x23f8988: mov    r12,rdi
    0x23f898b: mov    rax,QWORD PTR [rip+0x17102ce]        # 3b08c60 <vtable for GameEffects::Requirements::CollectionRequirement+0xe03e0>
    0x23f8992: add    rax,0x10
    0x23f8996: mov    QWORD PTR [r12],rax
    0x23f899a: lea    r14,[r12+0xe0]
    0x23f89a2: mov    rbx,QWORD PTR [r12+0xe0]
    0x23f89aa: mov    r15,QWORD PTR [r12+0xe8]
    0x23f89b2: cmp    rbx,r15
    0x23f89b5: je     23f89e4
    0x23f89b7: sub    r15,rbx
    0x23f89ba: add    rbx,0x20
    0x23f89be: xchg   ax,ax
    0x23f89c0: mov    rdi,QWORD PTR [rbx-0x10]
    0x23f89c4: test   rdi,rdi
    0x23f89c7: je     23f89da
    0x23f89c9: mov    rax,QWORD PTR [rdi]
    0x23f89cc: call   QWORD PTR [rax+0x78]
    0x23f89cf: mov    rcx,QWORD PTR [rax]
    0x23f89d2: mov    rdi,rax
    0x23f89d5: mov    rsi,rbx
    0x23f89d8: call   QWORD PTR [rcx]
    0x23f89da: add    rbx,0x30
    0x23f89de: add    r15,0xffffffffffffffd0
    0x23f89e2: jne    23f89c0
    0x23f89e4: lea    r15,[r12+0xd0]
    0x23f89ec: mov    rdi,QWORD PTR [r12+0xd0]
    0x23f89f4: test   rdi,rdi
    0x23f89f7: je     23f8a28
    0x23f89f9: mov    rax,QWORD PTR [rdi]
    0x23f89fc: call   QWORD PTR [rax+0x18]
    0x23f89ff: mov    rcx,QWORD PTR [rax]
    0x23f8a02: lea    rsi,[r12+0x88]
    0x23f8a0a: mov    rdi,rax
    0x23f8a0d: call   QWORD PTR [rcx]
    0x23f8a0f: mov    rdi,QWORD PTR [r15]
    0x23f8a12: mov    rax,QWORD PTR [rdi]
    0x23f8a15: call   QWORD PTR [rax+0x20]
    0x23f8a18: mov    rcx,QWORD PTR [rax]
    0x23f8a1b: lea    rsi,[r12+0x98]
    0x23f8a23: mov    rdi,rax
    0x23f8a26: call   QWORD PTR [rcx]
    0x23f8a28: mov    rdi,r14
    0x23f8a2b: call   1f040a0 <std::__1::__vector_base<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle>, GameEffects::Memory::Allocator<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> > >::~__vector_base()@plt>
    0x23f8a30: mov    rdi,r15
    0x23f8a33: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x23f8a38: lea    rdi,[r12+0xb8]
    0x23f8a40: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f8a45: lea    rdi,[r12+0x98]
    0x23f8a4d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f8a52: lea    rdi,[r12+0x88]
    0x23f8a5a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f8a5f: mov    rdi,r12
    0x23f8a62: add    rsp,0x8
    0x23f8a66: pop    rbx
    0x23f8a67: pop    r12
    0x23f8a69: pop    r14
    0x23f8a6b: pop    r15
    0x23f8a6d: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f8a72: jmp    23f8a74
    0x23f8a74: mov    rbx,rax
    0x23f8a77: mov    rdi,r14
    0x23f8a7a: call   1f040a0 <std::__1::__vector_base<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle>, GameEffects::Memory::Allocator<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> > >::~__vector_base()@plt>
    0x23f8a7f: lea    rdi,[r12+0xd0]
    0x23f8a87: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x23f8a8c: lea    rdi,[r12+0xb8]
    0x23f8a94: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f8a99: lea    rdi,[r12+0x98]
    0x23f8aa1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f8aa6: lea    rdi,[r12+0x88]
    0x23f8aae: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f8ab3: mov    rdi,r12
    0x23f8ab6: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f8abb: mov    rdi,rbx
    0x23f8abe: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23f8980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::NeverMet
// XP2 pending 0x2430be0
c6::requirements::NeverMetRequirement::~NeverMetRequirement() {
    /* XP2 assembly
    0x2430be0: push   rbx
    0x2430be1: mov    rbx,rdi
    0x2430be4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2430be9: mov    rdi,rbx
    0x2430bec: pop    rbx
    0x2430bed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430be0";
}
// XP2 pending 0x2454cb0
c6::requirements::NeverMetRequirement::NeverMetRequirement() {
    /* XP2 assembly
    0x2454cb0: push   rbx
    0x2454cb1: mov    rbx,rdi
    0x2454cb4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2454cb9: mov    rax,QWORD PTR [rip+0x16bee98]        # 3b13b58 <vtable for GameEffects::Requirements::NeverMet+0xdaa90>
    0x2454cc0: add    rax,0x10
    0x2454cc4: mov    QWORD PTR [rbx],rax
    0x2454cc7: pop    rbx
    0x2454cc8: ret
    */
    throw "TODO: reconstruct 0x2454cb0";
}
// XP2 pending 0x233aa70
void c6::requirements::NeverMetRequirement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x233aa70: push   rbx
    0x233aa71: mov    rbx,rdi
    0x233aa74: lea    rsi,[rip+0xb5bac6]        # 2e96541 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe11>
    0x233aa7b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x233aa80: lea    rsi,[rip+0xb5bac4]        # 2e9654b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe1b>
    0x233aa87: mov    rdi,rbx
    0x233aa8a: pop    rbx
    0x233aa8b: jmp    1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    */
    throw "TODO: reconstruct 0x233aa70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::RequirementSetIsMet
// XP2 pending 0x23913a0
c6::requirements::RequirementSetIsMet::~RequirementSetIsMet() {
    /* XP2 assembly
    0x23913a0: push   r15
    0x23913a2: push   r14
    0x23913a4: push   rbx
    0x23913a5: mov    rbx,rdi
    0x23913a8: mov    rax,QWORD PTR [rip+0x1783c69]        # 3b15018 <vtable for GameEffects::Requirements::RequirementSetIsMet+0xe59f8>
    0x23913af: add    rax,0x10
    0x23913b3: mov    QWORD PTR [rbx],rax
    0x23913b6: lea    r14,[rbx+0x88]
    0x23913bd: mov    rdi,QWORD PTR [rbx+0x88]
    0x23913c4: test   rdi,rdi
    0x23913c7: je     23913de
    0x23913c9: mov    rax,QWORD PTR [rdi]
    0x23913cc: call   QWORD PTR [rax+0x78]
    0x23913cf: mov    rcx,QWORD PTR [rax]
    0x23913d2: lea    rsi,[rbx+0x98]
    0x23913d9: mov    rdi,rax
    0x23913dc: call   QWORD PTR [rcx]
    0x23913de: lea    rdi,[rbx+0x98]
    0x23913e5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23913ea: mov    rdi,r14
    0x23913ed: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x23913f2: mov    rdi,rbx
    0x23913f5: pop    rbx
    0x23913f6: pop    r14
    0x23913f8: pop    r15
    0x23913fa: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23913ff: mov    r15,rax
    0x2391402: lea    rdi,[rbx+0x98]
    0x2391409: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239140e: mov    rdi,r14
    0x2391411: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2391416: mov    rdi,rbx
    0x2391419: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239141e: mov    rdi,r15
    0x2391421: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23913a0";
}
// XP2 pending 0x2391430
c6::requirements::RequirementSetIsMet::~RequirementSetIsMet() {
    /* XP2 assembly
    0x2391430: push   rbx
    0x2391431: mov    rbx,rdi
    0x2391434: call   1f3dd80 <GameEffects::Requirements::RequirementSetIsMet::~RequirementSetIsMet()@plt>
    0x2391439: mov    rdi,rbx
    0x239143c: pop    rbx
    0x239143d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2391430";
}
// XP2 pending 0x23911e0
void c6::requirements::RequirementSetIsMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23911e0: ret
    */
    throw "TODO: reconstruct 0x23911e0";
}
#endif // XP2 scaffold
