#include "GameEffects/Effects/RockBand.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace Simulation::RockBandEffects {
namespace {
Id negate(Id value) { return Id(0u - std::uint32_t(value)); }
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4a70
bool AdjustPlayerRockBandUnitAlbumSales::Initialize(const Simulation::RockBandEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d4af0
bool AdjustPlayerRockBandUnitAlbumSales::Apply(Simulation::Initialization::GrantPlayer& subject) const {
    subject.ChangeRockBandAlbumSalesModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d4b10
bool AdjustPlayerRockBandUnitAlbumSales::Remove(Simulation::Initialization::GrantPlayer& subject) const {
    subject.ChangeRockBandAlbumSalesModifier(Simulation::RockBandEffects::negate(amount));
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
bool AdjustRockBandLevelNationalPark::Initialize(const Simulation::RockBandEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6940
bool AdjustRockBandLevelNationalPark::Apply(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelNationalPark(amount);
    return true;
}

// Linux XP2 RVA 0x23d6960
bool AdjustRockBandLevelNationalPark::Remove(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelNationalPark(Simulation::RockBandEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d69a0
bool AdjustRockBandLevelNaturalWonder::Initialize(const Simulation::RockBandEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6a20
bool AdjustRockBandLevelNaturalWonder::Apply(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelNaturalWonder(amount);
    return true;
}

// Linux XP2 RVA 0x23d6a40
bool AdjustRockBandLevelNaturalWonder::Remove(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelNaturalWonder(Simulation::RockBandEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d6a80
bool AdjustRockBandTourismBombValueTargetPeace::Initialize(const Simulation::RockBandEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6b00
bool AdjustRockBandTourismBombValueTargetPeace::Apply(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueTargetPeace(amount);
    return true;
}

// Linux XP2 RVA 0x23d6b20
bool AdjustRockBandTourismBombValueTargetPeace::Remove(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueTargetPeace(Simulation::RockBandEffects::negate(amount));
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
bool AdjustTourismBombNationalPark::Initialize(const Simulation::RockBandEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7240
bool AdjustTourismBombNationalPark::Apply(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueNationalPark(amount);
    return true;
}

// Linux XP2 RVA 0x23d7260
bool AdjustTourismBombNationalPark::Remove(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueNationalPark(Simulation::RockBandEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d72a0
bool AdjustTourismBombNaturalWonder::Initialize(const Simulation::RockBandEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7320
bool AdjustTourismBombNaturalWonder::Apply(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueNaturalWonder(amount);
    return true;
}

// Linux XP2 RVA 0x23d7340
bool AdjustTourismBombNaturalWonder::Remove(GameCore::Unit::RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueNaturalWonder(Simulation::RockBandEffects::negate(amount));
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
bool AdjustUnitPostTourismBombLoyalty::Initialize(const Simulation::RockBandEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d8700
bool AdjustUnitPostTourismBombLoyalty::Apply(GameCore::Unit::RockBand& subject) const {
    subject.ChangePostTourismBombForeignLoyalty(amount);
    return true;
}

// Linux XP2 RVA 0x23d8720
bool AdjustUnitPostTourismBombLoyalty::Remove(GameCore::Unit::RockBand& subject) const {
    subject.ChangePostTourismBombForeignLoyalty(Simulation::RockBandEffects::negate(amount));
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

// Linux XP2 RVA 0x23d6980
const char* AdjustRockBandLevelNaturalWonder::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_NATURAL_WONDER"; }

// Linux XP2 RVA 0x23d6990
void AdjustRockBandLevelNaturalWonder::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23d6a60
const char* AdjustRockBandTourismBombValueTargetPeace::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_TOURISM_BOMB_VALUE_PEACE"; }

// Linux XP2 RVA 0x23d6a70
void AdjustRockBandTourismBombValueTargetPeace::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23d7280
const char* AdjustTourismBombNaturalWonder::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_NATURAL_WONDER"; }

// Linux XP2 RVA 0x23d7290
void AdjustTourismBombNaturalWonder::GetTypeInfo(GameEffects::TypeInfo&) {}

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
