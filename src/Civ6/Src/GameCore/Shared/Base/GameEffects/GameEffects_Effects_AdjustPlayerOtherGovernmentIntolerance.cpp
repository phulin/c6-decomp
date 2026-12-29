#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerOtherGovernmentIntolerance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerOtherGovernmentIntolerance.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f670
const char * AdjustPlayerOtherGovernmentIntolerance::GetTypeName() { return "EFFECT_ADJUST_PLAYER_OTHER_GOVERNMENT_INTOLERANCE"; }

// Linux XP2 RVA 0x234f680
void AdjustPlayerOtherGovernmentIntolerance::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f690
bool AdjustPlayerOtherGovernmentIntolerance::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iOtherGovernmentIntoleranceMod1 = args.GetNumericValue("IntoleranceMultiplier", 1).AsInt();
    m_iOtherGovernmentIntoleranceMod2 = args.GetNumericValue("SameEraIntoleranceFlatBonus", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>> autoregAdjustPlayerOtherGovernmentIntolerance;
}
