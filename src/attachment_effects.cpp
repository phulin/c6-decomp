#include "c6/attachment_effects.hpp"

#include "c6/effect_owners.hpp"
#include "c6/starting_grants.hpp"

namespace c6::modifiers {
namespace {

Object PlayerObject(const AttachmentBindings& data, Id id) {
    const auto& game = data.grants.game;
    if (id < 0 || id > game.scratch_id) return {};
    const auto* player = game.GetPlayer(id);
    return player ? data.player_object(*player) : Object{};
}

template<class Action>
bool ForMinorBonus(const AttachmentBindings& data, Id bonus, Action action) {
    const auto& game = data.grants.game;
    bool ok = true;
    for (Id id : game.GetWasEverAliveMinors()) {
        const auto* player = game.GetPlayer(id);
        if (!player || player->GetMinorCivBonus(game.config, data.bonuses) != bonus) continue;
        auto object = data.player_object(*player);
        if (!object || !action(object)) ok = false;
    }
    return ok;
}

template<class Match>
bool ClearFirst(ModifierSystem& system, const Object& owner, Match matches) {
    const auto owned = system.GetModifiersOwnedBy(owner);
    const auto it = std::find_if(owned.begin(), owned.end(), matches);
    if (it == owned.end()) return false;
    system.ClearModifier(*it);
    return true;
}

bool Matches(const initialization::StartingUnit& unit, const AttachmentBindings& data,
             const ModifierSystem* system, std::uint32_t expected) {
    const auto* def = unit.GetDefinition(data.grants);
    if (!def || !system) return false;
    const auto hash = def->promotion_class.empty() ? UINT32_MAX :
        initialization::MakeHash(def->promotion_class.c_str());
    return hash == expected;
}
} // namespace

// Linux XP2 RVA 0x2327cd0
bool BaseEffect::Initialize(const Definition&) { return true; }

// Linux XP2 RVA 0x2327ce0
void BaseEffect::AttachModifier(Id) {}

// Linux XP2 RVA 0x2327cf0
void BaseEffect::DetachModifier(Id) {}

// Linux XP2 RVA 0x2327d00
void BaseEffect::BeforeUpdate(Id) {}

// Linux XP2 RVA 0x2327d10
void BaseEffect::AfterUpdate(Id) {}

// Linux XP2 RVA 0x2327d20
bool BaseEffect::Remove(const Object&) { return false; }

// Linux XP2 RVA 0x2327d30
bool BaseEffect::SupportsRemove() const { return true; }

Effect BindEffect(const std::shared_ptr<BaseEffect>& effect) {
    return {
        [effect](Id id) { effect->AttachModifier(id); },
        [effect](Id id) { effect->DetachModifier(id); },
        [effect](Id id) { effect->BeforeUpdate(id); },
        [effect](Id id) { effect->AfterUpdate(id); },
        [effect](const Object& subject, Id) { return effect->Apply(subject); },
        [effect](const Object& subject, Id) { return effect->Remove(subject); }
    };
}

std::optional<EffectFactory> AttachmentBindings::Factory(std::uint32_t type, std::string_view name) {
    std::function<std::shared_ptr<BaseEffect>()> make;
    if (name == DoNothing::GetTypeName()) make = [] { return std::make_shared<DoNothing>(); };
    else if (name == AttachModifierEffect::GetTypeName())
        make = [this] { return std::make_shared<AttachModifierEffect>(*this); };
    else if (name == AttachModifierIfPromotionClassMatches::GetTypeName())
        make = [this] { return std::make_shared<AttachModifierIfPromotionClassMatches>(*this); };
    else if (name == AttachModifierToMinorCivBonusType::GetTypeName())
        make = [this] { return std::make_shared<AttachModifierToMinorCivBonusType>(*this); };
    else if (name == AttachModifierToPlayerType::GetTypeName())
        make = [this] { return std::make_shared<AttachModifierToPlayerType>(*this); };
    else return {};
    return MakeEffectFactory(type, std::move(make));
}

EffectFactory MakeEffectFactory(std::uint32_t type, std::function<std::shared_ptr<BaseEffect>()> make) {
    return EffectFactory{type,
        [make](const Definition& def, const Object& owner) -> std::optional<Effect> {
            auto effect = make();
            effect->context = owner;
            if (!effect->Initialize(def)) return {};
            return BindEffect(effect);
        },
        [make](const Definition& def) { return make()->Initialize(def) ? 0 : 2; }};
}

// Linux XP2 RVA 0x2327d70
std::string_view DoNothing::GetTypeName() { return "EFFECT_DO_NOTHING"; }

// Linux XP2 RVA 0x2327d90
bool DoNothing::Initialize(const Definition&) { return true; }

// Linux XP2 RVA 0x2327da0
bool DoNothing::Apply(const Object&) { return true; }

// Linux XP2 RVA 0x2327db0
bool DoNothing::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x235eb40
bool CityEffect::Apply(const Object& object) {
    const auto* subject = dynamic_cast<const events::CityInterface*>(object.get());
    auto* city = subject ? subject->GetCity() : nullptr;
    return city && Apply(*city);
}

// Linux XP2 RVA 0x235eb80
bool CityEffect::Remove(const Object& object) {
    const auto* subject = dynamic_cast<const events::CityInterface*>(object.get());
    auto* city = subject ? subject->GetCity() : nullptr;
    return city && Remove(*city);
}

// Linux XP2 RVA 0x235ebc0
bool CityEffect::Remove(found_city::Record&) { return false; }

// Linux XP2 RVA 0x2371be0
bool UnitEffect::Apply(const Object& object) {
    const auto* unit = data_.unit(object);
    return unit && Apply(*unit);
}

// Linux XP2 RVA 0x2371c20
bool UnitEffect::Remove(const Object& object) {
    const auto* unit = data_.unit(object);
    return unit && Remove(*unit);
}

// Linux XP2 RVA 0x2371c60
bool UnitEffect::Remove(const Unit&) { return false; }

// Linux XP2 RVA 0x235e370
std::string_view AttachModifierEffect::GetTypeName() { return "EFFECT_ATTACH_MODIFIER"; }

// Linux XP2 RVA 0x235e3d0
bool AttachModifierEffect::Initialize(const Definition& def) {
    system_ = data_.system;
    id_ = ArgumentProcessor(def, context).GetStringValue("ModifierId", "");
    arguments_ = def->GetArguments();
    std::erase_if(arguments_,
        // Linux XP2 RVA 0x23fcba0
        [](const ArgumentDefinition& arg) { return arg.name == "ModifierId"; });
    return system_ && !id_.empty();
}

// Linux XP2 RVA 0x235e5b0
bool AttachModifierEffect::Apply(const Object& object) {
    return system_ && system_->AttachModifier(object, id_, arguments_, true).code == 0;
}

// Linux XP2 RVA 0x235e650
bool AttachModifierEffect::Remove(const Object& object) {
    return system_ && ClearFirst(*system_, object,
        // Linux XP2 RVA 0x23fcc00
        [this](const Modifier& m) { return m->GetDefinition()->GetId() == id_; });
}

// Linux XP2 RVA 0x235e710
bool AttachModifierEffect::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d8c00
std::string_view AttachModifierIfPromotionClassMatches::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_IF_PROMOTION_CLASS_MATCHES";
}

