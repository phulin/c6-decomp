#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/RequirementParameters.hpp"

#include <bit>

namespace GameEffects {

RequirementSystem::TemporaryRequirements::~TemporaryRequirements() {
    while (!entries.empty()) entries.pop_back();
}

// Linux XP2 RVA 0x233b670
const std::string& SimpleRequirementDefinition::GetId() const { return id; }

// Linux XP2 RVA 0x233b680
std::uint32_t SimpleRequirementDefinition::GetTypeId() const { return type; }

// Linux XP2 RVA 0x233b910
const std::string& SimpleRequirementSetDefinition::GetId() const { return id; }

// Linux XP2 RVA 0x233b920
std::uint32_t SimpleRequirementSetDefinition::GetTypeId() const { return type; }

// Linux XP2 RVA 0x233b930
const std::vector<std::string>& SimpleRequirementSetDefinition::GetRequirements() const { return members; }

} // namespace GameEffects

namespace Simulation::Modifiers {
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

}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x2335d50
void ModifierObject::CacheRequirement(const Simulation::Requirements::Leaf& leaf) {
    leaves_[{leaf->GetContext()->GetInstanceId(), leaf->GetDefinition()->GetId()}] = leaf;
}

// Linux XP2 RVA 0x2335e80
void ModifierObject::CacheRequirementSet(const Simulation::Modifiers::Set& set) {
    sets_[{set->GetContext()->GetInstanceId(), set->GetDefinition()->GetId()}] = set;
}

// Linux XP2 RVA 0x2335fb0
Simulation::Requirements::Leaf ModifierObject::GetRequirement(const std::string& name, Simulation::Modifiers::Id context) const {
    const auto it = leaves_.find({context, name});
    return it == leaves_.end() ? nullptr : it->second.lock();
}

// Linux XP2 RVA 0x2336060
Simulation::Modifiers::Set ModifierObject::GetRequirementSet(const std::string& name, Simulation::Modifiers::Id context) const {
    const auto it = sets_.find({context, name});
    return it == sets_.end() ? nullptr : it->second.lock();
}

} // namespace GameEffects::Objects

