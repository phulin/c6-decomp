#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/Effects/AdjustUnitCombatUnitCapture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitCombatUnitCapture.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9010
const char * AdjustUnitCombatUnitCapture::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_COMBAT_UNIT_CAPTURE";
}

// Linux XP2 RVA 0x23a9020
void AdjustUnitCombatUnitCapture::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a9030
bool AdjustUnitCombatUnitCapture::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = parameters.Definition->GetId();
    m_bCanCapture = args.GetBooleanValue("CanCapture", false);
    m_eCapturedUnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23a9140
bool AdjustUnitCombatUnitCapture::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * owner = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    auto * proposedCombat = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (proposedCombat) {
        owner->GetPlayer();
        auto * combat = proposedCombat->EditCombat();
        combat->SetCaptureCombatUnits(m_bCanCapture);
        combat->SetCaptureUnitType(m_eCapturedUnitType);
    }
    return true;
}

// Linux XP2 RVA 0x23a91a0
bool AdjustUnitCombatUnitCapture::Remove(const GameEffects::ModifierObjectReference & object, int) {
    m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    auto * proposedCombat = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    object->QueryInterface<GameEffects::IPlotInterface>();
    if (proposedCombat) {
        auto * combat = proposedCombat->EditCombat();
        combat->SetCaptureCombatUnits(!m_bCanCapture);
        combat->SetCaptureUnitType(m_eCapturedUnitType);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitCombatUnitCapture.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture>> autoregAdjustUnitCombatUnitCapture;
}
