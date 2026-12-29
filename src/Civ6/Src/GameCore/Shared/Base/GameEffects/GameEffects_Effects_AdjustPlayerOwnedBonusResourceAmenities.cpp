#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerOwnedBonusResourceAmenities.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>> autoregAdjustPlayerOwnedBonusResourceAmenities;
}
