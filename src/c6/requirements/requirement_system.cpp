#include "c6/requirements/requirement_system.hpp"
#include "c6/initialization/starting_grants.hpp"

#include <bit>

namespace c6::requirements {

// Linux XP2 RVA 0x233b670
const std::string& Definition::GetId() const { return id; }

// Linux XP2 RVA 0x233b680
std::uint32_t Definition::GetTypeId() const { return type; }

// Linux XP2 RVA 0x233b910
const std::string& SetDefinition::GetId() const { return id; }

// Linux XP2 RVA 0x233b920
std::uint32_t SetDefinition::GetTypeId() const { return type; }

// Linux XP2 RVA 0x233b930
const std::vector<std::string>& SetDefinition::GetRequirements() const { return members; }

} // namespace c6::requirements

namespace c6::modifiers {
namespace {

template<class T>
void TrimWeakList(std::vector<std::weak_ptr<T>>& list, bool force) {
    if (force || list.size() == list.capacity())
        std::erase_if(list, [](const auto& item) { return item.expired(); });
}

template<class T>
void Remember(std::vector<std::weak_ptr<T>>& list, const std::shared_ptr<T>& instance) {
    TrimWeakList(list, false);
    list.push_back(instance);
}

template<class T, class Filter>
auto Select(const std::vector<std::weak_ptr<T>>& list, Filter filter) {
    std::vector<std::shared_ptr<T>> result;
    for (const auto& item : list) {
        if (auto live = item.lock(); live && filter(*live)) result.push_back(std::move(live));
    }
    return result;
}

template<class T>
auto Find(const std::vector<std::weak_ptr<T>>& list, Id id) {
    for (const auto& item : list) {
        if (auto live = item.lock(); live && live->GetInstanceId() == id) return live;
    }
    return std::shared_ptr<T>{};
}

} // namespace

// Linux XP2 RVA 0x2335d50
void ModifierObject::CacheRequirement(const requirements::Leaf& leaf) {
    leaves_[{leaf->GetContext()->instance_id, leaf->GetDefinition()->GetId()}] = leaf;
}

// Linux XP2 RVA 0x2335e80
void ModifierObject::CacheRequirementSet(const Set& set) {
    sets_[{set->GetContext()->instance_id, set->GetDefinition()->GetId()}] = set;
}

// Linux XP2 RVA 0x2335fb0
requirements::Leaf ModifierObject::GetRequirement(const std::string& name, Id context) const {
    const auto it = leaves_.find({context, name});
    return it == leaves_.end() ? nullptr : it->second.lock();
}

// Linux XP2 RVA 0x2336060
Set ModifierObject::GetRequirementSet(const std::string& name, Id context) const {
    const auto it = sets_.find({context, name});
    return it == sets_.end() ? nullptr : it->second.lock();
}

// Linux XP2 RVA 0x2337d00
RequirementSystem::RequirementSystem() = default;

// Linux XP2 RVA 0x2337dd0
RequirementSystem::~RequirementSystem() {
    TrimWeakList(sets_, true);
    TrimWeakList(leaves_, true);
}

// Linux XP2 RVA 0x2336130
RequirementLibrary::RequirementLibrary(Registry registered) : registered_(std::move(registered)) {
    leaves_.reserve(registered_.leaves.size());
    for (const auto& entry : registered_.leaves)
        leaves_.push_back(initialization::MakeHash(entry.first.c_str()));
    sets_.reserve(registered_.sets.size());
    for (const auto& entry : registered_.sets)
        sets_.push_back(initialization::MakeHash(entry.first.c_str()));
}

// Linux XP2 RVA 0x23362d0
const RequirementLibrary::Factory* RequirementLibrary::GetRequirementFactoryByType(std::uint32_t type) const {
    const auto match = std::ranges::find(leaves_, type);
    if (match != leaves_.end()) return &registered_.leaves[match - leaves_.begin()].second;
    const auto it = leaf_types.find(type);
    return it == leaf_types.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2336380
const RequirementLibrary::SetFactory* RequirementLibrary::GetRequirementSetFactoryByType(std::uint32_t type) const {
    const auto match = std::ranges::find(sets_, type);
    if (match != sets_.end()) return &registered_.sets[match - sets_.begin()].second;
    const auto it = set_types.find(type);
    return it == set_types.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2328d10
void RequirementSystem::Initialize() {
    definitions_.reserve(500);
    set_definitions_.reserve(500);
    sets_.reserve(10000);
    leaves_.reserve(10000);
}

// Linux XP2 RVA 0x2337e90
void RequirementSystem::AddRequirementDefinition(const LeafDefinition& definition) {
    const auto [it, inserted] = definitions_.emplace(definition->GetId(), definition);
    if (!inserted) return;
    const auto* type = GetRequirementFactoryByType(definition->GetTypeId());
    if (type && type->registered) type->registered(it->second);
}

// Linux XP2 RVA 0x2338530
void RequirementSystem::AddRequirementSetDefinition(const SetDefinition& definition) {
    set_definitions_.emplace(definition->GetId(), definition);
}

// Linux XP2 RVA 0x23289d0
void RequirementSystem::ClearAllRequirementDefinitions() { definitions_.clear(); }

// Linux XP2 RVA 0x23289c0
void RequirementSystem::ClearAllRequirementSetDefinitions() { set_definitions_.clear(); }

// Linux XP2 RVA 0x2337f30
RequirementSystem::LeafDefinition RequirementSystem::GetRequirementDefinition(const std::string& name) const {
    if (name.empty()) return {};
    const auto it = definitions_.find(name);
    return it == definitions_.end() ? nullptr : it->second;
}

// Linux XP2 RVA 0x23385a0
RequirementSystem::SetDefinition RequirementSystem::GetRequirementSetDefinition(const std::string& name) const {
    if (name.empty()) return {};
    const auto it = set_definitions_.find(name);
    return it == set_definitions_.end() ? nullptr : it->second;
}

// Linux XP2 RVA 0x2336a40
requirements::Leaf RequirementSystem::GetRequirement(
    const Object& context, const Object& subject, const std::string& name) {
    if (!context || !subject || name.empty()) return {};
    if (auto cached = subject->GetRequirement(name, context->GetInstanceId())) return cached;
    auto definition = GetRequirementDefinition(name);
    if (!definition) return {};
    const auto* type = GetRequirementFactoryByType(definition->GetTypeId());
    if (!type || !type->create) return {};
    auto leaf = type->create();
    if (!leaf || !leaf->Initialize({definition, context, subject})) return {};
    leaf->SetInstanceId(std::bit_cast<Id>(next_++));
    subject->CacheRequirement(leaf);
    Remember(leaves_, leaf);
    return leaf;
}

// Linux XP2 RVA 0x23326e0
Set RequirementSystem::GetRequirementSet(
    const Object& context, const Object& subject, const std::string& name) {
    if (!context || !subject || name.empty()) return {};
    if (auto cached = subject->GetRequirementSet(name, context->GetInstanceId())) return cached;
    auto definition = GetRequirementSetDefinition(name);
    if (!definition) return {};
    const auto* type = GetRequirementSetFactoryByType(definition->GetTypeId());
    if (!type || !*type) return {};
    auto set = (*type)();
    if (!set) return {};
    const auto resolve = [&](const auto&, const auto&, std::string_view id) {
        return GetRequirement(context, subject, std::string(id));
    };
    if (!set->Initialize({definition, context, subject, resolve})) return {};
    set->SetInstanceId(std::bit_cast<Id>(next_++));
    subject->CacheRequirementSet(set);
    Remember(sets_, set);
    return set;
}

Resolve RequirementSystem::Resolver() {
    return [this](const Object& context, const Object& subject, const std::string& name) {
        return GetRequirementSet(context, subject, name);
    };
}

// Linux XP2 RVA 0x2337fc0
requirements::Leaf RequirementSystem::GetRequirement(Id id) const { return Find(leaves_, id); }

// Linux XP2 RVA 0x2338630
Set RequirementSystem::GetRequirementSet(Id id) const { return Find(sets_, id); }

// Linux XP2 RVA 0x2338040
std::vector<requirements::Leaf> RequirementSystem::GetAllRequirements() const {
    return Select(leaves_, [](const auto&) { return true; });
}

// Linux XP2 RVA 0x23386b0
std::vector<Set> RequirementSystem::GetAllRequirementSets() const {
    return Select(sets_, [](const auto&) { return true; });
}

// Linux XP2 RVA 0x2338130
std::vector<requirements::Leaf> RequirementSystem::GetRequirementsOwnedBy(const Object& owner) const {
    if (!owner) return {};
    return Select(leaves_, [&](const auto& leaf) { return leaf.GetContext() == owner; });
}

// Linux XP2 RVA 0x23387a0
std::vector<Set> RequirementSystem::GetRequirementSetsOwnedBy(const Object& owner) const {
    if (!owner) return {};
    return Select(sets_, [&](const auto& set) { return set.GetContext() == owner; });
}

// Linux XP2 RVA 0x2338250
std::vector<requirements::Leaf> RequirementSystem::GetRequirementsReferencing(const Object& object) const {
    if (!object) return {};
    return Select(leaves_, [&](const auto& leaf) { return leaf.References(object); });
}

// Linux XP2 RVA 0x23388c0
std::vector<Set> RequirementSystem::GetRequirementSetsReferencing(const Object& object) const {
    if (!object) return {};
    return Select(sets_, [&](const auto& set) { return set.References(object); });
}

// Linux XP2 RVA 0x2338370
std::vector<requirements::Leaf> RequirementSystem::GetRequirementsById(const std::string& name) const {
    return Select(leaves_, [&](const auto& leaf) { return leaf.GetDefinition()->GetId() == name; });
}

// Linux XP2 RVA 0x23389e0
std::vector<Set> RequirementSystem::GetRequirementSetsById(const std::string& name) const {
    return Select(sets_, [&](const auto& set) { return set.GetDefinition()->GetId() == name; });
}

// Linux XP2 RVA 0x2338ba0
void RequirementSystem::AddTemporaryRequirement(Leaf leaf) {
    temporary_.push_back(std::move(leaf));
}

// Linux XP2 RVA 0x2338bf0
void RequirementSystem::ReleaseTemporaryRequirements() {
    while (!temporary_.empty()) temporary_.pop_back();
}

// Linux XP2 RVA 0x2338c50
void RequirementSystem::ReserveTemporaryRequirements(std::uint32_t count) {
    temporary_.reserve(count);
}

} // namespace c6::modifiers
