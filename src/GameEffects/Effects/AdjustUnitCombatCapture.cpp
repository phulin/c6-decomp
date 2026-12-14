#include "GameEffects/Effects/AdjustUnitCombatCapture.hpp"

#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355cc0
const char* AdjustUnitCombatCapture::GetTypeName() { return "EFFECT_ADJUST_UNIT_COMBAT_CAPTURE"; }

// Linux XP2 RVA 0x2355cd0
void AdjustUnitCombatCapture::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24b36e0
AdjustUnitCombatCapture::AdjustUnitCombatCapture(Simulation::Modifiers::AttachmentBindings& bindings)
    : GameEffects::Effects::UnitEffect(bindings) {}

// Linux XP2 RVA 0x2432ce0
AdjustUnitCombatCapture::~AdjustUnitCombatCapture() = default;

// Linux XP2 RVA 0x2355ce0
bool AdjustUnitCombatCapture::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    m_bCanCaptureCombatUnits = args.GetBooleanValue("CanCapture", false);
    std::string type;
    m_eCapturedUnitType = args.TryGetValue("UnitType", type) ? data_.grants.FindIndex(type.c_str()) : -1;
    return true;
}

// Linux XP2 RVA 0x2355d80
bool AdjustUnitCombatCapture::Apply(const Unit& object) {
    auto* unit = data_.EditSubject(object);
    if (!unit) return false;
    if (!data_.capture) throw std::logic_error("combat capture requires the live capture manager");
    auto& modifiers = data_.capture->modifiers[{unit->GetOwner(), unit->GetID()}];
    Simulation::Combat::SetCaptureCombatUnits(modifiers, m_bCanCaptureCombatUnits);
    m_eCapturedUnitType = data_.grants.players.at(unit->GetOwner()).GetBuildUnit(m_eCapturedUnitType);
    if (m_eCapturedUnitType != -1)
        unit->EditCombatModifiers().SetCapturedCombatUnitType(m_eCapturedUnitType);
    return true;
}

// Linux XP2 RVA 0x2355df0
bool AdjustUnitCombatCapture::Remove(const Unit& object) {
    auto* unit = data_.EditSubject(object);
    if (!unit) return false;
    if (!data_.capture) throw std::logic_error("combat capture requires the live capture manager");
    auto& modifiers = data_.capture->modifiers[{unit->GetOwner(), unit->GetID()}];
    Simulation::Combat::SetCaptureCombatUnits(modifiers, !m_bCanCaptureCombatUnits);
    unit->EditCombatModifiers().SetCapturedCombatUnitType(-1);
    return true;
}

} // namespace GameEffects::Effects
