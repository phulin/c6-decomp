#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantRandomCivicBoostsOnNewEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantRandomCivicBoostsOnNewEra.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236cb10
const char * GrantRandomCivicBoostsOnNewEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_CIVIC_BOOST_ON_NEW_ERA"; }

// Linux XP2 RVA 0x236cb20
void GrantRandomCivicBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236cb30
bool GrantRandomCivicBoostsOnNewEra::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_ApplyImmediately = args.GetBooleanValue("ApplyImmediately", false);
    return true;
}

// Linux XP2 RVA 0x236cbe0
bool GrantRandomCivicBoostsOnNewEra::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().SetNumFreeCivicBoostOnNewEra(m_Amount, m_ApplyImmediately);
    return true;
}

// Linux XP2 RVA 0x236cc00
bool GrantRandomCivicBoostsOnNewEra::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().SetNumFreeCivicBoostOnNewEra(-m_Amount, false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>> autoregGrantRandomCivicBoostsOnNewEra;
}
