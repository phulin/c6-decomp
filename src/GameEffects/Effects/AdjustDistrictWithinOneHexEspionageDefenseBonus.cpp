#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustDistrictWithinOneHexEspionageDefenseBonus.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDistrictWithinOneHexEspionageDefenseBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234add0
const char * AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_WITHIN_ONE_HEX_ESPIONAGE_DEFENSE_BONUS"; }

// Linux XP2 RVA 0x234ade0
void AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234adf0
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234ae70
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Apply(GameEffects::DistrictReference object) {
    object->ChangeWithinOneHexEspionageDefenseBonus(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x234ae90
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Remove(GameEffects::DistrictReference object) {
    object->ChangeWithinOneHexEspionageDefenseBonus(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictWithinOneHexEspionageDefenseBonus.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>> autoregAdjustDistrictWithinOneHexEspionageDefenseBonus;
}
