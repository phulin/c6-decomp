#include "FixedPointT.inl"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a98f0
const char * AdjustUnitStrengthFromCulturalIdentity::GetTypeName() { return "EFFECT_ADJUST_UNIT_STRENGTH_FROM_CITY_CULTURAL_IDENTITY"; }

// Linux XP2 RVA 0x23a9900
void AdjustUnitStrengthFromCulturalIdentity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a9910
bool AdjustUnitStrengthFromCulturalIdentity::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = parameters.Definition->GetId();
    m_iMaxAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_iThresholdPercent = args.GetNumericValue("ThresholdPercent", 100).AsInt();
    m_iCalculatedAmount = 0;
    return true;
}

// Linux XP2 RVA 0x23a9a60
bool AdjustUnitStrengthFromCulturalIdentity::Apply(
    const GameEffects::ModifierObjectReference & object, int) {
    auto * playerInterface = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    auto * proposedCombatInterface = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    auto * plotInterface = object->QueryInterface<GameEffects::IPlotInterface>();
    if (playerInterface && proposedCombatInterface && plotInterface) {
        const auto * plot = plotInterface->GetPlot();
        int amount = 0;
        if (plot->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
            const auto * city = GameCore::City::CManager::GetCity(
                plot->GetCityAttributes().GetOwningCity());
            if (city) {
                int identityPercent = city->GetCulturalIdentity()
                    .GetAccumulatedIdentityPercent(playerInterface->GetPlayerId()).AsInt();
                if (m_iThresholdPercent > 0) {
                    if (identityPercent > m_iThresholdPercent) identityPercent = m_iThresholdPercent;
                    amount = identityPercent * m_iMaxAmount / m_iThresholdPercent;
                }
            }
        }
        const auto * player = playerInterface->GetPlayer();
        auto * combat = proposedCombatInterface->EditCombat();
        combat->AdjustPlayerStrengthModifier(player->GetID(), amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a9b80
bool AdjustUnitStrengthFromCulturalIdentity::Remove(
    const GameEffects::ModifierObjectReference & object, int) {
    auto * playerInterface = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    auto * proposedCombatInterface = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    auto * plotInterface = object->QueryInterface<GameEffects::IPlotInterface>();
    if (playerInterface && proposedCombatInterface && plotInterface) {
        const auto * plot = plotInterface->GetPlot();
        int amount = 0;
        if (plot->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
            const auto * city = GameCore::City::CManager::GetCity(
                plot->GetCityAttributes().GetOwningCity());
            if (city) {
                int identityPercent = city->GetCulturalIdentity()
                    .GetAccumulatedIdentityPercent(playerInterface->GetPlayerId()).AsInt();
                if (m_iThresholdPercent > 0) {
                    if (identityPercent > m_iThresholdPercent) identityPercent = m_iThresholdPercent;
                    amount = identityPercent * m_iMaxAmount / m_iThresholdPercent;
                }
            }
        }
        const auto * player = playerInterface->GetPlayer();
        auto * combat = proposedCombatInterface->EditCombat();
        combat->AdjustPlayerStrengthModifier(player->GetID(), -amount);
    }
    return true;
}


// Linux XP2 RVA 0x23a9ca0
void AdjustUnitStrengthFromCulturalIdentity::PushTextArguments(LocalizedString& str, int, ModifierObjectReference) const {
    str << m_iCalculatedAmount;
    str.NameArgument(str.GetArgumentCount(), "CalculatedAmount");
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>> autoregAdjustUnitStrengthFromCulturalIdentity;
}
