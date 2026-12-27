#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Effects/GrantPlayerFaithFromHarvest.hpp"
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
#include "au/GameEffects/Effects/GrantPlayerFaithFromHarvest.cpp.h"

// Linux XP2 RVA 0x236bbe0
bool GameEffects::Effects::GrantPlayerFaithFromHarvest::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236bb10
const char * GrantPlayerFaithFromHarvest::GetTypeName() { return "EFFECT_GRANT_PLAYER_FAITH_FROM_HARVEST"; }

// Linux XP2 RVA 0x236bb20
void GrantPlayerFaithFromHarvest::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236bb30
bool GrantPlayerFaithFromHarvest::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236bbd0
bool GrantPlayerFaithFromHarvest::Remove(GameEffects::PlayerReference object) { return false; }

// Linux XP2 RVA 0x236bbb0
bool GrantPlayerFaithFromHarvest::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeFaithHarvestModifier(m_Amount);
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantPlayerFaithFromHarvest.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest>> autoregGrantPlayerFaithFromHarvest;
}
