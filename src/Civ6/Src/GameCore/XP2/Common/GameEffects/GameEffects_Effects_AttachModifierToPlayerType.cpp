#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AttachModifierToPlayerType.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityIgnoreStrategicResourceRequirements.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitMaxLevel.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AllianceEffect.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AssignCityProperty.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachModifiertoPlotUnits.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachModifiertoAdjacentPlotUnits.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachUnitModifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_TradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "au/GameEffects/Effects/AttachModifierToPlayerType.cpp.h"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d9440
const char * AttachModifierToPlayerType::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_TO_PLAYERTYPE";
}

// Linux XP2 RVA 0x23d9450
void AttachModifierToPlayerType::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Attach Modifier to PlayerType");
    info.Description("Attach a modifier of the specified ID to the specified PlayerType.");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("ModifierId")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .IsRequired();
    info.Argument("PlayerType")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x23d94d0
bool AttachModifierToPlayerType::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_PlayerID = GameCore::PlayerTypes(args.GetNumericValue("PlayerType", -1).AsInt());
    m_ModifierId = args.GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d9620
bool AttachModifierToPlayerType::Apply(const GameEffects::ModifierObjectReference &, int) {
    if (m_pGameEffects == nullptr) {
        return false;
    }

    const GameCore::Player::Instance * player =
        GameCore::Player::Manager::GetInstance().GetValidPlayer(m_PlayerID);
    if (player == nullptr) {
        return false;
    }

    const GameEffects::ModifierObjectReference target = GameEffects::MakeObject(player);
    if (!target) {
        return false;
    }

    const GameEffects::AttachModifierResult result =
        m_pGameEffects->GetModifierSystem().AttachModifier(target, m_ModifierId, true);
    return result.Code == GameEffects::AttachModifierResultCode::Success;
}

// Linux XP2 RVA 0x23d96d0
bool AttachModifierToPlayerType::Remove(const GameEffects::ModifierObjectReference &, int) {
    if (m_pGameEffects == nullptr) {
        return false;
    }

    const GameCore::Player::Instance * player =
        GameCore::Player::Manager::GetInstance().GetValidPlayer(m_PlayerID);
    if (player == nullptr) {
        return false;
    }

    auto target = GameEffects::MakeObject(player);
    if (target) {
        auto modifiers = m_pGameEffects->GetModifierSystem().GetModifiersOwnedBy(target);
        auto it = std::find_if(modifiers.begin(), modifiers.end(),
            [this](const GameEffects::ModifierReference & candidate) {
                return candidate->GetDefinition()->GetId() == m_ModifierId;
            });
        if (it != modifiers.end()) {
            m_pGameEffects->GetModifierSystem().ClearModifier(*it);
            return true;
        }
    }
    return false;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType>> autoregAttachModifierToPlayerType;
}
