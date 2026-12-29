#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_GrantBoostWithGreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantBoostWithGreatPerson.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23adf90
const char * GrantBoostWithGreatPerson::GetTypeName() { return "EFFECT_GRANT_BOOST_WITH_GREAT_PERSON"; }

// Linux XP2 RVA 0x23adfa0
void GrantBoostWithGreatPerson::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23adfb0
bool GrantBoostWithGreatPerson::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bTechBoost = args.GetBooleanValue("TechBoost", true);
    m_bOtherPlayers = args.GetBooleanValue("OtherPlayers", true);
    m_eGreatPersonClass = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClass", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23ae080
bool GrantBoostWithGreatPerson::Apply(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().AddGreatPersonEarnedBoost(m_eGreatPersonClass, m_bTechBoost, m_bOtherPlayers);
    return true;
}

// Linux XP2 RVA 0x23ae0b0
bool GrantBoostWithGreatPerson::Remove(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().RemoveGreatPersonEarnedBoost(m_eGreatPersonClass, m_bTechBoost, m_bOtherPlayers);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson>> autoregGrantBoostWithGreatPerson;
}
