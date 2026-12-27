#include "FixedPointT.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustPlayerRandomCivicBoostGoodyHut.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerRandomCivicBoostGoodyHut.cpp.h"

// Linux XP2 RVA 0x234fde0
bool GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234fc70
const char * AdjustPlayerRandomCivicBoostGoodyHut::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RANDOM_CIVIC_BOOST_GOODY_HUT"; }

// Linux XP2 RVA 0x234fc80
void AdjustPlayerRandomCivicBoostGoodyHut::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234fc90
bool AdjustPlayerRandomCivicBoostGoodyHut::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_eSource = GameCore::BoostSource(1);
    (void)(args.GetStringValue("Source", "") == "CAPTURED_CITY" &&
        (m_eSource = GameCore::BoostSource(7), true));
    return true;
}

// Linux XP2 RVA 0x234fdd0
bool AdjustPlayerRandomCivicBoostGoodyHut::Remove(GameEffects::PlayerReference object) { return false; }

// Linux XP2 RVA 0x234fdb0
bool AdjustPlayerRandomCivicBoostGoodyHut::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().GrantRandomBoostGoodyHut(m_Amount, m_eSource);
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerRandomCivicBoostGoodyHut.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>> autoregAdjustPlayerRandomCivicBoostGoodyHut;
}
