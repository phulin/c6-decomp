#include "GameEffects/Effects/AdjustPlayerRockBandUnitAlbumSales.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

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

} // namespace GameEffects::Effects
