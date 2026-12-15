#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"

#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Effects/Combat.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "RecycledIDContainer.hpp"
#include "GameEffects/ProposedCombat.hpp"

namespace {
// The native factory owns interface references. Keep the same shared gameplay
// objects and definition behind those references for the lifetime of the call.
struct CombatObjectRef final : GameEffects::IModifierObject {
    explicit CombatObjectRef(Simulation::Modifiers::Object value) : object(std::move(value)) {}
    int GetInstanceId() const override { return object ? object->GetInstanceId() : -1; }
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override { return object ? object->GetTypeId() : Simulation::Modifiers::ObjectTypeId{}; }
    GameEffects::IModifierObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) override {
        return object ? object->QueryInterface(type, report) : nullptr;
    }
    Simulation::Modifiers::Object object;
};

struct CombatDefinitionRef final : Simulation::Modifiers::DefinitionRef {
    CombatDefinitionRef(const Simulation::Combat::ProposalBindings& bindings, Simulation::Modifiers::Definition value)
        : DefinitionRef(std::move(value)), data(bindings) {}
    const Simulation::Combat::ProposalBindings& data;
};
} // namespace

namespace Simulation::Combat {
Modifiers::EffectFactory ProposalBindings::AdjacentUnitFactory(std::uint32_t type) const {
    using namespace GameEffects;
    using Factory = Factories::EffectFactory<Effects::GrantStrengthPerAdjacentUnitType>;
    return {type, [this](const Modifiers::Definition& def, const Modifiers::Object& owner)
        -> std::optional<Modifiers::Effect> {
        if (!effects || !def) return {};
        auto effect = Factory{}.Create({*effects, std::make_shared<CombatDefinitionRef>(*this, def),
                                        std::make_shared<CombatObjectRef>(owner)});
        if (!effect) return {};
        return Modifiers::Effect{
            [effect](int id) { effect->AttachModifier(id); },
            [effect](int id) { effect->DetachModifier(id); },
            [effect](int id) { effect->BeforeUpdate(id); },
            [effect](int id) { effect->AfterUpdate(id); },
            [effect](const auto& subject, int id) { return effect->Apply(std::make_shared<CombatObjectRef>(subject), id); },
            [effect](const auto& subject, int id) { return effect->Remove(std::make_shared<CombatObjectRef>(subject), id); }};
    }, [this](const Modifiers::Definition& def) {
        return int(Factory{}.ValidateDefinition(def ? std::make_shared<CombatDefinitionRef>(*this, def) : nullptr));
    }};
}
} // namespace Simulation::Combat

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236d290
const char * GrantStrengthPerAdjacentUnitType::GetTypeName() {
    return "EFFECT_GRANT_STRENGTH_PER_ADJACENT_UNIT_TYPE";
}

// Linux XP2 RVA 0x236d2a0
void GrantStrengthPerAdjacentUnitType::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x236d2b0
bool GrantStrengthPerAdjacentUnitType::Initialize(const EffectParameters& parameters) {
    m_Owner = parameters.Owner;
    const auto* def = dynamic_cast<const CombatDefinitionRef*>(parameters.Definition.get());
    if (!def) return false;
    const auto* owner = dynamic_cast<const CombatObjectRef*>(m_Owner.get());
    GameEffects::ArgumentProcessor args(def->definition, owner ? owner->object : nullptr);
    args.functions = def->data.functions;
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = parameters.Definition->GetId();
    m_iAmountPerType = args.GetNumericValue("Amount", 0) >> 8;
    std::string name;
    int type = -1;
    if (args.TryGetValue("UnitType", name)) {
        if (def->data.unit_type) type = def->data.unit_type(name);
        else if (def->data.game.grants) type = def->data.game.grants->FindIndex(name.c_str());
    }
    m_eUnitType = GameCore::UnitTypes(type);
    return true;
}

// Linux XP2 RVA 0x236d3e0
void GrantStrengthPerAdjacentUnitType::AttachModifier(int) {}

// Linux XP2 RVA 0x236d3f0
void GrantStrengthPerAdjacentUnitType::DetachModifier(int) {}

// Linux XP2 RVA 0x236d400
void GrantStrengthPerAdjacentUnitType::BeforeUpdate(int) {}

