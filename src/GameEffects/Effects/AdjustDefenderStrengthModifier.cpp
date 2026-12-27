#include "FixedPointT.inl"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/Effects/AdjustDefenderStrengthModifier.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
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
#include "au/GameEffects/Effects/AdjustDefenderStrengthModifier.cpp.h"

#include <cmath>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4340
const char * AdjustDefenderStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_DEFENDER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23a4350
void AdjustDefenderStrengthModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a4360
bool AdjustDefenderStrengthModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = parameters.Definition->GetId();
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_StackPercent = args.GetNumericValue("StackPercent", 100).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a4460
bool AdjustDefenderStrengthModifier::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * proposedCombatInterface = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (proposedCombatInterface) {
        auto * combat = proposedCombatInterface->EditCombat();
        if (combat->DefendingDistrict == nullptr && combat->DefendingUnit == nullptr) {
            return false;
        }

        GameCore::PlayerTypes player = combat->DefendingDistrict != nullptr
            ? combat->DefendingDistrict->GetOwner()
            : combat->DefendingUnit->GetOwner();
        int amount = m_Amount;
        if (m_StackPercent != 100) {
            const int count = m_pGameEffects->GetModifierSystem().GetModifierAffectedByCount(m_ModifierId, object);
            if (count > 0) {
                amount += static_cast<int>(std::pow(
                    static_cast<float>(m_Amount) * (static_cast<float>(m_StackPercent) * 0.01f),
                    static_cast<float>(count)));
            }
        }
        combat->AdjustPlayerStrengthModifier(player, amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a4520
bool AdjustDefenderStrengthModifier::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto * proposedCombatInterface = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (proposedCombatInterface) {
        auto * combat = proposedCombatInterface->EditCombat();
        if (combat->DefendingDistrict == nullptr && combat->DefendingUnit == nullptr) {
            return false;
        }

        GameCore::PlayerTypes player = combat->DefendingDistrict != nullptr
            ? combat->DefendingDistrict->GetOwner()
            : combat->DefendingUnit->GetOwner();
        int amount = m_Amount;
        if (m_StackPercent != 100) {
            int count = m_pGameEffects->GetModifierSystem().GetModifierAffectedByCount(m_ModifierId, object);
            if (count >= 2) {
                --count;
                amount += static_cast<int>(std::pow(
                    static_cast<float>(m_Amount) * (static_cast<float>(m_StackPercent) * 0.01f),
                    static_cast<float>(count)));
            }
        }
        combat->AdjustPlayerStrengthModifier(player, -amount);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDefenderStrengthModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier>> autoregAdjustDefenderStrengthModifier;
}
