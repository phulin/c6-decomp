#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AttachModifierToMinorCivBonusType.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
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
#include "au/GameEffects/Effects/AttachModifierToMinorCivBonusType.cpp.h"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d8fd0
const char * AttachModifierToMinorCivBonusType::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_TO_MINORCIVBONUSTYPE";
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d9190
bool AttachModifierToMinorCivBonusType::Apply(const GameEffects::ModifierObjectReference &, int) {
    if (m_pGameEffects == nullptr) {
        return false;
    }

    bool succeeded = true;
    for (const auto * player : GameCore::Player::Manager::GetInstance().GetWasEverAliveMinors()) {
        if (player == nullptr || player->GetMinorCivBonus() != m_MinorCivBonusType) {
            continue;
        }

        const GameEffects::ModifierObjectReference target = GameEffects::MakeObject(player);
        if (!target) {
            succeeded = false;
            continue;
        }

        const GameEffects::AttachModifierResult result =
            m_pGameEffects->GetModifierSystem().AttachModifier(target, m_ModifierId, true);
        if (result.Code != GameEffects::AttachModifierResultCode::Success) {
            succeeded = false;
        }
    }
    return succeeded;
}

// Linux XP2 RVA 0x23d92a0
bool AttachModifierToMinorCivBonusType::Remove(const GameEffects::ModifierObjectReference &, int) {
    if (m_pGameEffects == nullptr) {
        return false;
    }

    bool succeeded = true;
    for (const auto * player : GameCore::Player::Manager::GetInstance().GetWasEverAliveMinors()) {
        if (player != nullptr && player->GetMinorCivBonus() == m_MinorCivBonusType) {
            const GameEffects::ModifierObjectReference target = GameEffects::MakeObject(player);
            if (target) {
                const GameEffects::ModifierReferenceList modifiers =
                    m_pGameEffects->GetModifierSystem().GetModifiersOwnedBy(target);
                const auto modifier = std::find_if(modifiers.begin(), modifiers.end(),
                    // Linux XP2 RVA 0x2419cd0
                    [this](const GameEffects::ModifierReference & candidate) {
                        return candidate->GetDefinition()->GetId() == m_ModifierId;
                    });
                if (modifier == modifiers.end()) {
                    succeeded = false;
                } else {
                    m_pGameEffects->GetModifierSystem().ClearModifier(*modifier);
                }
            } else {
                succeeded = false;
            }
        }
    }
    return succeeded;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d9060
bool AttachModifierToMinorCivBonusType::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_MinorCivBonusType = GameCore::MinorCivBonusTypes(
        args.GetDefinitionIndex("MinorCivBonusType", GameCore::Definitions::GetMinorCivBonusDefinitions(), -1));
    m_ModifierId = args.GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d8fe0
void AttachModifierToMinorCivBonusType::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Attach Modifier to MinorCivBonusType");
    info.Description("Attach a modifier of the specified ID to the players matching the specified MinorCivBonusType.");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("ModifierId")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .IsRequired();
    info.Argument("MinorCivBonusType")
        .ArgumentType("int")
        .IsRequired();
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AttachModifierToMinorCivBonusType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType>> autoregAttachModifierToMinorCivBonusType;
}
