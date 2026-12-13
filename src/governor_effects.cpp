#include "c6/governor_effects.hpp"

#include <stdexcept>

namespace c6::governors {

// Linux XP2 RVA 0x276d070
Hash Instance::GetID() const { return id; }

// Linux XP2 RVA 0x211e0d0
Int Instance::GetType() const { return type; }

// Linux XP2 RVA 0x242fd90
CityID Instance::GetComponentID() const { return {owner, id}; }

// Linux XP2 RVA 0x2b09f70
const Instance* Governors::GetGovernorByID(Hash id) const {
    for (const auto& [_, g] : instances) if (g.GetID() == id) return &g;
    return nullptr;
}

// Linux XP2 RVA 0x2b0a0d0
Instance* Governors::EditGovernorByID(Hash id) {
    for (auto& [_, g] : instances) if (g.GetID() == id) return &g;
    return nullptr;
}

// Linux XP2 RVA 0x2b0c8b0
const Site* Governors::GetAssignedCity(const Instance* governor) const {
    return governor ? find(governor->assigned) : nullptr;
}

// Linux XP2 RVA 0x2b0c8e0
Site* Governors::EditAssignedCity(Instance* governor) {
    return governor ? find(governor->assigned) : nullptr;
}

// Linux XP2 RVA 0x23ebac0
GovernorObject::GovernorObject(Governors& manager, const Instance* governor, Int subtype, Int subvalue)
    : ModifierObject(-1), manager(manager), component_(governor ? governor->GetComponentID() : unassigned),
      subtype_(subtype), subvalue_(subvalue) {}

// Linux XP2 RVA 0x23ec0b0
bool GovernorObject::Less(const modifiers::ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const GovernorObject*>(&other);
    if (!rhs) return ModifierObject::Less(other);
    if (CityOrder{}(component_, rhs->component_)) return true;
    if (CityOrder{}(rhs->component_, component_)) return false;
    if (subtype_ != rhs->subtype_) return subtype_ < rhs->subtype_;
    return subvalue_ < rhs->subvalue_;
}

// Linux XP2 RVA 0x23ec180
bool GovernorObject::Equal(const modifiers::ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const GovernorObject*>(&other);
    return rhs && component_ == rhs->component_ && subtype_ == rhs->subtype_ && subvalue_ == rhs->subvalue_;
}

// Linux XP2 RVA 0x23ec200
const Instance* GovernorObject::GetGovernor() const {
    return manager.player.id == component_.owner ? manager.GetGovernorByID(component_.id) : nullptr;
}

// Linux XP2 RVA 0x23ec300
Instance* GovernorObject::EditGovernor() {
    return manager.player.id == component_.owner ? manager.EditGovernorByID(component_.id) : nullptr;
}

// Linux XP2 RVA 0x23ebce0
const Site* GovernorObject::GetCity() const {
    const auto* governor = GetGovernor();
    return governor ? manager.GetAssignedCity(governor) : nullptr;
}

// Linux XP2 RVA 0x23ec280
Site* GovernorObject::EditCity() {
    auto* governor = EditGovernor();
    return governor ? manager.EditAssignedCity(governor) : nullptr;
}

// Linux XP2 RVA 0x23ec250
bool GovernorObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23ec260
Int GovernorObject::GetGovernorSubType() const { return subtype_; }

// Linux XP2 RVA 0x23ec270
Int GovernorObject::GetGovernorSubValue() const { return subvalue_; }

// Linux XP2 RVA 0x23ec3a0
CityID GovernorObject::GetCityComponentId() const {
    const auto* city = GetCity();
    return city ? city->key() : unassigned;
}

// Linux XP2 RVA 0x23ec470
CityID GovernorObject::GetGovernorComponentId() const { return component_; }

// Linux XP2 RVA 0x23ec4b0
Int GovernorObject::GetGovernorType() const {
    const auto* governor = GetGovernor();
    return governor ? governor->GetType() : -1;
}

// Linux XP2 RVA 0x23ec500
Int GovernorObject::GetPlayerId() const { return component_.owner; }

// Linux XP2 RVA 0x23ec520
const Map::Plot* GovernorObject::GetPlot() const {
    const auto* city = GetCity();
    return city && manager.world.map ? manager.world.map->GetPlot(city->identity.location) : nullptr;
}

// Linux XP2 RVA 0x23ec550
Int GovernorObject::GetPlotIndex() const {
    const auto* plot = GetPlot();
    return plot ? plot->index : -1;
}

// Linux XP2 RVA 0x23ec5d0
bool GovernorObject::IsFixedLocation() const { return false; }

namespace {
bool Dispatch(const modifiers::Object& subject, std::size_t row, bool remove) {
    auto* owner = dynamic_cast<GovernorObject*>(subject.get());
    if (!owner) return false;
    auto* governor = owner->EditGovernor();
    return governor && ApplyGovernorRow(owner->manager, *governor, owner->EditCity(), row, remove);
}
} // namespace

GovernorEffects::GovernorEffects(Governors& manager, std::vector<modifiers::Definition> definitions,
                                 modifiers::Resolve resolve)
    : manager_(manager), definitions_(std::move(definitions)) {
    if (manager_.game_effects || definitions_.size() != manager_.rules.modifiers.size())
        throw std::invalid_argument("expected one definition for each governor modifier");
    auto factory = std::make_shared<modifiers::EffectFactory>();
    factory->type = 0;
    factory->create = [this](const auto& definition, const auto&) -> std::optional<modifiers::Effect> {
        const auto it = std::ranges::find(definitions_, definition);
        if (it == definitions_.end()) return {};
        const auto row = static_cast<std::size_t>(it - definitions_.begin());
        modifiers::Effect effect;
        effect.apply = [row](const auto& obj, Int) { return Dispatch(obj, row, false); };
        effect.remove = [row](const auto& obj, Int) { return Dispatch(obj, row, true); };
        return effect;
    };
    factory->validate = [](const auto&) { return 1; };
    auto owner = std::make_shared<modifiers::CollectionFactory>();
    owner->type = 0;
    owner->create = [](const auto& object) {
        auto result = std::make_shared<modifiers::Owner>();
        result->Initialize(object);
        return result;
    };
    auto dynamic = std::make_shared<modifiers::DynamicModifierFactory>(std::move(resolve),owner,factory);
    for (const auto& definition : definitions_) {
        if (!definition || definition->GetId().empty())
            throw std::invalid_argument("missing governor modifier ID");
        system.GetLibrary().factories.emplace(definition->GetTypeId(),dynamic);
        system.AddModifierDefinition(definition);
    }
    manager_.game_effects = this;
}

GovernorEffects::~GovernorEffects() {
    Clear();
    manager_.game_effects = nullptr;
}

std::shared_ptr<GovernorObject> GovernorEffects::Find(const Instance& governor) const {
    auto it = objects_.find(governor.GetID());
    return it == objects_.end() ? nullptr : it->second;
}

void GovernorEffects::Attach(Instance& governor, std::size_t row) {
    auto& owner = objects_[governor.GetID()];
    if (!owner) {
        owner = std::make_shared<GovernorObject>(manager_, &governor, 0, 0);
        owner->SetInstanceId(next_object_++);
    }
    system.AttachModifier(owner, definitions_.at(row)->GetId(), true);
}

void GovernorEffects::Detach(const Instance& governor) {
    auto node = objects_.extract(governor.GetID());
    if (node) system.ObjectDestroyed(node.mapped());
}

void GovernorEffects::Clear() {
    auto objects = std::exchange(objects_, {});
    for (const auto& [_, object] : objects) system.ObjectDestroyed(object);
}

} // namespace c6::governors
