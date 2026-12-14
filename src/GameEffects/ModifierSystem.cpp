#include "GameEffects/FactoryRepository.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <bit>
#include <unordered_set>

namespace c6::modifiers {

// Linux XP2 RVA 0x2325d50
ArgumentDefinition::ArgumentDefinition() = default;

// Linux XP2 RVA 0x2325d80
ArgumentDefinition::ArgumentDefinition(std::string key, std::string text)
    : name(std::move(key)), value(std::move(text)) {}

// Linux XP2 RVA 0x2325dd0
ArgumentDefinition::ArgumentDefinition(std::string key, std::string text, std::string kind,
                                       std::string first, std::string second)
    : name(std::move(key)), value(std::move(text)), type(std::move(kind)), extra(std::move(first)),
      second_extra(std::move(second)) {}

// Linux XP2 RVA 0x2325e60
bool ArgumentDefinition::operator==(const ArgumentDefinition&) const = default;

// Linux XP2 RVA 0x233b150
ModifierFlags::ModifierFlags() : permanent(false), run_once(false), new_only(false), repeatable(false) {}

// Linux XP2 RVA 0x233b160
SimpleModifierDefinition SimpleModifierDefinition::Create(std::string name, std::uint32_t kind,
        const ModifierFlags& flags, ModifierArguments args, std::string owner, std::string subject,
        std::uint16_t owner_count, std::uint16_t subject_count) {
    return {std::move(name), flags.permanent, flags.run_once, flags.new_only, flags.repeatable,
            owner_count, subject_count, std::move(owner), std::move(subject), kind, std::move(args)};
}

// Linux XP2 RVA 0x233b240
SimpleModifierDefinition SimpleModifierDefinition::WithArguments(const SimpleModifierDefinition& base,
                                                                 ModifierArguments overrides) {
    // The override constructor initializes the flags anew and copies only the first three.
    ModifierFlags flags;
    flags.new_only = base.IsNewOnly();
    flags.permanent = base.IsPermanent();
    flags.run_once = base.IsRunOnce();
    auto result = Create(base.GetId(), base.GetTypeId(), flags, base.GetArguments(),
                         base.GetOwnerRequirementSetId(), base.GetSubjectRequirementSetId(),
                         base.GetOwnerStackLimit(), base.GetSubjectStackLimit());
    std::unordered_set<std::string_view> names;
    for (const auto& argument : overrides) names.insert(argument.name);
    std::erase_if(result.arguments,
        // Linux XP2 RVA 0x23f9d40
        [&names](const ArgumentDefinition& arg) { return names.contains(arg.name); });
    result.arguments.insert(result.arguments.end(), std::make_move_iterator(overrides.begin()),
                            std::make_move_iterator(overrides.end()));
    return result;
}

// Linux XP2 RVA 0x233b580
const ModifierArguments& SimpleModifierDefinition::GetArguments() const { return arguments; }

// Linux XP2 RVA 0x233b590
ModifierArguments& SimpleModifierDefinition::EditArguments() { return arguments; }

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

// Linux XP2 RVA 0x241b900
bool ModifierLibrary::Register(std::uint32_t type, const std::shared_ptr<DynamicModifierFactory>& factory) {
    using Repository = GameEffects::FactoryRepository<std::uint32_t, std::shared_ptr<DynamicModifierFactory>>;
    return Repository::Register(factories, type, factory);
}

// Linux XP2 RVA 0x232eca0
void ModifierLibrary::Initialize(const ModifierRegistry& registry) {
    const auto owner = initialization::MakeHash("COLLECTION_OWNER");
    for (const auto& row : registry.rows) {
        std::shared_ptr<CollectionFactory> collection;
        if (row.collection != owner) {
            const auto found = std::ranges::find_if(registry.collections,
                // Linux XP2 RVA 0x23f91f0
                [&row](const auto& item) { return item->type == row.collection; });
            if (found == registry.collections.end()) continue;
            collection = *found;
        }
        const auto effect = std::ranges::find_if(registry.effects,
            // Linux XP2 RVA 0x23f9210
            [&row](const auto& item) { return item->type == row.effect; });
        if (effect == registry.effects.end()) continue;
        Register(row.type, std::make_shared<DynamicModifierFactory>(registry.resolve, collection, *effect));
    }
}

// Linux XP2 RVA 0x2328cf0
void ModifierSystem::Initialize(const ModifierRegistry& registry) {
    library_.Initialize(registry);
    library_.owner_type = initialization::MakeHash("COLLECTION_OWNER");
}

// Linux XP2 RVA 0x20ea2f0
std::uint32_t HashSequence(std::string_view key) {
    std::uint32_t hash = 0x811c9dc5;
    for (unsigned char byte : key) hash = (hash ^ byte) * 0x1000193;
    return hash;
}

// Linux XP2 RVA 0x232f120
std::vector<Definition> ModifierSystem::GetModifierDefinitions() const {
    // Replay the MSVC2012 table order only when enumerating. Each new bucket
    // goes at the end of the list, each collision at the front of its bucket.
    std::vector<std::vector<Definition>> buckets(8);
    std::vector<std::size_t> order;
    const auto insert = [&](const Definition& def) {
        const auto key = HashSequence(def->GetId()) & (buckets.size() - 1);
        auto& bucket = buckets[key];
        if (bucket.empty()) order.push_back(key);
        bucket.push_back(def);
    };
    std::vector<Definition> result;
    result.reserve(definitions_.size());
    const auto collect = [&] {
        result.clear();
        for (auto key : order) {
            const auto& bucket = buckets[key];
            result.insert(result.end(), bucket.rbegin(), bucket.rend());
        }
    };
    std::size_t size = 0;
    for (const auto& def : definition_insertion_) {
        insert(def);
        if (++size <= buckets.size()) continue;
        collect();
        const auto count = buckets.size();
        buckets.clear();
        buckets.resize(count * (count < 512 ? 8 : 2));
        order.clear();
        for (const auto& entry : result) insert(entry);
    }
    collect();
    return result;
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
    if (definitions_.emplace(definition->GetId(), definition).second)
        definition_insertion_.push_back(definition);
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
void ModifierSystem::ClearAllModifierDefinitions() {
    definition_insertion_.clear();
    definitions_.clear();
}

// Linux XP2 RVA 0x232f2d0
AttachModifierResult ModifierSystem::AttachModifier(const Object& owner, const std::string& name,
                                                     bool activate) {
    if (!owner || name.empty()) return AttachModifierResult(2);
    auto definition = GetModifierDefinition(name);
    if (!definition) return AttachModifierResult(1);
    return AttachModifier(owner, definition, activate);
}

// Linux XP2 RVA 0x232fa90
AttachModifierResult ModifierSystem::AttachModifierWithState(const Object& owner, Definition definition,
    Objects subjects, Objects tracked, const Objects& ignored, bool active, bool was_active, Id id) {
    if (!owner || !definition) return AttachModifierResult(3);
    const auto limit = definition->GetOwnerStackLimit();
    if (limit && GetModifierOwnedByCount(definition->GetId(), owner) >= limit)
        return AttachModifierResult(4);
    const auto factory = library_.GetModifierFactoryByType(definition->GetTypeId());
    if (!factory) return AttachModifierResult(1);
    if (factory->extend_arguments) factory->extend_arguments(definition);
    auto modifier = factory->Create(owner, definition, [this, lifetime = std::weak_ptr(lifetime_)](Id id) {
        if (!lifetime.expired()) ClearModifier(id);
    });
    if (!modifier) return AttachModifierResult(factory->ValidateDefinition(definition) == 2 ? 2 : 3);
    modifier->SetInstanceId(id);
    instances_.emplace(modifier->GetInstanceId(), modifier);
    modifier->LoadState(std::move(subjects), std::move(tracked), ignored, active, was_active);
    return AttachModifierResult(0, modifier);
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

// Linux XP2 RVA 0x232f720
AttachModifierResult ModifierSystem::AttachModifier(const Object& owner, const std::string& name,
                                                     ModifierArguments arguments, bool activate) {
    if (!owner || name.empty()) return AttachModifierResult(2);
    auto definition = GetModifierDefinition(name);
    if (!definition) return AttachModifierResult(1);
    return AttachModifier(owner, definition, std::move(arguments), activate);
}

// Linux XP2 RVA 0x232f810
AttachModifierResult ModifierSystem::AttachModifier(const Object& owner, const Definition& definition,
                                                     ModifierArguments arguments, bool activate) {
    if (!definition) return AttachModifierResult(3);
    if (arguments.empty()) return AttachModifier(owner, definition, activate);
    auto copy = std::make_shared<SimpleModifierDefinition>(
        SimpleModifierDefinition::WithArguments(*definition, std::move(arguments)));
    return AttachModifier(owner, copy, activate);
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
