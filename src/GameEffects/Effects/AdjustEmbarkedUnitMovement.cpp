#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameEffects/Effects/AdjustEmbarkedUnitMovement.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustEmbarkedUnitMovement.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234b4e0
const char * AdjustEmbarkedUnitMovement::GetTypeName() { return "EFFECT_ADJUST_PLAYER_EMBARKED_UNIT_MOVEMENT"; }

// Linux XP2 RVA 0x234b4f0
void AdjustEmbarkedUnitMovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234b500
bool AdjustEmbarkedUnitMovement::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234b580
bool AdjustEmbarkedUnitMovement::Apply(GameEffects::PlayerReference object) {
    object->EditUnits().ChangeEmbarkedMovementModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x234b5a0
bool AdjustEmbarkedUnitMovement::Remove(GameEffects::PlayerReference object) {
    object->EditUnits().ChangeEmbarkedMovementModifier(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustEmbarkedUnitMovement.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement>> autoregAdjustEmbarkedUnitMovement;
}
