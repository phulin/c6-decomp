#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustInfluencePointsPerTurn.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AllianceEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustInfluencePointsPerTurn.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234db00
const char * AdjustInfluencePointsPerTurn::GetTypeName() { return "EFFECT_ADJUST_INFLUENCE_POINTS_PER_TURN"; }

// Linux XP2 RVA 0x234db10
void AdjustInfluencePointsPerTurn::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234db20
bool AdjustInfluencePointsPerTurn::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234dba0
bool AdjustInfluencePointsPerTurn::Apply(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeBasePointsPerTurn(GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x234dbe0
bool AdjustInfluencePointsPerTurn::Remove(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeBasePointsPerTurn(GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn>> autoregAdjustInfluencePointsPerTurn;
}
