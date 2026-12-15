#include "GameEffects/Effects/AdjustUnitCombatCapture.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Instance.hpp"

#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355cc0
const char* AdjustUnitCombatCapture::GetTypeName() { return "EFFECT_ADJUST_UNIT_COMBAT_CAPTURE"; }

// Linux XP2 RVA 0x2355cd0
void AdjustUnitCombatCapture::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24b36e0
AdjustUnitCombatCapture::AdjustUnitCombatCapture() = default;

// Linux XP2 RVA 0x2432ce0
AdjustUnitCombatCapture::~AdjustUnitCombatCapture() = default;

// Linux XP2 RVA 0x2355ce0
bool AdjustUnitCombatCapture::Initialize(const EffectParameters& parameters) {
    auto* services = parameters.GameEffects.units();
    if (!services) return false;
    GameEffects::ArgumentProcessor args(parameters);
    m_bCanCaptureCombatUnits = args.GetBooleanValue("CanCapture", false);
    std::string type;
    m_eCapturedUnitType = args.TryGetValue("UnitType", type) ? services->grants.FindIndex(type.c_str()) : -1;
    return true;
}

// Linux XP2 RVA 0x2355d80
bool AdjustUnitCombatCapture::Apply(UnitReference unit) {
    auto services = unit->unit_services.lock();
    if (!services) return false;
    if (!services->capture) throw std::logic_error("combat capture requires the live capture manager");
    auto& modifiers = services->capture->modifiers[{unit->GetOwner(), unit->GetID()}];
    Simulation::Combat::SetCaptureCombatUnits(modifiers, m_bCanCaptureCombatUnits);
    m_eCapturedUnitType = services->grants.players.at(unit->GetOwner()).GetBuildUnit(m_eCapturedUnitType);
    if (m_eCapturedUnitType != -1)
        unit->EditCombatModifiers().SetCapturedCombatUnitType(m_eCapturedUnitType);
    return true;
}

// Linux XP2 RVA 0x2355df0
bool AdjustUnitCombatCapture::Remove(UnitReference unit) {
    auto services = unit->unit_services.lock();
    if (!services) return false;
    if (!services->capture) throw std::logic_error("combat capture requires the live capture manager");
    auto& modifiers = services->capture->modifiers[{unit->GetOwner(), unit->GetID()}];
    Simulation::Combat::SetCaptureCombatUnits(modifiers, !m_bCanCaptureCombatUnits);
    unit->EditCombatModifiers().SetCapturedCombatUnitType(-1);
    return true;
}

} // namespace GameEffects::Effects
