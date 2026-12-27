#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustAlliancePlayerStrengthModifier.hpp"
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
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustAlliancePlayerStrengthModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a1a40
const char * AdjustAlliancePlayerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_ALLIANCE_PLAYER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23a1a50
void AdjustAlliancePlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a1a60
bool AdjustAlliancePlayerStrengthModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a1b40
bool AdjustAlliancePlayerStrengthModifier::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * alliance = m_Owner->QueryInterface<GameEffects::IAllianceInterface>();
    auto * proposedCombat = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (alliance && proposedCombat) {
        const auto players = alliance->GetAlliance();
        auto * combat = proposedCombat->EditCombat();
        if (combat->HasPlayer(std::get<0>(players)))
            combat->AdjustPlayerStrengthModifier(std::get<0>(players), m_Amount);
        else
            combat->AdjustPlayerStrengthModifier(std::get<1>(players), m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a1bc0
bool AdjustAlliancePlayerStrengthModifier::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto * alliance = m_Owner->QueryInterface<GameEffects::IAllianceInterface>();
    auto * proposedCombat = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (alliance && proposedCombat) {
        const auto players = alliance->GetAlliance();
        auto * combat = proposedCombat->EditCombat();
        if (combat->HasPlayer(std::get<0>(players)))
            combat->AdjustPlayerStrengthModifier(std::get<0>(players), 0 - m_Amount);
        else
            combat->AdjustPlayerStrengthModifier(std::get<1>(players), 0 - m_Amount);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAlliancePlayerStrengthModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>> autoregAdjustAlliancePlayerStrengthModifier;
}
