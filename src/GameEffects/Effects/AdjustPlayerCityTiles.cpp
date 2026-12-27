#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerCityTiles.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerCityTiles.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles>> autoregAdjustPlayerCityTiles;
}
