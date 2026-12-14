#include "c6/rock_band_effects/rock_band_effects.hpp"
#include "GameEffects/type_info.hpp"

namespace c6::rock_band_effects {
namespace {
Id negate(Id value) { return Id(0u - std::uint32_t(value)); }
} // namespace

// Linux XP2 RVA 0x23d4a70
bool AdjustPlayerRockBandUnitAlbumSales::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d4af0
bool AdjustPlayerRockBandUnitAlbumSales::Apply(GrantPlayer& subject) const {
    subject.ChangeRockBandAlbumSalesModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d4b10
bool AdjustPlayerRockBandUnitAlbumSales::Remove(GrantPlayer& subject) const {
    subject.ChangeRockBandAlbumSalesModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d6680
bool AdjustRockBandLevelDistrict::Initialize(const Arguments& args) {
    district = args.district;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6740
bool AdjustRockBandLevelDistrict::Apply(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelDistrict(district, amount);
    return true;
}

// Linux XP2 RVA 0x23d6760
bool AdjustRockBandLevelDistrict::Remove(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelDistrict(district, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d67a0
bool AdjustRockBandLevelImprovement::Initialize(const Arguments& args) {
    improvement = args.improvement;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6860
bool AdjustRockBandLevelImprovement::Apply(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelImprovement(improvement, amount);
    return true;
}

// Linux XP2 RVA 0x23d6880
bool AdjustRockBandLevelImprovement::Remove(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelImprovement(improvement, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d68c0
bool AdjustRockBandLevelNationalPark::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6940
bool AdjustRockBandLevelNationalPark::Apply(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelNationalPark(amount);
    return true;
}

// Linux XP2 RVA 0x23d6960
bool AdjustRockBandLevelNationalPark::Remove(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelNationalPark(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d69a0
bool AdjustRockBandLevelNaturalWonder::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6a20
bool AdjustRockBandLevelNaturalWonder::Apply(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelNaturalWonder(amount);
    return true;
}

// Linux XP2 RVA 0x23d6a40
bool AdjustRockBandLevelNaturalWonder::Remove(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelNaturalWonder(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d6a80
bool AdjustRockBandTourismBombValueTargetPeace::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6b00
bool AdjustRockBandTourismBombValueTargetPeace::Apply(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueTargetPeace(amount);
    return true;
}

// Linux XP2 RVA 0x23d6b20
bool AdjustRockBandTourismBombValueTargetPeace::Remove(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueTargetPeace(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d6fc0
bool AdjustTourismBombConvertCity::Initialize(const Arguments& args) {
    convert = args.convert;
    return true;
}

// Linux XP2 RVA 0x23d7020
bool AdjustTourismBombConvertCity::Apply(RockBand& subject) const {
    if (convert) subject.AddTourismBombCityConvertCity();
    else subject.RemoveTourismBombCityConvertCity();
    return true;
}

// Linux XP2 RVA 0x23d7050
bool AdjustTourismBombConvertCity::Remove(RockBand& subject) const {
    if (convert) subject.RemoveTourismBombCityConvertCity();
    else subject.AddTourismBombCityConvertCity();
    return true;
}

// Linux XP2 RVA 0x23d70a0
bool AdjustTourismBombDistrict::Initialize(const Arguments& args) {
    district = args.district;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7160
bool AdjustTourismBombDistrict::Apply(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueDistrict(district, amount);
    return true;
}

// Linux XP2 RVA 0x23d7180
bool AdjustTourismBombDistrict::Remove(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueDistrict(district, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d71c0
bool AdjustTourismBombNationalPark::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7240
bool AdjustTourismBombNationalPark::Apply(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueNationalPark(amount);
    return true;
}

// Linux XP2 RVA 0x23d7260
bool AdjustTourismBombNationalPark::Remove(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueNationalPark(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d72a0
bool AdjustTourismBombNaturalWonder::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7320
bool AdjustTourismBombNaturalWonder::Apply(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueNaturalWonder(amount);
    return true;
}

// Linux XP2 RVA 0x23d7340
bool AdjustTourismBombNaturalWonder::Remove(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueNaturalWonder(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d7380
bool AdjustTourismBombRange::Initialize(const Arguments& args) {
    modifier = args.modifier_q8 >> 8;
    range = args.range_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7450
bool AdjustTourismBombRange::Apply(RockBand& subject) const {
    subject.ChangeModifiedTourismBombPlayerRange(range);
    subject.ChangeModifiedTourismBombValueAtRange(modifier);
    return true;
}

// Linux XP2 RVA 0x23d7490
bool AdjustTourismBombRange::Remove(RockBand& subject) const {
    subject.ChangeModifiedTourismBombPlayerRange(negate(range));
    subject.ChangeModifiedTourismBombValueAtRange(negate(modifier));
    return true;
}

// Linux XP2 RVA 0x23d74f0
bool AdjustTourismBombValueImprovement::Initialize(const Arguments& args) {
    improvement = args.improvement;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d75b0
bool AdjustTourismBombValueImprovement::Apply(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueImprovement(improvement, amount);
    return true;
}

// Linux XP2 RVA 0x23d75d0
bool AdjustTourismBombValueImprovement::Remove(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueImprovement(improvement, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d8680
bool AdjustUnitPostTourismBombLoyalty::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d8700
bool AdjustUnitPostTourismBombLoyalty::Apply(RockBand& subject) const {
    subject.ChangePostTourismBombForeignLoyalty(amount);
    return true;
}

// Linux XP2 RVA 0x23d8720
bool AdjustUnitPostTourismBombLoyalty::Remove(RockBand& subject) const {
    subject.ChangePostTourismBombForeignLoyalty(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d89c0
bool AdjustYieldPerTourismBomb::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23d8a80
bool AdjustYieldPerTourismBomb::Apply(RockBand& subject) const {
    subject.ChangeModifiedYieldPerTourismBomb(yield, amount);
    return true;
}

// Linux XP2 RVA 0x23d8aa0
bool AdjustYieldPerTourismBomb::Remove(RockBand& subject) const {
    subject.ChangeModifiedYieldPerTourismBomb(yield, negate(amount));
    return true;
}

} // namespace c6::rock_band_effects

namespace c6::rock_band_effects {

// Linux XP2 RVA 0x23d4a20
const char* AdjustPlayerRockBandUnitAlbumSales::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ROCK_BAND_UNIT_ALBUM_SALES"; }

// Linux XP2 RVA 0x23d4a30
void AdjustPlayerRockBandUnitAlbumSales::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Adjust rock band album sales.");
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x2437fa0
void AdjustPlayerRockBandUnitAlbumSales::Destruct() {
    /* XP2 assembly
    0x2437fa0: push   rbx
    0x2437fa1: mov    rbx,rdi
    0x2437fa4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437fa9: mov    rdi,rbx
    0x2437fac: pop    rbx
    0x2437fad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2437fa0);
}

// XP2 pending 0x2603620
void AdjustPlayerRockBandUnitAlbumSales::Construct() {
    /* XP2 assembly
    0x2603620: push   rbx
    0x2603621: mov    rbx,rdi
    0x2603624: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2603629: mov    rax,QWORD PTR [rip+0x15099a8]        # 3b0cfd8 <vtable for GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales+0xb1710>
    0x2603630: add    rax,0x10
    0x2603634: mov    QWORD PTR [rbx],rax
    0x2603637: pop    rbx
    0x2603638: ret
    */
    ::xp2::unimplemented(0x2603620);
}

} // namespace c6::rock_band_effects

namespace c6::rock_band_effects {

// Linux XP2 RVA 0x23d6660
const char* AdjustRockBandLevelDistrict::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_DISTRICT"; }

// Linux XP2 RVA 0x23d6670
void AdjustRockBandLevelDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2438260
void AdjustRockBandLevelDistrict::Destruct() {
    /* XP2 assembly
    0x2438260: push   rbx
    0x2438261: mov    rbx,rdi
    0x2438264: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438269: mov    rdi,rbx
    0x243826c: pop    rbx
    0x243826d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438260);
}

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

} // namespace c6::rock_band_effects

namespace c6::rock_band_effects {

// Linux XP2 RVA 0x23d6780
const char* AdjustRockBandLevelImprovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_IMPROVEMENT"; }

// Linux XP2 RVA 0x23d6790
void AdjustRockBandLevelImprovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2438280
void AdjustRockBandLevelImprovement::Destruct() {
    /* XP2 assembly
    0x2438280: push   rbx
    0x2438281: mov    rbx,rdi
    0x2438284: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438289: mov    rdi,rbx
    0x243828c: pop    rbx
    0x243828d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438280);
}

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

} // namespace c6::rock_band_effects

namespace c6::rock_band_effects {

// Linux XP2 RVA 0x23d68a0
const char* AdjustRockBandLevelNationalPark::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_NATIONAL_PARK"; }

// Linux XP2 RVA 0x23d68b0
void AdjustRockBandLevelNationalPark::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24382a0
void AdjustRockBandLevelNationalPark::Destruct() {
    /* XP2 assembly
    0x24382a0: push   rbx
    0x24382a1: mov    rbx,rdi
    0x24382a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24382a9: mov    rdi,rbx
    0x24382ac: pop    rbx
    0x24382ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24382a0);
}

// XP2 pending 0x260b7a0
void AdjustRockBandLevelNationalPark::Construct() {
    /* XP2 assembly
    0x260b7a0: push   rbx
    0x260b7a1: mov    rbx,rdi
    0x260b7a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260b7a9: mov    rax,QWORD PTR [rip+0x150f2c0]        # 3b1aa70 <vtable for GameEffects::Effects::AdjustRockBandLevelNationalPark+0xbe2a8>
    0x260b7b0: add    rax,0x10
    0x260b7b4: mov    QWORD PTR [rbx],rax
    0x260b7b7: pop    rbx
    0x260b7b8: ret
    */
    ::xp2::unimplemented(0x260b7a0);
}

} // namespace c6::rock_band_effects

namespace c6::rock_band_effects {

// Linux XP2 RVA 0x23d6980
const char* AdjustRockBandLevelNaturalWonder::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_NATURAL_WONDER"; }

// Linux XP2 RVA 0x23d6990
void AdjustRockBandLevelNaturalWonder::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24382c0
void AdjustRockBandLevelNaturalWonder::Destruct() {
    /* XP2 assembly
    0x24382c0: push   rbx
    0x24382c1: mov    rbx,rdi
    0x24382c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24382c9: mov    rdi,rbx
    0x24382cc: pop    rbx
    0x24382cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24382c0);
}

// XP2 pending 0x260bd00
void AdjustRockBandLevelNaturalWonder::Construct() {
    /* XP2 assembly
    0x260bd00: push   rbx
    0x260bd01: mov    rbx,rdi
    0x260bd04: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260bd09: mov    rax,QWORD PTR [rip+0x14ff828]        # 3b0b538 <vtable for GameEffects::Effects::AdjustRockBandLevelNaturalWonder+0xaecd0>
    0x260bd10: add    rax,0x10
    0x260bd14: mov    QWORD PTR [rbx],rax
    0x260bd17: pop    rbx
    0x260bd18: ret
    */
    ::xp2::unimplemented(0x260bd00);
}

} // namespace c6::rock_band_effects

namespace c6::rock_band_effects {

// Linux XP2 RVA 0x23d6a60
const char* AdjustRockBandTourismBombValueTargetPeace::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_TOURISM_BOMB_VALUE_PEACE"; }

// Linux XP2 RVA 0x23d6a70
void AdjustRockBandTourismBombValueTargetPeace::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24382e0
void AdjustRockBandTourismBombValueTargetPeace::Destruct() {
    /* XP2 assembly
    0x24382e0: push   rbx
    0x24382e1: mov    rbx,rdi
    0x24382e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24382e9: mov    rdi,rbx
    0x24382ec: pop    rbx
    0x24382ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24382e0);
}

// XP2 pending 0x260c260
void AdjustRockBandTourismBombValueTargetPeace::Construct() {
    /* XP2 assembly
    0x260c260: push   rbx
    0x260c261: mov    rbx,rdi
    0x260c264: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260c269: mov    rax,QWORD PTR [rip+0x1504308]        # 3b10578 <vtable for GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace+0xb3c70>
    0x260c270: add    rax,0x10
    0x260c274: mov    QWORD PTR [rbx],rax
    0x260c277: pop    rbx
    0x260c278: ret
    */
    ::xp2::unimplemented(0x260c260);
}

} // namespace c6::rock_band_effects

namespace c6::rock_band_effects {

// Linux XP2 RVA 0x23d6fa0
const char* AdjustTourismBombConvertCity::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_CONVERT_CITY"; }

// Linux XP2 RVA 0x23d6fb0
void AdjustTourismBombConvertCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2438380
void AdjustTourismBombConvertCity::Destruct() {
    /* XP2 assembly
    0x2438380: push   rbx
    0x2438381: mov    rbx,rdi
    0x2438384: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438389: mov    rdi,rbx
    0x243838c: pop    rbx
    0x243838d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438380);
}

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

} // namespace c6::rock_band_effects

namespace c6::rock_band_effects {

// Linux XP2 RVA 0x23d7080
const char* AdjustTourismBombDistrict::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_DISTRICT"; }

// Linux XP2 RVA 0x23d7090
void AdjustTourismBombDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24383a0
void AdjustTourismBombDistrict::Destruct() {
    /* XP2 assembly
    0x24383a0: push   rbx
    0x24383a1: mov    rbx,rdi
    0x24383a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24383a9: mov    rdi,rbx
    0x24383ac: pop    rbx
    0x24383ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24383a0);
}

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

} // namespace c6::rock_band_effects

namespace c6::rock_band_effects {

// Linux XP2 RVA 0x23d71a0
const char* AdjustTourismBombNationalPark::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_NATIONAL_PARK"; }

// Linux XP2 RVA 0x23d71b0
void AdjustTourismBombNationalPark::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24383c0
void AdjustTourismBombNationalPark::Destruct() {
    /* XP2 assembly
    0x24383c0: push   rbx
    0x24383c1: mov    rbx,rdi
    0x24383c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24383c9: mov    rdi,rbx
    0x24383cc: pop    rbx
    0x24383cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24383c0);
}

// XP2 pending 0x260e800
void AdjustTourismBombNationalPark::Construct() {
    /* XP2 assembly
    0x260e800: push   rbx
    0x260e801: mov    rbx,rdi
    0x260e804: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260e809: mov    rax,QWORD PTR [rip+0x14fb158]        # 3b09968 <vtable for GameEffects::Effects::AdjustTourismBombNationalPark+0xacc00>
    0x260e810: add    rax,0x10
    0x260e814: mov    QWORD PTR [rbx],rax
    0x260e817: pop    rbx
    0x260e818: ret
    */
    ::xp2::unimplemented(0x260e800);
}

} // namespace c6::rock_band_effects

namespace c6::rock_band_effects {

// Linux XP2 RVA 0x23d7280
const char* AdjustTourismBombNaturalWonder::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_NATURAL_WONDER"; }

// Linux XP2 RVA 0x23d7290
void AdjustTourismBombNaturalWonder::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24383e0
void AdjustTourismBombNaturalWonder::Destruct() {
    /* XP2 assembly
    0x24383e0: push   rbx
    0x24383e1: mov    rbx,rdi
    0x24383e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24383e9: mov    rdi,rbx
    0x24383ec: pop    rbx
    0x24383ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24383e0);
}

// XP2 pending 0x260ed60
void AdjustTourismBombNaturalWonder::Construct() {
    /* XP2 assembly
    0x260ed60: push   rbx
    0x260ed61: mov    rbx,rdi
    0x260ed64: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260ed69: mov    rax,QWORD PTR [rip+0x15057b0]        # 3b14520 <vtable for GameEffects::Effects::AdjustTourismBombNaturalWonder+0xb7718>
    0x260ed70: add    rax,0x10
    0x260ed74: mov    QWORD PTR [rbx],rax
    0x260ed77: pop    rbx
    0x260ed78: ret
    */
    ::xp2::unimplemented(0x260ed60);
}

} // namespace c6::rock_band_effects

namespace c6::rock_band_effects {

// Linux XP2 RVA 0x23d7360
const char* AdjustTourismBombRange::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_RANGE"; }

// Linux XP2 RVA 0x23d7370
void AdjustTourismBombRange::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2438400
void AdjustTourismBombRange::Destruct() {
    /* XP2 assembly
    0x2438400: push   rbx
    0x2438401: mov    rbx,rdi
    0x2438404: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438409: mov    rdi,rbx
    0x243840c: pop    rbx
    0x243840d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438400);
}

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

} // namespace c6::rock_band_effects

namespace c6::rock_band_effects {

// Linux XP2 RVA 0x23d74d0
const char* AdjustTourismBombValueImprovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_IMPROVEMENT"; }

// Linux XP2 RVA 0x23d74e0
void AdjustTourismBombValueImprovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2438420
void AdjustTourismBombValueImprovement::Destruct() {
    /* XP2 assembly
    0x2438420: push   rbx
    0x2438421: mov    rbx,rdi
    0x2438424: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438429: mov    rdi,rbx
    0x243842c: pop    rbx
    0x243842d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438420);
}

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

} // namespace c6::rock_band_effects

namespace c6::rock_band_effects {

// Linux XP2 RVA 0x23d8660
const char* AdjustUnitPostTourismBombLoyalty::GetTypeName() { return "EFFECT_ADJUST_UNIT_POST_TOURISM_BOMB_LOYALTY"; }

// Linux XP2 RVA 0x23d8670
void AdjustUnitPostTourismBombLoyalty::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24386a0
void AdjustUnitPostTourismBombLoyalty::Destruct() {
    /* XP2 assembly
    0x24386a0: push   rbx
    0x24386a1: mov    rbx,rdi
    0x24386a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24386a9: mov    rdi,rbx
    0x24386ac: pop    rbx
    0x24386ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24386a0);
}

// XP2 pending 0x26153a0
void AdjustUnitPostTourismBombLoyalty::Construct() {
    /* XP2 assembly
    0x26153a0: push   rbx
    0x26153a1: mov    rbx,rdi
    0x26153a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x26153a9: mov    rax,QWORD PTR [rip+0x15037d8]        # 3b18b88 <vtable for GameEffects::Effects::AdjustUnitPostTourismBombLoyalty+0xbb1b0>
    0x26153b0: add    rax,0x10
    0x26153b4: mov    QWORD PTR [rbx],rax
    0x26153b7: pop    rbx
    0x26153b8: ret
    */
    ::xp2::unimplemented(0x26153a0);
}

} // namespace c6::rock_band_effects

namespace c6::rock_band_effects {

// Linux XP2 RVA 0x23d89a0
const char* AdjustYieldPerTourismBomb::GetTypeName() { return "EFFECT_ADJUST_UNIT_YIELD_PER_TOURISM_BOMB"; }

// Linux XP2 RVA 0x23d89b0
void AdjustYieldPerTourismBomb::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2438700
void AdjustYieldPerTourismBomb::Destruct() {
    /* XP2 assembly
    0x2438700: push   rbx
    0x2438701: mov    rbx,rdi
    0x2438704: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438709: mov    rdi,rbx
    0x243870c: pop    rbx
    0x243870d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438700);
}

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

} // namespace c6::rock_band_effects
