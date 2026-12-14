#include "xp2/GameCore/Map/FeaturePlots.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2a427c0
void FeaturePlots::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2a427c0: push   rbx
    0x2a427c1: mov    rbx,rsi
    0x2a427c4: lea    rsi,[rip+0x513841]        # 2f5600c <GameCore::Map::CurrentVersion>
    0x2a427cb: mov    rdi,rbx
    0x2a427ce: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2a427d3: lea    rsi,[rip+0x11c3696]        # 3c05e70 <GameCore::Map::ms_kFeatureLayoutCache>
    0x2a427da: mov    rdi,rbx
    0x2a427dd: pop    rbx
    0x2a427de: jmp    1f9dce0 <Serialization::OStream& Serialization::operator<< <GameCore::Map::FeatureLayout, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u> const&)@plt>
    */
    xp2::unimplemented(0x2a427c0);
}

// XP2 pending 0x2a42810
void FeaturePlots::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2a42810: push   rbx
    0x2a42811: sub    rsp,0x10
    0x2a42815: mov    rbx,rsi
    0x2a42818: lea    rsi,[rsp+0xc]
    0x2a4281d: mov    rdi,rbx
    0x2a42820: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2a42825: lea    rsi,[rip+0x11c3644]        # 3c05e70 <GameCore::Map::ms_kFeatureLayoutCache>
    0x2a4282c: mov    rdi,rbx
    0x2a4282f: call   1f9d710 <Serialization::IStream& Serialization::operator>><GameCore::Map::FeatureLayout, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u>&)@plt>
    0x2a42834: add    rsp,0x10
    0x2a42838: pop    rbx
    0x2a42839: ret
    */
    xp2::unimplemented(0x2a42810);
}

// XP2 pending 0x2a428c0
FeaturePlots::FeaturePlots(GameCore::Map::Instance * pkParent) {
    /* XP2 assembly
    0x2a428c0: mov    BYTE PTR [rdi],0x0
    0x2a428c3: mov    QWORD PTR [rdi+0x8],rsi
    0x2a428c7: lea    rdi,[rip+0x11c35a2]        # 3c05e70 <GameCore::Map::ms_kFeatureLayoutCache>
    0x2a428ce: mov    esi,0x10
    0x2a428d3: jmp    1f86400 <RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u>::Reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x2a428c0);
}

// XP2 pending 0x2a428e0
FeaturePlots::~FeaturePlots() {
    /* XP2 assembly
    0x2a428e0: ret
    */
    xp2::unimplemented(0x2a428e0);
}

// XP2 pending 0x2a429b0
void FeaturePlots::Clear(int iX, int iY) {
    /* XP2 assembly
    0x2a429b0: push   rbp
    0x2a429b1: push   r15
    0x2a429b3: push   r14
    0x2a429b5: push   rbx
    0x2a429b6: push   rax
    0x2a429b7: mov    rdi,QWORD PTR [rdi+0x8]
    0x2a429bb: mov    rax,QWORD PTR [rdi]
    0x2a429be: call   QWORD PTR [rax+0x68]
    0x2a429c1: test   rax,rax
    0x2a429c4: je     2a42a3f
    0x2a429c6: mov    rdi,rax
    0x2a429c9: call   1ee8d10 <GameCore::Map::Plot::Instance::GetFeatureLayoutIndex() const@plt>
    0x2a429ce: test   ax,ax
    0x2a429d1: je     2a42a3f
    0x2a429d3: movzx  r14d,ax
    0x2a429d7: lea    rdi,[rip+0x11c3492]        # 3c05e70 <GameCore::Map::ms_kFeatureLayoutCache>
    0x2a429de: mov    esi,r14d
    0x2a429e1: call   1fa9e50 <RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u>::GetAtIndex(int) const@plt>
    0x2a429e6: mov    rdi,rax
    0x2a429e9: call   1f9d2b0 <GameCore::Map::FeatureLayout::GetPlots() const@plt>
    0x2a429ee: mov    r15,rax
    0x2a429f1: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2a429f6: mov    rbp,rax
    0x2a429f9: mov    rdi,r15
    0x2a429fc: call   1e92cb0 <eastl::vector<unsigned short, eastl::allocator>::begin() const@plt>
    0x2a42a01: mov    rbx,rax
    0x2a42a04: jmp    2a42a14
    0x2a42a06: cs nop WORD PTR [rax+rax*1+0x0]
    0x2a42a10: add    rbx,0x2
    0x2a42a14: mov    rdi,r15
    0x2a42a17: call   1ef1630 <eastl::vector<unsigned short, eastl::allocator>::end() const@plt>
    0x2a42a1c: cmp    rbx,rax
    0x2a42a1f: je     2a42a4a
    0x2a42a21: mov    rax,QWORD PTR [rbp+0x0]
    0x2a42a25: movzx  esi,WORD PTR [rbx]
    0x2a42a28: mov    rdi,rbp
    0x2a42a2b: call   QWORD PTR [rax+0x40]
    0x2a42a2e: test   rax,rax
    0x2a42a31: je     2a42a10
    0x2a42a33: xor    esi,esi
    0x2a42a35: mov    rdi,rax
    0x2a42a38: call   1fb74e0 <GameCore::Map::Plot::Instance::SetFeatureLayoutIndex(int)@plt>
    0x2a42a3d: jmp    2a42a10
    0x2a42a3f: add    rsp,0x8
    0x2a42a43: pop    rbx
    0x2a42a44: pop    r14
    0x2a42a46: pop    r15
    0x2a42a48: pop    rbp
    0x2a42a49: ret
    0x2a42a4a: mov    edi,r14d
    0x2a42a4d: add    rsp,0x8
    0x2a42a51: pop    rbx
    0x2a42a52: pop    r14
    0x2a42a54: pop    r15
    0x2a42a56: pop    rbp
    0x2a42a57: jmp    1ef8010 <GameCore::Map::FeaturePlots::DeallocateLayout(unsigned int)@plt>
    */
    xp2::unimplemented(0x2a429b0);
}

// XP2 pending 0x2a42aa0
const GameCore::Map::FeatureLayout * FeaturePlots::GetLayout(unsigned int uiIndex) {
    /* XP2 assembly
    0x2a42aa0: mov    eax,edi
    0x2a42aa2: lea    rdi,[rip+0x11c33c7]        # 3c05e70 <GameCore::Map::ms_kFeatureLayoutCache>
    0x2a42aa9: mov    esi,eax
    0x2a42aab: jmp    1fa9e50 <RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u>::GetAtIndex(int) const@plt>
    */
    xp2::unimplemented(0x2a42aa0);
}

} // namespace xp2::GameCore::Map
