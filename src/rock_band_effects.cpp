#include "c6/rock_band_effects.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales
// XP2 pending 0x2437fa0
c6::rock_band_effects::AdjustPlayerRockBandUnitAlbumSales::~AdjustPlayerRockBandUnitAlbumSales() {
    /* XP2 assembly
    0x2437fa0: push   rbx
    0x2437fa1: mov    rbx,rdi
    0x2437fa4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437fa9: mov    rdi,rbx
    0x2437fac: pop    rbx
    0x2437fad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437fa0";
}
// XP2 pending 0x2603620
c6::rock_band_effects::AdjustPlayerRockBandUnitAlbumSales::AdjustPlayerRockBandUnitAlbumSales() {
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
    throw "TODO: reconstruct 0x2603620";
}
// XP2 pending 0x23d4a20
const char * c6::rock_band_effects::AdjustPlayerRockBandUnitAlbumSales::GetTypeName() {
    /* XP2 assembly
    0x23d4a20: lea    rax,[rip+0xace9b0]        # 2ea33d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdca7>
    0x23d4a27: ret
    */
    throw "TODO: reconstruct 0x23d4a20";
}
// XP2 pending 0x23d4a30
void c6::rock_band_effects::AdjustPlayerRockBandUnitAlbumSales::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d4a30: push   rbx
    0x23d4a31: mov    rbx,rdi
    0x23d4a34: lea    rsi,[rip+0xace9cc]        # 2ea3407 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdcd7>
    0x23d4a3b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d4a40: lea    rsi,[rip+0xac416f]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d4a47: mov    rdi,rbx
    0x23d4a4a: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d4a4f: lea    rsi,[rip+0xbaba96]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d4a56: mov    rdi,rax
    0x23d4a59: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d4a5e: mov    rdi,rax
    0x23d4a61: pop    rbx
    0x23d4a62: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23d4a30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelDistrict
// XP2 pending 0x2438260
c6::rock_band_effects::AdjustRockBandLevelDistrict::~AdjustRockBandLevelDistrict() {
    /* XP2 assembly
    0x2438260: push   rbx
    0x2438261: mov    rbx,rdi
    0x2438264: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438269: mov    rdi,rbx
    0x243826c: pop    rbx
    0x243826d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438260";
}
// XP2 pending 0x260ace0
c6::rock_band_effects::AdjustRockBandLevelDistrict::AdjustRockBandLevelDistrict() {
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
    throw "TODO: reconstruct 0x260ace0";
}
// XP2 pending 0x23d6660
const char * c6::rock_band_effects::AdjustRockBandLevelDistrict::GetTypeName() {
    /* XP2 assembly
    0x23d6660: lea    rax,[rip+0xacd26f]        # 2ea38d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe1a6>
    0x23d6667: ret
    */
    throw "TODO: reconstruct 0x23d6660";
}
// XP2 pending 0x23d6670
void c6::rock_band_effects::AdjustRockBandLevelDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6670: ret
    */
    throw "TODO: reconstruct 0x23d6670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelImprovement
// XP2 pending 0x2438280
c6::rock_band_effects::AdjustRockBandLevelImprovement::~AdjustRockBandLevelImprovement() {
    /* XP2 assembly
    0x2438280: push   rbx
    0x2438281: mov    rbx,rdi
    0x2438284: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438289: mov    rdi,rbx
    0x243828c: pop    rbx
    0x243828d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438280";
}
// XP2 pending 0x260b240
c6::rock_band_effects::AdjustRockBandLevelImprovement::AdjustRockBandLevelImprovement() {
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
    throw "TODO: reconstruct 0x260b240";
}
// XP2 pending 0x23d6780
const char * c6::rock_band_effects::AdjustRockBandLevelImprovement::GetTypeName() {
    /* XP2 assembly
    0x23d6780: lea    rax,[rip+0xacd17b]        # 2ea3902 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe1d2>
    0x23d6787: ret
    */
    throw "TODO: reconstruct 0x23d6780";
}
// XP2 pending 0x23d6790
void c6::rock_band_effects::AdjustRockBandLevelImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6790: ret
    */
    throw "TODO: reconstruct 0x23d6790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelNationalPark
