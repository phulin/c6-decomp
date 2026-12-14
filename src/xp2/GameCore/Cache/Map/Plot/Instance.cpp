#include "xp2/GameCore/Cache/Map/Plot/Instance.hpp"

namespace xp2::GameCore::Cache::Map::Plot {

// XP2 pending 0x27993a0
bool Instance::IsValidFoundLocation() const {
    /* XP2 assembly
    0x27993a0: mov    al,BYTE PTR [rdi+0x50]
    0x27993a3: and    al,0x1
    0x27993a5: ret
    */
    xp2::unimplemented(0x27993a0);
}

// XP2 pending 0x27f7df0
Instance::Instance() {
    /* XP2 assembly
    0x27f7df0: push   rbx
    0x27f7df1: mov    rbx,rdi
    0x27f7df4: call   1f57be0 <GameCore::Map::Plot::Instance::Instance()@plt>
    0x27f7df9: mov    rax,QWORD PTR [rip+0x1314258]        # 3b0c058 <vtable for GameCore::Cache::Map::Plot::Instance+0x53b98>
    0x27f7e00: add    rax,0x10
    0x27f7e04: mov    QWORD PTR [rbx],rax
    0x27f7e07: mov    QWORD PTR [rbx+0x58],0x0
    0x27f7e0f: pop    rbx
    0x27f7e10: ret
    */
    xp2::unimplemented(0x27f7df0);
}

// XP2 pending 0x27f7e20
// XP2 pending 0x27f7e50
Instance::~Instance() {
    /* XP2 assembly
    0x27f7e20: push   rbx
    0x27f7e21: mov    rbx,rdi
    0x27f7e24: mov    rax,QWORD PTR [rip+0x131422d]        # 3b0c058 <vtable for GameCore::Cache::Map::Plot::Instance+0x53b98>
    0x27f7e2b: add    rax,0x10
    0x27f7e2f: mov    QWORD PTR [rbx],rax
    0x27f7e32: mov    rdi,QWORD PTR [rbx+0x58]
    0x27f7e36: test   rdi,rdi
    0x27f7e39: je     27f7e41
    0x27f7e3b: mov    rax,QWORD PTR [rdi]
    0x27f7e3e: call   QWORD PTR [rax+0x8]
    0x27f7e41: mov    rdi,rbx
    0x27f7e44: pop    rbx
    0x27f7e45: jmp    1fa4b60 <GameCore::Map::Plot::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x27f7e50: push   rbx
    0x27f7e51: mov    rbx,rdi
    0x27f7e54: call   1f57b00 <GameCore::Cache::Map::Plot::Instance::~Instance()@plt>
    0x27f7e59: mov    rdi,rbx
    0x27f7e5c: pop    rbx
    0x27f7e5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x27f7e20);
}

// XP2 pending 0x27f7e70
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x27f7e70: cmp    esi,0x49ec56a8
    0x27f7e76: jne    27f7e7b
    0x27f7e78: mov    al,0x1
    0x27f7e7a: ret
    0x27f7e7b: jmp    1e32f40 <GameCore::Map::Plot::Instance::IsKindOf(unsigned int) const@plt>
    */
    xp2::unimplemented(0x27f7e70);
}

// XP2 pending 0x27f7e90
void Instance::Initialize(const GameCore::Map::Plot::Instance * pkPlot, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27f7e90: push   r14
    0x27f7e92: push   rbx
    0x27f7e93: push   rax
    0x27f7e94: mov    rbx,rsi
    0x27f7e97: mov    r14,rdi
    0x27f7e9a: mov    rax,QWORD PTR [rbx+0x8]
    0x27f7e9e: mov    QWORD PTR [r14+0x8],rax
    0x27f7ea2: mov    rax,QWORD PTR [rbx+0x10]
    0x27f7ea6: mov    QWORD PTR [r14+0x10],rax
    0x27f7eaa: mov    rax,QWORD PTR [rbx+0x18]
    0x27f7eae: mov    QWORD PTR [r14+0x18],rax
    0x27f7eb2: lea    rsi,[r14+0x28]
    0x27f7eb6: mov    rdi,rbx
    0x27f7eb9: call   1f5b4c0 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Reflection::Constants1*)@plt>
    0x27f7ebe: lea    rsi,[r14+0x3c]
    0x27f7ec2: xor    edx,edx
    0x27f7ec4: mov    rdi,rbx
    0x27f7ec7: call   1f69660 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Reflection::Variants1*, bool)@plt>
    0x27f7ecc: lea    rsi,[r14+0x50]
    0x27f7ed0: mov    rdi,rbx
    0x27f7ed3: call   1ee3bc0 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Reflection::CacheVariants1*)@plt>
    0x27f7ed8: mov    rax,QWORD PTR [r14]
    0x27f7edb: mov    rdi,r14
    0x27f7ede: call   QWORD PTR [rax+0x80]
    0x27f7ee4: mov    rax,QWORD PTR [rbx]
    0x27f7ee7: mov    rdi,rbx
    0x27f7eea: call   QWORD PTR [rax+0x38]
    0x27f7eed: mov    rbx,rax
    0x27f7ef0: mov    rdi,rbx
    0x27f7ef3: call   1faf5d0 <GameCore::Map::Plot::CityAttributes::IsValid() const@plt>
    0x27f7ef8: test   al,al
    0x27f7efa: je     27f7f14
    0x27f7efc: mov    rax,QWORD PTR [r14]
    0x27f7eff: mov    rdi,r14
    0x27f7f02: call   QWORD PTR [rax+0x40]
    0x27f7f05: add    rbx,0x8
    0x27f7f09: mov    rdi,rax
    0x27f7f0c: mov    rsi,rbx
    0x27f7f0f: call   1ed3ad0 <GameCore::Map::Plot::CityAttributes::Update(GameCore::Map::Plot::Reflection::CityAttributes1 const&)@plt>
    0x27f7f14: mov    rdi,QWORD PTR [r14+0x58]
    0x27f7f18: test   rdi,rdi
    0x27f7f1b: je     27f7f23
    0x27f7f1d: mov    rax,QWORD PTR [rdi]
    0x27f7f20: call   QWORD PTR [rax+0x8]
    0x27f7f23: mov    QWORD PTR [r14+0x58],0x0
    0x27f7f2b: add    rsp,0x8
    0x27f7f2f: pop    rbx
    0x27f7f30: pop    r14
    0x27f7f32: ret
    */
    xp2::unimplemented(0x27f7e90);
}

