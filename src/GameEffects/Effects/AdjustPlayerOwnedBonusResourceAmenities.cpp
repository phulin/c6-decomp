#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/Effects/AdjustPlayerOwnedBonusResourceAmenities.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerOwnedBonusResourceAmenities.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f7e0
const char * AdjustPlayerOwnedBonusResourceAmenities::GetTypeName() { return "EFFECT_ADJUST_OWNED_BONUS_RESOURCE_EXTRA_AMENITIES"; }

// Linux XP2 RVA 0x234f7f0
void AdjustPlayerOwnedBonusResourceAmenities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f800
bool AdjustPlayerOwnedBonusResourceAmenities::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234f880
bool AdjustPlayerOwnedBonusResourceAmenities::Apply(GameEffects::PlayerReference object) {
    object->EditResources().ChangeExtraAmenitiesPerOwnedBonusResource(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234f8a0
bool AdjustPlayerOwnedBonusResourceAmenities::Remove(GameEffects::PlayerReference object) {
    object->EditResources().ChangeExtraAmenitiesPerOwnedBonusResource(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerOwnedBonusResourceAmenities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>> autoregAdjustPlayerOwnedBonusResourceAmenities;
}
