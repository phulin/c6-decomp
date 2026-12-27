#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustAutoThemedBuildingsWithXSlots.hpp"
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
#include "au/GameEffects/Effects/AdjustAutoThemedBuildingsWithXSlots.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cdce0
const char * AdjustAutoThemedBuildingsWithXSlots::GetTypeName() { return "EFFECT_ADJUST_AUTO_THEMED_BUILDINGS_WITH_X_SLOTS"; }

// Linux XP2 RVA 0x23cdcf0
void AdjustAutoThemedBuildingsWithXSlots::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cdd00
bool AdjustAutoThemedBuildingsWithXSlots::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_bIsWonder = args.GetBooleanValue("IsWonder", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAutoThemedBuildingsWithXSlots.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>> autoregAdjustAutoThemedBuildingsWithXSlots;
}
