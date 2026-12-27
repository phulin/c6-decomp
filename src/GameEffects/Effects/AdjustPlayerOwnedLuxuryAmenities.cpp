#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/Effects/AdjustPlayerOwnedLuxuryAmenities.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerOwnedLuxuryAmenities.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f8c0
const char * AdjustPlayerOwnedLuxuryAmenities::GetTypeName() { return "EFFECT_ADJUST_OWNED_LUXURY_EXTRA_AMENITIES"; }

// Linux XP2 RVA 0x234f8d0
void AdjustPlayerOwnedLuxuryAmenities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f8e0
bool AdjustPlayerOwnedLuxuryAmenities::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234f960
bool AdjustPlayerOwnedLuxuryAmenities::Apply(GameEffects::PlayerReference object) {
    object->EditResources().ChangeExtraAmenitiesPerOwnedLuxuryResource(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234f980
bool AdjustPlayerOwnedLuxuryAmenities::Remove(GameEffects::PlayerReference object) {
    object->EditResources().ChangeExtraAmenitiesPerOwnedLuxuryResource(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerOwnedLuxuryAmenities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>> autoregAdjustPlayerOwnedLuxuryAmenities;
}