// XP2 pending 0x27f7f40
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x27f7f40: movzx  eax,WORD PTR [rdi+0x28]
    0x27f7f44: mov    WORD PTR [rsi],ax
    0x27f7f47: movzx  eax,WORD PTR [rdi+0x2a]
    0x27f7f4b: mov    WORD PTR [rsi+0x2],ax
    0x27f7f4f: movzx  eax,WORD PTR [rdi+0x2c]
    0x27f7f53: mov    WORD PTR [rsi+0x4],ax
    0x27f7f57: mov    eax,DWORD PTR [rdi+0x30]
    0x27f7f5a: mov    DWORD PTR [rsi+0x8],eax
    0x27f7f5d: mov    al,BYTE PTR [rdi+0x34]
    0x27f7f60: mov    BYTE PTR [rsi+0xc],al
    0x27f7f63: mov    al,BYTE PTR [rdi+0x35]
    0x27f7f66: mov    BYTE PTR [rsi+0xd],al
    0x27f7f69: mov    al,BYTE PTR [rdi+0x36]
    0x27f7f6c: mov    BYTE PTR [rsi+0xe],al
    0x27f7f6f: mov    al,BYTE PTR [rdi+0x37]
    0x27f7f72: mov    BYTE PTR [rsi+0xf],al
    0x27f7f75: mov    al,BYTE PTR [rdi+0x38]
    0x27f7f78: mov    BYTE PTR [rsi+0x10],al
    0x27f7f7b: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f7f7f: and    ecx,0x10
    0x27f7f82: movzx  eax,WORD PTR [rsi+0x12]
    0x27f7f86: and    eax,0xffef
    0x27f7f8b: or     eax,ecx
    0x27f7f8d: mov    WORD PTR [rsi+0x12],ax
    0x27f7f91: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f7f95: and    ecx,0x20
    0x27f7f98: and    eax,0xffffffdf
    0x27f7f9b: or     eax,ecx
    0x27f7f9d: mov    WORD PTR [rsi+0x12],ax
    0x27f7fa1: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f7fa5: and    ecx,0x40
    0x27f7fa8: and    eax,0xffffffbf
    0x27f7fab: or     eax,ecx
    0x27f7fad: mov    WORD PTR [rsi+0x12],ax
    0x27f7fb1: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f7fb5: and    ecx,0x80
    0x27f7fbb: and    eax,0xffffff7f
    0x27f7fc0: or     eax,ecx
    0x27f7fc2: mov    WORD PTR [rsi+0x12],ax
    0x27f7fc6: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f7fca: and    ecx,0x100
    0x27f7fd0: and    eax,0xfffffeff
    0x27f7fd5: or     eax,ecx
    0x27f7fd7: mov    WORD PTR [rsi+0x12],ax
    0x27f7fdb: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f7fdf: and    ecx,0x200
    0x27f7fe5: and    eax,0xfffffdff
    0x27f7fea: or     eax,ecx
    0x27f7fec: mov    WORD PTR [rsi+0x12],ax
    0x27f7ff0: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f7ff4: and    ecx,0x1
    0x27f7ff7: and    eax,0xfffffffe
    0x27f7ffa: or     eax,ecx
    0x27f7ffc: mov    WORD PTR [rsi+0x12],ax
    0x27f8000: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f8004: and    ecx,0x2
    0x27f8007: and    eax,0xfffffffd
    0x27f800a: or     eax,ecx
    0x27f800c: mov    WORD PTR [rsi+0x12],ax
    0x27f8010: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f8014: and    ecx,0x4
    0x27f8017: and    eax,0xfffffffb
    0x27f801a: or     eax,ecx
    0x27f801c: mov    WORD PTR [rsi+0x12],ax
    0x27f8020: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f8024: and    ecx,0x8
    0x27f8027: and    eax,0xfffffff7
    0x27f802a: or     eax,ecx
    0x27f802c: mov    WORD PTR [rsi+0x12],ax
    0x27f8030: ret
    */
    xp2::unimplemented(0x27f7f40);
}

// XP2 pending 0x27f8040
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x27f8040: push   rbx
    0x27f8041: mov    rbx,rsi
    0x27f8044: mov    al,BYTE PTR [rdi+0x4c]
    0x27f8047: mov    BYTE PTR [rbx+0x10],al
    0x27f804a: movzx  eax,WORD PTR [rdi+0x3c]
    0x27f804e: mov    WORD PTR [rbx],ax
    0x27f8051: movzx  eax,WORD PTR [rdi+0x3e]
    0x27f8055: mov    WORD PTR [rbx+0x2],ax
    0x27f8059: movzx  eax,WORD PTR [rdi+0x40]
    0x27f805d: mov    WORD PTR [rbx+0x4],ax
    0x27f8061: movzx  eax,WORD PTR [rdi+0x42]
    0x27f8065: mov    WORD PTR [rbx+0x6],ax
    0x27f8069: movzx  eax,WORD PTR [rdi+0x44]
    0x27f806d: mov    WORD PTR [rbx+0x8],ax
    0x27f8071: mov    al,BYTE PTR [rdi+0x46]
    0x27f8074: mov    BYTE PTR [rbx+0xa],al
    0x27f8077: mov    al,BYTE PTR [rdi+0x47]
    0x27f807a: mov    BYTE PTR [rbx+0xb],al
    0x27f807d: mov    al,BYTE PTR [rdi+0x48]
    0x27f8080: mov    BYTE PTR [rbx+0xc],al
    0x27f8083: movzx  eax,WORD PTR [rdi+0x4a]
    0x27f8087: mov    WORD PTR [rbx+0xe],ax
    0x27f808b: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f808e: and    cl,0x1
    0x27f8091: mov    al,BYTE PTR [rbx+0x11]
    0x27f8094: and    al,0xfe
    0x27f8096: or     al,cl
    0x27f8098: mov    BYTE PTR [rbx+0x11],al
    0x27f809b: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f809e: and    cl,0x2
    0x27f80a1: and    al,0xfd
    0x27f80a3: or     al,cl
    0x27f80a5: mov    BYTE PTR [rbx+0x11],al
    0x27f80a8: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f80ab: and    cl,0x4
    0x27f80ae: and    al,0xfb
    0x27f80b0: or     al,cl
    0x27f80b2: mov    BYTE PTR [rbx+0x11],al
    0x27f80b5: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f80b8: and    cl,0x8
    0x27f80bb: and    al,0xf7
    0x27f80bd: or     al,cl
    0x27f80bf: mov    BYTE PTR [rbx+0x11],al
    0x27f80c2: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f80c5: and    cl,0x20
    0x27f80c8: and    al,0xdf
    0x27f80ca: or     al,cl
    0x27f80cc: mov    BYTE PTR [rbx+0x11],al
    0x27f80cf: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f80d2: and    cl,0x40
    0x27f80d5: and    al,0xbf
    0x27f80d7: or     al,cl
    0x27f80d9: mov    BYTE PTR [rbx+0x11],al
    0x27f80dc: mov    rax,QWORD PTR [rdi]
    0x27f80df: call   QWORD PTR [rax+0x30]
    0x27f80e2: mov    WORD PTR [rbx+0xe],ax
    0x27f80e6: pop    rbx
    0x27f80e7: ret
    */
    xp2::unimplemented(0x27f8040);
}

// XP2 pending 0x27f80f0
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CacheVariants1 * pkData) {
    /* XP2 assembly
    0x27f80f0: push   rbp
    0x27f80f1: push   r15
    0x27f80f3: push   r14
    0x27f80f5: push   r12
    0x27f80f7: push   rbx
    0x27f80f8: sub    rsp,0x10
    0x27f80fc: mov    r14,rsi
    0x27f80ff: mov    rbx,rdi
    0x27f8102: mov    rax,QWORD PTR [rbx]
    0x27f8105: call   QWORD PTR [rax+0x20]
    0x27f8108: mov    BYTE PTR [r14+0x2],al
    0x27f810c: mov    rdi,rbx
    0x27f810f: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x27f8114: test   rax,rax
    0x27f8117: je     27f814e
    0x27f8119: mov    rdi,rbx
    0x27f811c: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x27f8121: mov    r15,rax
    0x27f8124: lea    r12,[rsp+0x8]
    0x27f8129: mov    rdi,r12
    0x27f812c: mov    rsi,rbx
    0x27f812f: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x27f8134: mov    rdi,r15
    0x27f8137: mov    rsi,r12
    0x27f813a: call   1e1bf50 <GameCore::Map::Region::Instance::IsChokepoint(GameCore::PlotCoord const&) const@plt>
    0x27f813f: add    al,al
    0x27f8141: mov    cl,BYTE PTR [r14]
    0x27f8144: and    cl,0xfd
    0x27f8147: or     cl,al
    0x27f8149: mov    BYTE PTR [r14],cl
    0x27f814c: jmp    27f8152
    0x27f814e: and    BYTE PTR [r14],0xfd
    0x27f8152: mov    rdi,rbx
    0x27f8155: call   1fb87d8 <GameCore::Map::Plot::Instance::GetWorkerCount() const@plt>
    0x27f815a: mov    BYTE PTR [r14+0x1],al
    0x27f815e: mov    rax,QWORD PTR [rbx]
    0x27f8161: mov    rdi,rbx
    0x27f8164: call   QWORD PTR [rax+0x28]
    0x27f8167: mov    BYTE PTR [r14+0x3],al
    0x27f816b: mov    rdi,rbx
    0x27f816e: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x27f8173: mov    ebp,eax
    0x27f8175: mov    rdi,rbx
    0x27f8178: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x27f817d: mov    edi,0xffffffff
    0x27f8182: mov    esi,ebp
    0x27f8184: mov    edx,eax
    0x27f8186: call   1f95830 <GameCore::City::Placement::IsValidFoundLocation(GameCore::PlayerTypes, int, int)@plt>
    0x27f818b: cmp    eax,0x1
    0x27f818e: sete   al
    0x27f8191: mov    cl,BYTE PTR [r14]
    0x27f8194: and    cl,0xfe
    0x27f8197: or     cl,al
    0x27f8199: mov    BYTE PTR [r14],cl
    0x27f819c: mov    rdi,rbx
    0x27f819f: call   1f61070 <GameCore::Map::Plot::Instance::IsForcedWorkedState() const@plt>
    0x27f81a4: mov    cl,BYTE PTR [r14]
    0x27f81a7: shl    al,0x2
    0x27f81aa: and    cl,0xfb
    0x27f81ad: or     cl,al
    0x27f81af: mov    BYTE PTR [r14],cl
    0x27f81b2: add    rsp,0x10
    0x27f81b6: pop    rbx
    0x27f81b7: pop    r12
    0x27f81b9: pop    r14
    0x27f81bb: pop    r15
    0x27f81bd: pop    rbp
    0x27f81be: ret
    */
    xp2::unimplemented(0x27f80f0);
}

