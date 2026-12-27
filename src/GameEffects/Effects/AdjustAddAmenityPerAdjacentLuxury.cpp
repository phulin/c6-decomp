#include "GameEffects/Effects/AdjustAddAmenityPerAdjacentLuxury.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustAddAmenityPerAdjacentLuxury.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344830
const char * AdjustAddAmenityPerAdjacentLuxury::GetTypeName() { return "EFFECT_ADJUST_ADD_AMENITY_PER_ADJACENT_LUXURY"; }

// Linux XP2 RVA 0x2344840
void AdjustAddAmenityPerAdjacentLuxury::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2344850
bool AdjustAddAmenityPerAdjacentLuxury::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_AddAmenity = args.GetBooleanValue("AddAmenity", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAddAmenityPerAdjacentLuxury.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>> autoregAdjustAddAmenityPerAdjacentLuxury;
}
