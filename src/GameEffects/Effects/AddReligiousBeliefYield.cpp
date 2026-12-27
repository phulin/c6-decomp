#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/Effects/AddReligiousBeliefYield.hpp"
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
#include "au/GameEffects/Effects/AddReligiousBeliefYield.cpp.h"

// Linux XP2 RVA 0x2344380
bool GameEffects::Effects::AddReligiousBeliefYield::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344160
const char * AddReligiousBeliefYield::GetTypeName() { return "EFFECT_ADD_RELIGIOUS_BELIEF_YIELD"; }

// Linux XP2 RVA 0x2344170
void AddReligiousBeliefYield::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2344180
bool AddReligiousBeliefYield::Initialize(const GameEffects::EffectParameters & parameters) {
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

// Linux XP2 RVA 0x2344340
bool AddReligiousBeliefYield::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().AddBeliefYield(m_BeliefYieldType, m_YieldType, m_iAmount, m_iPerXItems, m_DistrictType);
    return true;
}

// Linux XP2 RVA 0x2344370
bool AddReligiousBeliefYield::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddReligiousBeliefYield.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield>> autoregAddReligiousBeliefYield;
}
