#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerCityTiles.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerCityTiles.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234e280
const char * AdjustPlayerCityTiles::GetTypeName() { return "EFFECT_ADJUST_PLAYER_CITY_TILES"; }

// Linux XP2 RVA 0x234e290
void AdjustPlayerCityTiles::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234e2a0
bool AdjustPlayerCityTiles::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234e320
bool AdjustPlayerCityTiles::Apply(GameEffects::PlayerReference object) {
    object->ChangeNumberOfModifiedCityTiles(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234e340
bool AdjustPlayerCityTiles::Remove(GameEffects::PlayerReference object) {
    object->ChangeNumberOfModifiedCityTiles(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles>> autoregAdjustPlayerCityTiles;
}
