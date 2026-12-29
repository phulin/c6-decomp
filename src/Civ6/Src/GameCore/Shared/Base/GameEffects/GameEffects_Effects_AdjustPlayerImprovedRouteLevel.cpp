#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerImprovedRouteLevel.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerImprovedRouteLevel.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234ebd0
const char * AdjustPlayerImprovedRouteLevel::GetTypeName() { return "EFFECT_ADJUST_PLAYER_IMPROVED_ROUTE_LEVEL"; }

// Linux XP2 RVA 0x234ebe0
void AdjustPlayerImprovedRouteLevel::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234ec70
bool AdjustPlayerImprovedRouteLevel::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeImprovedRouteLevel(m_iImprovedRouteLevel);
    return true;
}

// Linux XP2 RVA 0x234ec90
bool AdjustPlayerImprovedRouteLevel::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeImprovedRouteLevel(static_cast<int>(0u - m_iImprovedRouteLevel));
    return true;
}

// Linux XP2 RVA 0x234ebf0
bool AdjustPlayerImprovedRouteLevel::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iImprovedRouteLevel = args.GetNumericValue("ImprovedRouteLevel", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>> autoregAdjustPlayerImprovedRouteLevel;
}
