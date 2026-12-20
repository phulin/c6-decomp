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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d8fd0
const char * AttachModifierToMinorCivBonusType::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_TO_MINORCIVBONUSTYPE";
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d9060
bool AttachModifierToMinorCivBonusType::Initialize(const GameEffects::EffectParameters & parameters) {
    m_pGameEffects = &parameters.GameEffects;
    ArgumentProcessor args(parameters);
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
        .ArgumentType("text")
        .IsRequired();
    info.Argument("MinorCivBonusType")
        .ArgumentType("int")
        .IsRequired();
}

} // namespace GameEffects::Effects
