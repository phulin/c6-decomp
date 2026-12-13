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
    throw "TODO: reconstruct 0x2430ae0";
}
// XP2 pending 0x2450830
c6::requirements::AlwaysMetRequirement::AlwaysMetRequirement() {
    throw "TODO: reconstruct 0x2450830";
}
// XP2 pending 0x2338ca0
void c6::requirements::AlwaysMetRequirement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2338ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionAllMet
// XP2 pending 0x2430b00
c6::requirements::CollectionAllMet::~CollectionAllMet() {
    throw "TODO: reconstruct 0x2430b00";
}
// XP2 pending 0x2451030
c6::requirements::CollectionAllMet::CollectionAllMet() {
    throw "TODO: reconstruct 0x2451030";
}
// XP2 pending 0x2338d10
void c6::requirements::CollectionAllMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2338d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionAnyMet
// XP2 pending 0x2430b20
c6::requirements::CollectionAnyMet::~CollectionAnyMet() {
    throw "TODO: reconstruct 0x2430b20";
}
// XP2 pending 0x24518d0
c6::requirements::CollectionAnyMet::CollectionAnyMet() {
    throw "TODO: reconstruct 0x24518d0";
}
// XP2 pending 0x2338f60
void c6::requirements::CollectionAnyMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2338f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionCountAtLeast
// XP2 pending 0x2430b40
c6::requirements::CollectionCountAtLeast::~CollectionCountAtLeast() {
    throw "TODO: reconstruct 0x2430b40";
}
// XP2 pending 0x24520d0
c6::requirements::CollectionCountAtLeast::CollectionCountAtLeast() {
    throw "TODO: reconstruct 0x24520d0";
}
// XP2 pending 0x2339120
void c6::requirements::CollectionCountAtLeast::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2339120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionCountEquals
// XP2 pending 0x2430b60
c6::requirements::CollectionCountEquals::~CollectionCountEquals() {
    throw "TODO: reconstruct 0x2430b60";
}
// XP2 pending 0x24528d0
c6::requirements::CollectionCountEquals::CollectionCountEquals() {
    throw "TODO: reconstruct 0x24528d0";
}
// XP2 pending 0x2339280
void c6::requirements::CollectionCountEquals::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2339280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionCountGreaterThan
// XP2 pending 0x2430b80
c6::requirements::CollectionCountGreaterThan::~CollectionCountGreaterThan() {
    throw "TODO: reconstruct 0x2430b80";
}
// XP2 pending 0x24530d0
c6::requirements::CollectionCountGreaterThan::CollectionCountGreaterThan() {
    throw "TODO: reconstruct 0x24530d0";
}
// XP2 pending 0x23393f0
void c6::requirements::CollectionCountGreaterThan::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23393f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionRequirement
// XP2 pending 0x2451050
c6::requirements::CollectionRequirement::CollectionRequirement() {
    throw "TODO: reconstruct 0x2451050";
}
// XP2 pending 0x2339540
c6::requirements::CollectionRequirement::~CollectionRequirement() {
    throw "TODO: reconstruct 0x2339540";
}
// XP2 pending 0x23f8980
c6::requirements::CollectionRequirement::~CollectionRequirement() {
    throw "TODO: reconstruct 0x23f8980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::NeverMet
// XP2 pending 0x2430be0
c6::requirements::NeverMetRequirement::~NeverMetRequirement() {
    throw "TODO: reconstruct 0x2430be0";
}
// XP2 pending 0x2454cb0
c6::requirements::NeverMetRequirement::NeverMetRequirement() {
    throw "TODO: reconstruct 0x2454cb0";
}
// XP2 pending 0x233aa70
void c6::requirements::NeverMetRequirement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x233aa70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::RequirementSetIsMet
// XP2 pending 0x254eea0
c6::requirements::RequirementSetIsMet::RequirementSetIsMet() {
    throw "TODO: reconstruct 0x254eea0";
}
// XP2 pending 0x23913a0
c6::requirements::RequirementSetIsMet::~RequirementSetIsMet() {
    throw "TODO: reconstruct 0x23913a0";
}
// XP2 pending 0x2391430
c6::requirements::RequirementSetIsMet::~RequirementSetIsMet() {
    throw "TODO: reconstruct 0x2391430";
}
// XP2 pending 0x23911e0
void c6::requirements::RequirementSetIsMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23911e0";
}
#endif // XP2 scaffold