namespace GameEffects {

RequirementSystem::RequirementSystem() = default;

// Linux XP2 RVA 0x2337d00
RequirementSystem::RequirementSystem(Instance& game) : game_effects_(&game) {}

// Linux XP2 RVA 0x2337dd0
RequirementSystem::~RequirementSystem() {
    Simulation::Modifiers::TrimWeakList(sets_, true);
    Simulation::Modifiers::TrimWeakList(leaves_, true);
}

RequirementSystem::RequirementSystem(Registry registered) {
    Register(std::move(registered));
}

void RequirementSystem::Register(Registry registered) {
    for (auto& [name, factory] : registered.leaves)
        registered_leaves_.emplace(GameCore::Utilities::MakeHash(name.c_str()), std::move(factory));
    for (auto& [name, factory] : registered.sets)
        registered_sets_.emplace(GameCore::Utilities::MakeHash(name.c_str()), std::move(factory));
}

const RequirementSystem::Factory* RequirementSystem::GetRequirementFactoryByType(std::uint32_t type) const {
    if (auto it = registered_leaves_.find(type); it != registered_leaves_.end()) return &it->second;
    const auto it = leaf_types.find(type);
    return it == leaf_types.end() ? nullptr : &it->second;
}

const RequirementSystem::SetFactory* RequirementSystem::GetRequirementSetFactoryByType(std::uint32_t type) const {
    if (auto it = registered_sets_.find(type); it != registered_sets_.end()) return &it->second;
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
Simulation::Requirements::Leaf RequirementSystem::GetRequirement(
    const Simulation::Modifiers::Object& context, const Simulation::Modifiers::Object& subject, const std::string& name) {
    if (!context || !subject || name.empty()) return {};
    if (auto cached = subject->GetRequirement(name, context->GetInstanceId())) return cached;
    auto definition = GetRequirementDefinition(name);
    if (!definition) return {};
    Leaf leaf;
    if (auto* factory = library.GetRequirementFactoryByType(definition->GetTypeId())) {
        if (!game_effects_) return {};
        RequirementParameters parameters(*game_effects_, std::const_pointer_cast<SimpleRequirementDefinition>(definition),
                                         context, subject);
        leaf = factory->Create(parameters);
        if (!leaf) {
            factory->ValidateDefinition(parameters.Definition);
            return {};
        }
    } else {
        // Unconverted requirements still take their world services at construction.
        const auto* type = GetRequirementFactoryByType(definition->GetTypeId());
        if (!type || !type->create) return {};
        leaf = type->create();
        if (!leaf || !leaf->Initialize({definition, context, subject})) return {};
    }
    leaf->SetInstanceId(std::bit_cast<Simulation::Modifiers::Id>(next_++));
    subject->CacheRequirement(leaf);
    Simulation::Modifiers::Remember(leaves_, leaf);
    return leaf;
}

// Linux XP2 RVA 0x23326e0
Simulation::Modifiers::Set RequirementSystem::GetRequirementSet(
    const Simulation::Modifiers::Object& context, const Simulation::Modifiers::Object& subject, const std::string& name) {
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
    set->SetInstanceId(std::bit_cast<Simulation::Modifiers::Id>(next_++));
    subject->CacheRequirementSet(set);
    Simulation::Modifiers::Remember(sets_, set);
    return set;
}

Simulation::Modifiers::Resolve RequirementSystem::Resolver() {
    return [this](const Simulation::Modifiers::Object& context, const Simulation::Modifiers::Object& subject, const std::string& name) {
        return GetRequirementSet(context, subject, name);
    };
}

// Linux XP2 RVA 0x2337fc0
Simulation::Requirements::Leaf RequirementSystem::GetRequirement(Simulation::Modifiers::Id id) const { return Simulation::Modifiers::Find(leaves_, id); }

// Linux XP2 RVA 0x2338630
Simulation::Modifiers::Set RequirementSystem::GetRequirementSet(Simulation::Modifiers::Id id) const { return Simulation::Modifiers::Find(sets_, id); }

// Linux XP2 RVA 0x2338040
std::vector<Simulation::Requirements::Leaf> RequirementSystem::GetAllRequirements() const {
    return Simulation::Modifiers::Select(leaves_, [](const auto&) { return true; });
}

// Linux XP2 RVA 0x23386b0
std::vector<Simulation::Modifiers::Set> RequirementSystem::GetAllRequirementSets() const {
    return Simulation::Modifiers::Select(sets_, [](const auto&) { return true; });
}

// Linux XP2 RVA 0x2338130
std::vector<Simulation::Requirements::Leaf> RequirementSystem::GetRequirementsOwnedBy(const Simulation::Modifiers::Object& owner) const {
    if (!owner) return {};
    return Simulation::Modifiers::Select(leaves_, [&](const auto& leaf) { return leaf.GetContext() == owner; });
}

// Linux XP2 RVA 0x23387a0
std::vector<Simulation::Modifiers::Set> RequirementSystem::GetRequirementSetsOwnedBy(const Simulation::Modifiers::Object& owner) const {
    if (!owner) return {};
    return Simulation::Modifiers::Select(sets_, [&](const auto& set) { return set.GetContext() == owner; });
}

// Linux XP2 RVA 0x2338250
std::vector<Simulation::Requirements::Leaf> RequirementSystem::GetRequirementsReferencing(const Simulation::Modifiers::Object& object) const {
    if (!object) return {};
    return Simulation::Modifiers::Select(leaves_, [&](const auto& leaf) { return leaf.References(object); });
}

// Linux XP2 RVA 0x23388c0
std::vector<Simulation::Modifiers::Set> RequirementSystem::GetRequirementSetsReferencing(const Simulation::Modifiers::Object& object) const {
    if (!object) return {};
    return Simulation::Modifiers::Select(sets_, [&](const auto& set) { return set.References(object); });
}

// Linux XP2 RVA 0x2338370
std::vector<Simulation::Requirements::Leaf> RequirementSystem::GetRequirementsById(const std::string& name) const {
    return Simulation::Modifiers::Select(leaves_, [&](const auto& leaf) { return leaf.GetDefinition()->GetId() == name; });
}

// Linux XP2 RVA 0x23389e0
std::vector<Simulation::Modifiers::Set> RequirementSystem::GetRequirementSetsById(const std::string& name) const {
    return Simulation::Modifiers::Select(sets_, [&](const auto& set) { return set.GetDefinition()->GetId() == name; });
}

// Linux XP2 RVA 0x2338ba0
void RequirementSystem::AddTemporaryRequirement(Leaf leaf) {
    temporary_.entries.push_back(std::move(leaf));
}

// Linux XP2 RVA 0x2338bf0
void RequirementSystem::ReleaseTemporaryRequirements() {
    while (!temporary_.entries.empty()) temporary_.entries.pop_back();
}

// Linux XP2 RVA 0x2338c50
void RequirementSystem::ReserveTemporaryRequirements(std::uint32_t count) {
    temporary_.entries.reserve(count);
}

} // namespace GameEffects
