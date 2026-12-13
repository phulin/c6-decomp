#include "c6/governor_effects.hpp"

#include "c6/game_effects_interfaces_objects.hpp"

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

// Linux XP2 RVA 0x23ebc20
modifiers::ObjectTypeId GovernorObject::GetTypeId() const {
    return {{0x07,0xc8,0x46,0x19,0xf8,0x04,0x9a,0x48,0x89,0xe6,0x8a,0x7e,0x1b,0x9b,0x33,0x23}};
}

// Linux XP2 RVA 0x23ebd30
modifiers::events::ObjectInterface* GovernorObject::QueryInterface(const modifiers::ObjectTypeId& type, bool report) {
    using namespace modifiers::events;
    if (type == IGovernorInterface::GetInterfaceTypeId()) return static_cast<GovernorInterface*>(this);
    if (type == ICityInterface::GetInterfaceTypeId()) return static_cast<AssignedCityInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId()) return static_cast<PlayerInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId()) return static_cast<PlotInterface*>(this);
    if (type == ITeamInterface::GetInterfaceTypeId()) return static_cast<TeamInterface*>(this);
    if (report && manager.game_effects && manager.game_effects->unsupported_interface)
        manager.game_effects->unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23ec0b0
bool GovernorObject::Less(const modifiers::ModifierObject& other) const {
    if (other.GetTypeId() != GetTypeId()) return other.GetTypeId() < GetTypeId();
    const auto& rhs = dynamic_cast<const GovernorObject&>(other);
    if (CityOrder{}(component_, rhs.component_)) return true;
    if (CityOrder{}(rhs.component_, component_)) return false;
    if (subtype_ != rhs.subtype_) return subtype_ < rhs.subtype_;
    return subvalue_ < rhs.subvalue_;
}

// Linux XP2 RVA 0x23ec180
bool GovernorObject::Equal(const modifiers::ModifierObject& other) const {
    if (other.GetTypeId() != GetTypeId()) return false;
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

// Linux XP2 RVA 0x23ec410
initialization::Initializer* GovernorObject::EditGame() { return manager.game(); }

// Linux XP2 RVA 0x23ec430
const initialization::Initializer* GovernorObject::GetGame() const { return manager.game(); }

// Linux XP2 RVA 0x23ec2d0
initialization::Player* GovernorObject::EditPlayer() {
    auto* game = EditGame();
    return game ? game->GetPlayerManager().EditValidPlayer(component_.owner) : nullptr;
}

// Linux XP2 RVA 0x23ec360
const initialization::Player* GovernorObject::GetPlayer() const {
    const auto* game = GetGame();
    if (!game || static_cast<Hash>(component_.owner) > initialization::Initializer::scratch_id) return nullptr;
    const auto& players = game->GetPlayerManager();
    return players.GetPlayerToIndex()[component_.owner] == -1 ? nullptr : players.GetPlayer(component_.owner);
}

// Linux XP2 RVA 0x23ec580
PlotCoord GovernorObject::GetPlotLocation() const {
    const auto* plot = GetPlot();
    return plot ? plot->GetLocation() : PlotCoord::Default();
}

// Linux XP2 RVA 0x23ec5f0
Int GovernorObject::GetTeam() const {
    const auto* player = GetPlayer();
    return player ? GetGame()->GetTeam(player->GetID()) : -1;
}

// Linux XP2 RVA 0x23ec620
const std::vector<Int>* GovernorObject::GetTeamPlayers() const {
    const auto team = GetTeam();
    return team == -1 ? nullptr : GetGame()->GetPlayerManager().GetTeamPlayers(team);
}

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
    : manager_(manager) {
    if (manager_.game_effects) throw std::invalid_argument("governor effects already bound");
    for (const auto& row : manager_.rules.modifiers) {
        const auto index = names_.size();
        if (!row.id.empty()) names_.push_back(row.id);
        else if (index < definitions.size() && definitions[index])
            names_.push_back(definitions[index]->GetId());
        else throw std::invalid_argument("missing governor modifier ID");
    }
    auto factory = std::make_shared<modifiers::EffectFactory>();
    factory->type = 0;
    factory->create = [this](const auto& definition, const auto&) -> std::optional<modifiers::Effect> {
        const auto it = std::ranges::find(names_, definition->GetId());
        if (it == names_.end()) return {};
        const auto row = static_cast<std::size_t>(it - names_.begin());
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
    for (const auto& definition : definitions) {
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
    auto it = objects_.find(governor.GetComponentID());
    return it == objects_.end() ? nullptr : it->second;
}

std::shared_ptr<GovernorObject> GovernorEffects::MakeOwner(const Instance& governor) {
    auto& owner = objects_[governor.GetComponentID()];
    if (!owner) {
        owner = std::make_shared<GovernorObject>(manager_, &governor, 0, 0);
        owner->SetInstanceId(next_object_);
        next_object_ = static_cast<Int>(static_cast<Hash>(next_object_) + 1u);
    }
    return owner;
}

void GovernorEffects::Attach(Instance& governor, std::span<const std::size_t> rows) {
    std::vector<modifiers::Definition> selected;
    selected.reserve(rows.size());
    for (auto row : rows)
        if (auto def = system.GetModifierDefinition(names_.at(row))) selected.push_back(def);
    if (selected.empty()) return;
    const auto owner = MakeOwner(governor);
    for (const auto& def : selected) system.AttachModifier(owner, def, true);
}

void GovernorEffects::Detach(const Instance& governor) {
    const auto owner = MakeOwner(governor);
    objects_.erase(governor.GetComponentID());
    system.ObjectDestroyed(owner);
}

void GovernorEffects::Clear() {
    auto objects = std::exchange(objects_, {});
    for (const auto& [_, object] : objects) system.ObjectDestroyed(object);
}

} // namespace c6::governors

#if 0 // XP2 scaffold
// GameEffects::Objects::Governor
// XP2 pending 0x23ebc00
c6::governors::GovernorObject::~GovernorObject() {
    throw "TODO: reconstruct 0x23ebc00";
}
// XP2 pending 0x23ebeb0
std::__1::string c6::governors::GovernorObject::ToString() const {
    throw "TODO: reconstruct 0x23ebeb0";
}
// XP2 pending 0x23ebc40
std::__1::string c6::governors::GovernorObject::GetTypeName() const {
    throw "TODO: reconstruct 0x23ebc40";
}
// XP2 pending 0x23ebc80
std::__1::string c6::governors::GovernorObject::GetName() const {
    throw "TODO: reconstruct 0x23ebc80";
}
#endif // XP2 scaffold
