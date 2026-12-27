#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AddDiploActionOverride.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddDiploActionOverride.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride>> autoregAddDiploActionOverride;
}