// XP2 pending 0x27f81c0
void Instance::Update(const GameCore::Map::Plot::Instance * pkPlot, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f81c0: push   r15
    0x27f81c2: push   r14
    0x27f81c4: push   rbx
    0x27f81c5: mov    rbx,rsi
    0x27f81c8: mov    r15,rdi
    0x27f81cb: mov    rax,QWORD PTR [rbx+0x8]
    0x27f81cf: mov    QWORD PTR [r15+0x8],rax
    0x27f81d3: mov    rax,QWORD PTR [rbx+0x10]
    0x27f81d7: mov    QWORD PTR [r15+0x10],rax
    0x27f81db: mov    rax,QWORD PTR [rbx+0x18]
    0x27f81df: mov    QWORD PTR [r15+0x18],rax
    0x27f81e3: lea    rsi,[r15+0x28]
    0x27f81e7: mov    rdi,rbx
    0x27f81ea: call   1f5b4c0 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Reflection::Constants1*)@plt>
    0x27f81ef: lea    rsi,[r15+0x3c]
    0x27f81f3: xor    edx,edx
    0x27f81f5: mov    rdi,rbx
    0x27f81f8: call   1f69660 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Reflection::Variants1*, bool)@plt>
    0x27f81fd: lea    rsi,[r15+0x50]
    0x27f8201: mov    rdi,rbx
    0x27f8204: call   1ee3bc0 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Reflection::CacheVariants1*)@plt>
    0x27f8209: mov    rax,QWORD PTR [rbx]
    0x27f820c: mov    rdi,rbx
    0x27f820f: call   QWORD PTR [rax+0x38]
    0x27f8212: mov    r14,rax
    0x27f8215: mov    rdi,r14
    0x27f8218: call   1faf5d0 <GameCore::Map::Plot::CityAttributes::IsValid() const@plt>
    0x27f821d: test   al,al
    0x27f821f: je     27f823e
    0x27f8221: mov    rax,QWORD PTR [r15]
    0x27f8224: mov    rdi,r15
    0x27f8227: call   QWORD PTR [rax+0x40]
    0x27f822a: add    r14,0x8
    0x27f822e: mov    rdi,rax
    0x27f8231: mov    rsi,r14
    0x27f8234: pop    rbx
    0x27f8235: pop    r14
    0x27f8237: pop    r15
    0x27f8239: jmp    1ed3ad0 <GameCore::Map::Plot::CityAttributes::Update(GameCore::Map::Plot::Reflection::CityAttributes1 const&)@plt>
    0x27f823e: mov    rax,QWORD PTR [r15]
    0x27f8241: mov    rdi,r15
    0x27f8244: pop    rbx
    0x27f8245: pop    r14
    0x27f8247: pop    r15
    0x27f8249: jmp    QWORD PTR [rax+0x88]
    */
    xp2::unimplemented(0x27f81c0);
}

// XP2 pending 0x27f8250
void Instance::Update(const GameCore::Cache::Map::EventStream::PlotEntry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f8250: push   r14
    0x27f8252: push   rbx
    0x27f8253: push   rax
    0x27f8254: mov    rbx,rsi
    0x27f8257: mov    r14,rdi
    0x27f825a: call   1e95ed0 <GameCore::Cache::Context::EditMap()@plt>
    0x27f825f: mov    rdi,rax
    0x27f8262: mov    rsi,rbx
    0x27f8265: mov    rdx,r14
    0x27f8268: call   1eede90 <GameCore::Cache::Map::Instance::Update(GameCore::Cache::Map::EventStream::PlotEntry const&, GameCore::Cache::Map::Plot::Instance const&)@plt>
    0x27f826d: mov    eax,DWORD PTR [rbx+0x14]
    0x27f8270: mov    DWORD PTR [r14+0x38],eax
    0x27f8274: movups xmm0,XMMWORD PTR [rbx+0x4]
    0x27f8278: movups XMMWORD PTR [r14+0x28],xmm0
    0x27f827d: movzx  eax,WORD PTR [rbx+0x28]
    0x27f8281: mov    WORD PTR [r14+0x4c],ax
    0x27f8286: movups xmm0,XMMWORD PTR [rbx+0x18]
    0x27f828a: movups XMMWORD PTR [r14+0x3c],xmm0
    0x27f828f: mov    eax,DWORD PTR [rbx+0x2a]
    0x27f8292: mov    DWORD PTR [r14+0x50],eax
    0x27f8296: add    rbx,0x30
    0x27f829a: mov    rdi,rbx
    0x27f829d: call   1fa4e80 <GameCore::Map::Plot::Reflection::CityAttributes1::IsValid() const@plt>
    0x27f82a2: test   al,al
    0x27f82a4: je     27f82c1
    0x27f82a6: mov    rax,QWORD PTR [r14]
    0x27f82a9: mov    rdi,r14
    0x27f82ac: call   QWORD PTR [rax+0x40]
    0x27f82af: mov    rdi,rax
    0x27f82b2: mov    rsi,rbx
    0x27f82b5: add    rsp,0x8
    0x27f82b9: pop    rbx
    0x27f82ba: pop    r14
    0x27f82bc: jmp    1ed3ad0 <GameCore::Map::Plot::CityAttributes::Update(GameCore::Map::Plot::Reflection::CityAttributes1 const&)@plt>
    0x27f82c1: mov    rax,QWORD PTR [r14]
    0x27f82c4: mov    rdi,r14
    0x27f82c7: add    rsp,0x8
    0x27f82cb: pop    rbx
    0x27f82cc: pop    r14
    0x27f82ce: jmp    QWORD PTR [rax+0x88]
    */
    xp2::unimplemented(0x27f8250);
}

// XP2 pending 0x27f82e0
void Instance::Update(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f82e0: mov    rax,rsi
    0x27f82e3: mov    esi,DWORD PTR [rax+0x8]
    0x27f82e6: test   esi,esi
    0x27f82e8: je     27f82f8
    0x27f82ea: mov    rdx,QWORD PTR [rax+0x10]
    0x27f82ee: test   rdx,rdx
    0x27f82f1: je     27f82f9
    0x27f82f3: jmp    1ecca60 <GameCore::Cache::Map::Plot::Instance::SetCachedProperties(unsigned int, Data::VariantContainer const&)@plt>
    0x27f82f8: ret
    0x27f82f9: jmp    1f65900 <GameCore::Cache::Map::Plot::Instance::ClearCachedProperties(unsigned int)@plt>
    */
    xp2::unimplemented(0x27f82e0);
}

