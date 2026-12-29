#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AttachModifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityIgnoreStrategicResourceRequirements.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitMaxLevel.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AllianceEffect.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AssignCityProperty.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachModifiertoPlotUnits.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachModifiertoAdjacentPlotUnits.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachUnitModifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_TradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AttachModifierEffect.cpp.h"

#include <algorithm>

// Linux XP2 RVA 0x235e710
bool GameEffects::Effects::AttachModifierEffect::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235e370
const char * AttachModifierEffect::GetTypeName() { return "EFFECT_ATTACH_MODIFIER"; }

// Linux XP2 RVA 0x235e380
void AttachModifierEffect::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Attach Modifier");
    info.Description("Attach a modifier of the specified ID to the object.");
    info.Argument("ModifierId")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .IsRequired();
}

// Linux XP2 RVA 0x235e3d0
bool AttachModifierEffect::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = args.GetStringValue("ModifierId", "");
    m_Arguments = parameters.Definition->GetArguments();
    const auto end = std::remove_if(m_Arguments.begin(), m_Arguments.end(),
        // Linux XP2 RVA 0x23fcba0
        [](const GameEffects::ArgumentDefinition & argument) { return argument.Name == "ModifierId"; });
    m_Arguments.erase(end, m_Arguments.end());
    return m_pGameEffects && !m_ModifierId.empty();
}

// Linux XP2 RVA 0x235e5b0
bool AttachModifierEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    if (m_pGameEffects == nullptr) {
        return false;
    }

    const GameEffects::AttachModifierResult result =
        m_pGameEffects->GetModifierSystem().AttachModifier(object, m_ModifierId, m_Arguments, true);
    return result.Code == GameEffects::AttachModifierResultCode::Success;
}

// Linux XP2 RVA 0x235e650
bool AttachModifierEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    if (m_pGameEffects == nullptr) {
        return false;
    }

    GameEffects::ModifierReferenceList modifiers = m_pGameEffects->GetModifierSystem().GetModifiersOwnedBy(object);
    const auto modifier = std::find_if(modifiers.begin(), modifiers.end(),
        // Linux XP2 RVA 0x23fcc00
        [this](const GameEffects::ModifierReference & value) {
            return value->GetDefinition()->GetId() == m_ModifierId;
        });
    if (modifier == modifiers.end()) {
        return false;
    }

    m_pGameEffects->GetModifierSystem().ClearModifier(*modifier);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>> autoregAttachModifierEffect;
}
