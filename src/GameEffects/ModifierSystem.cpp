#include "GameEffects/FactoryRepository.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"

#include <bit>
#include <unordered_set>

namespace GameEffects {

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

} // namespace GameEffects

namespace GameEffects {

// Linux XP2 RVA 0x233b150
ModifierFlags::ModifierFlags() : permanent(false), run_once(false), new_only(false), repeatable(false) {}

// Linux XP2 RVA 0x233b160
SimpleModifierDefinition::SimpleModifierDefinition(ModifierId&& name, ModifierTypeId kind,
        const ModifierFlags& flags, ArgumentList&& args, RequirementSetId&& owner, RequirementSetId&& subject,
        std::uint16_t owner_count, std::uint16_t subject_count)
    : id(std::move(name)), permanent(flags.permanent), run_once(flags.run_once), new_only(flags.new_only),
      repeatable(flags.repeatable), owner_limit(owner_count), subject_limit(subject_count),
      owner_set(std::move(owner)), subject_set(std::move(subject)), type(kind), arguments(std::move(args)) {}

SimpleModifierDefinition SimpleModifierDefinition::Create(std::string name, std::uint32_t kind,
        const Simulation::Modifiers::ModifierFlags& flags, Simulation::Modifiers::ModifierArguments args, std::string owner, std::string subject,
        std::uint16_t owner_count, std::uint16_t subject_count) {
    return {std::move(name), kind, flags, std::move(args), std::move(owner), std::move(subject),
            owner_count, subject_count};
}

// Linux XP2 RVA 0x233b240
SimpleModifierDefinition SimpleModifierDefinition::WithArguments(const SimpleModifierDefinition& base,
                                                                 Simulation::Modifiers::ModifierArguments overrides) {
    // The override constructor initializes the flags anew and copies only the first three.
    Simulation::Modifiers::ModifierFlags flags;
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
const Simulation::Modifiers::ModifierArguments& SimpleModifierDefinition::GetArguments() const { return arguments; }

// Linux XP2 RVA 0x233b590
Simulation::Modifiers::ModifierArguments& SimpleModifierDefinition::EditArguments() { return arguments; }

// Linux XP2 RVA 0x233b510
std::uint32_t SimpleModifierDefinition::GetTypeId() const { return type; }

// Linux XP2 RVA 0x2331590
AttachModifierResult::AttachModifierResult(Simulation::Modifiers::Id code) : code(code) {}

// Linux XP2 RVA 0x23315a0
AttachModifierResult::AttachModifierResult(Simulation::Modifiers::Id code, Simulation::Modifiers::Modifier modifier)
    : code(code), modifier(std::move(modifier)) {}

} // namespace GameEffects

namespace GameEffects::Factories {

// Linux XP2 RVA 0x2327dc0
DynamicModifierFactory::DynamicModifierFactory(Simulation::Modifiers::Resolve resolve, std::shared_ptr<Simulation::Modifiers::CollectionFactory> collection,
                                               std::shared_ptr<Simulation::Modifiers::EffectFactory> effect, GameEffects::Instance* gameEffects)
    : m_GameEffects(gameEffects), resolve(std::move(resolve)), collection(std::move(collection)), effect(std::move(effect)) {}

// Linux XP2 RVA 0x2327e00
Simulation::Modifiers::Modifier DynamicModifierFactory::Create(const Simulation::Modifiers::Object& object, const Simulation::Modifiers::Definition& definition,
                                         std::function<void(Simulation::Modifiers::Id)> clear) const {
    auto primary = object->GetPrimaryObject();
    std::shared_ptr<GameEffects::Collections::SimpleCollection> items;
    if (collection) {
        items = collection->create(primary);
        if (!items) return {};
    }
    if (!effect) return {};
    auto instance = effect->create(definition, primary);
    if (!instance) return {};
    using Modifier = GameEffects::Modifiers::DynamicModifier;
    return std::allocate_shared<Modifier>(GameEffects::Memory::Allocator<Modifier>{}, object, definition,
        std::move(*instance), Simulation::Modifiers::Set{}, resolve, std::move(items), std::move(clear), m_GameEffects);
}

// Linux XP2 RVA 0x2328270
Simulation::Modifiers::Id DynamicModifierFactory::ValidateDefinition(const Simulation::Modifiers::Definition& definition) const {
    // Host bindings may supply only an effect type, without a validation implementation.
    return effect && effect->validate ? effect->validate(definition) : 1;
}

// Linux XP2 RVA 0x2328290
std::uint32_t DynamicModifierFactory::GetCollectionTypeId() const {
    return collection ? collection->type : 0;
}

// Linux XP2 RVA 0x23282b0
std::uint32_t DynamicModifierFactory::GetEffectTypeId() const { return effect ? effect->type : 0; }

} // namespace GameEffects::Factories

namespace GameEffects {

// Linux XP2 RVA 0x241ba10
std::shared_ptr<GameEffects::Factories::DynamicModifierFactory> ModifierLibrary::GetModifierFactoryByType(std::uint32_t type) const {
    const auto it = factories.find(type);
    return it == factories.end() ? nullptr : it->second;
}

// Linux XP2 RVA 0x241b900
bool ModifierLibrary::Register(std::uint32_t type, const std::shared_ptr<GameEffects::Factories::DynamicModifierFactory>& factory) {
    using Repository = GameEffects::FactoryRepository<std::uint32_t, std::shared_ptr<GameEffects::Factories::DynamicModifierFactory>>;
    return Repository::Register(factories, type, factory);
}

// Linux XP2 RVA 0x232eca0
void ModifierLibrary::Initialize(const Simulation::Modifiers::ModifierRegistry& registry) {
    const auto owner = GameCore::Utilities::MakeHash("COLLECTION_OWNER");
    for (const auto& row : registry.rows) {
        std::shared_ptr<Simulation::Modifiers::CollectionFactory> collection;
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
        Register(row.type, std::make_shared<GameEffects::Factories::DynamicModifierFactory>(registry.resolve, collection, *effect, m_GameEffects));
    }
}

// Linux XP2 RVA 0x2328cf0
void ModifierSystem::Initialize(const Simulation::Modifiers::ModifierRegistry& registry) {
    library_.Initialize(registry);
    library_.owner_type = GameCore::Utilities::MakeHash("COLLECTION_OWNER");
}

} // namespace GameEffects

namespace Simulation::Modifiers {

// Linux XP2 RVA 0x20ea2f0
std::uint32_t HashSequence(std::string_view key) {
    std::uint32_t hash = 0x811c9dc5;
    for (unsigned char byte : key) hash = (hash ^ byte) * 0x1000193;
    return hash;
}

}

namespace GameEffects {

// Linux XP2 RVA 0x232f120
std::vector<Simulation::Modifiers::Definition> ModifierSystem::GetModifierDefinitions() const {
    // Replay the MSVC2012 table order only when enumerating. Each new bucket
    // goes at the end of the list, each collision at the front of its bucket.
    std::vector<std::vector<Simulation::Modifiers::Definition>> buckets(8);
    std::vector<std::size_t> order;
    const auto insert = [&](const Simulation::Modifiers::Definition& def) {
        const auto key = Simulation::Modifiers::HashSequence(def->GetId()) & (buckets.size() - 1);
        auto& bucket = buckets[key];
        if (bucket.empty()) order.push_back(key);
        bucket.push_back(def);
    };
    std::vector<Simulation::Modifiers::Definition> result;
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
ModifierSystem::ModifierSystem(Instance& gameEffects) : m_GameEffects(&gameEffects), library_(gameEffects) {}

// Linux XP2 RVA 0x232f070
Simulation::Modifiers::Id ModifierSystem::GetNextModifierId() const { return next_; }

// Linux XP2 RVA 0x232f080
void ModifierSystem::SetNextModifierId(Simulation::Modifiers::Id id) { next_ = id; }

// Linux XP2 RVA 0x232f090
ModifierLibrary& ModifierSystem::GetLibrary() { return library_; }

// Registry callers can hold immutable definitions. Only replace the stored
// reference when the native factory actually adds a default.
static Simulation::Modifiers::Definition ExtendedDefinition(
        const Factories::DynamicModifierFactory& factory, Simulation::Modifiers::Definition definition) {
    if (factory.extend_arguments) factory.extend_arguments(definition);
    if (factory.effect && factory.effect->native) {
        auto copy = std::make_shared<SimpleModifierDefinition>(*definition);
        ModifierDefinitionReference editable = copy;
        if (factory.ExtendArguments(editable)) return copy;
    }
    return definition;
}

// Linux XP2 RVA 0x232f0a0
void ModifierSystem::AddModifierDefinition(const Simulation::Modifiers::Definition& definition) {
    const auto factory = library_.GetModifierFactoryByType(definition->GetTypeId());
    auto stored = factory ? ExtendedDefinition(*factory, definition) : definition;
    if (definitions_.emplace(stored->GetId(), stored).second)
        definition_insertion_.push_back(std::move(stored));
}

// Linux XP2 RVA 0x232f1e0
Simulation::Modifiers::Definition ModifierSystem::GetModifierDefinition(const std::string& name) const {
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
AttachModifierResult ModifierSystem::AttachModifier(const Simulation::Modifiers::Object& owner, const std::string& name,
                                                     bool activate) {
    if (!owner || name.empty()) return AttachModifierResult(2);
    auto definition = GetModifierDefinition(name);
    if (!definition) return AttachModifierResult(1);
    return AttachModifier(owner, definition, activate);
}

// Linux XP2 RVA 0x232fa90
AttachModifierResult ModifierSystem::AttachModifierWithState(const Simulation::Modifiers::Object& owner, Simulation::Modifiers::Definition definition,
    Simulation::Modifiers::Objects subjects, Simulation::Modifiers::Objects tracked, const Simulation::Modifiers::Objects& ignored, bool active, bool was_active, Simulation::Modifiers::Id id) {
    if (!owner || !definition) return AttachModifierResult(3);
    const auto limit = definition->GetOwnerStackLimit();
    if (limit && GetModifierOwnedByCount(definition->GetId(), owner) >= limit)
        return AttachModifierResult(4);
    const auto factory = library_.GetModifierFactoryByType(definition->GetTypeId());
    if (!factory) return AttachModifierResult(1);
    definition = ExtendedDefinition(*factory, definition);
    auto modifier = factory->Create(owner, definition, [this, lifetime = std::weak_ptr(lifetime_)](Simulation::Modifiers::Id id) {
        if (!lifetime.expired()) ClearModifier(id);
    });
    if (!modifier) return AttachModifierResult(factory->ValidateDefinition(definition) == 2 ? 2 : 3);
    modifier->SetInstanceId(id);
    instances_.emplace(modifier->GetInstanceId(), modifier);
    modifier->LoadState(std::move(subjects), std::move(tracked), ignored, active, was_active);
    return AttachModifierResult(0, modifier);
}

// Linux XP2 RVA 0x232f380
AttachModifierResult ModifierSystem::AttachModifier(const Simulation::Modifiers::Object& owner, const Simulation::Modifiers::Definition& definition,
                                                     bool activate) {
    if (!owner || !definition) return AttachModifierResult(3);
    const auto limit = definition->GetOwnerStackLimit();
    if (limit && GetModifierOwnedByCount(definition->GetId(), owner) >= limit)
        return AttachModifierResult(4);
    const auto factory = library_.GetModifierFactoryByType(definition->GetTypeId());
    if (!factory) return AttachModifierResult(1);
    auto modifier = factory->Create(owner, definition, [this, lifetime = std::weak_ptr(lifetime_)](Simulation::Modifiers::Id id) {
        if (!lifetime.expired()) ClearModifier(id);
    });
    if (!modifier) return AttachModifierResult(factory->ValidateDefinition(definition) == 2 ? 2 : 3);
    const auto id = next_;
    next_ = std::bit_cast<Simulation::Modifiers::Id>(static_cast<std::uint32_t>(id) + 1u);
    modifier->SetInstanceId(id);
    instances_.emplace(modifier->GetInstanceId(), modifier);
    if (activate) modifier->Activate();
    return AttachModifierResult(0, modifier);
}

// Linux XP2 RVA 0x232f720
AttachModifierResult ModifierSystem::AttachModifier(const Simulation::Modifiers::Object& owner, const std::string& name,
                                                     Simulation::Modifiers::ModifierArguments arguments, bool activate) {
    if (!owner || name.empty()) return AttachModifierResult(2);
    auto definition = GetModifierDefinition(name);
    if (!definition) return AttachModifierResult(1);
    return AttachModifier(owner, definition, std::move(arguments), activate);
}

// Linux XP2 RVA 0x232f810
AttachModifierResult ModifierSystem::AttachModifier(const Simulation::Modifiers::Object& owner, const Simulation::Modifiers::Definition& definition,
                                                     Simulation::Modifiers::ModifierArguments arguments, bool activate) {
    if (!definition) return AttachModifierResult(3);
    if (arguments.empty()) return AttachModifier(owner, definition, activate);
    auto copy = std::make_shared<SimpleModifierDefinition>(
        SimpleModifierDefinition::WithArguments(*definition, std::move(arguments)));
    return AttachModifier(owner, copy, activate);
}

// Linux XP2 RVA 0x232f920
Simulation::Modifiers::Id ModifierSystem::GetModifierOwnedByCount(const std::string& name, const Simulation::Modifiers::Object& object) const {
    if (!object) return 0;
    Simulation::Modifiers::Id count = 0;
    for (const auto& [id, modifier] : instances_) {
        if (!modifier || modifier->GetDefinition()->GetId() != name) continue;
        const auto& owner = modifier->GetOwner();
        if (owner && owner->Equal(*object)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2330750
Simulation::Modifiers::Modifier ModifierSystem::GetModifier(Simulation::Modifiers::Id id) const {
    const auto it = instances_.find(id);
    return it == instances_.end() ? nullptr : it->second;
}

// Linux XP2 RVA 0x2331100
Simulation::Modifiers::Modifiers ModifierSystem::GetAllModifiers() const {
    Simulation::Modifiers::Modifiers result;
    for (const auto& [_, instance] : instances_) result.push_back(instance);
    return result;
}

// Linux XP2 RVA 0x2331200
Simulation::Modifiers::Modifiers ModifierSystem::GetModifiersAffecting(const Simulation::Modifiers::Object& object) const {
    Simulation::Modifiers::Modifiers result;
    if (!object) return result;
    std::vector<Simulation::Modifiers::Id> ids;
    object->GetModifiersAffecting(ids);
    for (Simulation::Modifiers::Id id : ids) result.push_back(GetModifier(id));
    return result;
}

// Linux XP2 RVA 0x2331310
Simulation::Modifiers::Modifiers ModifierSystem::GetModifiersOwnedBy(const Simulation::Modifiers::Object& object) const {
    Simulation::Modifiers::Modifiers result;
    if (!object) return result;
    for (Simulation::Modifiers::Id id : object->GetOwnedModifiers())
        if (auto instance = GetModifier(id)) result.push_back(std::move(instance));
    return result;
}

// Linux XP2 RVA 0x2331400
Simulation::Modifiers::Modifiers ModifierSystem::GetModifiersReferencing(const Simulation::Modifiers::Object& object) const {
    Simulation::Modifiers::Modifiers result;
    for (const auto& [_, instance] : instances_)
        if (instance->References(object)) result.push_back(instance);
    return result;
}

// Linux XP2 RVA 0x23307b0
void ModifierSystem::ClearModifier(const Simulation::Modifiers::Modifier& modifier) {
    if (modifier) ClearModifier(modifier->GetInstanceId());
}

// Linux XP2 RVA 0x2331050
bool ModifierSystem::ClearModifier(Simulation::Modifiers::Id id) {
    const auto it = instances_.find(id);
    if (it == instances_.end()) return false;
    auto held = it->second;
    instances_.erase(it);
    return true;
}

// Linux XP2 RVA 0x2330fd0
void ModifierSystem::ClearModifiers(const Simulation::Modifiers::Object& owner) {
    if (!owner) return;
    const auto ids = owner->GetOwnedModifiers();
    for (Simulation::Modifiers::Id id : ids) ClearModifier(id);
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
void ModifierSystem::ObjectDestroyed(const Simulation::Modifiers::Object& object) {
    if (!object) return;
    ClearModifiers(object);
    object->GetOnDestroyed().Emit(object);
}

} // namespace GameEffects