// Linux XP2 RVA 0x236d410
void GrantStrengthPerAdjacentUnitType::AfterUpdate(int) {}

// Linux XP2 RVA 0x236d420
bool GrantStrengthPerAdjacentUnitType::Apply(const ModifierObjectReference& subject, int) {
    const auto* owner = dynamic_cast<const CombatObjectRef*>(m_Owner.get());
    const auto* object = dynamic_cast<const CombatObjectRef*>(subject.get());
    const auto* interface = owner ? dynamic_cast<const Simulation::Modifiers::Events::PlayerInterface*>(
        owner->object.get()) : nullptr;
    auto* proposal = object ? dynamic_cast<GameEffects::Objects::ProposedCombat*>(object->object.get()) : nullptr;
    const auto* player = interface ? interface->GetPlayer() : nullptr;
    if (!player || !proposal || !proposal->Objects()) return false;
    auto& combat = proposal->EditCombat();
    const auto id = player->GetID();
    const auto* participant = combat.PlayerIsAttacking(id) ? combat.attacker : combat.defender;
    if (!participant) return false;
    const auto& grants = proposal->Objects()->world.grants;
    const auto find = [&grants](int owner, unsigned key) -> const GameCore::Unit::Instance* {
        const auto it = grants.players.find(owner);
        return it == grants.players.end() ? nullptr :
            RecycledIDContainer<const GameCore::Unit::Instance>::Find(it->second.units, key);
    };
    const auto* center = find(participant->owner, participant->id);
    if (!center || !center->GetLocation().IsValid()) return false;
    std::uint32_t count = 0;
    const auto& units = grants.occupants;
    for (int dir = 0; dir < 6; ++dir) {
        const auto* plot = grants.game.map->GetAdjacentPlot(center->GetLocation(), dir);
        if (!plot) continue;
        for (int layer = 0; layer < units.GetLayerCount(); ++layer) {
            for (auto key : units.GetUnitsByIndex(plot->GetLocation(), layer)) {
                const GameCore::Player::ComponentID component{std::int16_t(key.owner), 0, key.id};
                if (!component.IsValid()) continue;
                const auto* unit = find(component.owner, component.id);
                if (unit && unit->GetOwner() == id && unit->GetType() == int(m_eUnitType)) ++count;
            }
        }
    }
    m_iCalculatedAmount = int(count * std::uint32_t(m_iAmountPerType));
    combat.AdjustPlayerStrengthModifier(id, m_iCalculatedAmount);
    return true;
}

// Linux XP2 RVA 0x236d6a0
bool GrantStrengthPerAdjacentUnitType::Remove(const GameEffects::ModifierObjectReference&, int) { return true; }

// XP2 pending 0x236d6b0
void GrantStrengthPerAdjacentUnitType::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x236d6b0: push   rbx
    0x236d6b1: mov    rbx,rsi
    0x236d6b4: mov    esi,DWORD PTR [rdi+0x3c]
    0x236d6b7: mov    rdi,rbx
    0x236d6ba: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x236d6bf: mov    rdi,rbx
    0x236d6c2: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x236d6c7: lea    rdx,[rip+0xb2db86]        # 2e9b254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b24>
    0x236d6ce: mov    rdi,rbx
    0x236d6d1: mov    esi,eax
    0x236d6d3: pop    rbx
    0x236d6d4: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    */
    xp2::unimplemented(0x236d6b0);
}

// Linux XP2 RVA 0x236d6e0
bool GrantStrengthPerAdjacentUnitType::GetMetaDataValue(const std::string&, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint&) const { return false; }

// Linux XP2 RVA 0x236d6f0
bool GrantStrengthPerAdjacentUnitType::GetMetaDataValue(const std::string&, GameEffects::ModifierObjectReference, int, std::string&) const { return false; }

// Linux XP2 RVA 0x24348a0
bool GrantStrengthPerAdjacentUnitType::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x24348b0
// Linux XP2 RVA 0x24348e0
GrantStrengthPerAdjacentUnitType::~GrantStrengthPerAdjacentUnitType() = default;

// Linux XP2 RVA 0x24ef4c0
GrantStrengthPerAdjacentUnitType::GrantStrengthPerAdjacentUnitType() = default;

} // namespace GameEffects::Effects
