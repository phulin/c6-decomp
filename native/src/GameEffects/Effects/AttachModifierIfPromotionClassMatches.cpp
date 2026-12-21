#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Effects/AttachModifierIfPromotionClassMatches.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/AttachModifierResult.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/ModifierSystem.hpp"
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

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d8c00
const char * AttachModifierIfPromotionClassMatches::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_IF_PROMOTION_CLASS_MATCHES";
}

// Linux XP2 RVA 0x23d8c10
void AttachModifierIfPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Attach Modifier to all units with a particular PromotionClass");
    info.Description("Attach a modifier of the specified ID to the units matching the specified UnitPromotionClassType.");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("ModifierId")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("UnitPromotionClassType")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x23d8c90
bool AttachModifierIfPromotionClassMatches::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_UnitPromotionClassType = GameCore::UnitPromotionClassTypes(args.GetDefinitionHash(
        "UnitPromotionClass", GameCore::Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    m_ModifierId = args.GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d8dc0
bool AttachModifierIfPromotionClassMatches::Apply(GameEffects::UnitReference object) {
    const GameCore::Definition::Unit * unit =
        GameCore::Definitions::GetUnitDefinitions().Find(static_cast<uint32_t>(object->GetType()));
    if (unit == nullptr || m_pGameEffects == nullptr) {
        return false;
    }
    if (unit->GetPromotionClassHash() != static_cast<uint32_t>(m_UnitPromotionClassType)) {
        return false;
    }

    const GameEffects::ModifierObjectReference modifierObject = GameEffects::MakeObject(object);
    if (object == nullptr) {
        return false;
    }

    const GameEffects::AttachModifierResult result =
        m_pGameEffects->GetModifierSystem().AttachModifier(modifierObject, m_ModifierId, true);
    return result.Code == GameEffects::AttachModifierResultCode::Success;
}

// Linux XP2 RVA 0x23d8e90
bool AttachModifierIfPromotionClassMatches::Remove(GameEffects::UnitReference object) {
    const GameCore::Definition::Unit * unit =
        GameCore::Definitions::GetUnitDefinitions().Find(static_cast<uint32_t>(object->GetType()));
    if (unit == nullptr || m_pGameEffects == nullptr) {
        return false;
    }
    if (unit->GetPromotionClassHash() != static_cast<uint32_t>(m_UnitPromotionClassType)) {
        return false;
    }

    const GameEffects::ModifierObjectReference modifierObject = GameEffects::MakeObject(object);
    if (object == nullptr) {
        return false;
    }

    const GameEffects::ModifierReferenceList modifiers =
        m_pGameEffects->GetModifierSystem().GetModifiersOwnedBy(modifierObject);
    const auto modifier = std::find_if(modifiers.begin(), modifiers.end(),
        // Linux XP2 RVA 0x2419c10
        [this](const GameEffects::ModifierReference & candidate) {
            return candidate->GetDefinition()->GetId() == m_ModifierId;
        });
    if (modifier == modifiers.end()) {
        return false;
    }

    m_pGameEffects->GetModifierSystem().ClearModifier(*modifier);
    return true;
}

} // namespace GameEffects::Effects
