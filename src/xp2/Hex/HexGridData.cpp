#include "xp2/Hex/HexGridData.hpp"

namespace xp2::Hex {

// XP2 pending 0x2d1b280
xp2::Type<"CachedPlotData"> & HexGridData<xp2::Type<"CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX">>::GetValue(xp2::Type<"FGXInt2"> i2Pos) const {
    /* XP2 assembly
    0x2d1b280: push   rbx
    0x2d1b281: mov    rbx,rdi
    0x2d1b284: call   1f13e30 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(TFGXInt2<int>) const@plt>
    0x2d1b289: mov    rdx,rax
    0x2d1b28c: shr    rdx,0x20
    0x2d1b290: mov    rdi,rbx
    0x2d1b293: mov    esi,eax
    0x2d1b295: call   2d1b2e0 <Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValueFromIndex(int, int) const>
    0x2d1b29a: pop    rbx
    0x2d1b29b: ret
    */
    xp2::unimplemented(0x2d1b280);
}

// XP2 pending 0x2d1b2e0
xp2::Type<"CachedPlotData"> & HexGridData<xp2::Type<"CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX">>::GetValueFromIndex(int i, int j) const {
    /* XP2 assembly
    0x2d1b2e0: imul   edx,DWORD PTR [rdi]
    0x2d1b2e3: add    edx,esi
    0x2d1b2e5: movsxd rax,edx
    0x2d1b2e8: shl    rax,0x2
    0x2d1b2ec: add    rax,QWORD PTR [rdi+0x10]
    0x2d1b2f0: ret
    */
    xp2::unimplemented(0x2d1b2e0);
}

// XP2 pending 0x2d1b570
HexGridData<xp2::Type<"CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX">>::HexGridData() {
    /* XP2 assembly
    0x2d1b570: push   rbx
    0x2d1b571: mov    rbx,rdi
    0x2d1b574: call   1e12f20 <Hex::SquareGridPolicyX_OptionalWrapX::SquareGridPolicyX_OptionalWrapX()@plt>
    0x2d1b579: mov    QWORD PTR [rbx+0x10],0x0
    0x2d1b581: xor    esi,esi
    0x2d1b583: xor    edx,edx
    0x2d1b585: mov    rdi,rbx
    0x2d1b588: pop    rbx
    0x2d1b589: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    xp2::unimplemented(0x2d1b570);
}

// XP2 pending 0x2d07490
HexGridData<xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::HexGridData() {
    /* XP2 assembly
    0x2d07490: push   rbx
    0x2d07491: mov    rbx,rdi
    0x2d07494: call   1e12f20 <Hex::SquareGridPolicyX_OptionalWrapX::SquareGridPolicyX_OptionalWrapX()@plt>
    0x2d07499: mov    QWORD PTR [rbx+0x10],0x0
    0x2d074a1: xor    esi,esi
    0x2d074a3: xor    edx,edx
    0x2d074a5: mov    rdi,rbx
    0x2d074a8: pop    rbx
    0x2d074a9: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    xp2::unimplemented(0x2d07490);
}

// XP2 pending 0x2d07770
void HexGridData<xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::SetAll(const xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData"> & kVal) {
    /* XP2 assembly
    0x2d07770: movsxd rcx,DWORD PTR [rdi+0x4]
    0x2d07774: movsxd rax,DWORD PTR [rdi]
    0x2d07777: imul   rax,rcx
    0x2d0777b: test   eax,eax
    0x2d0777d: je     2d0779f
    0x2d0777f: mov    rcx,QWORD PTR [rdi+0x10]
    0x2d07783: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d07790: movzx  edx,BYTE PTR [rsi]
    0x2d07793: mov    BYTE PTR [rcx],dl
    0x2d07795: add    rcx,0x1
    0x2d07799: add    rax,0xffffffffffffffff
    0x2d0779d: jne    2d07790
    0x2d0779f: ret
    */
    xp2::unimplemented(0x2d07770);
}

// XP2 pending 0x2d083e0
void HexGridData<xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::SetValue(xp2::Type<"FGXInt2"> i2Pos, const xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData"> & kVal) {
    /* XP2 assembly
    0x2d083e0: push   r14
    0x2d083e2: push   rbx
    0x2d083e3: push   rax
    0x2d083e4: mov    r14,rdx
    0x2d083e7: mov    rbx,rdi
    0x2d083ea: call   1f13e30 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(TFGXInt2<int>) const@plt>
    0x2d083ef: mov    rdx,rax
    0x2d083f2: shr    rdx,0x20
    0x2d083f6: mov    esi,eax
    0x2d083f8: mov    rdi,rbx
    0x2d083fb: mov    rcx,r14
    0x2d083fe: add    rsp,0x8
    0x2d08402: pop    rbx
    0x2d08403: pop    r14
    0x2d08405: jmp    1e4b310 <Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::SetValueFromIndex(int, int, GameCore::Map::Region::RegionSplitter::MarkData const&)@plt>
    */
    xp2::unimplemented(0x2d083e0);
}

// XP2 pending 0x2d08450
void HexGridData<xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::SetValueFromIndex(const int i, const int j, const xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData"> & kVal) {
    /* XP2 assembly
    0x2d08450: mov    rax,QWORD PTR [rdi+0x10]
    0x2d08454: imul   edx,DWORD PTR [rdi]
    0x2d08457: add    edx,esi
    0x2d08459: movsxd rdx,edx
    0x2d0845c: mov    cl,BYTE PTR [rcx]
    0x2d0845e: mov    BYTE PTR [rax+rdx*1],cl
    0x2d08461: ret
    */
    xp2::unimplemented(0x2d08450);
}

// XP2 pending 0x2d08590
xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData"> & HexGridData<xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::GetValue(xp2::Type<"FGXInt2"> i2Pos) const {
    /* XP2 assembly
    0x2d08590: push   rbx
    0x2d08591: mov    rbx,rdi
    0x2d08594: call   1f13e30 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(TFGXInt2<int>) const@plt>
    0x2d08599: mov    rdx,rax
    0x2d0859c: shr    rdx,0x20
    0x2d085a0: mov    esi,eax
    0x2d085a2: mov    rdi,rbx
    0x2d085a5: pop    rbx
    0x2d085a6: jmp    1edba50 <Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValueFromIndex(int, int) const@plt>
    */
    xp2::unimplemented(0x2d08590);
}

