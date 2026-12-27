#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustBannedDiplomaticActionsSpecificCivilization.hpp"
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
#include "au/GameEffects/Effects/AdjustBannedDiplomaticActionsSpecificCivilization.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cdf70
const char * AdjustBannedDiplomaticActionsSpecificCivilization::GetTypeName() { return "EFFECT_ADJUST_BANNED_DIPLOMATIC_ACTIONS_SPECIFIC_CIVILIZATION"; }

// Linux XP2 RVA 0x23cdf80
void AdjustBannedDiplomaticActionsSpecificCivilization::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cdf90
bool AdjustBannedDiplomaticActionsSpecificCivilization::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_DiploAction = static_cast<GameCore::AI::DiplomaticActions>(
        args.GetDefinitionIndex("DiplomaticActionType", GameCore::Definitions::GetDiplomaticActionDefinitions(), UINT32_MAX));
    m_CivilizationType = static_cast<GameCore::CivilizationTypes>(
        args.GetDefinitionIndex("CivilizationType", GameCore::Definitions::GetCivilizationDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23ce040
bool AdjustBannedDiplomaticActionsSpecificCivilization::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().AddBannedDiploActionsSpecificCivilizations(m_DiploAction, m_CivilizationType);
    return true;
}

// Linux XP2 RVA 0x23ce060
bool AdjustBannedDiplomaticActionsSpecificCivilization::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().RemoveBannedDiploActionsSpecificCivilizations(m_DiploAction, m_CivilizationType);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustBannedDiplomaticActionsSpecificCivilization.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>> autoregAdjustBannedDiplomaticActionsSpecificCivilization;
}
