#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustBannedDiplomaticActions.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustBannedDiplomaticActions.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cde30
const char * AdjustBannedDiplomaticActions::GetTypeName() { return "EFFECT_ADJUST_BANNED_DIPLOMATIC_ACTIONS"; }

// Linux XP2 RVA 0x23cde40
void AdjustBannedDiplomaticActions::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cde50
bool AdjustBannedDiplomaticActions::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_DiploAction = static_cast<GameCore::AI::DiplomaticActions>(
        args.GetDefinitionIndex("DiplomaticActionType", GameCore::Definitions::GetDiplomaticActionDefinitions(), UINT32_MAX));
    m_Banned = args.GetBooleanValue("Banned", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustBannedDiplomaticActions.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions>> autoregAdjustBannedDiplomaticActions;
}
