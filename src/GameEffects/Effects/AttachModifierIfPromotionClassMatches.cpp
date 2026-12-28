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
#include "au/GameEffects/Effects/AttachModifierIfPromotionClassMatches.cpp.h"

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
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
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
    if (unit && m_pGameEffects &&
        unit->GetPromotionClassHash() == static_cast<uint32_t>(m_UnitPromotionClassType)) {
        auto modifierObject = GameEffects::MakeObject(object);
        if (object) {
            auto result = m_pGameEffects->GetModifierSystem().AttachModifier(modifierObject, m_ModifierId, true);
            if (result.Code == GameEffects::AttachModifierResultCode::Success) {
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x23d8e90
bool AttachModifierIfPromotionClassMatches::Remove(GameEffects::UnitReference object) {
    const GameCore::Definition::Unit * unit =
        GameCore::Definitions::GetUnitDefinitions().Find(static_cast<uint32_t>(object->GetType()));
    if (unit && m_pGameEffects &&
        unit->GetPromotionClassHash() == static_cast<uint32_t>(m_UnitPromotionClassType)) {
        auto modifierObject = GameEffects::MakeObject(object);
        if (object) {
            auto modifiers = m_pGameEffects->GetModifierSystem().GetModifiersOwnedBy(modifierObject);
            auto it = std::find_if(modifiers.begin(), modifiers.end(),
                // Linux XP2 RVA 0x2419c10
                [this](const GameEffects::ModifierReference & candidate) {
                    return candidate->GetDefinition()->GetId() == m_ModifierId;
                });
            if (it != modifiers.end()) {
                m_pGameEffects->GetModifierSystem().ClearModifier(*it);
                return true;
            }
        }
    }
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AttachModifierIfPromotionClassMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches>> autoregAttachModifierIfPromotionClassMatches;
}
