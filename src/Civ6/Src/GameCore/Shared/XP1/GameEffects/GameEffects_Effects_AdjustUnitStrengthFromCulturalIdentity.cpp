#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitStrengthFromCulturalIdentity.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>> autoregAdjustUnitStrengthFromCulturalIdentity;
}
