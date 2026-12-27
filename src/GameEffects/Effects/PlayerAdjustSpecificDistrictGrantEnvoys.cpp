#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/PlayerAdjustSpecificDistrictGrantEnvoys.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/PlayerAdjustSpecificDistrictGrantEnvoys.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370220
const char * PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SPECIFIC_DISTRICT_GRANT_ENVOYS"; }

// Linux XP2 RVA 0x2370230
void PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2370240
bool PlayerAdjustSpecificDistrictGrantEnvoys::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2370300
bool PlayerAdjustSpecificDistrictGrantEnvoys::Apply(GameEffects::PlayerReference object) {
    object->EditDistricts().ChangeSpecificDistrictGrantEnvoys(m_District, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2370320
bool PlayerAdjustSpecificDistrictGrantEnvoys::Remove(GameEffects::PlayerReference object) {
    object->EditDistricts().ChangeSpecificDistrictGrantEnvoys(m_District, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/PlayerAdjustSpecificDistrictGrantEnvoys.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>> autoregPlayerAdjustSpecificDistrictGrantEnvoys;
}
