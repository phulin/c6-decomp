#include "FixedPointT.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustInfluencePointsPerTurn.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustInfluencePointsPerTurn.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn>> autoregAdjustInfluencePointsPerTurn;
}