// XP2 pending 0x27f8300
void Instance::SetCachedProperties(unsigned int hKey, const xp2::Type<"Data::VariantContainer"> & kContainer) {
    /* XP2 assembly
    0x27f8300: push   rbp
    0x27f8301: push   r15
    0x27f8303: push   r14
    0x27f8305: push   rbx
    0x27f8306: sub    rsp,0x18
    0x27f830a: mov    rbp,rdx
    0x27f830d: mov    r14d,esi
    0x27f8310: mov    r15,rdi
    0x27f8313: mov    rbx,QWORD PTR [r15+0x58]
    0x27f8317: test   rbx,rbx
    0x27f831a: jne    27f8335
    0x27f831c: mov    edi,0x48
    0x27f8321: call   1e72570 <operator new(unsigned long)@plt>
    0x27f8326: mov    rbx,rax
    0x27f8329: mov    rdi,rbx
    0x27f832c: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x27f8331: mov    QWORD PTR [r15+0x58],rbx
    0x27f8335: mov    rax,QWORD PTR [rbx]
    0x27f8338: mov    rdi,rbx
    0x27f833b: mov    esi,r14d
    0x27f833e: call   QWORD PTR [rax+0x148]
    0x27f8344: mov    rdi,rsp
    0x27f8347: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x27f834c: mov    rax,QWORD PTR [rbp+0x0]
    0x27f8350: mov    rdi,rbp
    0x27f8353: call   QWORD PTR [rax+0x10]
    0x27f8356: cmp    eax,0x5
    0x27f8359: jne    27f837f
    0x27f835b: mov    rbx,QWORD PTR [r15+0x58]
    0x27f835f: mov    rax,QWORD PTR [rbx]
    0x27f8362: mov    r15,QWORD PTR [rax+0x138]
    0x27f8369: mov    rdi,rbp
    0x27f836c: call   1e97400 <Data::TypedVariantSingle::GetVariant() const@plt>
    0x27f8371: mov    rdi,rbx
    0x27f8374: mov    esi,r14d
    0x27f8377: mov    rdx,rax
    0x27f837a: call   r15
    0x27f837d: jmp    27f83fa
    0x27f837f: mov    rax,QWORD PTR [rbp+0x0]
    0x27f8383: mov    rdi,rbp
    0x27f8386: call   QWORD PTR [rax+0x10]
    0x27f8389: cmp    eax,0x2
    0x27f838c: je     27f83ac
    0x27f838e: mov    rax,QWORD PTR [rbp+0x0]
    0x27f8392: mov    rdi,rbp
    0x27f8395: call   QWORD PTR [rax+0x10]
    0x27f8398: cmp    eax,0x3
    0x27f839b: je     27f83ac
    0x27f839d: mov    rax,QWORD PTR [rbp+0x0]
    0x27f83a1: mov    rdi,rbp
    0x27f83a4: call   QWORD PTR [rax+0x10]
    0x27f83a7: cmp    eax,0x4
    0x27f83aa: jne    27f83fa
    0x27f83ac: mov    rdi,QWORD PTR [r15+0x58]
    0x27f83b0: mov    rax,QWORD PTR [rdi]
    0x27f83b3: call   QWORD PTR [rax+0x20]
    0x27f83b6: mov    rbx,rax
    0x27f83b9: mov    rax,QWORD PTR [rbp+0x0]
    0x27f83bd: mov    rdi,rbp
    0x27f83c0: call   QWORD PTR [rax+0x10]
    0x27f83c3: mov    rsi,rsp
    0x27f83c6: mov    rdi,rbx
    0x27f83c9: mov    edx,eax
    0x27f83cb: call   1f40cc0 <Data::TypedVariantManager::CreateVariantContainer(Data::TypedVariant&, Data::VariantContainerTypes)@plt>
    0x27f83d0: mov    rdi,rsp
    0x27f83d3: call   1ee0a20 <Data::TypedVariant::operator Data::TypedVariantKeyedContainer*()@plt>
    0x27f83d8: mov    rcx,QWORD PTR [rax]
    0x27f83db: mov    rdi,rax
    0x27f83de: mov    rsi,rbp
    0x27f83e1: call   QWORD PTR [rcx+0x1d0]
    0x27f83e7: mov    rdi,QWORD PTR [r15+0x58]
    0x27f83eb: mov    rax,QWORD PTR [rdi]
    0x27f83ee: mov    rdx,rsp
    0x27f83f1: mov    esi,r14d
    0x27f83f4: call   QWORD PTR [rax+0x140]
    0x27f83fa: mov    rdi,rsp
    0x27f83fd: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x27f8402: add    rsp,0x18
    0x27f8406: pop    rbx
    0x27f8407: pop    r14
    0x27f8409: pop    r15
    0x27f840b: pop    rbp
    0x27f840c: ret
    0x27f840d: mov    rbp,rax
    0x27f8410: mov    rdi,rbx
    0x27f8413: call   1e79f60 <operator delete(void*)@plt>
    0x27f8418: mov    rdi,rbp
    0x27f841b: call   1f76d40 <_Unwind_Resume@plt>
    0x27f8420: jmp    27f8422
    0x27f8422: mov    rbp,rax
    0x27f8425: mov    rdi,rsp
    0x27f8428: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x27f842d: mov    rdi,rbp
    0x27f8430: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27f8300);
}

// XP2 pending 0x27f8440
void Instance::ClearCachedProperties(unsigned int hKey) {
    /* XP2 assembly
    0x27f8440: push   rax
    0x27f8441: mov    rdi,QWORD PTR [rdi+0x58]
    0x27f8445: test   rdi,rdi
    0x27f8448: je     27f8453
    0x27f844a: mov    rax,QWORD PTR [rdi]
    0x27f844d: call   QWORD PTR [rax+0x148]
    0x27f8453: pop    rax
    0x27f8454: ret
    */
    xp2::unimplemented(0x27f8440);
}

// XP2 pending 0x27f8460
void Instance::Update(const GameCore::Cache::Map::EventStream::PlotAppealEntryValue & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f8460: movzx  eax,WORD PTR [rsi]
    0x27f8463: mov    WORD PTR [rdi+0x4a],ax
    0x27f8467: ret
    */
    xp2::unimplemented(0x27f8460);
}

