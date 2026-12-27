#include "FixedPointT.inl"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustGreatPersonPointsRefundPercent.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustGreatPersonPointsRefundPercent.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234d460
const char * AdjustGreatPersonPointsRefundPercent::GetTypeName() { return "EFFECT_ADJUST_GREAT_PERSON_POINTS_REFUND_PERCENT"; }

// Linux XP2 RVA 0x234d470
void AdjustGreatPersonPointsRefundPercent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234d480
bool AdjustGreatPersonPointsRefundPercent::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234d500
bool AdjustGreatPersonPointsRefundPercent::Apply(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().ChangePointsRefundPercent(m_Amount);
    return false;
}

// Linux XP2 RVA 0x234d520
bool AdjustGreatPersonPointsRefundPercent::Remove(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().ChangePointsRefundPercent(static_cast<int>(0u - m_Amount));
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGreatPersonPointsRefundPercent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>> autoregAdjustGreatPersonPointsRefundPercent;
}
