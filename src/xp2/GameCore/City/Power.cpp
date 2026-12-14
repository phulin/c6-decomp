#include "xp2/GameCore/City/Power.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x271d3a0
const GameCore::City::FreePowerSourceList & Power::GetFreePowerSources() const {
    /* XP2 assembly
    0x271d3a0: lea    rax,[rdi+0x10]
    0x271d3a4: ret
    */
    xp2::unimplemented(0x271d3a0);
}

// XP2 pending 0x271d440
const GameCore::City::TemporaryPowerSourceList & Power::GetTemporaryPowerSources() const {
    /* XP2 assembly
    0x271d440: lea    rax,[rdi+0x38]
    0x271d444: ret
    */
    xp2::unimplemented(0x271d440);
}

// XP2 pending 0x271d4e0
const GameCore::City::RequiredPowerSourceList & Power::GetRequiredPowerSources() const {
    /* XP2 assembly
    0x271d4e0: lea    rax,[rdi+0x60]
    0x271d4e4: ret
    */
    xp2::unimplemented(0x271d4e0);
}

// XP2 pending 0x271d570
const GameCore::City::GeneratedPowerSourceList & Power::GetGeneratedPowerSources() const {
    /* XP2 assembly
    0x271d570: sub    rdi,0xffffffffffffff80
    0x271d574: mov    rax,rdi
    0x271d577: ret
    */
    xp2::unimplemented(0x271d570);
}

// XP2 pending 0x28b68f0
GameCore::City::Power & Power::operator=(const GameCore::City::Power &) {
    /* XP2 assembly
    0x28b68f0: push   r14
    0x28b68f2: push   rbx
    0x28b68f3: push   rax
    0x28b68f4: mov    r14,rsi
    0x28b68f7: mov    rbx,rdi
    0x28b68fa: call   1fb69a0 <GameCore::ParentPtr<GameCore::City::Instance>::operator=(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x28b68ff: lea    rdi,[rbx+0x8]
    0x28b6903: lea    rsi,[r14+0x8]
    0x28b6907: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b690c: lea    rdi,[rbx+0x10]
    0x28b6910: lea    rsi,[r14+0x10]
    0x28b6914: call   1f1c230 <eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>::operator=(eastl::vector<GameCore::City::FreePowerSource, eastl::allocator> const&)@plt>
    0x28b6919: lea    rdi,[rbx+0x30]
    0x28b691d: lea    rsi,[r14+0x30]
    0x28b6921: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b6926: lea    rdi,[rbx+0x38]
    0x28b692a: lea    rsi,[r14+0x38]
    0x28b692e: call   1ee7540 <eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator>::operator=(eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator> const&)@plt>
    0x28b6933: lea    rdi,[rbx+0x58]
    0x28b6937: lea    rsi,[r14+0x58]
    0x28b693b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b6940: lea    rdi,[rbx+0x5c]
    0x28b6944: lea    rsi,[r14+0x5c]
    0x28b6948: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b694d: lea    rdi,[rbx+0x60]
    0x28b6951: lea    rsi,[r14+0x60]
    0x28b6955: call   1eb5950 <eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator>::operator=(eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator> const&)@plt>
    0x28b695a: mov    rdi,rbx
    0x28b695d: sub    rdi,0xffffffffffffff80
    0x28b6961: mov    rsi,r14
    0x28b6964: sub    rsi,0xffffffffffffff80
    0x28b6968: call   1e94840 <eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator>::operator=(eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator> const&)@plt>
    0x28b696d: mov    rax,QWORD PTR [r14+0xa0]
    0x28b6974: mov    QWORD PTR [rbx+0xa0],rax
    0x28b697b: mov    eax,DWORD PTR [r14+0xa8]
    0x28b6982: mov    DWORD PTR [rbx+0xa8],eax
    0x28b6988: mov    rax,rbx
    0x28b698b: add    rsp,0x8
    0x28b698f: pop    rbx
    0x28b6990: pop    r14
    0x28b6992: ret
    */
    xp2::unimplemented(0x28b68f0);
}

