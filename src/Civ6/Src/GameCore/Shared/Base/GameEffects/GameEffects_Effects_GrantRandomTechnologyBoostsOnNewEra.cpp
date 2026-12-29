#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantRandomTechnologyBoostsOnNewEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantRandomTechnologyBoostsOnNewEra.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236ce10
const char * GrantRandomTechnologyBoostsOnNewEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_TECHNOLOGY_BOOST_ON_NEW_ERA"; }

// Linux XP2 RVA 0x236ce20
void GrantRandomTechnologyBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236ce30
bool GrantRandomTechnologyBoostsOnNewEra::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_ApplyImmediately = args.GetBooleanValue("ApplyImmediately", false);
    return true;
}

// Linux XP2 RVA 0x236cee0
bool GrantRandomTechnologyBoostsOnNewEra::Apply(GameEffects::PlayerReference object) {
    object->EditTechs().SetNumFreeTechBoostOnNewEra(m_Amount, m_ApplyImmediately);
    return true;
}

// Linux XP2 RVA 0x236cf00
bool GrantRandomTechnologyBoostsOnNewEra::Remove(GameEffects::PlayerReference object) {
    object->EditTechs().SetNumFreeTechBoostOnNewEra(-m_Amount, false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>> autoregGrantRandomTechnologyBoostsOnNewEra;
}
