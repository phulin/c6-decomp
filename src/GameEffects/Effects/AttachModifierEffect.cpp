#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/Effects/AttachModifierEffect.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/AttachModifierResult.hpp"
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
#include "GameEffects/IModifier.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/ModifierReferenceList.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AttachModifierEffect.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>> autoregAttachModifierEffect;
}
