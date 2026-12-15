#include "GameEffects/Effects/RockBand.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace Simulation::RockBandEffects {
namespace {
Id negate(Id value) { return Id(0u - std::uint32_t(value)); }
} // namespace

}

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
bool AdjustRockBandLevelDistrict::Initialize(const Simulation::RockBandEffects::Arguments& args) {
    district = args.district;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6740
bool AdjustRockBandLevelDistrict::Apply(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelDistrict(district, amount);
    return true;
}

// Linux XP2 RVA 0x23d6760
bool AdjustRockBandLevelDistrict::Remove(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelDistrict(district, Simulation::RockBandEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d67a0
bool AdjustRockBandLevelImprovement::Initialize(const Simulation::RockBandEffects::Arguments& args) {
    improvement = args.improvement;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6860
bool AdjustRockBandLevelImprovement::Apply(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelImprovement(improvement, amount);
    return true;
}

// Linux XP2 RVA 0x23d6880
bool AdjustRockBandLevelImprovement::Remove(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelImprovement(improvement, Simulation::RockBandEffects::negate(amount));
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
bool AdjustTourismBombConvertCity::Initialize(const Simulation::RockBandEffects::Arguments& args) {
    convert = args.convert;
    return true;
}

// Linux XP2 RVA 0x23d7020
bool AdjustTourismBombConvertCity::Apply(GameCore::Unit::RockBand& subject) const {
    if (convert) subject.AddTourismBombCityConvertCity();
    else subject.RemoveTourismBombCityConvertCity();
    return true;
}

// Linux XP2 RVA 0x23d7050
bool AdjustTourismBombConvertCity::Remove(GameCore::Unit::RockBand& subject) const {
    if (convert) subject.RemoveTourismBombCityConvertCity();
    else subject.AddTourismBombCityConvertCity();
    return true;
}

// Linux XP2 RVA 0x23d70a0
bool AdjustTourismBombDistrict::Initialize(const Simulation::RockBandEffects::Arguments& args) {
    district = args.district;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7160
bool AdjustTourismBombDistrict::Apply(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueDistrict(district, amount);
    return true;
}

// Linux XP2 RVA 0x23d7180
bool AdjustTourismBombDistrict::Remove(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueDistrict(district, Simulation::RockBandEffects::negate(amount));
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
bool AdjustTourismBombRange::Initialize(const Simulation::RockBandEffects::Arguments& args) {
    modifier = args.modifier_q8 >> 8;
    range = args.range_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7450
bool AdjustTourismBombRange::Apply(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedTourismBombPlayerRange(range);
    subject.ChangeModifiedTourismBombValueAtRange(modifier);
    return true;
}

// Linux XP2 RVA 0x23d7490
bool AdjustTourismBombRange::Remove(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedTourismBombPlayerRange(Simulation::RockBandEffects::negate(range));
    subject.ChangeModifiedTourismBombValueAtRange(Simulation::RockBandEffects::negate(modifier));
    return true;
}

// Linux XP2 RVA 0x23d74f0
bool AdjustTourismBombValueImprovement::Initialize(const Simulation::RockBandEffects::Arguments& args) {
    improvement = args.improvement;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d75b0
bool AdjustTourismBombValueImprovement::Apply(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueImprovement(improvement, amount);
    return true;
}

// Linux XP2 RVA 0x23d75d0
bool AdjustTourismBombValueImprovement::Remove(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueImprovement(improvement, Simulation::RockBandEffects::negate(amount));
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
bool AdjustYieldPerTourismBomb::Initialize(const Simulation::RockBandEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23d8a80
bool AdjustYieldPerTourismBomb::Apply(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedYieldPerTourismBomb(yield, amount);
    return true;
}

// Linux XP2 RVA 0x23d8aa0
bool AdjustYieldPerTourismBomb::Remove(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedYieldPerTourismBomb(yield, Simulation::RockBandEffects::negate(amount));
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

// XP2 pending 0x260ace0
void AdjustRockBandLevelDistrict::Construct() {
    /* XP2 assembly
    0x260ace0: push   rbx
    0x260ace1: mov    rbx,rdi
    0x260ace4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260ace9: mov    rax,QWORD PTR [rip+0x1513c50]        # 3b1e940 <vtable for GameEffects::Effects::AdjustRockBandLevelDistrict+0xc22b8>
    0x260acf0: add    rax,0x10
    0x260acf4: mov    QWORD PTR [rbx],rax
    0x260acf7: pop    rbx
    0x260acf8: ret
    */
    ::xp2::unimplemented(0x260ace0);
}

// Linux XP2 RVA 0x23d6780
const char* AdjustRockBandLevelImprovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_IMPROVEMENT"; }

// Linux XP2 RVA 0x23d6790
void AdjustRockBandLevelImprovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x260b240
void AdjustRockBandLevelImprovement::Construct() {
    /* XP2 assembly
    0x260b240: push   rbx
    0x260b241: mov    rbx,rdi
    0x260b244: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260b249: mov    rax,QWORD PTR [rip+0x14fc1b8]        # 3b07408 <vtable for GameEffects::Effects::AdjustRockBandLevelImprovement+0xaace0>
    0x260b250: add    rax,0x10
    0x260b254: mov    QWORD PTR [rbx],rax
    0x260b257: pop    rbx
    0x260b258: ret
    */
    ::xp2::unimplemented(0x260b240);
}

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

// XP2 pending 0x260dd40
void AdjustTourismBombConvertCity::Construct() {
    /* XP2 assembly
    0x260dd40: push   rbx
    0x260dd41: mov    rbx,rdi
    0x260dd44: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260dd49: mov    rax,QWORD PTR [rip+0x15010b0]        # 3b0ee00 <vtable for GameEffects::Effects::AdjustTourismBombConvertCity+0xb21d8>
    0x260dd50: add    rax,0x10
    0x260dd54: mov    QWORD PTR [rbx],rax
    0x260dd57: pop    rbx
    0x260dd58: ret
    */
    ::xp2::unimplemented(0x260dd40);
}

// Linux XP2 RVA 0x23d7080
const char* AdjustTourismBombDistrict::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_DISTRICT"; }

// Linux XP2 RVA 0x23d7090
void AdjustTourismBombDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x260e2a0
void AdjustTourismBombDistrict::Construct() {
    /* XP2 assembly
    0x260e2a0: push   rbx
    0x260e2a1: mov    rbx,rdi
    0x260e2a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260e2a9: mov    rax,QWORD PTR [rip+0x14fd9f8]        # 3b0bca8 <vtable for GameEffects::Effects::AdjustTourismBombDistrict+0xaefe0>
    0x260e2b0: add    rax,0x10
    0x260e2b4: mov    QWORD PTR [rbx],rax
    0x260e2b7: pop    rbx
    0x260e2b8: ret
    */
    ::xp2::unimplemented(0x260e2a0);
}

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

// XP2 pending 0x260f2c0
void AdjustTourismBombRange::Construct() {
    /* XP2 assembly
    0x260f2c0: push   rbx
    0x260f2c1: mov    rbx,rdi
    0x260f2c4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260f2c9: mov    rax,QWORD PTR [rip+0x1503e20]        # 3b130f0 <vtable for GameEffects::Effects::AdjustTourismBombRange+0xb6248>
    0x260f2d0: add    rax,0x10
    0x260f2d4: mov    QWORD PTR [rbx],rax
    0x260f2d7: pop    rbx
    0x260f2d8: ret
    */
    ::xp2::unimplemented(0x260f2c0);
}

// Linux XP2 RVA 0x23d74d0
const char* AdjustTourismBombValueImprovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_IMPROVEMENT"; }

// Linux XP2 RVA 0x23d74e0
void AdjustTourismBombValueImprovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x260f820
void AdjustTourismBombValueImprovement::Construct() {
    /* XP2 assembly
    0x260f820: push   rbx
    0x260f821: mov    rbx,rdi
    0x260f824: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260f829: mov    rax,QWORD PTR [rip+0x14f6640]        # 3b05e70 <vtable for GameEffects::Effects::AdjustTourismBombValueImprovement+0xa8f28>
    0x260f830: add    rax,0x10
    0x260f834: mov    QWORD PTR [rbx],rax
    0x260f837: pop    rbx
    0x260f838: ret
    */
    ::xp2::unimplemented(0x260f820);
}

// Linux XP2 RVA 0x23d8660
const char* AdjustUnitPostTourismBombLoyalty::GetTypeName() { return "EFFECT_ADJUST_UNIT_POST_TOURISM_BOMB_LOYALTY"; }

// Linux XP2 RVA 0x23d8670
void AdjustUnitPostTourismBombLoyalty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d89a0
const char* AdjustYieldPerTourismBomb::GetTypeName() { return "EFFECT_ADJUST_UNIT_YIELD_PER_TOURISM_BOMB"; }

// Linux XP2 RVA 0x23d89b0
void AdjustYieldPerTourismBomb::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26163c0
void AdjustYieldPerTourismBomb::Construct() {
    /* XP2 assembly
    0x26163c0: push   rbx
    0x26163c1: mov    rbx,rdi
    0x26163c4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x26163c9: mov    rax,QWORD PTR [rip+0x14fdc30]        # 3b14000 <vtable for GameEffects::Effects::AdjustYieldPerTourismBomb+0xb6448>
    0x26163d0: add    rax,0x10
    0x26163d4: mov    QWORD PTR [rbx],rax
    0x26163d7: pop    rbx
    0x26163d8: ret
    */
    ::xp2::unimplemented(0x26163c0);
}

} // namespace GameEffects::Effects
