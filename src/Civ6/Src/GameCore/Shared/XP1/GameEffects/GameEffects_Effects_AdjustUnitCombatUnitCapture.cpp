#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitCombatUnitCapture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitStrengthFromCulturalIdentity.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantStrengthPerAdjacentUnitType.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture>> autoregAdjustUnitCombatUnitCapture;
}
