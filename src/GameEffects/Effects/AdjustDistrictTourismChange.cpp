#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustDistrictTourismChange.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDistrictTourismChange.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234acf0
const char * AdjustDistrictTourismChange::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_TOURISM_CHANGE"; }

// Linux XP2 RVA 0x234ad00
void AdjustDistrictTourismChange::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234ad10
bool AdjustDistrictTourismChange::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234ad90
bool AdjustDistrictTourismChange::Apply(GameEffects::DistrictReference object) {
    object->ChangeTourismChange(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234adb0
bool AdjustDistrictTourismChange::Remove(GameEffects::DistrictReference object) {
    object->ChangeTourismChange(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictTourismChange.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange>> autoregAdjustDistrictTourismChange;
}
