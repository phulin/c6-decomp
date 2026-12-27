#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Effects/NaturalWonderRelic.hpp"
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
#include "au/GameEffects/Effects/NaturalWonderRelic.cpp.h"

// Linux XP2 RVA 0x236fda0
bool GameEffects::Effects::NaturalWonderRelic::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236fca0
const char * NaturalWonderRelic::GetTypeName() { return "EFFECT_ADJUST_NATURAL_WONDER_RELIC"; }

// Linux XP2 RVA 0x236fcb0
void NaturalWonderRelic::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x236fce0
bool NaturalWonderRelic::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236fd60
bool NaturalWonderRelic::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().SetNaturalWonderRelic(m_Amount);
    return false;
}

// Linux XP2 RVA 0x236fd80
bool NaturalWonderRelic::Remove(GameEffects::PlayerReference object) {
    object->EditReligion().SetNaturalWonderRelic(static_cast<int>(0u - m_Amount));
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/NaturalWonderRelic.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic>> autoregNaturalWonderRelic;
}