// XP2 pending 0x2d085b0
xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData"> & HexGridData<xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::GetValueFromIndex(int i, int j) const {
    /* XP2 assembly
    0x2d085b0: imul   edx,DWORD PTR [rdi]
    0x2d085b3: add    edx,esi
    0x2d085b5: movsxd rax,edx
    0x2d085b8: add    rax,QWORD PTR [rdi+0x10]
    0x2d085bc: ret
    */
    xp2::unimplemented(0x2d085b0);
}

// XP2 pending 0x2d085c0
xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData"> & HexGridData<xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::GetValue(const xp2::Type<"HEXVec_i"> & hiPos) const {
    /* XP2 assembly
    0x2d085c0: push   r14
    0x2d085c2: push   rbx
    0x2d085c3: sub    rsp,0x18
    0x2d085c7: mov    rbx,rdi
    0x2d085ca: lea    r14,[rsp+0x8]
    0x2d085cf: mov    rdi,r14
    0x2d085d2: call   1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    0x2d085d7: mov    rdi,rbx
    0x2d085da: mov    rsi,r14
    0x2d085dd: call   1e7c680 <Hex::SquareGridPolicyX_OptionalWrapX::ToGridFromHex(HEXVec_i) const@plt>
    0x2d085e2: mov    rdi,rbx
    0x2d085e5: mov    rsi,rax
    0x2d085e8: call   1e17a10 <Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValue(TFGXInt2<int>) const@plt>
    0x2d085ed: add    rsp,0x18
    0x2d085f1: pop    rbx
    0x2d085f2: pop    r14
    0x2d085f4: ret
    */
    xp2::unimplemented(0x2d085c0);
}

