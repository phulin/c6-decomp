#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Effects/AttachModifierToPlayerType.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustCityIgnoreStrategicResourceRequirements.hpp"
#include "GameEffects/Effects/AdjustUnitMaxLevel.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/Effects/AssignCityProperty.hpp"
#include "GameEffects/Effects/AttachModifierPlotUnitsEffect.hpp"
#include "GameEffects/Effects/AttachModifierToAdjacentPlotUnits.hpp"
#include "GameEffects/Effects/AttachUnitModifier.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/AttachModifierResult.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/ModifierSystem.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AttachModifierToPlayerType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType>> autoregAttachModifierToPlayerType;
}
