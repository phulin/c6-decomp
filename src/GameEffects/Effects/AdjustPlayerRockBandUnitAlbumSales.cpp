#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameEffects/Effects/AdjustPlayerRockBandUnitAlbumSales.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerRockBandUnitAlbumSales.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4a20
const char * AdjustPlayerRockBandUnitAlbumSales::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ROCK_BAND_UNIT_ALBUM_SALES"; }

// Linux XP2 RVA 0x23d4a30
void AdjustPlayerRockBandUnitAlbumSales::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Description("Adjust rock band album sales.");
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x23d4a70
bool AdjustPlayerRockBandUnitAlbumSales::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d4af0
bool AdjustPlayerRockBandUnitAlbumSales::Apply(GameEffects::PlayerReference object) {
    object->EditUnits().ChangeRockBandAlbumSalesModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d4b10
bool AdjustPlayerRockBandUnitAlbumSales::Remove(GameEffects::PlayerReference object) {
    object->EditUnits().ChangeRockBandAlbumSalesModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerRockBandUnitAlbumSales.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>> autoregAdjustPlayerRockBandUnitAlbumSales;
}