// XP2 pending 0x27f8470
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) {
    /* XP2 assembly
    0x27f8470: push   r14
    0x27f8472: push   rbx
    0x27f8473: push   rax
    0x27f8474: mov    r14,rsi
    0x27f8477: mov    rbx,rdi
    0x27f847a: movzx  eax,WORD PTR [rbx+0x28]
    0x27f847e: mov    WORD PTR [r14],ax
    0x27f8482: movzx  eax,WORD PTR [rbx+0x2a]
    0x27f8486: mov    WORD PTR [r14+0x2],ax
    0x27f848b: movzx  eax,WORD PTR [rbx+0x2c]
    0x27f848f: mov    WORD PTR [r14+0x4],ax
    0x27f8494: movzx  eax,WORD PTR [rbx+0x3c]
    0x27f8498: mov    WORD PTR [r14+0x6],ax
    0x27f849d: movzx  eax,WORD PTR [rbx+0x3e]
    0x27f84a1: mov    WORD PTR [r14+0x8],ax
    0x27f84a6: mov    eax,DWORD PTR [rbx+0x30]
    0x27f84a9: mov    DWORD PTR [r14+0xc],eax
    0x27f84ad: movzx  eax,WORD PTR [rbx+0x40]
    0x27f84b1: mov    WORD PTR [r14+0x10],ax
    0x27f84b6: movzx  eax,WORD PTR [rbx+0x42]
    0x27f84ba: mov    WORD PTR [r14+0x12],ax
    0x27f84bf: mov    rax,QWORD PTR [rbx]
    0x27f84c2: call   QWORD PTR [rax+0x20]
    0x27f84c5: mov    BYTE PTR [r14+0x14],al
    0x27f84c9: mov    rax,QWORD PTR [rbx]
    0x27f84cc: mov    rdi,rbx
    0x27f84cf: call   QWORD PTR [rax+0x28]
    0x27f84d2: mov    BYTE PTR [r14+0x15],al
    0x27f84d6: movzx  eax,WORD PTR [rbx+0x44]
    0x27f84da: mov    WORD PTR [r14+0x16],ax
    0x27f84df: mov    rax,QWORD PTR [rbx]
    0x27f84e2: mov    rdi,rbx
    0x27f84e5: call   QWORD PTR [rax+0x38]
    0x27f84e8: mov    rdi,rax
    0x27f84eb: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x27f84f0: mov    WORD PTR [r14+0x18],ax
    0x27f84f5: mov    rax,QWORD PTR [rbx]
    0x27f84f8: mov    rdi,rbx
    0x27f84fb: call   QWORD PTR [rax+0x38]
    0x27f84fe: mov    rdi,rax
    0x27f8501: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x27f8506: mov    WORD PTR [r14+0x1a],ax
    0x27f850b: mov    al,BYTE PTR [rbx+0x47]
    0x27f850e: mov    BYTE PTR [r14+0x1c],al
    0x27f8512: mov    al,BYTE PTR [rbx+0x34]
    0x27f8515: mov    BYTE PTR [r14+0x1d],al
    0x27f8519: mov    al,BYTE PTR [rbx+0x35]
    0x27f851c: mov    BYTE PTR [r14+0x1e],al
    0x27f8520: mov    al,BYTE PTR [rbx+0x36]
    0x27f8523: mov    BYTE PTR [r14+0x1f],al
    0x27f8527: mov    al,BYTE PTR [rbx+0x37]
    0x27f852a: mov    BYTE PTR [r14+0x20],al
    0x27f852e: mov    al,BYTE PTR [rbx+0x38]
    0x27f8531: mov    BYTE PTR [r14+0x21],al
    0x27f8535: movzx  eax,BYTE PTR [rbx+0x4d]
    0x27f8539: and    eax,0x1
    0x27f853c: movzx  ecx,WORD PTR [r14+0x22]
    0x27f8541: and    ecx,0xfffe
    0x27f8547: or     ecx,eax
    0x27f8549: mov    WORD PTR [r14+0x22],cx
    0x27f854e: movzx  eax,BYTE PTR [rbx+0x4d]
    0x27f8552: and    eax,0x2
    0x27f8555: and    ecx,0xfffffffd
    0x27f8558: or     ecx,eax
    0x27f855a: mov    WORD PTR [r14+0x22],cx
    0x27f855f: movzx  eax,WORD PTR [rbx+0x3a]
    0x27f8563: and    eax,0x1
    0x27f8566: and    ecx,0xfffffffb
    0x27f8569: lea    eax,[rcx+rax*4]
    0x27f856c: mov    WORD PTR [r14+0x22],ax
    0x27f8571: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f8575: shr    ecx,1
    0x27f8577: and    ecx,0x8
    0x27f857a: and    eax,0xfffffff7
    0x27f857d: or     eax,ecx
    0x27f857f: mov    WORD PTR [r14+0x22],ax
    0x27f8584: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f8588: shr    ecx,1
    0x27f858a: and    ecx,0x10
    0x27f858d: and    eax,0xffffffef
    0x27f8590: or     eax,ecx
    0x27f8592: mov    WORD PTR [r14+0x22],ax
    0x27f8597: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f859b: shr    ecx,1
    0x27f859d: and    ecx,0x20
    0x27f85a0: and    eax,0xffffffdf
    0x27f85a3: or     eax,ecx
    0x27f85a5: mov    WORD PTR [r14+0x22],ax
    0x27f85aa: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f85ae: shr    ecx,1
    0x27f85b0: and    ecx,0x40
    0x27f85b3: and    eax,0xffffffbf
    0x27f85b6: or     eax,ecx
    0x27f85b8: mov    WORD PTR [r14+0x22],ax
    0x27f85bd: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f85c1: shr    ecx,1
    0x27f85c3: and    ecx,0x80
    0x27f85c9: and    eax,0xffffff7f
    0x27f85ce: or     eax,ecx
    0x27f85d0: mov    WORD PTR [r14+0x22],ax
    0x27f85d5: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f85d9: shr    ecx,1
    0x27f85db: and    ecx,0x100
    0x27f85e1: and    eax,0xfffffeff
    0x27f85e6: or     eax,ecx
    0x27f85e8: mov    WORD PTR [r14+0x22],ax
    0x27f85ed: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f85f1: and    ecx,0x2
    0x27f85f4: shl    ecx,0x8
    0x27f85f7: and    eax,0xfffffdff
    0x27f85fc: or     eax,ecx
    0x27f85fe: mov    WORD PTR [r14+0x22],ax
    0x27f8603: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f8607: and    ecx,0x4
    0x27f860a: shl    ecx,0x8
    0x27f860d: and    eax,0xfffffbff
    0x27f8612: or     eax,ecx
    0x27f8614: mov    WORD PTR [r14+0x22],ax
    0x27f8619: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f861d: and    ecx,0x8
    0x27f8620: shl    ecx,0x8
    0x27f8623: and    eax,0xfffff7ff
    0x27f8628: or     eax,ecx
    0x27f862a: mov    WORD PTR [r14+0x22],ax
    0x27f862f: mov    cl,BYTE PTR [rbx+0x4d]
    0x27f8632: shr    cl,0x5
    0x27f8635: and    cl,0x1
    0x27f8638: movzx  ecx,cl
    0x27f863b: shl    ecx,0xc
    0x27f863e: and    eax,0xffffefff
    0x27f8643: or     eax,ecx
    0x27f8645: mov    WORD PTR [r14+0x22],ax
    0x27f864a: mov    cl,BYTE PTR [rbx+0x4d]
    0x27f864d: shr    cl,0x6
    0x27f8650: and    cl,0x1
    0x27f8653: movzx  ecx,cl
    0x27f8656: shl    ecx,0xd
    0x27f8659: and    eax,0xffffdfff
    0x27f865e: or     eax,ecx
    0x27f8660: mov    WORD PTR [r14+0x22],ax
    0x27f8665: add    rsp,0x8
    0x27f8669: pop    rbx
    0x27f866a: pop    r14
    0x27f866c: ret
    */
    xp2::unimplemented(0x27f8470);
}

// XP2 pending 0x27f8670
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x27f8670: push   rbx
    0x27f8671: mov    rbx,rsi
    0x27f8674: mov    rax,QWORD PTR [rdi]
    0x27f8677: call   QWORD PTR [rax+0x38]
    0x27f867a: movups xmm0,XMMWORD PTR [rax+0x8]
    0x27f867e: movups XMMWORD PTR [rbx],xmm0
    0x27f8681: mov    rax,QWORD PTR [rax+0x18]
    0x27f8685: mov    QWORD PTR [rbx+0x10],rax
    0x27f8689: pop    rbx
    0x27f868a: ret
    */
    xp2::unimplemented(0x27f8670);
}

