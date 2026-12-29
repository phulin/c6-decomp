#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustBannedDiplomaticActionsSpecificCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_ConvertCity.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_DiplomacyCulturalId.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Tension.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>> autoregAdjustBannedDiplomaticActionsSpecificCivilization;
}
