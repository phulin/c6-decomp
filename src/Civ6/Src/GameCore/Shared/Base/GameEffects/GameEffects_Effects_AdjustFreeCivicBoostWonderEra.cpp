#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustFreeCivicBoostWonderEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustFreeCivicBoostWonderEra.cpp.h"

// Linux XP2 RVA 0x234c7c0
bool GameEffects::Effects::AdjustFreeCivicBoostWonderEra::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c6e0
const char * AdjustFreeCivicBoostWonderEra::GetTypeName() { return "EFFECT_ADJUST_FREE_CIVIC_BOOST_WONDER_ERA"; }

// Linux XP2 RVA 0x234c6f0
void AdjustFreeCivicBoostWonderEra::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234c700
bool AdjustFreeCivicBoostWonderEra::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234c780
bool AdjustFreeCivicBoostWonderEra::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().ChangeFreeCivicBoostWonderEra(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234c7a0
bool AdjustFreeCivicBoostWonderEra::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().ChangeFreeCivicBoostWonderEra(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>> autoregAdjustFreeCivicBoostWonderEra;
}