// XP2 pending 0x24382a0
c6::rock_band_effects::AdjustRockBandLevelNationalPark::~AdjustRockBandLevelNationalPark() {
    /* XP2 assembly
    0x24382a0: push   rbx
    0x24382a1: mov    rbx,rdi
    0x24382a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24382a9: mov    rdi,rbx
    0x24382ac: pop    rbx
    0x24382ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24382a0";
}
// XP2 pending 0x260b7a0
c6::rock_band_effects::AdjustRockBandLevelNationalPark::AdjustRockBandLevelNationalPark() {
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
    throw "TODO: reconstruct 0x260b7a0";
}
// XP2 pending 0x23d68a0
const char * c6::rock_band_effects::AdjustRockBandLevelNationalPark::GetTypeName() {
    /* XP2 assembly
    0x23d68a0: lea    rax,[rip+0xacd08a]        # 2ea3931 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe201>
    0x23d68a7: ret
    */
    throw "TODO: reconstruct 0x23d68a0";
}
// XP2 pending 0x23d68b0
void c6::rock_band_effects::AdjustRockBandLevelNationalPark::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d68b0: ret
    */
    throw "TODO: reconstruct 0x23d68b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelNaturalWonder
// XP2 pending 0x24382c0
c6::rock_band_effects::AdjustRockBandLevelNaturalWonder::~AdjustRockBandLevelNaturalWonder() {
    /* XP2 assembly
    0x24382c0: push   rbx
    0x24382c1: mov    rbx,rdi
    0x24382c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24382c9: mov    rdi,rbx
    0x24382cc: pop    rbx
    0x24382cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24382c0";
}
// XP2 pending 0x260bd00
c6::rock_band_effects::AdjustRockBandLevelNaturalWonder::AdjustRockBandLevelNaturalWonder() {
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
    throw "TODO: reconstruct 0x260bd00";
}
// XP2 pending 0x23d6980
const char * c6::rock_band_effects::AdjustRockBandLevelNaturalWonder::GetTypeName() {
    /* XP2 assembly
    0x23d6980: lea    rax,[rip+0xaccfdb]        # 2ea3962 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe232>
    0x23d6987: ret
    */
    throw "TODO: reconstruct 0x23d6980";
}
// XP2 pending 0x23d6990
void c6::rock_band_effects::AdjustRockBandLevelNaturalWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6990: ret
    */
    throw "TODO: reconstruct 0x23d6990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace
// XP2 pending 0x24382e0
c6::rock_band_effects::AdjustRockBandTourismBombValueTargetPeace::~AdjustRockBandTourismBombValueTargetPeace() {
    /* XP2 assembly
    0x24382e0: push   rbx
    0x24382e1: mov    rbx,rdi
    0x24382e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24382e9: mov    rdi,rbx
    0x24382ec: pop    rbx
    0x24382ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24382e0";
}
// XP2 pending 0x260c260
c6::rock_band_effects::AdjustRockBandTourismBombValueTargetPeace::AdjustRockBandTourismBombValueTargetPeace() {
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
    throw "TODO: reconstruct 0x260c260";
}
// XP2 pending 0x23d6a60
const char * c6::rock_band_effects::AdjustRockBandTourismBombValueTargetPeace::GetTypeName() {
    /* XP2 assembly
    0x23d6a60: lea    rax,[rip+0xa3ca69]        # 2e134d0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a20>
    0x23d6a67: ret
    */
    throw "TODO: reconstruct 0x23d6a60";
}
// XP2 pending 0x23d6a70
void c6::rock_band_effects::AdjustRockBandTourismBombValueTargetPeace::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6a70: ret
    */
    throw "TODO: reconstruct 0x23d6a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombConvertCity
// XP2 pending 0x2438380
c6::rock_band_effects::AdjustTourismBombConvertCity::~AdjustTourismBombConvertCity() {
    /* XP2 assembly
    0x2438380: push   rbx
    0x2438381: mov    rbx,rdi
    0x2438384: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438389: mov    rdi,rbx
    0x243838c: pop    rbx
    0x243838d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438380";
}
// XP2 pending 0x260dd40
c6::rock_band_effects::AdjustTourismBombConvertCity::AdjustTourismBombConvertCity() {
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
    throw "TODO: reconstruct 0x260dd40";
}
// XP2 pending 0x23d6fa0
const char * c6::rock_band_effects::AdjustTourismBombConvertCity::GetTypeName() {
    /* XP2 assembly
    0x23d6fa0: lea    rax,[rip+0xaccac0]        # 2ea3a67 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe337>
    0x23d6fa7: ret
    */
    throw "TODO: reconstruct 0x23d6fa0";
}
// XP2 pending 0x23d6fb0
void c6::rock_band_effects::AdjustTourismBombConvertCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6fb0: ret
    */
    throw "TODO: reconstruct 0x23d6fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombDistrict
