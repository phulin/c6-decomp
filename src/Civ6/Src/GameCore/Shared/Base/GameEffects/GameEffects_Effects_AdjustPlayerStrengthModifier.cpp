#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerStrengthModifier.h"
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
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameEffects/Effects/AdjustPlayerStrengthModifier.cpp.h"

#include <algorithm>
#include <cmath>

// Linux XP2 RVA 0x23505b0
void GameEffects::Effects::AdjustPlayerStrengthModifier::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x23505c0
void GameEffects::Effects::AdjustPlayerStrengthModifier::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x23505d0
void GameEffects::Effects::AdjustPlayerStrengthModifier::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x23505e0
void GameEffects::Effects::AdjustPlayerStrengthModifier::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2432390
bool GameEffects::Effects::AdjustPlayerStrengthModifier::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23505f0
bool AdjustPlayerStrengthModifier::Apply(
        const GameEffects::ModifierObjectReference & object, int) {
    m_AmountApplied = 0;
    const auto * playerInterface = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    auto * proposedCombatInterface = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (!playerInterface || !proposedCombatInterface) return true;

    int amount = m_Amount;
    if (m_StackPercent != 100) {
        const int count = m_pGameEffects->GetModifierSystem().GetModifierAffectedByCount(m_ModifierId, object);
        if (count > 0) {
            amount += static_cast<int>(std::pow(
                static_cast<float>(m_Amount) * (static_cast<float>(m_StackPercent) * 0.01f),
                static_cast<float>(count)));
        }
    }
    const auto * player = playerInterface->GetPlayer();
    auto * combat = proposedCombatInterface->EditCombat();
    combat->AdjustPlayerStrengthModifier(player->GetID(), amount);
    m_AmountApplied += amount;

    int advanceStartBonus = 0;
    if (GameCore::Context::Globals::GetGame()->GetGameEndTurn() != 0) {
        const int multiplier = m_AdvanceStartMultiplier;
        advanceStartBonus = GameCore::Context::Globals::GetGame()->GetGameStartTurn() * multiplier
            / GameCore::Context::Globals::GetGame()->GetGameEndTurn();
    }
    combat->AdjustPlayerStrengthModifier(player->GetID(), advanceStartBonus);
    m_AmountApplied += advanceStartBonus;

    if (m_Key != UINT32_MAX) {
        int value = 0;
        const auto * unitInterface = m_Owner->QueryInterface<GameEffects::IUnitInterface>();
        if (unitInterface) {
            const auto * unit = unitInterface->GetUnit();
            if (unit) {
                value = static_cast<int>(unit->GetDynamicProperties().GetVariant(m_Key));
            }
        }
        if (playerInterface && value == 0) {
            const auto * owner = playerInterface->GetPlayer();
            if (owner) {
                value = static_cast<int>(owner->GetDynamicProperties().GetVariant(m_Key));
            }
        }
        const auto * gameInterface = m_Owner->QueryInterface<GameEffects::IGameInterface>();
        if (value == 0 && gameInterface) {
            const auto * game = gameInterface->GetGame();
            if (!game) return true;
            value = static_cast<int>(game->GetDynamicProperties().GetVariant(m_Key));
        }
        if (value != 0) {
            GameCore::FixedPoint scalar = m_Scalar * GameCore::FixedPoint(100);
            if (m_bInversePlayerScaling) {
                scalar = scalar / GameCore::FixedPoint(
                    GameCore::Context::Globals::GetPlayerManager().GetWasEverAliveMajorsCount());
            }
            const int scaledAmount = GameCore::FixedPoint(value)
                .ScaleByPercentage(scalar, nullptr).AsInt();
            const int amountFromProperty = std::min(scaledAmount, m_Max);
            combat->AdjustPlayerStrengthModifier(player->GetID(), amountFromProperty);
            m_AmountApplied += amountFromProperty;
        }
    }
    return true;
}

// Linux XP2 RVA 0x23508d0
bool AdjustPlayerStrengthModifier::Remove(
        const GameEffects::ModifierObjectReference & object, int) {
    const auto * playerInterface = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    auto * proposedCombatInterface = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (!playerInterface || !proposedCombatInterface) return true;
    const int amount = m_AmountApplied;
    const auto * player = playerInterface->GetPlayer();
    auto * combat = proposedCombatInterface->EditCombat();
    combat->AdjustPlayerStrengthModifier(player->GetID(), -amount);
    return true;
}

// Linux XP2 RVA 0x2350280
const char * AdjustPlayerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x2350290
void AdjustPlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23502a0
bool AdjustPlayerStrengthModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = parameters.Definition->GetId();
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_StackPercent = args.GetNumericValue("StackPercent", 100).AsInt();
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    m_Scalar = args.GetNumericValue("Scalar", 1);
    m_Max = args.GetNumericValue("Max", -1).AsInt();
    m_bInversePlayerScaling = args.GetBooleanValue("InversePlayerScaling", false);
    if (m_Max == -1) m_Max = INT32_MAX;
    m_AmountApplied = 0;
    m_AdvanceStartMultiplier = args.GetNumericValue("AdvancedStartMultiplier", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2350970
bool AdjustPlayerStrengthModifier::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const { return false; }

// Linux XP2 RVA 0x2350980
bool AdjustPlayerStrengthModifier::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }

// Linux XP2 RVA 0x2350940
void AdjustPlayerStrengthModifier::PushTextArguments(LocalizedString& str, int, ModifierObjectReference) const {
    str << m_AmountApplied;
    str.NameArgument(str.GetArgumentCount(), "Property");
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier>> autoregAdjustPlayerStrengthModifier;
}
