#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/GrantYield.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantYield.cpp.h"

// Linux XP2 RVA 0x236ed50
bool GameEffects::Effects::GrantYield::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236ebd0
const char * GrantYield::GetTypeName() { return "EFFECT_GRANT_YIELD"; }

// Linux XP2 RVA 0x236ebe0
void GrantYield::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236ebf0
bool GrantYield::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_ScaleWithGameSpeed = args.GetBooleanValue("Scale", false);
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x236ece0
bool GrantYield::Apply(GameEffects::PlayerReference object) {
    if (m_ScaleWithGameSpeed == true)
        m_Amount = GameCore::Rules::Economic::Get().AdjustForGameSpeed(m_Amount);
    object->GrantYield(m_Yield, FixedPointT<8u>(m_Amount));
    return false;
}

// Linux XP2 RVA 0x236ed40
bool GrantYield::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantYield.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield>> autoregGrantYield;
}
