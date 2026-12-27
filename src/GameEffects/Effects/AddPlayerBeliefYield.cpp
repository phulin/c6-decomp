#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/Effects/AddPlayerBeliefYield.hpp"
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
#include "au/GameEffects/Effects/AddPlayerBeliefYield.cpp.h"

// Linux XP2 RVA 0x2344070
bool GameEffects::Effects::AddPlayerBeliefYield::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2343e50
const char * AddPlayerBeliefYield::GetTypeName() { return "EFFECT_ADD_PLAYER_BELIEF_YIELD"; }

// Linux XP2 RVA 0x2343e60
void AddPlayerBeliefYield::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2343e70
bool AddPlayerBeliefYield::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_BeliefYieldType = GameCore::Definition::Utility::NameToBeliefYieldType(
        static_cast<int>(GameCore::Utilities::MakeHash(args.GetStringValue("BeliefYieldType", "").c_str())));
    m_DistrictType = static_cast<GameCore::DistrictTypes>(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_iPerXItems = args.GetNumericValue("PerXItems", 0).AsInt();
    m_YieldType = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2344030
bool AddPlayerBeliefYield::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().AddBeliefYield(m_BeliefYieldType, m_YieldType, m_iAmount, m_iPerXItems, m_DistrictType);
    return true;
}

// Linux XP2 RVA 0x2344060
bool AddPlayerBeliefYield::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddPlayerBeliefYield.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield>> autoregAddPlayerBeliefYield;
}
