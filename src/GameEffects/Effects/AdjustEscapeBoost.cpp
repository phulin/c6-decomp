#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/Effects/AdjustEscapeBoost.hpp"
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
#include "au/GameEffects/Effects/AdjustEscapeBoost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234b5c0
const char * AdjustEscapeBoost::GetTypeName() { return "EFFECT_ADJUST_UNIT_ESCAPE_BOOST"; }

// Linux XP2 RVA 0x234b5d0
void AdjustEscapeBoost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234b5e0
bool AdjustEscapeBoost::Initialize(const GameEffects::EffectParameters & parameters) {
    (void)GameCore::Definitions::GetUnitOperationDefinitions();
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234b680
bool AdjustEscapeBoost::Apply(GameEffects::UnitReference object) {
    object->EditEspionage().ChangeEscapeBoost(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x234b6a0
bool AdjustEscapeBoost::Remove(GameEffects::UnitReference object) {
    object->EditEspionage().ChangeEscapeBoost(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustEscapeBoost.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost>> autoregAdjustEscapeBoost;
}
