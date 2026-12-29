#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AttachModifierToMinorCivBonusType.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType>> autoregAttachModifierToMinorCivBonusType;
}