// Linux XP2 RVA 0x23d8c90
bool AttachModifierIfPromotionClassMatches::Initialize(const Definition& def) {
    system_ = data_.system;
    promotion_class_ = data_.promotion_class ? data_.promotion_class(def) : UINT32_MAX;
    id_ = ArgumentProcessor(def, context).GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d8dc0
bool AttachModifierIfPromotionClassMatches::Apply(const Unit& unit) {
    if (!Matches(unit, data_, system_, promotion_class_)) return false;
    return system_->AttachModifier(data_.unit_object(unit), id_, true).code == 0;
}

// Linux XP2 RVA 0x23d8e90
bool AttachModifierIfPromotionClassMatches::Remove(const Unit& unit) {
    if (!Matches(unit, data_, system_, promotion_class_)) return false;
    return ClearFirst(*system_, data_.unit_object(unit),
        // Linux XP2 RVA 0x2419c10
        [this](const Modifier& m) { return m->GetDefinition()->GetId() == id_; });
}

// Linux XP2 RVA 0x23d8fd0
std::string_view AttachModifierToMinorCivBonusType::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_TO_MINORCIVBONUSTYPE";
}

// Linux XP2 RVA 0x23d9060
bool AttachModifierToMinorCivBonusType::Initialize(const Definition& def) {
    system_ = data_.system;
    ArgumentProcessor args(def, context);
    const auto it = data_.bonuses.indices.find(args.GetStringValue("MinorCivBonusType", ""));
    bonus_ = data_.minor_bonus ? data_.minor_bonus(def) :
        (it == data_.bonuses.indices.end() ? -1 : it->second);
    id_ = args.GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d9190
bool AttachModifierToMinorCivBonusType::Apply(const Object&) {
    return system_ && ForMinorBonus(data_, bonus_, [&](const Object& object) {
        return system_->AttachModifier(object, id_, true).code == 0;
    });
}

// Linux XP2 RVA 0x23d92a0
bool AttachModifierToMinorCivBonusType::Remove(const Object&) {
    return system_ && ForMinorBonus(data_, bonus_, [&](const Object& object) {
        return ClearFirst(*system_, object,
            // Linux XP2 RVA 0x2419cd0
            [this](const Modifier& m) { return m->GetDefinition()->GetId() == id_; });
    });
}

// Linux XP2 RVA 0x23d9440
std::string_view AttachModifierToPlayerType::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_TO_PLAYERTYPE";
}

// Linux XP2 RVA 0x23d94d0
bool AttachModifierToPlayerType::Initialize(const Definition& def) {
    system_ = data_.system;
    ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    player_ = args.GetNumericValue("PlayerType", -256) >> 8;
    id_ = args.GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d9620
bool AttachModifierToPlayerType::Apply(const Object&) {
    if (!system_) return false;
    const auto object = PlayerObject(data_, player_);
    return object && system_->AttachModifier(object, id_, true).code == 0;
}

// Linux XP2 RVA 0x23d96d0
bool AttachModifierToPlayerType::Remove(const Object&) {
    if (!system_) return false;
    const auto object = PlayerObject(data_, player_);
    return object && ClearFirst(*system_, object,
        // Linux XP2 RVA 0x2419d90
        [this](const Modifier& m) { return m->GetDefinition()->GetId() == id_; });
}

} // namespace c6::modifiers