// XP2 pending 0x24383a0
c6::rock_band_effects::AdjustTourismBombDistrict::~AdjustTourismBombDistrict() {
    /* XP2 assembly
    0x24383a0: push   rbx
    0x24383a1: mov    rbx,rdi
    0x24383a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24383a9: mov    rdi,rbx
    0x24383ac: pop    rbx
    0x24383ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24383a0";
}
// XP2 pending 0x260e2a0
c6::rock_band_effects::AdjustTourismBombDistrict::AdjustTourismBombDistrict() {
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
    throw "TODO: reconstruct 0x260e2a0";
}
// XP2 pending 0x23d7080
const char * c6::rock_band_effects::AdjustTourismBombDistrict::GetTypeName() {
    /* XP2 assembly
    0x23d7080: lea    rax,[rip+0xacca0d]        # 2ea3a94 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe364>
    0x23d7087: ret
    */
    throw "TODO: reconstruct 0x23d7080";
}
// XP2 pending 0x23d7090
void c6::rock_band_effects::AdjustTourismBombDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7090: ret
    */
    throw "TODO: reconstruct 0x23d7090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombNationalPark
// XP2 pending 0x24383c0
c6::rock_band_effects::AdjustTourismBombNationalPark::~AdjustTourismBombNationalPark() {
    /* XP2 assembly
    0x24383c0: push   rbx
    0x24383c1: mov    rbx,rdi
    0x24383c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24383c9: mov    rdi,rbx
    0x24383cc: pop    rbx
    0x24383cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24383c0";
}
// XP2 pending 0x260e800
c6::rock_band_effects::AdjustTourismBombNationalPark::AdjustTourismBombNationalPark() {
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
    throw "TODO: reconstruct 0x260e800";
}
// XP2 pending 0x23d71a0
const char * c6::rock_band_effects::AdjustTourismBombNationalPark::GetTypeName() {
    /* XP2 assembly
    0x23d71a0: lea    rax,[rip+0xacc916]        # 2ea3abd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe38d>
    0x23d71a7: ret
    */
    throw "TODO: reconstruct 0x23d71a0";
}
// XP2 pending 0x23d71b0
void c6::rock_band_effects::AdjustTourismBombNationalPark::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d71b0: ret
    */
    throw "TODO: reconstruct 0x23d71b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombNaturalWonder
// XP2 pending 0x24383e0
c6::rock_band_effects::AdjustTourismBombNaturalWonder::~AdjustTourismBombNaturalWonder() {
    /* XP2 assembly
    0x24383e0: push   rbx
    0x24383e1: mov    rbx,rdi
    0x24383e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24383e9: mov    rdi,rbx
    0x24383ec: pop    rbx
    0x24383ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24383e0";
}
// XP2 pending 0x260ed60
c6::rock_band_effects::AdjustTourismBombNaturalWonder::AdjustTourismBombNaturalWonder() {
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
    throw "TODO: reconstruct 0x260ed60";
}
// XP2 pending 0x23d7280
const char * c6::rock_band_effects::AdjustTourismBombNaturalWonder::GetTypeName() {
    /* XP2 assembly
    0x23d7280: lea    rax,[rip+0xacc864]        # 2ea3aeb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe3bb>
    0x23d7287: ret
    */
    throw "TODO: reconstruct 0x23d7280";
}
// XP2 pending 0x23d7290
void c6::rock_band_effects::AdjustTourismBombNaturalWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7290: ret
    */
    throw "TODO: reconstruct 0x23d7290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombRange
