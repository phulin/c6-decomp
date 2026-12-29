#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AddDiploActionOverride.h"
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
#include "au/GameEffects/Effects/AddDiploActionOverride.cpp.h"

// Linux XP2 RVA 0x23a0b30
bool GameEffects::Effects::AddDiploActionOverride::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a09f0
const char * AddDiploActionOverride::GetTypeName() { return "EFFECT_ADD_DIPLOMATIC_ACTION_OVERRIDE"; }

// Linux XP2 RVA 0x23a0a00
void AddDiploActionOverride::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a0a10
bool AddDiploActionOverride::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eAction = static_cast<GameCore::AI::DiplomaticActions>(
        args.GetDefinitionIndex("DiplomaticAction", GameCore::Definitions::GetDiplomaticActionDefinitions(), 0));
    m_eCivic = static_cast<GameCore::CivicTypes>(
        args.GetDefinitionIndex("CivicType", GameCore::Definitions::GetCivicDefinitions(), UINT32_MAX));
    m_eTech = static_cast<GameCore::TechTypes>(
        args.GetDefinitionIndex("TechnologyType", GameCore::Definitions::GetTechnologyDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23a0af0
bool AddDiploActionOverride::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().AddDiploActionPrereqOverride(m_eAction, m_eCivic, m_eTech);
    return true;
}

// Linux XP2 RVA 0x23a0b20
bool AddDiploActionOverride::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride>> autoregAddDiploActionOverride;
}
