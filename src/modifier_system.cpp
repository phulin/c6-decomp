#include "c6/modifiers.hpp"

#include <bit>

namespace c6::modifiers {

// Linux XP2 RVA 0x233b510
std::uint32_t SimpleModifierDefinition::GetTypeId() const { return type; }

// Linux XP2 RVA 0x2331590
AttachModifierResult::AttachModifierResult(Id code) : code(code) {}

// Linux XP2 RVA 0x23315a0
AttachModifierResult::AttachModifierResult(Id code, Modifier modifier)
    : code(code), modifier(std::move(modifier)) {}

// Linux XP2 RVA 0x2327dc0
DynamicModifierFactory::DynamicModifierFactory(Resolve resolve, std::shared_ptr<CollectionFactory> collection,
                                               std::shared_ptr<EffectFactory> effect)
    : resolve(std::move(resolve)), collection(std::move(collection)), effect(std::move(effect)) {}

// Linux XP2 RVA 0x2327e00
Modifier DynamicModifierFactory::Create(const Object& object, const Definition& definition,
                                         std::function<void(Id)> clear) const {
    auto primary = object->GetPrimaryObject();
    std::shared_ptr<SimpleCollection> items;
    if (collection) {
        items = collection->create(primary);
        if (!items) return {};
    }
    if (!effect) return {};
    auto instance = effect->create(definition, primary);
    if (!instance) return {};
    return std::make_shared<DynamicModifier>(object, definition, std::move(*instance), Set{},
                                             resolve, std::move(items), std::move(clear));
}

// Linux XP2 RVA 0x2328270
Id DynamicModifierFactory::ValidateDefinition(const Definition& definition) const {
    return effect ? effect->validate(definition) : 1;
}

// Linux XP2 RVA 0x2328290
std::uint32_t DynamicModifierFactory::GetCollectionTypeId() const {
    return collection ? collection->type : 0;
}

// Linux XP2 RVA 0x23282b0
std::uint32_t DynamicModifierFactory::GetEffectTypeId() const { return effect ? effect->type : 0; }

// Linux XP2 RVA 0x241ba10
std::shared_ptr<DynamicModifierFactory> ModifierLibrary::GetModifierFactoryByType(std::uint32_t type) const {
    const auto it = factories.find(type);
    return it == factories.end() ? nullptr : it->second;
}

// Linux XP2 RVA 0x232efd0
ModifierSystem::ModifierSystem() = default;

// Linux XP2 RVA 0x232f070
Id ModifierSystem::GetNextModifierId() const { return next_; }

// Linux XP2 RVA 0x232f080
void ModifierSystem::SetNextModifierId(Id id) { next_ = id; }

// Linux XP2 RVA 0x232f090
ModifierLibrary& ModifierSystem::GetLibrary() { return library_; }

// Linux XP2 RVA 0x232f0a0
void ModifierSystem::AddModifierDefinition(const Definition& definition) {
    const auto factory = library_.GetModifierFactoryByType(definition->GetTypeId());
    if (factory && factory->extend_arguments) factory->extend_arguments(definition);
    definitions_.emplace(definition->GetId(), definition);
}

// Linux XP2 RVA 0x232f1e0
Definition ModifierSystem::GetModifierDefinition(const std::string& name) const {
    const auto it = definitions_.find(name);
    return it == definitions_.end() ? nullptr : it->second;
}

// Linux XP2 RVA 0x232f250
bool ModifierSystem::GetDynamicModifierDetails(std::uint32_t type, std::uint32_t& collection,
                                                std::uint32_t& effect) const {
    const auto factory = library_.GetModifierFactoryByType(type);
    if (!factory) return false;
    collection = factory->GetCollectionTypeId();
    effect = factory->GetEffectTypeId();
    if (!collection) collection = library_.owner_type;
    return true;
}

// Linux XP2 RVA 0x23289b0
void ModifierSystem::ClearAllModifierDefinitions() { definitions_.clear(); }

// Linux XP2 RVA 0x232f2d0
AttachModifierResult ModifierSystem::AttachModifier(const Object& owner, const std::string& name,
                                                     bool activate) {
    if (!owner || name.empty()) return AttachModifierResult(2);
    auto definition = GetModifierDefinition(name);
    if (!definition) return AttachModifierResult(1);
    return AttachModifier(owner, definition, activate);
}

// Linux XP2 RVA 0x232f380
AttachModifierResult ModifierSystem::AttachModifier(const Object& owner, const Definition& definition,
                                                     bool activate) {
    if (!owner || !definition) return AttachModifierResult(3);
    const auto limit = definition->GetOwnerStackLimit();
    if (limit && GetModifierOwnedByCount(definition->GetId(), owner) >= limit)
        return AttachModifierResult(4);
    const auto factory = library_.GetModifierFactoryByType(definition->GetTypeId());
    if (!factory) return AttachModifierResult(1);
    auto modifier = factory->Create(owner, definition, [this, lifetime = std::weak_ptr(lifetime_)](Id id) {
        if (!lifetime.expired()) ClearModifier(id);
    });
    if (!modifier) return AttachModifierResult(factory->ValidateDefinition(definition) == 2 ? 2 : 3);
    const auto id = next_;
    next_ = std::bit_cast<Id>(static_cast<std::uint32_t>(id) + 1u);
    modifier->SetInstanceId(id);
    instances_.emplace(modifier->GetInstanceId(), modifier);
    if (activate) modifier->Activate();
    return AttachModifierResult(0, modifier);
}

// Linux XP2 RVA 0x232f920
Id ModifierSystem::GetModifierOwnedByCount(const std::string& name, const Object& object) const {
    if (!object) return 0;
    Id count = 0;
    for (const auto& [id, modifier] : instances_) {
        if (!modifier || modifier->GetDefinition()->GetId() != name) continue;
        const auto& owner = modifier->GetOwner();
        if (owner && owner->Equal(*object)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2330750
Modifier ModifierSystem::GetModifier(Id id) const {
    const auto it = instances_.find(id);
    return it == instances_.end() ? nullptr : it->second;
}

// Linux XP2 RVA 0x2331100
Modifiers ModifierSystem::GetAllModifiers() const {
    Modifiers result;
    for (const auto& [_, instance] : instances_) result.push_back(instance);
    return result;
}

// Linux XP2 RVA 0x2331200
Modifiers ModifierSystem::GetModifiersAffecting(const Object& object) const {
    Modifiers result;
    if (!object) return result;
    std::vector<Id> ids;
    object->GetModifiersAffecting(ids);
    for (Id id : ids) result.push_back(GetModifier(id));
    return result;
}

// Linux XP2 RVA 0x2331310
Modifiers ModifierSystem::GetModifiersOwnedBy(const Object& object) const {
    Modifiers result;
    if (!object) return result;
    for (Id id : object->GetOwnedModifiers())
        if (auto instance = GetModifier(id)) result.push_back(std::move(instance));
    return result;
}

// Linux XP2 RVA 0x2331400
Modifiers ModifierSystem::GetModifiersReferencing(const Object& object) const {
    Modifiers result;
    for (const auto& [_, instance] : instances_)
        if (instance->References(object)) result.push_back(instance);
    return result;
}

// Linux XP2 RVA 0x23307b0
void ModifierSystem::ClearModifier(const Modifier& modifier) {
    if (modifier) ClearModifier(modifier->GetInstanceId());
}

// Linux XP2 RVA 0x2331050
bool ModifierSystem::ClearModifier(Id id) {
    const auto it = instances_.find(id);
    if (it == instances_.end()) return false;
    auto held = it->second;
    instances_.erase(it);
    return true;
}

// Linux XP2 RVA 0x2330fd0
void ModifierSystem::ClearModifiers(const Object& owner) {
    if (!owner) return;
    const auto ids = owner->GetOwnedModifiers();
    for (Id id : ids) ClearModifier(id);
}

// Linux XP2 RVA 0x2328980
void ModifierSystem::ClearAllModifiers() {
    auto held = std::exchange(instances_, {});
    held.clear();
}

// Linux XP2 RVA 0x23286b0
void ModifierSystem::DisableAllModifiers() {
    for (const auto& [_, instance] : instances_) instance->Disable();
}

// Linux XP2 RVA 0x2331560
void ModifierSystem::ObjectDestroyed(const Object& object) {
    if (!object) return;
    ClearModifiers(object);
    object->GetOnDestroyed().Emit(object);
}

} // namespace c6::modifiers