// XP2 pending 0x27f8690
void Instance::Fill(GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) const {
    /* XP2 assembly
    0x27f8690: push   r14
    0x27f8692: push   rbx
    0x27f8693: push   rax
    0x27f8694: mov    r14,rsi
    0x27f8697: mov    rbx,rdi
    0x27f869a: movzx  eax,WORD PTR [rbx+0x28]
    0x27f869e: mov    WORD PTR [r14],ax
    0x27f86a2: movzx  eax,WORD PTR [rbx+0x2a]
    0x27f86a6: mov    WORD PTR [r14+0x2],ax
    0x27f86ab: movzx  eax,WORD PTR [rbx+0x2c]
    0x27f86af: mov    WORD PTR [r14+0x4],ax
    0x27f86b4: movzx  eax,WORD PTR [rbx+0x3c]
    0x27f86b8: mov    WORD PTR [r14+0x6],ax
    0x27f86bd: movzx  eax,WORD PTR [rbx+0x3e]
    0x27f86c1: mov    WORD PTR [r14+0x8],ax
    0x27f86c6: mov    eax,DWORD PTR [rbx+0x30]
    0x27f86c9: mov    DWORD PTR [r14+0xc],eax
    0x27f86cd: movzx  eax,WORD PTR [rbx+0x40]
    0x27f86d1: mov    WORD PTR [r14+0x10],ax
    0x27f86d6: movzx  eax,WORD PTR [rbx+0x42]
    0x27f86da: mov    WORD PTR [r14+0x12],ax
    0x27f86df: mov    rax,QWORD PTR [rbx]
    0x27f86e2: call   QWORD PTR [rax+0x20]
    0x27f86e5: mov    BYTE PTR [r14+0x14],al
    0x27f86e9: mov    rax,QWORD PTR [rbx]
    0x27f86ec: mov    rdi,rbx
    0x27f86ef: call   QWORD PTR [rax+0x28]
    0x27f86f2: mov    BYTE PTR [r14+0x15],al
    0x27f86f6: movzx  eax,WORD PTR [rbx+0x44]
    0x27f86fa: mov    WORD PTR [r14+0x16],ax
    0x27f86ff: mov    rax,QWORD PTR [rbx]
    0x27f8702: mov    rdi,rbx
    0x27f8705: call   QWORD PTR [rax+0x38]
    0x27f8708: mov    rdi,rax
    0x27f870b: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x27f8710: mov    WORD PTR [r14+0x18],ax
    0x27f8715: mov    rax,QWORD PTR [rbx]
    0x27f8718: mov    rdi,rbx
    0x27f871b: call   QWORD PTR [rax+0x38]
    0x27f871e: mov    rdi,rax
    0x27f8721: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x27f8726: mov    WORD PTR [r14+0x1a],ax
    0x27f872b: mov    al,BYTE PTR [rbx+0x47]
    0x27f872e: mov    BYTE PTR [r14+0x1c],al
    0x27f8732: mov    al,BYTE PTR [rbx+0x34]
    0x27f8735: mov    BYTE PTR [r14+0x1d],al
    0x27f8739: mov    al,BYTE PTR [rbx+0x35]
    0x27f873c: mov    BYTE PTR [r14+0x1e],al
    0x27f8740: mov    al,BYTE PTR [rbx+0x36]
    0x27f8743: mov    BYTE PTR [r14+0x1f],al
    0x27f8747: mov    al,BYTE PTR [rbx+0x37]
    0x27f874a: mov    BYTE PTR [r14+0x20],al
    0x27f874e: mov    al,BYTE PTR [rbx+0x38]
    0x27f8751: mov    BYTE PTR [r14+0x21],al
    0x27f8755: movzx  eax,BYTE PTR [rbx+0x4d]
    0x27f8759: and    eax,0x1
    0x27f875c: movzx  ecx,WORD PTR [r14+0x22]
    0x27f8761: and    ecx,0xfffe
    0x27f8767: or     ecx,eax
    0x27f8769: mov    WORD PTR [r14+0x22],cx
    0x27f876e: movzx  eax,BYTE PTR [rbx+0x4d]
    0x27f8772: and    eax,0x2
    0x27f8775: and    ecx,0xfffffffd
    0x27f8778: or     ecx,eax
    0x27f877a: mov    WORD PTR [r14+0x22],cx
    0x27f877f: movzx  eax,WORD PTR [rbx+0x3a]
    0x27f8783: and    eax,0x1
    0x27f8786: and    ecx,0xfffffffb
    0x27f8789: lea    eax,[rcx+rax*4]
    0x27f878c: mov    WORD PTR [r14+0x22],ax
    0x27f8791: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f8795: shr    ecx,1
    0x27f8797: and    ecx,0x8
    0x27f879a: and    eax,0xfffffff7
    0x27f879d: or     eax,ecx
    0x27f879f: mov    WORD PTR [r14+0x22],ax
    0x27f87a4: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f87a8: shr    ecx,1
    0x27f87aa: and    ecx,0x10
    0x27f87ad: and    eax,0xffffffef
    0x27f87b0: or     eax,ecx
    0x27f87b2: mov    WORD PTR [r14+0x22],ax
    0x27f87b7: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f87bb: shr    ecx,1
    0x27f87bd: and    ecx,0x20
    0x27f87c0: and    eax,0xffffffdf
    0x27f87c3: or     eax,ecx
    0x27f87c5: mov    WORD PTR [r14+0x22],ax
    0x27f87ca: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f87ce: shr    ecx,1
    0x27f87d0: and    ecx,0x40
    0x27f87d3: and    eax,0xffffffbf
    0x27f87d6: or     eax,ecx
    0x27f87d8: mov    WORD PTR [r14+0x22],ax
    0x27f87dd: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f87e1: shr    ecx,1
    0x27f87e3: and    ecx,0x80
    0x27f87e9: and    eax,0xffffff7f
    0x27f87ee: or     eax,ecx
    0x27f87f0: mov    WORD PTR [r14+0x22],ax
    0x27f87f5: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f87f9: shr    ecx,1
    0x27f87fb: and    ecx,0x100
    0x27f8801: and    eax,0xfffffeff
    0x27f8806: or     eax,ecx
    0x27f8808: mov    WORD PTR [r14+0x22],ax
    0x27f880d: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f8811: and    ecx,0x2
    0x27f8814: shl    ecx,0x8
    0x27f8817: and    eax,0xfffffdff
    0x27f881c: or     eax,ecx
    0x27f881e: mov    WORD PTR [r14+0x22],ax
    0x27f8823: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f8827: and    ecx,0x4
    0x27f882a: shl    ecx,0x8
    0x27f882d: and    eax,0xfffffbff
    0x27f8832: or     eax,ecx
    0x27f8834: mov    WORD PTR [r14+0x22],ax
    0x27f8839: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f883d: and    ecx,0x8
    0x27f8840: shl    ecx,0x8
    0x27f8843: and    eax,0xfffff7ff
    0x27f8848: or     eax,ecx
    0x27f884a: mov    WORD PTR [r14+0x22],ax
    0x27f884f: mov    cl,BYTE PTR [rbx+0x4d]
    0x27f8852: shr    cl,0x5
    0x27f8855: and    cl,0x1
    0x27f8858: movzx  ecx,cl
    0x27f885b: shl    ecx,0xc
    0x27f885e: and    eax,0xffffefff
    0x27f8863: or     eax,ecx
    0x27f8865: mov    WORD PTR [r14+0x22],ax
    0x27f886a: mov    cl,BYTE PTR [rbx+0x4d]
    0x27f886d: shr    cl,0x6
    0x27f8870: and    cl,0x1
    0x27f8873: movzx  ecx,cl
    0x27f8876: shl    ecx,0xd
    0x27f8879: and    eax,0xffffdfff
    0x27f887e: or     eax,ecx
    0x27f8880: mov    WORD PTR [r14+0x22],ax
    0x27f8885: add    rsp,0x8
    0x27f8889: pop    rbx
    0x27f888a: pop    r14
    0x27f888c: ret
    */
    xp2::unimplemented(0x27f8690);
}

// XP2 pending 0x27f8890
void Instance::Fill(GameCore::Map::Plot::Reflection::Constants1 * pkData) const {
    /* XP2 assembly
    0x27f8890: movzx  eax,WORD PTR [rdi+0x28]
    0x27f8894: mov    WORD PTR [rsi],ax
    0x27f8897: movzx  eax,WORD PTR [rdi+0x2a]
    0x27f889b: mov    WORD PTR [rsi+0x2],ax
    0x27f889f: movzx  eax,WORD PTR [rdi+0x2c]
    0x27f88a3: mov    WORD PTR [rsi+0x4],ax
    0x27f88a7: mov    eax,DWORD PTR [rdi+0x30]
    0x27f88aa: mov    DWORD PTR [rsi+0x8],eax
    0x27f88ad: mov    al,BYTE PTR [rdi+0x34]
    0x27f88b0: mov    BYTE PTR [rsi+0xc],al
    0x27f88b3: mov    al,BYTE PTR [rdi+0x35]
    0x27f88b6: mov    BYTE PTR [rsi+0xd],al
    0x27f88b9: mov    al,BYTE PTR [rdi+0x36]
    0x27f88bc: mov    BYTE PTR [rsi+0xe],al
    0x27f88bf: mov    al,BYTE PTR [rdi+0x37]
    0x27f88c2: mov    BYTE PTR [rsi+0xf],al
    0x27f88c5: mov    al,BYTE PTR [rdi+0x38]
    0x27f88c8: mov    BYTE PTR [rsi+0x10],al
    0x27f88cb: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f88cf: and    ecx,0x10
    0x27f88d2: movzx  eax,WORD PTR [rsi+0x12]
    0x27f88d6: and    eax,0xffef
    0x27f88db: or     eax,ecx
    0x27f88dd: mov    WORD PTR [rsi+0x12],ax
    0x27f88e1: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f88e5: and    ecx,0x20
    0x27f88e8: and    eax,0xffffffdf
    0x27f88eb: or     eax,ecx
    0x27f88ed: mov    WORD PTR [rsi+0x12],ax
    0x27f88f1: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f88f5: and    ecx,0x40
    0x27f88f8: and    eax,0xffffffbf
    0x27f88fb: or     eax,ecx
    0x27f88fd: mov    WORD PTR [rsi+0x12],ax
    0x27f8901: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f8905: and    ecx,0x80
    0x27f890b: and    eax,0xffffff7f
    0x27f8910: or     eax,ecx
    0x27f8912: mov    WORD PTR [rsi+0x12],ax
    0x27f8916: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f891a: and    ecx,0x100
    0x27f8920: and    eax,0xfffffeff
    0x27f8925: or     eax,ecx
    0x27f8927: mov    WORD PTR [rsi+0x12],ax
    0x27f892b: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f892f: and    ecx,0x200
    0x27f8935: and    eax,0xfffffdff
    0x27f893a: or     eax,ecx
    0x27f893c: mov    WORD PTR [rsi+0x12],ax
    0x27f8940: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f8944: and    ecx,0x1
    0x27f8947: and    eax,0xfffffffe
    0x27f894a: or     eax,ecx
    0x27f894c: mov    WORD PTR [rsi+0x12],ax
    0x27f8950: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f8954: and    ecx,0x2
    0x27f8957: and    eax,0xfffffffd
    0x27f895a: or     eax,ecx
    0x27f895c: mov    WORD PTR [rsi+0x12],ax
    0x27f8960: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f8964: and    ecx,0x4
    0x27f8967: and    eax,0xfffffffb
    0x27f896a: or     eax,ecx
    0x27f896c: mov    WORD PTR [rsi+0x12],ax
    0x27f8970: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f8974: and    ecx,0x8
    0x27f8977: and    eax,0xfffffff7
    0x27f897a: or     eax,ecx
    0x27f897c: mov    WORD PTR [rsi+0x12],ax
    0x27f8980: ret
    */
    xp2::unimplemented(0x27f8890);
}

