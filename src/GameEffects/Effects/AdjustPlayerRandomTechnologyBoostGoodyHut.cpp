#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustPlayerRandomTechnologyBoostGoodyHut.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerRandomTechnologyBoostGoodyHut.cpp.h"

// Linux XP2 RVA 0x234ff60
bool GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234fdf0
const char * AdjustPlayerRandomTechnologyBoostGoodyHut::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RANDOM_TECHNOLOGY_BOOST_GOODY_HUT"; }

// Linux XP2 RVA 0x234fe00
void AdjustPlayerRandomTechnologyBoostGoodyHut::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234fe10
bool AdjustPlayerRandomTechnologyBoostGoodyHut::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_eSource = GameCore::BoostSource(1);
    const auto source = args.GetStringValue("Source", "");
    if (source == "CAPTURED_CITY") {
        m_eSource = GameCore::BoostSource(7);
    }
    return true;
}

// Linux XP2 RVA 0x234ff50
bool AdjustPlayerRandomTechnologyBoostGoodyHut::Remove(GameEffects::PlayerReference object) { return false; }

// Linux XP2 RVA 0x234ff30
bool AdjustPlayerRandomTechnologyBoostGoodyHut::Apply(GameEffects::PlayerReference object) {
    object->EditTechs().GrantRandomBoostGoodyHut(m_Amount, m_eSource);
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerRandomTechnologyBoostGoodyHut.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>> autoregAdjustPlayerRandomTechnologyBoostGoodyHut;
}
