#include "c6/requirements/collection.hpp"
#include "GameEffects/type_info.hpp"

#include "c6/player_effects/player_effects.hpp"
#include "c6/initialization/starting_grants.hpp"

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

void CollectionRequirement::Disconnect() {
    for (auto& entry : items_)
        if (entry.set) entry.handle.Unsubscribe();
    if (collection_) {
        changed_.Unsubscribe();
        membership_.Unsubscribe();
    }
    while (!items_.empty()) items_.pop_back();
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
    collection_ = factory->create(rules_.object(GetSubject()));
    if (!collection_) return false;
    changed_ = collection_->GetOnChanged().SubscribeHandle(
        // Linux XP2 RVA 0x23f9aa0
        [this] { OnCollectionUpdated(); });
    membership_ = collection_->GetOnItemsAddedOrRemoved().SubscribeHandle(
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
            entry.handle.Unsubscribe();
            entry = {};
        }
    }
    std::erase_if(items_,
        // Linux XP2 RVA 0x23f9b90
        [](const Item& entry) { return !entry.object; });

    std::vector<Item> additions;
    additions.reserve(pending.size());
    const std::weak_ptr<SimpleRequirement> weak = weak_from_this();
    const auto subject = rules_.object(GetSubject());
    for (const auto& object : pending) {
        if (args_.requirement_set.empty()) {
            additions.push_back({object, {}, {}});
            continue;
        }
        auto set = rules_.system.GetRequirementSet(subject, object, args_.requirement_set);
        if (!set) continue;
        auto handle = set->GetOnStateChanged().SubscribeHandle(
            // Linux XP2 RVA 0x23f9cf0
            [weak](const SimpleRequirementSet*, State, State) {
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

// Linux XP2 RVA 0x23913a0
// Linux XP2 RVA 0x2391430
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

namespace c6::requirements {

// Linux XP2 RVA 0x2338ca0
void AlwaysMetRequirement::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Always Met");
    info.Description("This requirement is always going to be marked as 'always met'.  It's useful for debugging.");
}

// Linux XP2 RVA 0x2430ae0
AlwaysMetRequirement::~AlwaysMetRequirement() = default;

// Linux XP2 RVA 0x2450830
AlwaysMetRequirement::AlwaysMetRequirement() = default;

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2338d10
void CollectionAllMet::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2430b00
CollectionAllMet::~CollectionAllMet() = default;

// XP2 pending 0x2451030
void CollectionAllMet::Construct() {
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
    ::xp2::unimplemented(0x2451030);
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2338f60
void CollectionAnyMet::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2430b20
CollectionAnyMet::~CollectionAnyMet() = default;

// XP2 pending 0x24518d0
void CollectionAnyMet::Construct() {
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
    ::xp2::unimplemented(0x24518d0);
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2339120
void CollectionCountAtLeast::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2430b40
CollectionCountAtLeast::~CollectionCountAtLeast() = default;

// XP2 pending 0x24520d0
void CollectionCountAtLeast::Construct() {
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
    ::xp2::unimplemented(0x24520d0);
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2339280
void CollectionCountEquals::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2430b60
CollectionCountEquals::~CollectionCountEquals() = default;

// XP2 pending 0x24528d0
void CollectionCountEquals::Construct() {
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
    ::xp2::unimplemented(0x24528d0);
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23393f0
void CollectionCountGreaterThan::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2430b80
CollectionCountGreaterThan::~CollectionCountGreaterThan() = default;

// XP2 pending 0x24530d0
void CollectionCountGreaterThan::Construct() {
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
    ::xp2::unimplemented(0x24530d0);
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2339540
// Linux XP2 RVA 0x23f8980
CollectionRequirement::~CollectionRequirement() {
    Disconnect();
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x233aa70
void NeverMetRequirement::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Never Met");
    info.Description("This requirement is always going to be marked as 'never met'.  It's useful for debugging.");
}

// Linux XP2 RVA 0x2430be0
NeverMetRequirement::~NeverMetRequirement() = default;

// Linux XP2 RVA 0x2454cb0
NeverMetRequirement::NeverMetRequirement() = default;

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23911e0
void RequirementSetIsMet::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements
