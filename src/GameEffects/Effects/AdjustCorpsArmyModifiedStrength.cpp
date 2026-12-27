#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCorpsArmyModifiedStrength.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameEffects/Effects/AdjustCorpsArmyModifiedStrength.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4190
const char * AdjustCorpsArmyModifiedStrength::GetTypeName() { return "EFFECT_ADJUST_CORPS_ARMY_MODIFIED_STRENGTH"; }

// Linux XP2 RVA 0x23a41a0
void AdjustCorpsArmyModifiedStrength::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a41b0
bool AdjustCorpsArmyModifiedStrength::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_bCorps = args.GetBooleanValue("Corps", true);
    const auto domain = args.GetStringValue("Domain", "DOMAIN_LAND");
    m_eDomain = GameCore::Definition::Utility::NameToDomainType(
        GameCore::Utilities::MakeHash(domain.c_str()));
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCorpsArmyModifiedStrength.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>> autoregAdjustCorpsArmyModifiedStrength;
}