// XP2 pending 0x27f8990
void Instance::Fill(GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x27f8990: push   rbx
    0x27f8991: mov    rbx,rsi
    0x27f8994: mov    al,BYTE PTR [rdi+0x4c]
    0x27f8997: mov    BYTE PTR [rbx+0x10],al
    0x27f899a: movzx  eax,WORD PTR [rdi+0x3c]
    0x27f899e: mov    WORD PTR [rbx],ax
    0x27f89a1: movzx  eax,WORD PTR [rdi+0x3e]
    0x27f89a5: mov    WORD PTR [rbx+0x2],ax
    0x27f89a9: movzx  eax,WORD PTR [rdi+0x40]
    0x27f89ad: mov    WORD PTR [rbx+0x4],ax
    0x27f89b1: movzx  eax,WORD PTR [rdi+0x42]
    0x27f89b5: mov    WORD PTR [rbx+0x6],ax
    0x27f89b9: movzx  eax,WORD PTR [rdi+0x44]
    0x27f89bd: mov    WORD PTR [rbx+0x8],ax
    0x27f89c1: mov    al,BYTE PTR [rdi+0x46]
    0x27f89c4: mov    BYTE PTR [rbx+0xa],al
    0x27f89c7: mov    al,BYTE PTR [rdi+0x47]
    0x27f89ca: mov    BYTE PTR [rbx+0xb],al
    0x27f89cd: mov    al,BYTE PTR [rdi+0x48]
    0x27f89d0: mov    BYTE PTR [rbx+0xc],al
    0x27f89d3: movzx  eax,WORD PTR [rdi+0x4a]
    0x27f89d7: mov    WORD PTR [rbx+0xe],ax
    0x27f89db: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f89de: and    cl,0x1
    0x27f89e1: mov    al,BYTE PTR [rbx+0x11]
    0x27f89e4: and    al,0xfe
    0x27f89e6: or     al,cl
    0x27f89e8: mov    BYTE PTR [rbx+0x11],al
    0x27f89eb: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f89ee: and    cl,0x2
    0x27f89f1: and    al,0xfd
    0x27f89f3: or     al,cl
    0x27f89f5: mov    BYTE PTR [rbx+0x11],al
    0x27f89f8: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f89fb: and    cl,0x4
    0x27f89fe: and    al,0xfb
    0x27f8a00: or     al,cl
    0x27f8a02: mov    BYTE PTR [rbx+0x11],al
    0x27f8a05: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f8a08: and    cl,0x8
    0x27f8a0b: and    al,0xf7
    0x27f8a0d: or     al,cl
    0x27f8a0f: mov    BYTE PTR [rbx+0x11],al
    0x27f8a12: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f8a15: and    cl,0x20
    0x27f8a18: and    al,0xdf
    0x27f8a1a: or     al,cl
    0x27f8a1c: mov    BYTE PTR [rbx+0x11],al
    0x27f8a1f: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f8a22: and    cl,0x40
    0x27f8a25: and    al,0xbf
    0x27f8a27: or     al,cl
    0x27f8a29: mov    BYTE PTR [rbx+0x11],al
    0x27f8a2c: mov    rax,QWORD PTR [rdi]
    0x27f8a2f: call   QWORD PTR [rax+0x30]
    0x27f8a32: mov    WORD PTR [rbx+0xe],ax
    0x27f8a36: pop    rbx
    0x27f8a37: ret
    */
    xp2::unimplemented(0x27f8990);
}

// XP2 pending 0x27f8a40
void Instance::Fill(GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x27f8a40: push   rbx
    0x27f8a41: mov    rbx,rsi
    0x27f8a44: mov    rax,QWORD PTR [rdi]
    0x27f8a47: call   QWORD PTR [rax+0x38]
    0x27f8a4a: movups xmm0,XMMWORD PTR [rax+0x8]
    0x27f8a4e: movups XMMWORD PTR [rbx],xmm0
    0x27f8a51: mov    rax,QWORD PTR [rax+0x18]
    0x27f8a55: mov    QWORD PTR [rbx+0x10],rax
    0x27f8a59: pop    rbx
    0x27f8a5a: ret
    */
    xp2::unimplemented(0x27f8a40);
}

// XP2 pending 0x27f8a60
void Instance::Fill(GameCore::Map::Plot::Reflection::CacheVariants1 * pkData) const {
    /* XP2 assembly
    0x27f8a60: push   rbp
    0x27f8a61: push   r15
    0x27f8a63: push   r14
    0x27f8a65: push   r12
    0x27f8a67: push   rbx
    0x27f8a68: sub    rsp,0x10
    0x27f8a6c: mov    r14,rsi
    0x27f8a6f: mov    rbx,rdi
    0x27f8a72: mov    rax,QWORD PTR [rbx]
    0x27f8a75: call   QWORD PTR [rax+0x20]
    0x27f8a78: mov    BYTE PTR [r14+0x2],al
    0x27f8a7c: mov    rdi,rbx
    0x27f8a7f: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x27f8a84: test   rax,rax
    0x27f8a87: je     27f8abe
    0x27f8a89: mov    rdi,rbx
    0x27f8a8c: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x27f8a91: mov    r15,rax
    0x27f8a94: lea    r12,[rsp+0x8]
    0x27f8a99: mov    rdi,r12
    0x27f8a9c: mov    rsi,rbx
    0x27f8a9f: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x27f8aa4: mov    rdi,r15
    0x27f8aa7: mov    rsi,r12
    0x27f8aaa: call   1e1bf50 <GameCore::Map::Region::Instance::IsChokepoint(GameCore::PlotCoord const&) const@plt>
    0x27f8aaf: add    al,al
    0x27f8ab1: mov    cl,BYTE PTR [r14]
    0x27f8ab4: and    cl,0xfd
    0x27f8ab7: or     cl,al
    0x27f8ab9: mov    BYTE PTR [r14],cl
    0x27f8abc: jmp    27f8ac2
    0x27f8abe: and    BYTE PTR [r14],0xfd
    0x27f8ac2: mov    rdi,rbx
    0x27f8ac5: call   1e2a0c0 <GameCore::Cache::Map::Plot::Instance::GetWorkerCount() const@plt>
    0x27f8aca: mov    BYTE PTR [r14+0x1],al
    0x27f8ace: mov    rax,QWORD PTR [rbx]
    0x27f8ad1: mov    rdi,rbx
    0x27f8ad4: call   QWORD PTR [rax+0x28]
    0x27f8ad7: mov    BYTE PTR [r14+0x3],al
    0x27f8adb: mov    rdi,rbx
    0x27f8ade: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x27f8ae3: mov    ebp,eax
    0x27f8ae5: mov    rdi,rbx
    0x27f8ae8: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x27f8aed: mov    edi,0xffffffff
    0x27f8af2: mov    esi,ebp
    0x27f8af4: mov    edx,eax
    0x27f8af6: call   1f95830 <GameCore::City::Placement::IsValidFoundLocation(GameCore::PlayerTypes, int, int)@plt>
    0x27f8afb: cmp    eax,0x1
    0x27f8afe: sete   al
    0x27f8b01: mov    cl,BYTE PTR [r14]
    0x27f8b04: and    cl,0xfe
    0x27f8b07: or     cl,al
    0x27f8b09: mov    BYTE PTR [r14],cl
    0x27f8b0c: mov    rdi,rbx
    0x27f8b0f: call   1f19870 <GameCore::Cache::Map::Plot::Instance::IsForcedWorkedState() const@plt>
    0x27f8b14: mov    cl,BYTE PTR [r14]
    0x27f8b17: shl    al,0x2
    0x27f8b1a: and    cl,0xfb
    0x27f8b1d: or     cl,al
    0x27f8b1f: mov    BYTE PTR [r14],cl
    0x27f8b22: add    rsp,0x10
    0x27f8b26: pop    rbx
    0x27f8b27: pop    r12
    0x27f8b29: pop    r14
    0x27f8b2b: pop    r15
    0x27f8b2d: pop    rbp
    0x27f8b2e: ret
    */
    xp2::unimplemented(0x27f8a60);
}

