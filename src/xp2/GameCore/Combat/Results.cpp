#include "xp2/GameCore/Combat/Results.hpp"

namespace xp2::GameCore::Combat {

// XP2 pending 0x21678e0
Results::~Results() {
    /* XP2 assembly
    0x21678e0: push   r15
    0x21678e2: push   r14
    0x21678e4: push   rbx
    0x21678e5: mov    r14,rdi
    0x21678e8: lea    rbx,[r14+0xf60]
    0x21678ef: mov    r15,0xfffffffffffff1f0
    0x21678f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2167900: mov    rdi,rbx
    0x2167903: call   1ee7570 <GameCore::Combat::Member::~Member()@plt>
    0x2167908: add    rbx,0xffffffffffffffb8
    0x216790c: add    r15,0x48
    0x2167910: jne    2167900
    0x2167912: add    r14,0x148
    0x2167919: mov    rbx,0xfffffffffffffee0
    0x2167920: mov    rdi,r14
    0x2167923: call   1ee7570 <GameCore::Combat::Member::~Member()@plt>
    0x2167928: add    r14,0xffffffffffffffb8
    0x216792c: add    rbx,0x48
    0x2167930: jne    2167920
    0x2167932: pop    rbx
    0x2167933: pop    r14
    0x2167935: pop    r15
    0x2167937: ret
    */
    xp2::unimplemented(0x21678e0);
}

// XP2 pending 0x26acd10
void Results::AddPreviewText(GameCore::Combat::CombatMemberTypes memberType, xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType, const xp2::Type<"Localization::String"> & str) {
    /* XP2 assembly
    0x26acd10: mov    eax,esi
    0x26acd12: lea    rax,[rax+rax*8]
    0x26acd16: lea    rdi,[rdi+rax*8]
    0x26acd1a: add    rdi,0x70
    0x26acd1e: mov    esi,edx
    0x26acd20: mov    rdx,rcx
    0x26acd23: jmp    1f0b090 <GameCore::Combat::Member::AddPreviewText(GameCore::Combat::Member::PreviewTextType, Localization::String const&)@plt>
    */
    xp2::unimplemented(0x26acd10);
}

// XP2 pending 0x28e0480
void Results::SetWMDType(GameCore::WMDTypes eWMD) {
    /* XP2 assembly
    0x28e0480: mov    DWORD PTR [rdi+0x5c],esi
    0x28e0483: ret
    */
    xp2::unimplemented(0x28e0480);
}

// XP2 pending 0x28e0510
GameCore::WMDTypes Results::GetWMDType() const {
    /* XP2 assembly
    0x28e0510: mov    eax,DWORD PTR [rdi+0x5c]
    0x28e0513: ret
    */
    xp2::unimplemented(0x28e0510);
}

// XP2 pending 0x28e07e0
void Results::SetVisualizeCombat(bool bVisualize) {
    /* XP2 assembly
    0x28e07e0: mov    BYTE PTR [rdi+0x68],sil
    0x28e07e4: ret
    */
    xp2::unimplemented(0x28e07e0);
}

// XP2 pending 0x28e07f0
void Results::SetAttackerAdvancedVisualization(bool bAdvance) {
    /* XP2 assembly
    0x28e07f0: mov    BYTE PTR [rdi+0x69],sil
    0x28e07f4: ret
    */
    xp2::unimplemented(0x28e07f0);
}

// XP2 pending 0x28e09c0
bool Results::GetAttackerAdvancedVisualization() const {
    /* XP2 assembly
    0x28e09c0: mov    al,BYTE PTR [rdi+0x69]
    0x28e09c3: ret
    */
    xp2::unimplemented(0x28e09c0);
}

// XP2 pending 0x28e0a30
GameCore::WMDStatus Results::GetWMDStatus() const {
    /* XP2 assembly
    0x28e0a30: mov    eax,DWORD PTR [rdi+0x64]
    0x28e0a33: ret
    */
    xp2::unimplemented(0x28e0a30);
}

// XP2 pending 0x28e3000
GameCore::Combat::Results & Results::operator=(const GameCore::Combat::Results & rhs) {
    /* XP2 assembly
    0x28e3000: push   r15
    0x28e3002: push   r14
    0x28e3004: push   r12
    0x28e3006: push   rbx
    0x28e3007: push   rax
    0x28e3008: mov    r15,rsi
    0x28e300b: mov    r14,rdi
    0x28e300e: mov    rax,QWORD PTR [r15+0x48]
    0x28e3012: mov    QWORD PTR [r14+0x48],rax
    0x28e3016: mov    rax,QWORD PTR [r15+0x40]
    0x28e301a: mov    QWORD PTR [r14+0x40],rax
    0x28e301e: mov    eax,DWORD PTR [r15+0x50]
    0x28e3022: mov    DWORD PTR [r14+0x50],eax
    0x28e3026: mov    al,BYTE PTR [r15+0x58]
    0x28e302a: mov    BYTE PTR [r14+0x58],al
    0x28e302e: mov    al,BYTE PTR [r15+0x5a]
    0x28e3032: mov    BYTE PTR [r14+0x5a],al
    0x28e3036: mov    al,BYTE PTR [r15+0x5b]
    0x28e303a: mov    BYTE PTR [r14+0x5b],al
    0x28e303e: mov    al,BYTE PTR [r15+0x59]
    0x28e3042: mov    BYTE PTR [r14+0x59],al
    0x28e3046: mov    al,BYTE PTR [r15+0x68]
    0x28e304a: mov    BYTE PTR [r14+0x68],al
    0x28e304e: mov    al,BYTE PTR [r15+0x69]
    0x28e3052: mov    BYTE PTR [r14+0x69],al
    0x28e3056: mov    eax,DWORD PTR [r15+0x5c]
    0x28e305a: mov    DWORD PTR [r14+0x5c],eax
    0x28e305e: mov    eax,DWORD PTR [r15+0x60]
    0x28e3062: mov    DWORD PTR [r14+0x60],eax
    0x28e3066: mov    eax,DWORD PTR [r15+0x64]
    0x28e306a: mov    DWORD PTR [r14+0x64],eax
    0x28e306e: mov    eax,DWORD PTR [r15+0x54]
    0x28e3072: mov    DWORD PTR [r14+0x54],eax
    0x28e3076: mov    rbx,0xfffffffffffffffc
    0x28e307d: mov    r12d,0x70
    0x28e3083: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28e3090: mov    rax,QWORD PTR [r15+rbx*8+0x20]
    0x28e3095: mov    QWORD PTR [r14+rbx*8+0x20],rax
    0x28e309a: mov    rax,QWORD PTR [r15+rbx*8+0x40]
    0x28e309f: mov    QWORD PTR [r14+rbx*8+0x40],rax
    0x28e30a4: lea    rsi,[r15+r12*1]
    0x28e30a8: lea    rdi,[r14+r12*1]
    0x28e30ac: call   1e97110 <GameCore::Combat::Member::operator=(GameCore::Combat::Member const&)@plt>
    0x28e30b1: add    r12,0x48
    0x28e30b5: add    rbx,0x1
    0x28e30b9: jne    28e3090
    0x28e30bb: mov    eax,DWORD PTR [r15+0x190]
    0x28e30c2: mov    DWORD PTR [r14+0x190],eax
    0x28e30c9: test   eax,eax
    0x28e30cb: jle    28e3103
    0x28e30cd: add    r15,0x198
    0x28e30d4: lea    r12,[r14+0x198]
    0x28e30db: xor    ebx,ebx
    0x28e30dd: nop    DWORD PTR [rax]
    0x28e30e0: mov    rdi,r12
    0x28e30e3: mov    rsi,r15
    0x28e30e6: call   1e97110 <GameCore::Combat::Member::operator=(GameCore::Combat::Member const&)@plt>
    0x28e30eb: add    rbx,0x1
    0x28e30ef: movsxd rax,DWORD PTR [r14+0x190]
    0x28e30f6: add    r15,0x48
    0x28e30fa: add    r12,0x48
    0x28e30fe: cmp    rbx,rax
    0x28e3101: jl     28e30e0
    0x28e3103: mov    rax,r14
    0x28e3106: add    rsp,0x8
    0x28e310a: pop    rbx
    0x28e310b: pop    r12
    0x28e310d: pop    r14
    0x28e310f: pop    r15
    0x28e3111: ret
    */
    xp2::unimplemented(0x28e3000);
}

// XP2 pending 0x28e3120
void Results::Clear() {
    /* XP2 assembly
    0x28e3120: push   r15
    0x28e3122: push   r14
    0x28e3124: push   rbx
    0x28e3125: mov    r14,rdi
    0x28e3128: lea    rdi,[r14+0x48]
    0x28e312c: call   1e3dd70 <GameCore::PlotCoord::SetInvalid()@plt>
    0x28e3131: lea    rdi,[r14+0x40]
    0x28e3135: call   1e3dd70 <GameCore::PlotCoord::SetInvalid()@plt>
    0x28e313a: movaps xmm0,XMMWORD PTR [rip+0x64232f]        # 2f25470 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x980>
    0x28e3141: movups XMMWORD PTR [r14+0x50],xmm0
    0x28e3146: mov    WORD PTR [r14+0x68],0x0
    0x28e314d: movabs rax,0xa629ecf700000000
    0x28e3157: mov    QWORD PTR [r14+0x60],rax
    0x28e315b: lea    r15,[r14+0x70]
    0x28e315f: mov    rbx,0xffffffffffffffe0
    0x28e3166: cs nop WORD PTR [rax+rax*1+0x0]
    0x28e3170: mov    QWORD PTR [r14+rbx*1+0x20],0x0
    0x28e3179: mov    QWORD PTR [r14+rbx*1+0x40],0x0
    0x28e3182: mov    rdi,r15
    0x28e3185: call   1f8f010 <GameCore::Combat::Member::Clear()@plt>
    0x28e318a: add    r15,0x48
    0x28e318e: add    rbx,0x8
    0x28e3192: jne    28e3170
    0x28e3194: mov    DWORD PTR [r14+0x190],0x0
    0x28e319f: pop    rbx
    0x28e31a0: pop    r14
    0x28e31a2: pop    r15
    0x28e31a4: ret
    */
    xp2::unimplemented(0x28e3120);
}

// XP2 pending 0x28e3350
void Results::Write(xp2::Type<"Data::TypedVariantMap"> & kTo) {
    /* XP2 assembly
    0x28e3350: push   rbp
    0x28e3351: push   r15
    0x28e3353: push   r14
    0x28e3355: push   rbx
    0x28e3356: push   rax
    0x28e3357: mov    rbx,rsi
    0x28e335a: mov    r14,rdi
    0x28e335d: lea    rdx,[r14+0x48]
    0x28e3361: mov    esi,0x95f2cf6e
    0x28e3366: mov    ecx,0xd
    0x28e336b: mov    r8d,0x1000000
    0x28e3371: mov    rdi,rbx
    0x28e3374: call   1f72030 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::PlotCoord>(unsigned int, GameCore::PlotCoord const&, Data::VariantValueType, unsigned int)@plt>
    0x28e3379: lea    rdx,[r14+0x40]
    0x28e337d: mov    esi,0xfb690aab
    0x28e3382: mov    ecx,0xd
    0x28e3387: mov    r8d,0x1000000
    0x28e338d: mov    rdi,rbx
    0x28e3390: call   1f72030 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::PlotCoord>(unsigned int, GameCore::PlotCoord const&, Data::VariantValueType, unsigned int)@plt>
    0x28e3395: mov    rax,QWORD PTR [rbx]
    0x28e3398: mov    edx,DWORD PTR [r14+0x50]
    0x28e339c: mov    esi,0x82a7e998
    0x28e33a1: mov    rdi,rbx
    0x28e33a4: call   QWORD PTR [rax+0x90]
    0x28e33aa: mov    rax,QWORD PTR [rbx]
    0x28e33ad: movzx  edx,BYTE PTR [r14+0x58]
    0x28e33b2: mov    esi,0x3399a202
    0x28e33b7: mov    rdi,rbx
    0x28e33ba: call   QWORD PTR [rax+0x88]
    0x28e33c0: mov    rax,QWORD PTR [rbx]
    0x28e33c3: movzx  edx,BYTE PTR [r14+0x59]
    0x28e33c8: mov    esi,0x23adddf8
    0x28e33cd: mov    rdi,rbx
    0x28e33d0: call   QWORD PTR [rax+0x88]
    0x28e33d6: mov    rax,QWORD PTR [rbx]
    0x28e33d9: movzx  edx,BYTE PTR [r14+0x5a]
    0x28e33de: mov    esi,0x38e3f060
    0x28e33e3: mov    rdi,rbx
    0x28e33e6: call   QWORD PTR [rax+0x88]
    0x28e33ec: mov    rax,QWORD PTR [rbx]
    0x28e33ef: movzx  edx,BYTE PTR [r14+0x5b]
    0x28e33f4: mov    esi,0xef680bed
    0x28e33f9: mov    rdi,rbx
    0x28e33fc: call   QWORD PTR [rax+0x88]
    0x28e3402: mov    rax,QWORD PTR [rbx]
    0x28e3405: movzx  edx,BYTE PTR [r14+0x68]
    0x28e340a: mov    esi,0x19cc5583
    0x28e340f: mov    rdi,rbx
    0x28e3412: call   QWORD PTR [rax+0x88]
    0x28e3418: mov    rax,QWORD PTR [rbx]
    0x28e341b: movzx  edx,BYTE PTR [r14+0x69]
    0x28e3420: mov    esi,0xffa71056
    0x28e3425: mov    rdi,rbx
    0x28e3428: call   QWORD PTR [rax+0x88]
    0x28e342e: mov    rax,QWORD PTR [rbx]
    0x28e3431: mov    edx,DWORD PTR [r14+0x54]
    0x28e3435: mov    esi,0xf142173d
    0x28e343a: mov    rdi,rbx
    0x28e343d: call   QWORD PTR [rax+0x90]
    0x28e3443: mov    rax,QWORD PTR [rbx]
    0x28e3446: mov    edx,DWORD PTR [r14+0x5c]
    0x28e344a: mov    esi,0xa7c79e07
    0x28e344f: mov    rdi,rbx
    0x28e3452: call   QWORD PTR [rax+0x90]
    0x28e3458: mov    rax,QWORD PTR [rbx]
    0x28e345b: mov    edx,DWORD PTR [r14+0x60]
    0x28e345f: mov    esi,0x1bf8bff0
    0x28e3464: mov    rdi,rbx
    0x28e3467: call   QWORD PTR [rax+0x90]
    0x28e346d: mov    rax,QWORD PTR [rbx]
    0x28e3470: mov    edx,DWORD PTR [r14+0x64]
    0x28e3474: mov    esi,0x2a10b898
    0x28e3479: mov    rdi,rbx
    0x28e347c: call   QWORD PTR [rax+0x90]
    0x28e3482: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28e3487: mov    r15d,eax
    0x28e348a: lea    rdx,[rip+0x641fef]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e3491: mov    edi,0x58
    0x28e3496: mov    ecx,0x143
    0x28e349b: mov    r8d,0x33
    0x28e34a1: xor    r9d,r9d
    0x28e34a4: mov    esi,r15d
    0x28e34a7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28e34ac: mov    rbp,rax
    0x28e34af: mov    rdi,rbp
    0x28e34b2: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x28e34b7: lea    rdi,[r14+0x70]
    0x28e34bb: mov    rsi,rbp
    0x28e34be: call   1e3afd0 <GameCore::Combat::Member::Write(Data::TypedVariantMap&)@plt>
    0x28e34c3: mov    rax,QWORD PTR [rbx]
    0x28e34c6: mov    esi,0x55592f25
    0x28e34cb: mov    rdi,rbx
    0x28e34ce: mov    rdx,rbp
    0x28e34d1: call   QWORD PTR [rax+0x118]
    0x28e34d7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28e34dc: mov    r15d,eax
    0x28e34df: lea    rdx,[rip+0x641f9a]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e34e6: mov    edi,0x58
    0x28e34eb: mov    ecx,0x147
    0x28e34f0: mov    r8d,0x33
    0x28e34f6: xor    r9d,r9d
    0x28e34f9: mov    esi,r15d
    0x28e34fc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28e3501: mov    rbp,rax
    0x28e3504: mov    rdi,rbp
    0x28e3507: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x28e350c: lea    rdi,[r14+0xb8]
    0x28e3513: mov    rsi,rbp
    0x28e3516: call   1e3afd0 <GameCore::Combat::Member::Write(Data::TypedVariantMap&)@plt>
    0x28e351b: mov    rax,QWORD PTR [rbx]
    0x28e351e: mov    esi,0x9eb82c8b
    0x28e3523: mov    rdi,rbx
    0x28e3526: mov    rdx,rbp
    0x28e3529: call   QWORD PTR [rax+0x118]
    0x28e352f: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28e3534: mov    r15d,eax
    0x28e3537: lea    rdx,[rip+0x641f42]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e353e: mov    edi,0x58
    0x28e3543: mov    ecx,0x14b
    0x28e3548: mov    r8d,0x33
    0x28e354e: xor    r9d,r9d
    0x28e3551: mov    esi,r15d
    0x28e3554: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28e3559: mov    rbp,rax
    0x28e355c: mov    rdi,rbp
    0x28e355f: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x28e3564: lea    rdi,[r14+0x100]
    0x28e356b: mov    rsi,rbp
    0x28e356e: call   1e3afd0 <GameCore::Combat::Member::Write(Data::TypedVariantMap&)@plt>
    0x28e3573: mov    rax,QWORD PTR [rbx]
    0x28e3576: mov    esi,0x2eea931f
    0x28e357b: mov    rdi,rbx
    0x28e357e: mov    rdx,rbp
    0x28e3581: call   QWORD PTR [rax+0x118]
    0x28e3587: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28e358c: mov    r15d,eax
    0x28e358f: lea    rdx,[rip+0x641eea]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e3596: mov    edi,0x58
    0x28e359b: mov    ecx,0x14f
    0x28e35a0: mov    r8d,0x33
    0x28e35a6: xor    r9d,r9d
    0x28e35a9: mov    esi,r15d
    0x28e35ac: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28e35b1: mov    rbp,rax
    0x28e35b4: mov    rdi,rbp
    0x28e35b7: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x28e35bc: add    r14,0x148
    0x28e35c3: mov    rdi,r14
    0x28e35c6: mov    rsi,rbp
    0x28e35c9: call   1e3afd0 <GameCore::Combat::Member::Write(Data::TypedVariantMap&)@plt>
    0x28e35ce: mov    rax,QWORD PTR [rbx]
    0x28e35d1: mov    esi,0x1d6a8599
    0x28e35d6: mov    rdi,rbx
    0x28e35d9: mov    rdx,rbp
    0x28e35dc: call   QWORD PTR [rax+0x118]
    0x28e35e2: mov    rax,QWORD PTR [rbx]
    0x28e35e5: mov    rax,QWORD PTR [rax+0x90]
    0x28e35ec: mov    esi,0x19d2b3f6
    0x28e35f1: xor    edx,edx
    0x28e35f3: mov    rdi,rbx
    0x28e35f6: add    rsp,0x8
    0x28e35fa: pop    rbx
    0x28e35fb: pop    r14
    0x28e35fd: pop    r15
    0x28e35ff: pop    rbp
    0x28e3600: jmp    rax
    0x28e3602: mov    rbx,rax
    0x28e3605: lea    rdx,[rip+0x641e74]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e360c: mov    ecx,0x14f
    0x28e3611: jmp    28e3644
    0x28e3613: mov    rbx,rax
    0x28e3616: lea    rdx,[rip+0x641e63]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e361d: mov    ecx,0x14b
    0x28e3622: jmp    28e3644
    0x28e3624: mov    rbx,rax
    0x28e3627: lea    rdx,[rip+0x641e52]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e362e: mov    ecx,0x147
    0x28e3633: jmp    28e3644
    0x28e3635: mov    rbx,rax
    0x28e3638: lea    rdx,[rip+0x641e41]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e363f: mov    ecx,0x143
    0x28e3644: mov    r8d,0x33
    0x28e364a: xor    r9d,r9d
    0x28e364d: mov    rdi,rbp
    0x28e3650: mov    esi,r15d
    0x28e3653: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x28e3658: mov    rdi,rbx
    0x28e365b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28e3350);
}

// XP2 pending 0x28e3660
bool Results::Read(const xp2::Type<"Data::TypedVariantMap"> & kFrom) {
    /* XP2 assembly
    0x28e3660: push   r15
    0x28e3662: push   r14
    0x28e3664: push   rbx
    0x28e3665: mov    rbx,rsi
    0x28e3668: mov    r14,rdi
    0x28e366b: mov    rax,QWORD PTR [rbx]
    0x28e366e: mov    esi,0x95f2cf6e
    0x28e3673: mov    rdi,rbx
    0x28e3676: call   QWORD PTR [rax+0x70]
    0x28e3679: mov    rdi,rax
    0x28e367c: call   1e92830 <GameCore::PlotCoord const* Data::TypedVariant::GetAs<GameCore::PlotCoord>() const@plt>
    0x28e3681: mov    rdi,r14
    0x28e3684: mov    rsi,rax
    0x28e3687: call   1e73a00 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const*)@plt>
    0x28e368c: mov    rax,QWORD PTR [rbx]
    0x28e368f: mov    esi,0xfb690aab
    0x28e3694: mov    rdi,rbx
    0x28e3697: call   QWORD PTR [rax+0x70]
    0x28e369a: mov    rdi,rax
    0x28e369d: call   1e92830 <GameCore::PlotCoord const* Data::TypedVariant::GetAs<GameCore::PlotCoord>() const@plt>
    0x28e36a2: mov    rdi,r14
    0x28e36a5: mov    rsi,rax
    0x28e36a8: call   1f04380 <GameCore::Combat::Results::SetAltSourceLocation(GameCore::PlotCoord const*)@plt>
    0x28e36ad: mov    rax,QWORD PTR [rbx]
    0x28e36b0: mov    esi,0x82a7e998
    0x28e36b5: mov    rdi,rbx
    0x28e36b8: call   QWORD PTR [rax+0x70]
    0x28e36bb: mov    rdi,rax
    0x28e36be: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e36c3: mov    rdi,r14
    0x28e36c6: mov    esi,eax
    0x28e36c8: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x28e36cd: mov    rax,QWORD PTR [rbx]
    0x28e36d0: mov    esi,0x3399a202
    0x28e36d5: mov    rdi,rbx
    0x28e36d8: call   QWORD PTR [rax+0x70]
    0x28e36db: mov    rdi,rax
    0x28e36de: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x28e36e3: movzx  esi,al
    0x28e36e6: mov    rdi,r14
    0x28e36e9: call   1f83370 <GameCore::Combat::Results::SetAttackerAdvances(bool)@plt>
    0x28e36ee: mov    rax,QWORD PTR [rbx]
    0x28e36f1: mov    esi,0x23adddf8
    0x28e36f6: mov    rdi,rbx
    0x28e36f9: call   QWORD PTR [rax+0x70]
    0x28e36fc: mov    rdi,rax
    0x28e36ff: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x28e3704: movzx  esi,al
    0x28e3707: mov    rdi,r14
    0x28e370a: call   1e88380 <GameCore::Combat::Results::SetDefenderRetaliates(bool)@plt>
    0x28e370f: mov    rax,QWORD PTR [rbx]
    0x28e3712: mov    esi,0x38e3f060
    0x28e3717: mov    rdi,rbx
    0x28e371a: call   QWORD PTR [rax+0x70]
    0x28e371d: mov    rdi,rax
    0x28e3720: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x28e3725: movzx  esi,al
    0x28e3728: mov    rdi,r14
    0x28e372b: call   1e1d2f0 <GameCore::Combat::Results::SetDefenderCaptured(bool)@plt>
    0x28e3730: mov    rax,QWORD PTR [rbx]
    0x28e3733: mov    esi,0xef680bed
    0x28e3738: mov    rdi,rbx
    0x28e373b: call   QWORD PTR [rax+0x70]
    0x28e373e: mov    rdi,rax
    0x28e3741: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x28e3746: movzx  esi,al
    0x28e3749: mov    rdi,r14
    0x28e374c: call   1e3df20 <GameCore::Combat::Results::SetLocationIsPillaged(bool)@plt>
    0x28e3751: mov    rax,QWORD PTR [rbx]
    0x28e3754: mov    esi,0xa7c79e07
    0x28e3759: mov    rdi,rbx
    0x28e375c: call   QWORD PTR [rax+0x70]
    0x28e375f: mov    rdi,rax
    0x28e3762: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e3767: mov    rdi,r14
    0x28e376a: mov    esi,eax
    0x28e376c: call   1e636d0 <GameCore::Combat::Results::SetWMDType(GameCore::WMDTypes)@plt>
    0x28e3771: mov    rax,QWORD PTR [rbx]
    0x28e3774: mov    esi,0x1bf8bff0
    0x28e3779: mov    rdi,rbx
    0x28e377c: call   QWORD PTR [rax+0x70]
    0x28e377f: mov    rdi,rax
    0x28e3782: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e3787: mov    rdi,r14
    0x28e378a: mov    esi,eax
    0x28e378c: call   1f6b5d0 <GameCore::Combat::Results::SetWMDStrikeRange(int)@plt>
    0x28e3791: mov    rax,QWORD PTR [rbx]
    0x28e3794: mov    esi,0x2a10b898
    0x28e3799: mov    rdi,rbx
    0x28e379c: call   QWORD PTR [rax+0x70]
    0x28e379f: mov    rdi,rax
    0x28e37a2: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e37a7: mov    rdi,r14
    0x28e37aa: mov    esi,eax
    0x28e37ac: call   1f1b9b0 <GameCore::Combat::Results::SetWMDStatus(GameCore::WMDStatus)@plt>
    0x28e37b1: mov    rax,QWORD PTR [rbx]
    0x28e37b4: mov    esi,0x19cc5583
    0x28e37b9: mov    rdi,rbx
    0x28e37bc: call   QWORD PTR [rax+0x70]
    0x28e37bf: mov    rdi,rax
    0x28e37c2: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x28e37c7: movzx  esi,al
    0x28e37ca: mov    rdi,r14
    0x28e37cd: call   1e231b0 <GameCore::Combat::Results::SetVisualizeCombat(bool)@plt>
    0x28e37d2: mov    rax,QWORD PTR [rbx]
    0x28e37d5: mov    esi,0xffa71056
    0x28e37da: mov    rdi,rbx
    0x28e37dd: call   QWORD PTR [rax+0x70]
    0x28e37e0: mov    rdi,rax
    0x28e37e3: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x28e37e8: movzx  esi,al
    0x28e37eb: mov    rdi,r14
    0x28e37ee: call   1e788e0 <GameCore::Combat::Results::SetAttackerAdvancedVisualization(bool)@plt>
    0x28e37f3: mov    rax,QWORD PTR [rbx]
    0x28e37f6: mov    esi,0xf142173d
    0x28e37fb: mov    rdi,rbx
    0x28e37fe: call   QWORD PTR [rax+0x70]
    0x28e3801: mov    rdi,rax
    0x28e3804: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e3809: mov    rdi,r14
    0x28e380c: mov    esi,eax
    0x28e380e: call   1ecd040 <GameCore::Combat::Results::SetDefenseType(GameCore::DefenseTypes)@plt>
    0x28e3813: lea    r15,[r14+0x70]
    0x28e3817: mov    rdi,r15
    0x28e381a: call   1f8f010 <GameCore::Combat::Member::Clear()@plt>
    0x28e381f: mov    rax,QWORD PTR [rbx]
    0x28e3822: mov    esi,0x55592f25
    0x28e3827: mov    rdi,rbx
    0x28e382a: call   QWORD PTR [rax+0x70]
    0x28e382d: mov    rdi,rax
    0x28e3830: call   1f49100 <Data::TypedVariant::operator Data::TypedVariantMap const*() const@plt>
    0x28e3835: test   rax,rax
    0x28e3838: je     28e3845
    0x28e383a: mov    rdi,r15
    0x28e383d: mov    rsi,rax
    0x28e3840: call   1f94890 <GameCore::Combat::Member::Read(Data::TypedVariantMap const&)@plt>
    0x28e3845: lea    r15,[r14+0xb8]
    0x28e384c: mov    rdi,r15
    0x28e384f: call   1f8f010 <GameCore::Combat::Member::Clear()@plt>
    0x28e3854: mov    rax,QWORD PTR [rbx]
    0x28e3857: mov    esi,0x9eb82c8b
    0x28e385c: mov    rdi,rbx
    0x28e385f: call   QWORD PTR [rax+0x70]
    0x28e3862: mov    rdi,rax
    0x28e3865: call   1f49100 <Data::TypedVariant::operator Data::TypedVariantMap const*() const@plt>
    0x28e386a: test   rax,rax
    0x28e386d: je     28e387a
    0x28e386f: mov    rdi,r15
    0x28e3872: mov    rsi,rax
    0x28e3875: call   1f94890 <GameCore::Combat::Member::Read(Data::TypedVariantMap const&)@plt>
    0x28e387a: lea    r15,[r14+0x100]
    0x28e3881: mov    rdi,r15
    0x28e3884: call   1f8f010 <GameCore::Combat::Member::Clear()@plt>
    0x28e3889: mov    rax,QWORD PTR [rbx]
    0x28e388c: mov    esi,0x2eea931f
    0x28e3891: mov    rdi,rbx
    0x28e3894: call   QWORD PTR [rax+0x70]
    0x28e3897: mov    rdi,rax
    0x28e389a: call   1f49100 <Data::TypedVariant::operator Data::TypedVariantMap const*() const@plt>
    0x28e389f: test   rax,rax
    0x28e38a2: je     28e38af
    0x28e38a4: mov    rdi,r15
    0x28e38a7: mov    rsi,rax
    0x28e38aa: call   1f94890 <GameCore::Combat::Member::Read(Data::TypedVariantMap const&)@plt>
    0x28e38af: lea    r15,[r14+0x148]
    0x28e38b6: mov    rdi,r15
    0x28e38b9: call   1f8f010 <GameCore::Combat::Member::Clear()@plt>
    0x28e38be: mov    rax,QWORD PTR [rbx]
    0x28e38c1: mov    esi,0x1d6a8599
    0x28e38c6: mov    rdi,rbx
    0x28e38c9: call   QWORD PTR [rax+0x70]
    0x28e38cc: mov    rdi,rax
    0x28e38cf: call   1f49100 <Data::TypedVariant::operator Data::TypedVariantMap const*() const@plt>
    0x28e38d4: test   rax,rax
    0x28e38d7: je     28e38e4
    0x28e38d9: mov    rdi,r15
    0x28e38dc: mov    rsi,rax
    0x28e38df: call   1f94890 <GameCore::Combat::Member::Read(Data::TypedVariantMap const&)@plt>
    0x28e38e4: mov    rax,QWORD PTR [rbx]
    0x28e38e7: mov    esi,0x19d2b3f6
    0x28e38ec: mov    rdi,rbx
    0x28e38ef: call   QWORD PTR [rax+0x70]
    0x28e38f2: mov    rdi,rax
    0x28e38f5: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e38fa: mov    DWORD PTR [r14+0x190],eax
    0x28e3901: mov    al,0x1
    0x28e3903: pop    rbx
    0x28e3904: pop    r14
    0x28e3906: pop    r15
    0x28e3908: ret
    */
    xp2::unimplemented(0x28e3660);
}

// XP2 pending 0x28e39c0
const char * Results::GetMemberTypeName(GameCore::Combat::CombatMemberTypes eMemberType) const {
    /* XP2 assembly
    0x28e39c0: push   r15
    0x28e39c2: push   r14
    0x28e39c4: push   rbx
    0x28e39c5: sub    rsp,0x10
    0x28e39c9: call   1eab5d0 <GameCore::Combat::Results::GetCombatMember(GameCore::Combat::CombatMemberTypes) const@plt>
    0x28e39ce: mov    rbx,rax
    0x28e39d1: lea    r14,[rip+0x51a599]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x28e39d8: test   rbx,rbx
    0x28e39db: je     28e3a62
    0x28e39e1: mov    rdi,rbx
    0x28e39e4: call   1edbb40 <GameCore::Combat::Member::IsValid() const@plt>
    0x28e39e9: test   al,al
    0x28e39eb: je     28e3a62
    0x28e39ed: mov    rdi,rbx
    0x28e39f0: call   1e67ec0 <GameCore::Combat::Member::IsUnit() const@plt>
    0x28e39f5: test   al,al
    0x28e39f7: je     28e3a27
    0x28e39f9: lea    r15,[rsp+0x8]
    0x28e39fe: mov    rdi,r15
    0x28e3a01: mov    rsi,rbx
    0x28e3a04: call   1e83de0 <GameCore::Combat::Member::GetUnitID() const@plt>
    0x28e3a09: mov    rdi,r15
    0x28e3a0c: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x28e3a11: test   rax,rax
    0x28e3a14: je     28e3a62
    0x28e3a16: mov    rdi,rax
    0x28e3a19: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x28e3a1e: mov    edi,eax
    0x28e3a20: call   1e96810 <GameCore::Types::GetName(GameCore::UnitTypes)@plt>
    0x28e3a25: jmp    28e3a5f
    0x28e3a27: mov    rdi,rbx
    0x28e3a2a: call   1fb7cd0 <GameCore::Combat::Member::IsDistrict() const@plt>
    0x28e3a2f: test   al,al
    0x28e3a31: je     28e3a62
    0x28e3a33: lea    r15,[rsp+0x8]
    0x28e3a38: mov    rdi,r15
    0x28e3a3b: mov    rsi,rbx
    0x28e3a3e: call   1f1bfc0 <GameCore::Combat::Member::GetDistrictID() const@plt>
    0x28e3a43: mov    rdi,r15
    0x28e3a46: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x28e3a4b: test   rax,rax
    0x28e3a4e: je     28e3a62
    0x28e3a50: mov    rdi,rax
    0x28e3a53: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x28e3a58: mov    edi,eax
    0x28e3a5a: call   1ec4cb0 <GameCore::Types::GetName(GameCore::DistrictTypes)@plt>
    0x28e3a5f: mov    r14,rax
    0x28e3a62: mov    rax,r14
    0x28e3a65: add    rsp,0x10
    0x28e3a69: pop    rbx
    0x28e3a6a: pop    r14
    0x28e3a6c: pop    r15
    0x28e3a6e: ret
    */
    xp2::unimplemented(0x28e39c0);
}

// XP2 pending 0x28e3ab0
const char * Results::GetCombatName() const {
    /* XP2 assembly
    0x28e3ab0: mov    edi,DWORD PTR [rdi+0x50]
    0x28e3ab3: jmp    1f0ee20 <GameCore::Combat::Results::GetCombatName(GameCore::CombatTypes)@plt>
    */
    xp2::unimplemented(0x28e3ab0);
}

// XP2 pending 0x28e3ac0
const char * Results::GetCombatName(GameCore::CombatTypes eType) {
    /* XP2 assembly
    0x28e3ac0: cmp    edi,0x46a0d8c4
    0x28e3ac6: jle    28e3ae8
    0x28e3ac8: cmp    edi,0x5e2f7467
    0x28e3ace: jg     28e3b05
    0x28e3ad0: cmp    edi,0x46a0d8c5
    0x28e3ad6: je     28e3b1d
    0x28e3ad8: cmp    edi,0x4fc9163d
    0x28e3ade: jne    28e3b35
    0x28e3ae0: lea    rax,[rip+0x6419fa]        # 2f254e1 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x9f1>
    0x28e3ae7: ret
    0x28e3ae8: cmp    edi,0xffffffff
    0x28e3aeb: je     28e3b25
    0x28e3aed: cmp    edi,0x2ca3edd1
    0x28e3af3: je     28e3b3d
    0x28e3af5: cmp    edi,0x2ec4ce4d
    0x28e3afb: jne    28e3b35
    0x28e3afd: lea    rax,[rip+0x658f61]        # 2f3ca65 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x19a5>
    0x28e3b04: ret
    0x28e3b05: cmp    edi,0x5e2f7468
    0x28e3b0b: je     28e3b2d
    0x28e3b0d: cmp    edi,0x61c414a2
    0x28e3b13: jne    28e3b35
    0x28e3b15: lea    rax,[rip+0x6419df]        # 2f254fb <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa0b>
    0x28e3b1c: ret
    0x28e3b1d: lea    rax,[rip+0x6419cc]        # 2f254f0 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa00>
    0x28e3b24: ret
    0x28e3b25: lea    rax,[rip+0x64199e]        # 2f254ca <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x9da>
    0x28e3b2c: ret
    0x28e3b2d: lea    rax,[rip+0x6419d3]        # 2f25507 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa17>
    0x28e3b34: ret
    0x28e3b35: lea    rax,[rip+0x51a435]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x28e3b3c: ret
    0x28e3b3d: lea    rax,[rip+0x641990]        # 2f254d4 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x9e4>
    0x28e3b44: ret
    */
    xp2::unimplemented(0x28e3ac0);
}

// XP2 pending 0x28e3b50
const char * Results::GetDefenseName() const {
    /* XP2 assembly
    0x28e3b50: mov    edi,DWORD PTR [rdi+0x54]
    0x28e3b53: jmp    1eaefa0 <GameCore::Combat::Results::GetDefenseName(GameCore::DefenseTypes)@plt>
    */
    xp2::unimplemented(0x28e3b50);
}

// XP2 pending 0x28e3b60
const char * Results::GetDefenseName(GameCore::DefenseTypes eType) {
    /* XP2 assembly
    0x28e3b60: cmp    edi,0xffffffff
    0x28e3b63: je     28e3b7d
    0x28e3b65: cmp    edi,0x5e97d629
    0x28e3b6b: je     28e3b85
    0x28e3b6d: cmp    edi,0x6da56a3d
    0x28e3b73: jne    28e3b8d
    0x28e3b75: lea    rax,[rip+0x6419a7]        # 2f25523 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa33>
    0x28e3b7c: ret
    0x28e3b7d: lea    rax,[rip+0x641994]        # 2f25518 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa28>
    0x28e3b84: ret
    0x28e3b85: lea    rax,[rip+0x6419ae]        # 2f2553a <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa4a>
    0x28e3b8c: ret
    0x28e3b8d: lea    rax,[rip+0x51a3dd]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x28e3b94: ret
    */
    xp2::unimplemented(0x28e3b60);
}

// XP2 pending 0x28e3ba0
const char * Results::GetCombatVsName() const {
    /* XP2 assembly
    0x28e3ba0: push   rax
    0x28e3ba1: call   1e90870 <GameCore::Combat::Results::GetVersusType() const@plt>
    0x28e3ba6: mov    edi,eax
    0x28e3ba8: pop    rax
    0x28e3ba9: jmp    1f5d370 <GameCore::Combat::Results::GetCombatVsName(GameCore::CombatVersusTypes)@plt>
    */
    xp2::unimplemented(0x28e3ba0);
}

// XP2 pending 0x28e3bb0
const char * Results::GetCombatVsName(GameCore::CombatVersusTypes eType) {
    /* XP2 assembly
    0x28e3bb0: cmp    edi,0xc2f3d822
    0x28e3bb6: jle    28e3bd8
    0x28e3bb8: cmp    edi,0x68286e9
    0x28e3bbe: jg     28e3bf8
    0x28e3bc0: cmp    edi,0xc2f3d823
    0x28e3bc6: je     28e3c10
    0x28e3bc8: cmp    edi,0xc6867715
    0x28e3bce: jne    28e3c28
    0x28e3bd0: lea    rax,[rip+0x64197d]        # 2f25554 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa64>
    0x28e3bd7: ret
    0x28e3bd8: cmp    edi,0xad159255
    0x28e3bde: je     28e3c18
    0x28e3be0: cmp    edi,0xadac056f
    0x28e3be6: je     28e3c30
    0x28e3be8: cmp    edi,0xc24a4f19
    0x28e3bee: jne    28e3c28
    0x28e3bf0: lea    rax,[rip+0x6419b3]        # 2f255aa <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xaba>
    0x28e3bf7: ret
    0x28e3bf8: cmp    edi,0x68286ea
    0x28e3bfe: je     28e3c20
    0x28e3c00: cmp    edi,0x58e7998b
    0x28e3c06: jne    28e3c28
    0x28e3c08: lea    rax,[rip+0x641957]        # 2f25566 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa76>
    0x28e3c0f: ret
    0x28e3c10: lea    rax,[rip+0x641963]        # 2f2557a <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa8a>
    0x28e3c17: ret
    0x28e3c18: lea    rax,[rip+0x6419bf]        # 2f255de <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xaee>
    0x28e3c1f: ret
    0x28e3c20: lea    rax,[rip+0x64196b]        # 2f25592 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xaa2>
    0x28e3c27: ret
    0x28e3c28: lea    rax,[rip+0x51a342]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x28e3c2f: ret
    0x28e3c30: lea    rax,[rip+0x64198f]        # 2f255c6 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xad6>
    0x28e3c37: ret
    */
    xp2::unimplemented(0x28e3bb0);
}

// XP2 pending 0x28e3df0
void Results::SetLocation(const GameCore::PlotCoord * pkLocation) {
    /* XP2 assembly
    0x28e3df0: test   rsi,rsi
    0x28e3df3: je     28e3dfc
    0x28e3df5: mov    rax,QWORD PTR [rsi]
    0x28e3df8: mov    QWORD PTR [rdi+0x48],rax
    0x28e3dfc: ret
    */
    xp2::unimplemented(0x28e3df0);
}

// XP2 pending 0x28e3e00
void Results::SetAltSourceLocation(const GameCore::PlotCoord * pkLocation) {
    /* XP2 assembly
    0x28e3e00: test   rsi,rsi
    0x28e3e03: je     28e3e0c
    0x28e3e05: mov    rax,QWORD PTR [rsi]
    0x28e3e08: mov    QWORD PTR [rdi+0x40],rax
    0x28e3e0c: ret
    */
    xp2::unimplemented(0x28e3e00);
}

// XP2 pending 0x28e3e20
void Results::SetWMDStrikeRange(int iRange) {
    /* XP2 assembly
    0x28e3e20: mov    DWORD PTR [rdi+0x60],esi
    0x28e3e23: ret
    */
    xp2::unimplemented(0x28e3e20);
}

// XP2 pending 0x28e3e30
void Results::SetWMDStatus(GameCore::WMDStatus eWMDStatus) {
    /* XP2 assembly
    0x28e3e30: mov    DWORD PTR [rdi+0x64],esi
    0x28e3e33: ret
    */
    xp2::unimplemented(0x28e3e30);
}

} // namespace xp2::GameCore::Combat
