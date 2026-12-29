#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AttachModifierIfPromotionClassMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches>> autoregAttachModifierIfPromotionClassMatches;
}
