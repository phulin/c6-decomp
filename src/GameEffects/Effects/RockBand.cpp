#include "GameEffects/Effects/RockBand.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4a70
bool AdjustPlayerRockBandUnitAlbumSales::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d4af0
bool AdjustPlayerRockBandUnitAlbumSales::Apply(PlayerReference player) {
    player->EditUnits()->ChangeRockBandAlbumSalesModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d4b10
bool AdjustPlayerRockBandUnitAlbumSales::Remove(PlayerReference player) {
    player->EditUnits()->ChangeRockBandAlbumSalesModifier(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d6680
bool AdjustRockBandLevelDistrict::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eDistrictType = GameCore::DistrictTypes(args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d6740
bool AdjustRockBandLevelDistrict::Apply(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedRockbandLevelDistrict(int(m_eDistrictType), m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d6760
bool AdjustRockBandLevelDistrict::Remove(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedRockbandLevelDistrict(int(m_eDistrictType), int(0u - unsigned(m_iAmount)));
    return true;
}

// Linux XP2 RVA 0x23d67a0
bool AdjustRockBandLevelImprovement::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eImprovementType = GameCore::ImprovementTypes(args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d6860
bool AdjustRockBandLevelImprovement::Apply(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedRockbandLevelImprovement(int(m_eImprovementType), m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d6880
bool AdjustRockBandLevelImprovement::Remove(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedRockbandLevelImprovement(int(m_eImprovementType), int(0u - unsigned(m_iAmount)));
    return true;
}

// Linux XP2 RVA 0x23d68c0
bool AdjustRockBandLevelNationalPark::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d6940
bool AdjustRockBandLevelNationalPark::Apply(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedRockbandLevelNationalPark(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d6960
bool AdjustRockBandLevelNationalPark::Remove(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedRockbandLevelNationalPark(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d69a0
bool AdjustRockBandLevelNaturalWonder::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d6a20
bool AdjustRockBandLevelNaturalWonder::Apply(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedRockbandLevelNaturalWonder(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d6a40
bool AdjustRockBandLevelNaturalWonder::Remove(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedRockbandLevelNaturalWonder(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d6a80
bool AdjustRockBandTourismBombValueTargetPeace::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d6b00
bool AdjustRockBandTourismBombValueTargetPeace::Apply(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedTourismBombValueTargetPeace(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d6b20
bool AdjustRockBandTourismBombValueTargetPeace::Remove(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedTourismBombValueTargetPeace(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d6fc0
bool AdjustTourismBombConvertCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bConvert = args.GetBooleanValue("Convert", false);
    return true;
}

// Linux XP2 RVA 0x23d7020
bool AdjustTourismBombConvertCity::Apply(UnitReference unit) {
    if (m_bConvert) unit->EditRockBand().AddTourismBombCityConvertCity();
    else unit->EditRockBand().RemoveTourismBombCityConvertCity();
    return true;
}

// Linux XP2 RVA 0x23d7050
bool AdjustTourismBombConvertCity::Remove(UnitReference unit) {
    if (m_bConvert) unit->EditRockBand().RemoveTourismBombCityConvertCity();
    else unit->EditRockBand().AddTourismBombCityConvertCity();
    return true;
}

// Linux XP2 RVA 0x23d70a0
bool AdjustTourismBombDistrict::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eDistrictType = GameCore::DistrictTypes(args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d7160
bool AdjustTourismBombDistrict::Apply(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedTourismBombValueDistrict(int(m_eDistrictType), m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d7180
bool AdjustTourismBombDistrict::Remove(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedTourismBombValueDistrict(int(m_eDistrictType), int(0u - unsigned(m_iAmount)));
    return true;
}

// Linux XP2 RVA 0x23d71c0
bool AdjustTourismBombNationalPark::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d7240
bool AdjustTourismBombNationalPark::Apply(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedTourismBombValueNationalPark(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d7260
bool AdjustTourismBombNationalPark::Remove(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedTourismBombValueNationalPark(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d72a0
bool AdjustTourismBombNaturalWonder::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d7320
bool AdjustTourismBombNaturalWonder::Apply(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedTourismBombValueNaturalWonder(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d7340
bool AdjustTourismBombNaturalWonder::Remove(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedTourismBombValueNaturalWonder(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d7380
bool AdjustTourismBombRange::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("Modifier", 0));
    m_iRange = GameCore::FixedPoint::AsInt(args.GetNumericValue("Range", 0));
    return true;
}

// Linux XP2 RVA 0x23d7450
bool AdjustTourismBombRange::Apply(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedTourismBombPlayerRange(m_iRange);
    unit->EditRockBand().ChangeModifiedTourismBombValueAtRange(m_iModifier);
    return true;
}

// Linux XP2 RVA 0x23d7490
bool AdjustTourismBombRange::Remove(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedTourismBombPlayerRange(int(0u - unsigned(m_iRange)));
    unit->EditRockBand().ChangeModifiedTourismBombValueAtRange(int(0u - unsigned(m_iModifier)));
    return true;
}

// Linux XP2 RVA 0x23d74f0
bool AdjustTourismBombValueImprovement::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eImprovementType = GameCore::ImprovementTypes(args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d75b0
bool AdjustTourismBombValueImprovement::Apply(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedTourismBombValueImprovement(int(m_eImprovementType), m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d75d0
bool AdjustTourismBombValueImprovement::Remove(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedTourismBombValueImprovement(int(m_eImprovementType), int(0u - unsigned(m_iAmount)));
    return true;
}

// Linux XP2 RVA 0x23d8680
bool AdjustUnitPostTourismBombLoyalty::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d8700
bool AdjustUnitPostTourismBombLoyalty::Apply(UnitReference unit) {
    unit->EditRockBand().ChangePostTourismBombForeignLoyalty(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d8720
bool AdjustUnitPostTourismBombLoyalty::Remove(UnitReference unit) {
    unit->EditRockBand().ChangePostTourismBombForeignLoyalty(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d89c0
bool AdjustYieldPerTourismBomb::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_eYieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d8a80
bool AdjustYieldPerTourismBomb::Apply(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedYieldPerTourismBomb(int(m_eYieldType), m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d8aa0
bool AdjustYieldPerTourismBomb::Remove(UnitReference unit) {
    unit->EditRockBand().ChangeModifiedYieldPerTourismBomb(int(m_eYieldType), int(0u - unsigned(m_iAmount)));
    return true;
}

// Linux XP2 RVA 0x23d4a20
const char* AdjustPlayerRockBandUnitAlbumSales::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ROCK_BAND_UNIT_ALBUM_SALES"; }

// Linux XP2 RVA 0x23d4a30
void AdjustPlayerRockBandUnitAlbumSales::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Adjust rock band album sales.");
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x23d6660
const char* AdjustRockBandLevelDistrict::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_DISTRICT"; }

// Linux XP2 RVA 0x23d6670
void AdjustRockBandLevelDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d6780
const char* AdjustRockBandLevelImprovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_IMPROVEMENT"; }

// Linux XP2 RVA 0x23d6790
void AdjustRockBandLevelImprovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d68a0
const char* AdjustRockBandLevelNationalPark::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_NATIONAL_PARK"; }

// Linux XP2 RVA 0x23d68b0
void AdjustRockBandLevelNationalPark::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d6980
const char* AdjustRockBandLevelNaturalWonder::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_NATURAL_WONDER"; }

// Linux XP2 RVA 0x23d6990
void AdjustRockBandLevelNaturalWonder::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d6a60
const char* AdjustRockBandTourismBombValueTargetPeace::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_TOURISM_BOMB_VALUE_PEACE"; }

// Linux XP2 RVA 0x23d6a70
void AdjustRockBandTourismBombValueTargetPeace::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d6fa0
const char* AdjustTourismBombConvertCity::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_CONVERT_CITY"; }

// Linux XP2 RVA 0x23d6fb0
void AdjustTourismBombConvertCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d7080
const char* AdjustTourismBombDistrict::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_DISTRICT"; }

// Linux XP2 RVA 0x23d7090
void AdjustTourismBombDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d71a0
const char* AdjustTourismBombNationalPark::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_NATIONAL_PARK"; }

// Linux XP2 RVA 0x23d71b0
void AdjustTourismBombNationalPark::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d7280
const char* AdjustTourismBombNaturalWonder::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_NATURAL_WONDER"; }

// Linux XP2 RVA 0x23d7290
void AdjustTourismBombNaturalWonder::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d7360
const char* AdjustTourismBombRange::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_RANGE"; }

// Linux XP2 RVA 0x23d7370
void AdjustTourismBombRange::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d74d0
const char* AdjustTourismBombValueImprovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_IMPROVEMENT"; }

// Linux XP2 RVA 0x23d74e0
void AdjustTourismBombValueImprovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d8660
const char* AdjustUnitPostTourismBombLoyalty::GetTypeName() { return "EFFECT_ADJUST_UNIT_POST_TOURISM_BOMB_LOYALTY"; }

// Linux XP2 RVA 0x23d8670
void AdjustUnitPostTourismBombLoyalty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d89a0
const char* AdjustYieldPerTourismBomb::GetTypeName() { return "EFFECT_ADJUST_UNIT_YIELD_PER_TOURISM_BOMB"; }

// Linux XP2 RVA 0x23d89b0
void AdjustYieldPerTourismBomb::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
