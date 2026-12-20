#include "Simulation/Requirements/Factory.hpp"
#include "GameEffects/Requirements/Collection.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameEffects/Effects/Player.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <bit>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2451050
CollectionRequirement::CollectionRequirement() = default;

// Linux XP2 RVA 0x2451030
CollectionAllMet::CollectionAllMet() = default;

// Linux XP2 RVA 0x24518d0
CollectionAnyMet::CollectionAnyMet() = default;

// Linux XP2 RVA 0x24520d0
CollectionCountAtLeast::CollectionCountAtLeast() = default;

// Linux XP2 RVA 0x24528d0
CollectionCountEquals::CollectionCountEquals() = default;

// Linux XP2 RVA 0x24530d0
CollectionCountGreaterThan::CollectionCountGreaterThan() = default;

// Linux XP2 RVA 0x2338cc0
bool AlwaysMet::OnInitialize(const Simulation::Requirements::Parameters&) {
    SetState(GameEffects::RequirementState::AlwaysMet);
    return true;
}

// Linux XP2 RVA 0x233aa90
bool NeverMet::OnInitialize(const Simulation::Requirements::Parameters&) {
    SetState(GameEffects::RequirementState::NeverMet);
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
std::vector<std::shared_ptr<Simulation::Requirements::RequirementSet>> CollectionRequirement::GetInnerRequirementSets() const {
    std::vector<std::shared_ptr<Simulation::Requirements::RequirementSet>> sets;
    sets.reserve(items_.size());
    for (const auto& item : items_) if (item.set) sets.push_back(item.set);
    return sets;
}

// Linux XP2 RVA 0x2339660
bool CollectionRequirement::References(const Object& object) const {
    if (SimpleRequirement::References(object)) return true;
    if (!object) return false;
    for (const auto& item : items_) {
        if (item.object && item.object->GetInstanceId() == object->GetInstanceId()) return true;
        if (item.set && item.set->References(object)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x23397d0
bool CollectionRequirement::CollectionRequirement_OnInitialize(const RequirementParameters&) { return true; }

// Linux XP2 RVA 0x23397e0
bool CollectionRequirement::OnInitialize(const RequirementParameters& params) {
    Disconnect();
    m_GameEffects = &params.GameEffects;
    ArgumentProcessor args(params);
    m_CollectionId = GameCore::Utilities::MakeHash(args.GetStringValue("CollectionType", "").c_str());
    m_RequirementSetId = args.GetStringValue("RequirementSetId", "");
    const auto& factories = m_GameEffects->collectionFactories();
    const auto factory = std::ranges::find_if(factories,
        // Linux XP2 RVA 0x23f99b0
        [this](const auto& f) { return f && f->type == m_CollectionId; });
    if (factory == factories.end() || !(*factory)->create) return false;
    collection_ = (*factory)->create(std::dynamic_pointer_cast<Objects::ModifierObject>(params.Subject));
    if (!collection_) return false;
    changed_ = collection_->GetOnChanged().SubscribeHandle(
        // Linux XP2 RVA 0x23f9aa0
        [this] { OnCollectionUpdated(); });
    membership_ = collection_->GetOnItemsAddedOrRemoved().SubscribeHandle(
        // Linux XP2 RVA 0x23f9b80
        [this](const Simulation::Modifiers::Object&, bool) { OnCollectionUpdated(); });
    UpdateRequirements();
    return CollectionRequirement_OnInitialize(params);
}

// Linux XP2 RVA 0x2339bc0
void CollectionRequirement::UpdateRequirements() {
    Simulation::Modifiers::Objects pending;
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
    const std::weak_ptr<CollectionRequirement> weak =
        std::static_pointer_cast<CollectionRequirement>(weak_from_this().lock());
    const auto subject = std::dynamic_pointer_cast<Objects::ModifierObject>(
        std::const_pointer_cast<IModifierObject>(GetSubject()));
    for (const auto& object : pending) {
        if (m_RequirementSetId.empty()) {
            additions.push_back({object, {}, {}});
            continue;
        }
        auto set = m_GameEffects->GetRequirementSystem().GetRequirementSet(subject, object, m_RequirementSetId);
        if (!set) continue;
        // Linux XP2 RVA 0x233a3a0
        // Linux XP2 RVA 0x23f9cb0
        // Linux XP2 RVA 0x233a3f0
        // Linux XP2 RVA 0x23f9cf0
        auto changed = [weak](const RequirementSets::SimpleRequirementSet*, RequirementState, RequirementState) {
            if (auto self = weak.lock()) self->OnRequirementStateChanged();
        };
        auto handle = set->GetOnStateChanged().SubscribeHandle(std::move(changed));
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
bool CollectionAllMet::CollectionRequirement_OnInitialize(const RequirementParameters& params) {
    m_MinimumCount = static_cast<unsigned>(GameCore::FixedPoint::AsInt(ArgumentProcessor(params).GetNumericValue("MinimumCount", 0)));
    return true;
}

// Linux XP2 RVA 0x2338ee0
GameEffects::RequirementState CollectionAllMet::Test() {
    std::uint32_t count = 0;
    for (const auto& item : GetRequirements()) {
        if (!item.set) continue;
        const auto state = item.set->GetState();
        if (state == GameEffects::RequirementState::NotMet || state == GameEffects::RequirementState::NeverMet) return GameEffects::RequirementState::NotMet;
        ++count;
    }
    return count >= m_MinimumCount ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

namespace {
void Add(std::int32_t& out, std::int32_t value) {
    out = std::bit_cast<std::int32_t>(std::uint32_t(out) + std::uint32_t(value));
}
}

}

namespace GameEffects::Requirements {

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
            Simulation::Requirements::Add(current, value);
            Simulation::Requirements::Add(total, maximum);
        } else {
            Simulation::Requirements::Add(total, 1);
            if (set->IsMet()) Simulation::Requirements::Add(current, 1);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23390c0
GameEffects::RequirementState CollectionAnyMet::Test() {
    for (const auto& item : GetRequirements()) if (!item.set || item.set->IsMet()) return GameEffects::RequirementState::Met;
    return GameEffects::RequirementState::NotMet;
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
        if (!set || set->IsMet()) Simulation::Requirements::Add(count, 1);
    }
    return count;
}

// Linux XP2 RVA 0x2339130
bool CollectionCountAtLeast::CollectionRequirement_OnInitialize(const RequirementParameters& params) {
    m_Count = GameCore::FixedPoint::AsInt(ArgumentProcessor(params).GetNumericValue("Count", 0));
    return true;
}

// Linux XP2 RVA 0x23391c0
GameEffects::RequirementState CollectionCountAtLeast::Test() { return CountMet() >= m_Count ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet; }

// Linux XP2 RVA 0x2339290
bool CollectionCountEquals::CollectionRequirement_OnInitialize(const RequirementParameters& params) {
    m_Count = GameCore::FixedPoint::AsInt(ArgumentProcessor(params).GetNumericValue("Count", 0));
    return true;
}

// Linux XP2 RVA 0x2339320
GameEffects::RequirementState CollectionCountEquals::Test() { return CountMet() == m_Count ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet; }

// Linux XP2 RVA 0x23393d0
bool CollectionCountEquals::GetProgress(Int&, Int&) const { return false; }

// Linux XP2 RVA 0x2339400
bool CollectionCountGreaterThan::CollectionRequirement_OnInitialize(const RequirementParameters& params) {
    m_Count = GameCore::FixedPoint::AsInt(ArgumentProcessor(params).GetNumericValue("Count", 0));
    return true;
}

// Linux XP2 RVA 0x2339490
GameEffects::RequirementState CollectionCountGreaterThan::Test() { return CountMet() > m_Count ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet; }

// Linux XP2 RVA 0x2338c90
const char* AlwaysMet::GetTypeName() { return "REQUIREMENT_ALWAYS_MET"; }

// Linux XP2 RVA 0x233aa60
const char* NeverMet::GetTypeName() { return "REQUIREMENT_NEVER_MET"; }

// Linux XP2 RVA 0x2338d00
const char* CollectionAllMet::GetTypeName() { return "REQUIREMENT_COLLECTION_ALL_MET"; }

// Linux XP2 RVA 0x2338f50
const char* CollectionAnyMet::GetTypeName() { return "REQUIREMENT_COLLECTION_ANY_MET"; }

// Linux XP2 RVA 0x2339110
const char* CollectionCountAtLeast::GetTypeName() { return "REQUIREMENT_COLLECTION_COUNT_ATLEAST"; }

// Linux XP2 RVA 0x2339270
const char* CollectionCountEquals::GetTypeName() { return "REQUIREMENT_COLLECTION_COUNT_EQUALS"; }

// Linux XP2 RVA 0x23393e0
const char* CollectionCountGreaterThan::GetTypeName() { return "REQUIREMENT_COLLECTION_COUNT_GREATERTHAN"; }

// Linux XP2 RVA 0x23911d0
const char* RequirementSetIsMet::GetTypeName() { return "REQUIREMENT_REQUIREMENTSET_IS_MET"; }

// Linux XP2 RVA 0x23913a0
// Linux XP2 RVA 0x2391430
RequirementSetIsMet::~RequirementSetIsMet() {
    m_OnRequirementSetStateChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23911f0
bool RequirementSetIsMet::OnInitialize(const RequirementParameters& params) {
    m_OnRequirementSetStateChangedHandle.Unsubscribe();
    const auto id = ArgumentProcessor(params).GetStringValue("RequirementSetId", "");
    m_RequirementSet = params.GameEffects.GetRequirementSystem().GetRequirementSet(
        std::dynamic_pointer_cast<Objects::ModifierObject>(params.Context),
        std::dynamic_pointer_cast<Objects::ModifierObject>(params.Subject), id);
    if (!m_RequirementSet) return false;
    m_OnRequirementSetStateChangedHandle = m_RequirementSet->GetOnStateChanged().SubscribeHandle(
        // Linux XP2 RVA 0x2407c80
        [this](const GameEffects::RequirementSets::SimpleRequirementSet*, GameEffects::RequirementState, GameEffects::RequirementState next) {
            if (next == GameEffects::RequirementState::MetOnce || next != GetState()) Invalidate();
        });
    return true;
}

// Linux XP2 RVA 0x2391450
GameEffects::RequirementState RequirementSetIsMet::Test() {
    return m_RequirementSet ? static_cast<GameEffects::RequirementState>(m_RequirementSet->GetState()) : GameEffects::RequirementState::NeverMet;
}

// Linux XP2 RVA 0x2391470
bool RequirementSetIsMet::References(const Object& object) const {
    return SimpleRequirement::References(object) || (m_RequirementSet && m_RequirementSet->References(object));
}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

using CollectionRequirements = NativeRequirements<
    GameEffects::Requirements::AlwaysMet, GameEffects::Requirements::NeverMet,
    GameEffects::Requirements::CollectionAllMet,
    GameEffects::Requirements::CollectionAnyMet,
    GameEffects::Requirements::CollectionCountAtLeast,
    GameEffects::Requirements::CollectionCountEquals,
    GameEffects::Requirements::CollectionCountGreaterThan>;

void RegisterCollectionRequirements(GameEffects::RequirementLibrary& library) {
    CollectionRequirements::Register(library);
}

bool CollectionRules::Register(std::uint32_t type, std::string_view name) {
    if (!CollectionRequirements::Contains(type, name)) return false;
    RegisterCollectionRequirements(system.library);
    return true;
}

} // namespace Simulation::Requirements

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2338ca0
void AlwaysMet::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Always Met");
    info.Description("This requirement is always going to be marked as 'always met'.  It's useful for debugging.");
}

// Linux XP2 RVA 0x2430ae0
AlwaysMet::~AlwaysMet() = default;

// Linux XP2 RVA 0x2450830
AlwaysMet::AlwaysMet() = default;

// Linux XP2 RVA 0x2338d10
void CollectionAllMet::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2430b00
CollectionAllMet::~CollectionAllMet() = default;

// Linux XP2 RVA 0x2338f60
void CollectionAnyMet::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2430b20
CollectionAnyMet::~CollectionAnyMet() = default;

// Linux XP2 RVA 0x2339120
void CollectionCountAtLeast::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2430b40
CollectionCountAtLeast::~CollectionCountAtLeast() = default;

// Linux XP2 RVA 0x2339280
void CollectionCountEquals::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2430b60
CollectionCountEquals::~CollectionCountEquals() = default;

// Linux XP2 RVA 0x23393f0
void CollectionCountGreaterThan::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2430b80
CollectionCountGreaterThan::~CollectionCountGreaterThan() = default;

// Linux XP2 RVA 0x2339540
// Linux XP2 RVA 0x23f8980
CollectionRequirement::~CollectionRequirement() {
    Disconnect();
}

// Linux XP2 RVA 0x233aa70
void NeverMet::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Never Met");
    info.Description("This requirement is always going to be marked as 'never met'.  It's useful for debugging.");
}

// Linux XP2 RVA 0x2430be0
NeverMet::~NeverMet() = default;

// Linux XP2 RVA 0x2454cb0
NeverMet::NeverMet() = default;

// Linux XP2 RVA 0x23911e0
void RequirementSetIsMet::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