// XP2 pending 0x28be660
Power::~Power() {
    /* XP2 assembly
    0x28be660: push   rbx
    0x28be661: mov    rbx,rdi
    0x28be664: sub    rdi,0xffffffffffffff80
    0x28be668: call   1e79100 <eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator>::~vector()@plt>
    0x28be66d: lea    rdi,[rbx+0x60]
    0x28be671: call   1ede6d0 <eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator>::~vector()@plt>
    0x28be676: lea    rdi,[rbx+0x38]
    0x28be67a: call   1e8ef70 <eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator>::~vector()@plt>
    0x28be67f: lea    rdi,[rbx+0x10]
    0x28be683: call   1e99aa0 <eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>::~vector()@plt>
    0x28be688: mov    rdi,rbx
    0x28be68b: pop    rbx
    0x28be68c: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    */
    xp2::unimplemented(0x28be660);
}

// XP2 pending 0x28bed00
GameCore::FixedPoint Power::GetFreePowerAtPlot(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x28bed00: push   rbp
    0x28bed01: push   r15
    0x28bed03: push   r14
    0x28bed05: push   r13
    0x28bed07: push   r12
    0x28bed09: push   rbx
    0x28bed0a: sub    rsp,0x28
    0x28bed0e: mov    r12,rdx
    0x28bed11: mov    r15,rsi
    0x28bed14: mov    rbx,rdi
    0x28bed17: mov    rdi,r15
    0x28bed1a: call   1f0c020 <GameCore::City::Power::GetModifiedFreePower() const@plt>
    0x28bed1f: test   eax,eax
    0x28bed21: jle    28bedb8
    0x28bed27: mov    QWORD PTR [rsp+0x8],rbx
    0x28bed2c: lea    r13,[r15+0x10]
    0x28bed30: mov    rdi,r13
    0x28bed33: call   1e363c0 <eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>::begin() const@plt>
    0x28bed38: mov    rbx,rax
    0x28bed3b: mov    rdi,r13
    0x28bed3e: call   1ed9690 <eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>::end() const@plt>
    0x28bed43: mov    rbp,rax
    0x28bed46: lea    r14,[rsp+0x20]
    0x28bed4b: mov    rdi,r14
    0x28bed4e: mov    rsi,r12
    0x28bed51: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x28bed56: mov    rdi,rbx
    0x28bed59: mov    rsi,rbp
    0x28bed5c: mov    rdx,r14
    0x28bed5f: call   28bedf0 <GameCore::City::FreePowerSource const* eastl::find_if<GameCore::City::FreePowerSource const*, GameCore::City::Power::GetFreePowerAtPlot(GameCore::PlotCoord) const::$_0>(GameCore::City::FreePowerSource const*, GameCore::City::FreePowerSource const*, GameCore::City::Power::GetFreePowerAtPlot(GameCore::PlotCoord) const::$_0)>
    0x28bed64: mov    rbx,rax
    0x28bed67: test   rbx,rbx
    0x28bed6a: je     28bedc7
    0x28bed6c: mov    rdi,r13
    0x28bed6f: call   1ed9690 <eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>::end() const@plt>
    0x28bed74: cmp    rbx,rax
    0x28bed77: je     28bedc7
    0x28bed79: lea    r14,[rsp+0x18]
    0x28bed7e: mov    rdi,r14
    0x28bed81: mov    rsi,rbx
    0x28bed84: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28bed89: mov    rdi,r15
    0x28bed8c: call   1f0c020 <GameCore::City::Power::GetModifiedFreePower() const@plt>
    0x28bed91: lea    esi,[rax+0x64]
    0x28bed94: lea    rbx,[rsp+0x10]
    0x28bed99: mov    rdi,rbx
    0x28bed9c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28beda1: xor    ecx,ecx
    0x28beda3: mov    rbp,QWORD PTR [rsp+0x8]
    0x28beda8: mov    rdi,rbp
    0x28bedab: mov    rsi,r14
    0x28bedae: mov    rdx,rbx
    0x28bedb1: call   1e7c870 <FixedPointT<8u>::ScaleByPercentage(FixedPointT<8u> const&, bool*) const@plt>
    0x28bedb6: jmp    28bedd6
    0x28bedb8: xor    esi,esi
    0x28bedba: mov    rdi,rbx
    0x28bedbd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28bedc2: mov    rax,rbx
    0x28bedc5: jmp    28bedd9
    0x28bedc7: xor    esi,esi
    0x28bedc9: mov    rbp,QWORD PTR [rsp+0x8]
    0x28bedce: mov    rdi,rbp
    0x28bedd1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28bedd6: mov    rax,rbp
    0x28bedd9: add    rsp,0x28
    0x28beddd: pop    rbx
    0x28bedde: pop    r12
    0x28bede0: pop    r13
    0x28bede2: pop    r14
    0x28bede4: pop    r15
    0x28bede6: pop    rbp
    0x28bede7: ret
    */
    xp2::unimplemented(0x28bed00);
}