// XP2 pending 0x2d1cec0
HexGridData<xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::HexGridData() {
    /* XP2 assembly
    0x2d1cec0: push   rbx
    0x2d1cec1: mov    rbx,rdi
    0x2d1cec4: call   1e12f20 <Hex::SquareGridPolicyX_OptionalWrapX::SquareGridPolicyX_OptionalWrapX()@plt>
    0x2d1cec9: mov    QWORD PTR [rbx+0x10],0x0
    0x2d1ced1: xor    esi,esi
    0x2d1ced3: xor    edx,edx
    0x2d1ced5: mov    rdi,rbx
    0x2d1ced8: pop    rbx
    0x2d1ced9: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    xp2::unimplemented(0x2d1cec0);
}

// XP2 pending 0x2d1d060
void HexGridData<xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::SetAll(const xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> & kVal) {
    /* XP2 assembly
    0x2d1d060: movsxd rcx,DWORD PTR [rdi+0x4]
    0x2d1d064: movsxd rax,DWORD PTR [rdi]
    0x2d1d067: imul   rax,rcx
    0x2d1d06b: test   eax,eax
    0x2d1d06d: je     2d1d08f
    0x2d1d06f: mov    rcx,QWORD PTR [rdi+0x10]
    0x2d1d073: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d1d080: movzx  edx,BYTE PTR [rsi]
    0x2d1d083: mov    BYTE PTR [rcx],dl
    0x2d1d085: add    rcx,0x1
    0x2d1d089: add    rax,0xffffffffffffffff
    0x2d1d08d: jne    2d1d080
    0x2d1d08f: ret
    */
    xp2::unimplemented(0x2d1d060);
}

// XP2 pending 0x2d1dd90
void HexGridData<xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::SetValue(const xp2::Type<"HEXVec_i"> & hiPos, const xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> & kVal) {
    /* XP2 assembly
    0x2d1dd90: push   r15
    0x2d1dd92: push   r14
    0x2d1dd94: push   rbx
    0x2d1dd95: sub    rsp,0x10
    0x2d1dd99: mov    r14,rdx
    0x2d1dd9c: mov    rbx,rdi
    0x2d1dd9f: mov    r15,rsp
    0x2d1dda2: mov    rdi,r15
    0x2d1dda5: call   1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    0x2d1ddaa: mov    rdi,rbx
    0x2d1ddad: mov    rsi,r15
    0x2d1ddb0: call   1e7c680 <Hex::SquareGridPolicyX_OptionalWrapX::ToGridFromHex(HEXVec_i) const@plt>
    0x2d1ddb5: mov    rdi,rbx
    0x2d1ddb8: mov    rsi,rax
    0x2d1ddbb: mov    rdx,r14
    0x2d1ddbe: call   1f829d0 <Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::SetValue(TFGXInt2<int>, GameCore::Map::Territory::OceanSplitter::MarkData const&)@plt>
    0x2d1ddc3: add    rsp,0x10
    0x2d1ddc7: pop    rbx
    0x2d1ddc8: pop    r14
    0x2d1ddca: pop    r15
    0x2d1ddcc: ret
    */
    xp2::unimplemented(0x2d1dd90);
}

// XP2 pending 0x2d1ddd0
xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> & HexGridData<xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::GetValue(xp2::Type<"FGXInt2"> i2Pos) const {
    /* XP2 assembly
    0x2d1ddd0: push   rbx
    0x2d1ddd1: mov    rbx,rdi
    0x2d1ddd4: call   1f13e30 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(TFGXInt2<int>) const@plt>
    0x2d1ddd9: mov    rdx,rax
    0x2d1dddc: shr    rdx,0x20
    0x2d1dde0: mov    esi,eax
    0x2d1dde2: mov    rdi,rbx
    0x2d1dde5: pop    rbx
    0x2d1dde6: jmp    1e76d10 <Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValueFromIndex(int, int) const@plt>
    */
    xp2::unimplemented(0x2d1ddd0);
}

