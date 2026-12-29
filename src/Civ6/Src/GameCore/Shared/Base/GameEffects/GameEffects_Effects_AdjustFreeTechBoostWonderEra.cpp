#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustFreeTechBoostWonderEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustFreeTechBoostWonderEra.cpp.h"

// Linux XP2 RVA 0x234c9a0
bool GameEffects::Effects::AdjustFreeTechBoostWonderEra::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c8c0
const char * AdjustFreeTechBoostWonderEra::GetTypeName() { return "EFFECT_ADJUST_FREE_TECH_BOOST_WONDER_ERA"; }

// Linux XP2 RVA 0x234c8d0
void AdjustFreeTechBoostWonderEra::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234c8e0
bool AdjustFreeTechBoostWonderEra::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234c960
bool AdjustFreeTechBoostWonderEra::Apply(GameEffects::PlayerReference object) {
    object->EditTechs().ChangeFreeTechBoostWonderEra(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234c980
bool AdjustFreeTechBoostWonderEra::Remove(GameEffects::PlayerReference object) {
    object->EditTechs().ChangeFreeTechBoostWonderEra(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra>> autoregAdjustFreeTechBoostWonderEra;
}
