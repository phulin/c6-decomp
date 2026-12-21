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
        .ArgumentType("text")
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

} // namespace GameEffects::Effects
