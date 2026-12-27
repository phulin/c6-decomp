#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Effects/AdjustGainsAllFollowerBeliefs.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustGainsAllFollowerBeliefs.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c9b0
const char * AdjustGainsAllFollowerBeliefs::GetTypeName() { return "EFFECT_ADJUST_GAINS_ALL_FOLLOWER_BELIEFS"; }

// Linux XP2 RVA 0x234c9c0
void AdjustGainsAllFollowerBeliefs::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234c9d0
bool AdjustGainsAllFollowerBeliefs::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x234ca70
bool AdjustGainsAllFollowerBeliefs::Remove(GameEffects::PlayerReference object) {
    object->EditReligion().SetGainsAllFollowerBeliefs(!m_Enable);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGainsAllFollowerBeliefs.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>> autoregAdjustGainsAllFollowerBeliefs;
}
