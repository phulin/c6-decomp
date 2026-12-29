#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustAttackerStrengthModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitStrengthFromCulturalIdentity.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantStrengthPerAdjacentUnitType.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustAttackerStrengthModifier.cpp.h"

#include <cmath>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a1c40
const char * AdjustAttackerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_ATTACKER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23a1c50
void AdjustAttackerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a1c60
bool AdjustAttackerStrengthModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = parameters.Definition->GetId();
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_StackPercent = args.GetNumericValue("StackPercent", 100).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a1d60
bool AdjustAttackerStrengthModifier::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * proposedCombat = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (proposedCombat) {
        auto * combat = proposedCombat->EditCombat();
        if (combat->AttackingDistrict == nullptr && combat->AttackingUnit == nullptr) {
            return false;
        }

        GameCore::PlayerTypes owner = combat->AttackingDistrict != nullptr
            ? combat->AttackingDistrict->GetOwner()
            : combat->AttackingUnit->GetOwner();
        int amount = m_Amount;
        if (m_StackPercent != 100) {
            const int count = m_pGameEffects->GetModifierSystem().GetModifierAffectedByCount(m_ModifierId, object);
            if (count > 0) {
                const float base = float(m_Amount) * (float(m_StackPercent) * 0.01f);
                amount += static_cast<int>(std::pow(base, float(count)));
            }
        }
        combat->AdjustPlayerStrengthModifier(owner, amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a1e20
bool AdjustAttackerStrengthModifier::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto * proposedCombat = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (proposedCombat) {
        auto * combat = proposedCombat->EditCombat();
        if (combat->AttackingDistrict == nullptr && combat->AttackingUnit == nullptr) {
            return false;
        }

        GameCore::PlayerTypes owner = combat->AttackingDistrict != nullptr
            ? combat->AttackingDistrict->GetOwner()
            : combat->AttackingUnit->GetOwner();
        int amount = m_Amount;
        if (m_StackPercent != 100) {
            int count = m_pGameEffects->GetModifierSystem().GetModifierAffectedByCount(m_ModifierId, object);
            if (count >= 2) {
                --count;
                const float base = float(m_Amount) * (float(m_StackPercent) * 0.01f);
                amount += static_cast<int>(std::pow(base, float(count)));
            }
        }
        combat->AdjustPlayerStrengthModifier(owner, -amount);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier>> autoregAdjustAttackerStrengthModifier;
}
