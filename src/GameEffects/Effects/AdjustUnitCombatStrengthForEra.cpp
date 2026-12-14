#include "GameEffects/Effects/AdjustUnitCombatStrengthForEra.hpp"

#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/WorldTurn.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Combat/Ranged.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23561a0
const char* AdjustUnitCombatStrengthForEra::GetTypeName() { return "EFFECT_ADJUST_UNIT_COMBAT_STRENGTH_FOR_ERA"; }

// Linux XP2 RVA 0x23561b0
void AdjustUnitCombatStrengthForEra::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24b41a0
AdjustUnitCombatStrengthForEra::AdjustUnitCombatStrengthForEra(Simulation::Modifiers::AttachmentBindings& bindings)
    : GameEffects::Effects::UnitEffect(bindings) {}

// Linux XP2 RVA 0x2432d20
AdjustUnitCombatStrengthForEra::~AdjustUnitCombatStrengthForEra() = default;

// Linux XP2 RVA 0x23561c0
bool AdjustUnitCombatStrengthForEra::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_iAncientEraAmount = args.GetNumericValue("AncientEraAmount", 0) >> 8;
    m_iClassicalEraAmount = args.GetNumericValue("ClassicalEraAmount", 0) >> 8;
    m_iMedievalEraAmount = args.GetNumericValue("MedievalEraAmount", 0) >> 8;
    m_iRenaissanceEraAmount = args.GetNumericValue("RenaissanceEraAmount", 0) >> 8;
    m_iIndustrialEraAmount = args.GetNumericValue("IndustrialEraAmount", 0) >> 8;
    m_iModernEraAmount = args.GetNumericValue("ModernEraAmount", 0) >> 8;
    m_iAtomicEraAmount = args.GetNumericValue("AtomicEraAmount", 0) >> 8;
    m_iInformationEraAmount = args.GetNumericValue("InformationEraAmount", 0) >> 8;
    m_iFutureEraAmount = args.GetNumericValue("FutureEraAmount", 0) >> 8;
    const auto type = args.GetStringValue("Type", "");
    m_eType = static_cast<StrengthTypes>(type == "RANGED" ? 2 : type == "BOMBARD" ? 3 : type == "ANTIAIR" ? 4 : 1);
    return true;
}

// Linux XP2 RVA 0x2356720
int AdjustUnitCombatStrengthForEra::GetEraAmount(const Unit&) const {
    auto& game = data_.grants.game;
    auto* eras = game.components ? Simulation::Components::ErasComponent::Edit(*game.components) : nullptr;
    if (!eras) throw std::logic_error("era strength requires game eras");
    auto index = eras->GetCurrentEra();
    if (index == -1 || index == 0) index = eras->GetFirstEra();
    if (std::uint32_t(index) >= game.config.eras.size()) return 0;
    switch (game.config.eras[index].type) {
    case 0x91a5c357: return m_iAncientEraAmount;
    case 0x53804a82: return m_iClassicalEraAmount;
    case 0xe7d909fe: return m_iMedievalEraAmount;
    case 0x3293c0c9: return m_iRenaissanceEraAmount;
    case 0xa503a0d0: return m_iIndustrialEraAmount;
    case 0x1a436c9a: return m_iModernEraAmount;
    case 0x74246bec: return m_iAtomicEraAmount;
    case 0xf63c800a: return m_iInformationEraAmount;
    case 0x81393e1d: return m_iFutureEraAmount;
    default: return 0;
    }
}

bool AdjustUnitCombatStrengthForEra::Change(const Unit& object, int delta) {
    if (!delta) return true;
    auto* unit = data_.EditSubject(object);
    if (!unit) return false;
    auto& roster = data_.grants.players.at(unit->owner);
    auto& moving = roster.grants->players.at(unit->owner).movement.units.at(unit->id);
    Simulation::TurnUnit turn{moving, unit->health, unit->operations};
    switch (static_cast<int>(m_eType)) {
    case 1: turn.ChangeCombatStrengthModifier(delta); break;
    case 2:
        turn.ranged_modifier = unit->hero_ranged_modifier;
        turn.ChangeRangedStrengthModifier(delta);
        unit->hero_ranged_modifier = turn.ranged_modifier;
        break;
    case 3: unit->EditCombatModifiers().ChangeBombardStrengthModifier(delta); break;
    case 4: {
        if (!data_.combat_world) throw std::logic_error("anti-air strength requires combat actors");
        auto& actor = data_.combat_world->actor(moving);
        if (&actor.xp.state.unit != unit) return false;
        Simulation::Combat::ChangeAntiAirStrengthModifier(actor, delta);
        break;
    }
    }
    return true;
}

// Linux XP2 RVA 0x2356690
bool AdjustUnitCombatStrengthForEra::Apply(const Unit& object) {
    return Change(object, GetEraAmount(object));
}

// Linux XP2 RVA 0x2356810
bool AdjustUnitCombatStrengthForEra::Remove(const Unit& object) {
    return Change(object, static_cast<int>(0u - std::uint32_t(GetEraAmount(object))));
}

} // namespace GameEffects::Effects