// XP2 pending 0x2d1ddf0
xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> & HexGridData<xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::GetValue(const xp2::Type<"HEXVec_i"> & hiPos) const {
    /* XP2 assembly
    0x2d1ddf0: push   r14
    0x2d1ddf2: push   rbx
    0x2d1ddf3: sub    rsp,0x18
    0x2d1ddf7: mov    rbx,rdi
    0x2d1ddfa: lea    r14,[rsp+0x8]
    0x2d1ddff: mov    rdi,r14
    0x2d1de02: call   1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    0x2d1de07: mov    rdi,rbx
    0x2d1de0a: mov    rsi,r14
    0x2d1de0d: call   1e7c680 <Hex::SquareGridPolicyX_OptionalWrapX::ToGridFromHex(HEXVec_i) const@plt>
    0x2d1de12: mov    rdi,rbx
    0x2d1de15: mov    rsi,rax
    0x2d1de18: call   1f29fd0 <Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValue(TFGXInt2<int>) const@plt>
    0x2d1de1d: add    rsp,0x18
    0x2d1de21: pop    rbx
    0x2d1de22: pop    r14
    0x2d1de24: ret
    */
    xp2::unimplemented(0x2d1ddf0);
}

// XP2 pending 0x2d1de60
void HexGridData<xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::SetValueFromIndex(const int i, const int j, const xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> & kVal) {
    /* XP2 assembly
    0x2d1de60: mov    rax,QWORD PTR [rdi+0x10]
    0x2d1de64: imul   edx,DWORD PTR [rdi]
    0x2d1de67: add    edx,esi
    0x2d1de69: movsxd rdx,edx
    0x2d1de6c: mov    cl,BYTE PTR [rcx]
    0x2d1de6e: mov    BYTE PTR [rax+rdx*1],cl
    0x2d1de71: ret
    */
    xp2::unimplemented(0x2d1de60);
}

// XP2 pending 0x2d1de80
xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> & HexGridData<xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::GetValueFromIndex(int i, int j) const {
    /* XP2 assembly
    0x2d1de80: imul   edx,DWORD PTR [rdi]
    0x2d1de83: add    edx,esi
    0x2d1de85: movsxd rax,edx
    0x2d1de88: add    rax,QWORD PTR [rdi+0x10]
    0x2d1de8c: ret
    */
    xp2::unimplemented(0x2d1de80);
}

// XP2 pending 0x2d1dee0
void HexGridData<xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">>::SetValue(xp2::Type<"FGXInt2"> i2Pos, const xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> & kVal) {
    /* XP2 assembly
    0x2d1dee0: push   r14
    0x2d1dee2: push   rbx
    0x2d1dee3: push   rax
    0x2d1dee4: mov    r14,rdx
    0x2d1dee7: mov    rbx,rdi
    0x2d1deea: call   1f13e30 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(TFGXInt2<int>) const@plt>
    0x2d1deef: mov    rdx,rax
    0x2d1def2: shr    rdx,0x20
    0x2d1def6: mov    esi,eax
    0x2d1def8: mov    rdi,rbx
    0x2d1defb: mov    rcx,r14
    0x2d1defe: add    rsp,0x8
    0x2d1df02: pop    rbx
    0x2d1df03: pop    r14
    0x2d1df05: jmp    1e5ff40 <Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::SetValueFromIndex(int, int, GameCore::Map::Territory::OceanSplitter::MarkData const&)@plt>
    */
    xp2::unimplemented(0x2d1dee0);
}

} // namespace xp2::Hex