// XP2 pending 0x28bf750
xp2::Type<"AutoVariableString"> Power::toString() const {
    /* XP2 assembly
    0x28bf750: push   r14
    0x28bf752: push   rbx
    0x28bf753: sub    rsp,0x18
    0x28bf757: mov    rbx,rsi
    0x28bf75a: mov    r14,rdi
    0x28bf75d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28bf762: mov    esi,0x100
    0x28bf767: mov    rdi,r14
    0x28bf76a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28bf76f: lea    rdi,[rbx+0x8]
    0x28bf773: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28bf778: cvtss2sd xmm0,xmm0
    0x28bf77c: movsd  QWORD PTR [rsp+0x10],xmm0
    0x28bf782: lea    rdi,[rbx+0x30]
    0x28bf786: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28bf78b: cvtss2sd xmm0,xmm0
    0x28bf78f: movsd  QWORD PTR [rsp+0x8],xmm0
    0x28bf795: lea    rdi,[rbx+0x58]
    0x28bf799: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28bf79e: cvtss2sd xmm0,xmm0
    0x28bf7a2: movsd  QWORD PTR [rsp],xmm0
    0x28bf7a7: lea    rdi,[rbx+0x5c]
    0x28bf7ab: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28bf7b0: cvtss2sd xmm3,xmm0
    0x28bf7b4: movzx  edx,BYTE PTR [rbx+0xa0]
    0x28bf7bb: mov    ecx,DWORD PTR [rbx+0xa4]
    0x28bf7c1: lea    rsi,[rip+0x664f74]        # 2f2473c <Serialization::CurrentVersion+0x54>
    0x28bf7c8: mov    al,0x4
    0x28bf7ca: mov    rdi,r14
    0x28bf7cd: movsd  xmm0,QWORD PTR [rsp+0x10]
    0x28bf7d3: movsd  xmm1,QWORD PTR [rsp+0x8]
    0x28bf7d9: movsd  xmm2,QWORD PTR [rsp]
    0x28bf7de: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28bf7e3: lea    rsi,[rip+0x664ffd]        # 2f247e7 <Serialization::CurrentVersion+0xff>
    0x28bf7ea: mov    rdi,r14
    0x28bf7ed: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x28bf7f2: lea    rsi,[rbx+0x10]
    0x28bf7f6: mov    rdi,r14
    0x28bf7f9: call   1eb39a0 <AutoVariableString& operator<< <GameCore::City::FreePowerSource, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::City::FreePowerSource, eastl::allocator> const&)@plt>
    0x28bf7fe: lea    rsi,[rip+0x664ff9]        # 2f247fe <Serialization::CurrentVersion+0x116>
    0x28bf805: mov    rdi,r14
    0x28bf808: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x28bf80d: lea    rsi,[rbx+0x38]
    0x28bf811: mov    rdi,r14
    0x28bf814: call   1e665b0 <AutoVariableString& operator<< <GameCore::City::TemporaryPowerSource, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator> const&)@plt>
    0x28bf819: lea    rsi,[rip+0x664ffa]        # 2f2481a <Serialization::CurrentVersion+0x132>
    0x28bf820: mov    rdi,r14
    0x28bf823: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x28bf828: lea    rsi,[rbx+0x60]
    0x28bf82c: mov    rdi,r14
    0x28bf82f: call   1dfebd0 <AutoVariableString& operator<< <GameCore::City::RequiredPowerSource, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator> const&)@plt>
    0x28bf834: lea    rsi,[rip+0x664ffa]        # 2f24835 <Serialization::CurrentVersion+0x14d>
    0x28bf83b: mov    rdi,r14
    0x28bf83e: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x28bf843: sub    rbx,0xffffffffffffff80
    0x28bf847: mov    rdi,r14
    0x28bf84a: mov    rsi,rbx
    0x28bf84d: call   1f970d0 <AutoVariableString& operator<< <GameCore::City::GeneratedPowerSource, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator> const&)@plt>
    0x28bf852: mov    rax,r14
    0x28bf855: add    rsp,0x18
    0x28bf859: pop    rbx
    0x28bf85a: pop    r14
    0x28bf85c: ret
    0x28bf85d: mov    rbx,rax
    0x28bf860: mov    rdi,r14
    0x28bf863: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28bf868: mov    rdi,rbx
    0x28bf86b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28bf750);
}

} // namespace xp2::GameCore::City