// XP2 pending 0x2438400
c6::rock_band_effects::AdjustTourismBombRange::~AdjustTourismBombRange() {
    /* XP2 assembly
    0x2438400: push   rbx
    0x2438401: mov    rbx,rdi
    0x2438404: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438409: mov    rdi,rbx
    0x243840c: pop    rbx
    0x243840d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438400";
}
// XP2 pending 0x260f2c0
c6::rock_band_effects::AdjustTourismBombRange::AdjustTourismBombRange() {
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
    throw "TODO: reconstruct 0x260f2c0";
}
// XP2 pending 0x23d7360
const char * c6::rock_band_effects::AdjustTourismBombRange::GetTypeName() {
    /* XP2 assembly
    0x23d7360: lea    rax,[rip+0xacc7b3]        # 2ea3b1a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe3ea>
    0x23d7367: ret
    */
    throw "TODO: reconstruct 0x23d7360";
}
// XP2 pending 0x23d7370
void c6::rock_band_effects::AdjustTourismBombRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7370: ret
    */
    throw "TODO: reconstruct 0x23d7370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombValueImprovement
// XP2 pending 0x2438420
c6::rock_band_effects::AdjustTourismBombValueImprovement::~AdjustTourismBombValueImprovement() {
    /* XP2 assembly
    0x2438420: push   rbx
    0x2438421: mov    rbx,rdi
    0x2438424: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438429: mov    rdi,rbx
    0x243842c: pop    rbx
    0x243842d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438420";
}
// XP2 pending 0x260f820
c6::rock_band_effects::AdjustTourismBombValueImprovement::AdjustTourismBombValueImprovement() {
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
    throw "TODO: reconstruct 0x260f820";
}
// XP2 pending 0x23d74d0
const char * c6::rock_band_effects::AdjustTourismBombValueImprovement::GetTypeName() {
    /* XP2 assembly
    0x23d74d0: lea    rax,[rip+0xacc669]        # 2ea3b40 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe410>
    0x23d74d7: ret
    */
    throw "TODO: reconstruct 0x23d74d0";
}
// XP2 pending 0x23d74e0
void c6::rock_band_effects::AdjustTourismBombValueImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d74e0: ret
    */
    throw "TODO: reconstruct 0x23d74e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPostTourismBombLoyalty
// XP2 pending 0x24386a0
c6::rock_band_effects::AdjustUnitPostTourismBombLoyalty::~AdjustUnitPostTourismBombLoyalty() {
    /* XP2 assembly
    0x24386a0: push   rbx
    0x24386a1: mov    rbx,rdi
    0x24386a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24386a9: mov    rdi,rbx
    0x24386ac: pop    rbx
    0x24386ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24386a0";
}
// XP2 pending 0x26153a0
c6::rock_band_effects::AdjustUnitPostTourismBombLoyalty::AdjustUnitPostTourismBombLoyalty() {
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
    throw "TODO: reconstruct 0x26153a0";
}
// XP2 pending 0x23d8660
const char * c6::rock_band_effects::AdjustUnitPostTourismBombLoyalty::GetTypeName() {
    /* XP2 assembly
    0x23d8660: lea    rax,[rip+0xacb811]        # 2ea3e78 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe748>
    0x23d8667: ret
    */
    throw "TODO: reconstruct 0x23d8660";
}
// XP2 pending 0x23d8670
void c6::rock_band_effects::AdjustUnitPostTourismBombLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8670: ret
    */
    throw "TODO: reconstruct 0x23d8670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustYieldPerTourismBomb
// XP2 pending 0x2438700
c6::rock_band_effects::AdjustYieldPerTourismBomb::~AdjustYieldPerTourismBomb() {
    /* XP2 assembly
    0x2438700: push   rbx
    0x2438701: mov    rbx,rdi
    0x2438704: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438709: mov    rdi,rbx
    0x243870c: pop    rbx
    0x243870d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438700";
}
// XP2 pending 0x26163c0
c6::rock_band_effects::AdjustYieldPerTourismBomb::AdjustYieldPerTourismBomb() {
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
    throw "TODO: reconstruct 0x26163c0";
}
// XP2 pending 0x23d89a0
const char * c6::rock_band_effects::AdjustYieldPerTourismBomb::GetTypeName() {
    /* XP2 assembly
    0x23d89a0: lea    rax,[rip+0xacb56e]        # 2ea3f15 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe7e5>
    0x23d89a7: ret
    */
    throw "TODO: reconstruct 0x23d89a0";
}
// XP2 pending 0x23d89b0
void c6::rock_band_effects::AdjustYieldPerTourismBomb::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d89b0: ret
    */
    throw "TODO: reconstruct 0x23d89b0";
}
#endif // XP2 scaffold
