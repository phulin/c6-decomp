#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Religion.hpp"
#include "GameEffects/Effects/AdjustUnitRelicUponDeath.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitRelicUponDeath.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235afa0
const char * AdjustUnitRelicUponDeath::GetTypeName() { return "EFFECT_ADJUST_UNIT_RELIC_UPON_DEATH"; }

// Linux XP2 RVA 0x235afb0
void AdjustUnitRelicUponDeath::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235afc0
bool AdjustUnitRelicUponDeath::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    const auto source = args.GetStringValue("RelicSource", "");
    m_eRelicSource = GameCore::RelicSource(source == "" ? -1 : int(GameCore::Utilities::MakeHash(source.c_str())));
    return true;
}

// Linux XP2 RVA 0x235b0c0
bool AdjustUnitRelicUponDeath::Apply(GameEffects::UnitReference object) {
    object->EditReligion().SetRelicUponDeath(m_eRelicSource);
    return true;
}

// Linux XP2 RVA 0x235b0e0
bool AdjustUnitRelicUponDeath::Remove(GameEffects::UnitReference object) {
    object->EditReligion().SetRelicUponDeath(GameCore::RelicSource(-1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitRelicUponDeath.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath>> autoregAdjustUnitRelicUponDeath;
}
