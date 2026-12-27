#include "FixedPointT.inl"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/Effects/AdjustAttackerStrengthModifier.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAttackerStrengthModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier>> autoregAdjustAttackerStrengthModifier;
}