// XP2 pending 0x27f8b30
const GameCore::Cache::Map::Plot::CityAttributes & Instance::GetCityAttributes() const {
    /* XP2 assembly
    0x27f8b30: push   rax
    0x27f8b31: movzx  edi,WORD PTR [rdi+0x4e]
    0x27f8b35: call   1f957a0 <GameCore::Cache::Map::CityPlots::GetAttributes(unsigned int)@plt>
    0x27f8b3a: pop    rcx
    0x27f8b3b: ret
    */
    xp2::unimplemented(0x27f8b30);
}

// XP2 pending 0x27f8b40
GameCore::Cache::Map::Plot::CityAttributes & Instance::EditCityAttributes() {
    /* XP2 assembly
    0x27f8b40: push   rbx
    0x27f8b41: mov    rbx,rdi
    0x27f8b44: cmp    WORD PTR [rbx+0x4e],0x0
    0x27f8b49: jne    27f8b54
    0x27f8b4b: call   1f5a7f0 <GameCore::Cache::Map::CityPlots::AllocateAttributes()@plt>
    0x27f8b50: mov    WORD PTR [rbx+0x4e],ax
    0x27f8b54: movzx  edi,WORD PTR [rbx+0x4e]
    0x27f8b58: call   1ed21d0 <GameCore::Cache::Map::CityPlots::EditAttributes(unsigned int)@plt>
    0x27f8b5d: pop    rbx
    0x27f8b5e: ret
    */
    xp2::unimplemented(0x27f8b40);
}

// XP2 pending 0x27f8b60
void Instance::ClearCityAttributes() {
    /* XP2 assembly
    0x27f8b60: push   rbx
    0x27f8b61: mov    rbx,rdi
    0x27f8b64: movzx  edi,WORD PTR [rbx+0x4e]
    0x27f8b68: call   1e5bb70 <GameCore::Cache::Map::CityPlots::DeallocateAttributes(unsigned int)@plt>
    0x27f8b6d: mov    WORD PTR [rbx+0x4e],0x0
    0x27f8b73: pop    rbx
    0x27f8b74: ret
    */
    xp2::unimplemented(0x27f8b60);
}

// XP2 pending 0x27f8b80
void Instance::InitializeCityAttributes() {
    /* XP2 assembly
    0x27f8b80: mov    WORD PTR [rdi+0x4e],0x0
    0x27f8b86: ret
    */
    xp2::unimplemented(0x27f8b80);
}

// XP2 pending 0x27f8b90
const xp2::Type<"GameCore::Map::Plot::Instance::PropertyMap"> & Instance::GetDynamicProperties() const {
    /* XP2 assembly
    0x27f8b90: push   r15
    0x27f8b92: push   r14
    0x27f8b94: push   rbx
    0x27f8b95: mov    r14,rdi
    0x27f8b98: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x27f8b9d: mov    rbx,rax
    0x27f8ba0: mov    rax,QWORD PTR [rbx]
    0x27f8ba3: mov    r15,QWORD PTR [rax+0x48]
    0x27f8ba7: mov    rdi,r14
    0x27f8baa: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x27f8baf: mov    rdi,rbx
    0x27f8bb2: mov    esi,eax
    0x27f8bb4: call   r15
    0x27f8bb7: mov    rcx,QWORD PTR [rax]
    0x27f8bba: mov    rdi,rax
    0x27f8bbd: call   QWORD PTR [rcx+0x50]
    0x27f8bc0: pop    rbx
    0x27f8bc1: pop    r14
    0x27f8bc3: pop    r15
    0x27f8bc5: ret
    */
    xp2::unimplemented(0x27f8b90);
}

// XP2 pending 0x27f8bd0
const GameCore::Map::IInstance & Instance::GetMap() const {
    /* XP2 assembly
    0x27f8bd0: push   rax
    0x27f8bd1: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x27f8bd6: pop    rcx
    0x27f8bd7: ret
    */
    xp2::unimplemented(0x27f8bd0);
}

// XP2 pending 0x27f8be0
GameCore::Map::IInstance & Instance::EditMap() {
    /* XP2 assembly
    0x27f8be0: push   rax
    0x27f8be1: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x27f8be6: pop    rcx
    0x27f8be7: ret
    */
    xp2::unimplemented(0x27f8be0);
}

// XP2 pending 0x27f8bf0
const xp2::Type<"GameCore::Map::Plot::Instance::PropertyMap"> & Instance::GetCachedProperties() const {
    /* XP2 assembly
    0x27f8bf0: mov    rcx,QWORD PTR [rdi+0x58]
    0x27f8bf4: test   rcx,rcx
    0x27f8bf7: lea    rax,[rip+0x140ab72]        # 3c03770 <GameCore::Cache::Map::Plot::ms_kEmptyProperties>
    0x27f8bfe: cmovne rax,rcx
    0x27f8c02: ret
    */
    xp2::unimplemented(0x27f8bf0);
}

// XP2 pending 0x27f8c10
const xp2::Type<"GameCore::Map::Plot::Instance::PropertyMap"> & Instance::GetCachedProperties(unsigned int hKey) const {
    /* XP2 assembly
    0x27f8c10: push   rax
    0x27f8c11: mov    rdi,QWORD PTR [rdi+0x58]
    0x27f8c15: test   rdi,rdi
    0x27f8c18: je     27f8c34
    0x27f8c1a: mov    rax,QWORD PTR [rdi]
    0x27f8c1d: call   QWORD PTR [rax+0x68]
    0x27f8c20: test   rax,rax
    0x27f8c23: je     27f8c34
    0x27f8c25: mov    rdi,rax
    0x27f8c28: call   1ee0a20 <Data::TypedVariant::operator Data::TypedVariantKeyedContainer*()@plt>
    0x27f8c2d: test   rax,rax
    0x27f8c30: je     27f8c34
    0x27f8c32: pop    rcx
    0x27f8c33: ret
    0x27f8c34: lea    rax,[rip+0x140ab35]        # 3c03770 <GameCore::Cache::Map::Plot::ms_kEmptyProperties>
    0x27f8c3b: pop    rcx
    0x27f8c3c: ret
    */
    xp2::unimplemented(0x27f8c10);
}

// XP2 pending 0x27f8c60
int Instance::GetWorkerCount() const {
    /* XP2 assembly
    0x27f8c60: movsx  eax,BYTE PTR [rdi+0x51]
    0x27f8c64: ret
    */
    xp2::unimplemented(0x27f8c60);
}

// XP2 pending 0x27f8c70
bool Instance::IsForcedWorkedState() const {
    /* XP2 assembly
    0x27f8c70: mov    al,BYTE PTR [rdi+0x50]
    0x27f8c73: and    al,0x4
    0x27f8c75: shr    al,0x2
    0x27f8c78: ret
    */
    xp2::unimplemented(0x27f8c70);
}

// XP2 pending 0x27f8c90
int Instance::GetMovementCost() const {
    /* XP2 assembly
    0x27f8c90: movsx  eax,BYTE PTR [rdi+0x52]
    0x27f8c94: ret
    */
    xp2::unimplemented(0x27f8c90);
}

// XP2 pending 0x27f8ca0
int Instance::GetDefenseModifier() const {
    /* XP2 assembly
    0x27f8ca0: movsx  eax,BYTE PTR [rdi+0x53]
    0x27f8ca4: ret
    */
    xp2::unimplemented(0x27f8ca0);
}

// XP2 pending 0x27f8cb0
int Instance::GetAppeal() const {
    /* XP2 assembly
    0x27f8cb0: movsx  eax,WORD PTR [rdi+0x4a]
    0x27f8cb4: ret
    */
    xp2::unimplemented(0x27f8cb0);
}

// XP2 pending 0x2cc9c40
bool Instance::IsChokepoint() const {
    /* XP2 assembly
    0x2cc9c40: mov    al,BYTE PTR [rdi+0x50]
    0x2cc9c43: and    al,0x2
    0x2cc9c45: shr    al,1
    0x2cc9c47: ret
    */
    xp2::unimplemented(0x2cc9c40);
}

} // namespace xp2::GameCore::Cache::Map::Plot
