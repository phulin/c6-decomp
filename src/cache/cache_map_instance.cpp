
#if 0 // XP2 scaffold
// GameCore::Cache::Map::Instance
// XP2 pending 0x27c2f00
GameCore::Cache::Map::Instance::Instance(GameCore::Cache::Game::Instance * pkParent) {
    /* XP2 assembly
    0x27c2f00: push   rbp
    0x27c2f01: push   r15
    0x27c2f03: push   r14
    0x27c2f05: push   r13
    0x27c2f07: push   r12
    0x27c2f09: push   rbx
    0x27c2f0a: push   rax
    0x27c2f0b: mov    rbx,rdi
    0x27c2f0e: call   1ead900 <GameCore::Map::IInstance::IInstance(GameCore::Game::IInstance*)@plt>
    0x27c2f13: mov    rax,QWORD PTR [rip+0x13569fe]        # 3b19918 <vtable for GameCore::Cache::Map::Instance+0x61c48>
    0x27c2f1a: add    rax,0x10
    0x27c2f1e: mov    QWORD PTR [rbx],rax
    0x27c2f21: lea    r14,[rbx+0x70]
    0x27c2f25: mov    rdi,r14
    0x27c2f28: call   1e5d1a0 <GameCore::Map::Reflection::Resources1::Resources1()@plt>
    0x27c2f2d: xorps  xmm0,xmm0
    0x27c2f30: movups XMMWORD PTR [rbx+0x140],xmm0
    0x27c2f37: movups XMMWORD PTR [rbx+0x130],xmm0
    0x27c2f3e: movups XMMWORD PTR [rbx+0x120],xmm0
    0x27c2f45: movups XMMWORD PTR [rbx+0x110],xmm0
    0x27c2f4c: movups XMMWORD PTR [rbx+0x100],xmm0
    0x27c2f53: movups XMMWORD PTR [rbx+0xf0],xmm0
    0x27c2f5a: movups XMMWORD PTR [rbx+0xe0],xmm0
    0x27c2f61: movups XMMWORD PTR [rbx+0xd0],xmm0
    0x27c2f68: movups XMMWORD PTR [rbx+0xc0],xmm0
    0x27c2f6f: lea    r15,[rbx+0xb0]
    0x27c2f76: movups XMMWORD PTR [rbx+0xb0],xmm0
    0x27c2f7d: mov    QWORD PTR [rbx+0x150],0x0
    0x27c2f88: mov    rdi,r15
    0x27c2f8b: call   1f1cc90 <GameCore::Cache::Map::UnitContainer::UnitContainer()@plt>
    0x27c2f90: lea    r13,[rbx+0x158]
    0x27c2f97: mov    rdi,r13
    0x27c2f9a: mov    rsi,rbx
    0x27c2f9d: call   1ed9a60 <GameCore::Cache::Map::CityContainer::CityContainer(GameCore::Map::IInstance*)@plt>
    0x27c2fa2: mov    DWORD PTR [rbx+0x168],0x0
    0x27c2fac: mov    QWORD PTR [rbx+0x170],0x0
    0x27c2fb7: lea    rbp,[rbx+0x178]
    0x27c2fbe: mov    rdi,rbp
    0x27c2fc1: call   1f33470 <GameCore::Cache::Map::Player::Visibility::Manager::Manager()@plt>
    0x27c2fc6: lea    rdi,[rbx+0x1c8]
    0x27c2fcd: mov    rsi,rbx
    0x27c2fd0: call   1f3d320 <GameCore::Cache::Map::CityPlots::CityPlots(GameCore::Cache::Map::Instance*)@plt>
    0x27c2fd5: add    rsp,0x8
    0x27c2fd9: pop    rbx
    0x27c2fda: pop    r12
    0x27c2fdc: pop    r13
    0x27c2fde: pop    r14
    0x27c2fe0: pop    r15
    0x27c2fe2: pop    rbp
    0x27c2fe3: ret
    0x27c2fe4: mov    r12,rax
    0x27c2fe7: mov    rdi,rbp
    0x27c2fea: call   1e578c0 <GameCore::Cache::Map::Player::Visibility::Manager::~Manager()@plt>
    0x27c2fef: jmp    27c2ff4
    0x27c2ff1: mov    r12,rax
    0x27c2ff4: mov    rdi,r13
    0x27c2ff7: call   1f4e670 <GameCore::Map::CityContainer::~CityContainer()@plt>
    0x27c2ffc: jmp    27c3001
    0x27c2ffe: mov    r12,rax
    0x27c3001: mov    rdi,r15
    0x27c3004: call   1f419e0 <GameCore::Map::UnitContainer::~UnitContainer()@plt>
    0x27c3009: jmp    27c300e
    0x27c300b: mov    r12,rax
    0x27c300e: mov    rdi,r14
    0x27c3011: call   1e39790 <GameCore::Map::Reflection::Resources1::~Resources1()@plt>
    0x27c3016: jmp    27c301b
    0x27c3018: mov    r12,rax
    0x27c301b: mov    rdi,rbx
    0x27c301e: call   1f57190 <GameCore::Map::IInstance::~IInstance()@plt>
    0x27c3023: mov    rdi,r12
    0x27c3026: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27c2f00";
}
// XP2 pending 0x27c3030
GameCore::Cache::Map::Instance::~Instance() {
    /* XP2 assembly
    0x27c3030: push   r15
    0x27c3032: push   r14
    0x27c3034: push   r12
    0x27c3036: push   rbx
    0x27c3037: push   rax
    0x27c3038: mov    r15,rdi
    0x27c303b: mov    rax,QWORD PTR [rip+0x13568d6]        # 3b19918 <vtable for GameCore::Cache::Map::Instance+0x61c48>
    0x27c3042: add    rax,0x10
    0x27c3046: mov    QWORD PTR [r15],rax
    0x27c3049: mov    rax,QWORD PTR [r15+0x170]
    0x27c3050: test   rax,rax
    0x27c3053: je     27c309a
    0x27c3055: lea    r14,[rax-0x8]
    0x27c3059: mov    rcx,QWORD PTR [rax-0x8]
    0x27c305d: test   rcx,rcx
    0x27c3060: je     27c3092
    0x27c3062: imul   r12,rcx,0xffffffffffffffa0
    0x27c3066: lea    rcx,[rcx+rcx*2]
    0x27c306a: shl    rcx,0x5
    0x27c306e: lea    rbx,[rax+rcx*1]
    0x27c3072: add    rbx,0xffffffffffffffa0
    0x27c3076: cs nop WORD PTR [rax+rax*1+0x0]
    0x27c3080: mov    rdi,rbx
    0x27c3083: call   1e90dc0 <GameCore::Cache::Map::Plot::Instance::~Instance()@plt>
    0x27c3088: add    rbx,0xffffffffffffffa0
    0x27c308c: add    r12,0x60
    0x27c3090: jne    27c3080
    0x27c3092: mov    rdi,r14
    0x27c3095: call   1ed8620 <operator delete[](void*)@plt>
    0x27c309a: mov    QWORD PTR [r15+0x170],0x0
    0x27c30a5: lea    rdi,[r15+0x1c8]
    0x27c30ac: call   1f664c0 <GameCore::Cache::Map::CityPlots::~CityPlots()@plt>
    0x27c30b1: lea    rdi,[r15+0x178]
    0x27c30b8: call   1e578c0 <GameCore::Cache::Map::Player::Visibility::Manager::~Manager()@plt>
    0x27c30bd: lea    rdi,[r15+0x158]
    0x27c30c4: call   1f4e670 <GameCore::Map::CityContainer::~CityContainer()@plt>
    0x27c30c9: lea    rdi,[r15+0xb0]
    0x27c30d0: call   1f419e0 <GameCore::Map::UnitContainer::~UnitContainer()@plt>
    0x27c30d5: lea    rdi,[r15+0x70]
    0x27c30d9: call   1e39790 <GameCore::Map::Reflection::Resources1::~Resources1()@plt>
    0x27c30de: mov    rdi,r15
    0x27c30e1: add    rsp,0x8
    0x27c30e5: pop    rbx
    0x27c30e6: pop    r12
    0x27c30e8: pop    r14
    0x27c30ea: pop    r15
    0x27c30ec: jmp    1f57190 <GameCore::Map::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x27c3030";
}
// XP2 pending 0x27c3100
GameCore::Cache::Map::Instance::~Instance() {
    /* XP2 assembly
    0x27c3100: push   rbx
    0x27c3101: mov    rbx,rdi
    0x27c3104: call   1f56960 <GameCore::Cache::Map::Instance::~Instance()@plt>
    0x27c3109: mov    rdi,rbx
    0x27c310c: pop    rbx
    0x27c310d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27c3100";
}
// XP2 pending 0x27c2ee0
bool GameCore::Cache::Map::Instance::IsKindOf(uint uiType) const {
    /* XP2 assembly
    0x27c2ee0: cmp    esi,0x49ec56a8
    0x27c2ee6: sete   al
    0x27c2ee9: ret
    */
    throw "TODO: reconstruct 0x27c2ee0";
}
// XP2 pending 0x27c2ef0
bool GameCore::Cache::Map::Instance::IsFinalKindOf(uint uiType) const {
    /* XP2 assembly
    0x27c2ef0: cmp    esi,0x49ec56a8
    0x27c2ef6: sete   al
    0x27c2ef9: ret
    */
    throw "TODO: reconstruct 0x27c2ef0";
}
// XP2 pending 0x27c4240
const GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::GetPlot(int iIndex) const {
    /* XP2 assembly
    0x27c4240: push   rbp
    0x27c4241: push   rbx
    0x27c4242: push   rax
    0x27c4243: mov    ebp,esi
    0x27c4245: mov    rbx,rdi
    0x27c4248: xor    eax,eax
    0x27c424a: test   ebp,ebp
    0x27c424c: js     27c427c
    0x27c424e: mov    rcx,QWORD PTR [rbx+0x170]
    0x27c4255: test   rcx,rcx
    0x27c4258: je     27c427c
    0x27c425a: mov    rdi,rbx
    0x27c425d: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x27c4262: cmp    eax,ebp
    0x27c4264: jle    27c427a
    0x27c4266: movsxd rax,ebp
    0x27c4269: lea    rax,[rax+rax*2]
    0x27c426d: shl    rax,0x5
    0x27c4271: add    rax,QWORD PTR [rbx+0x170]
    0x27c4278: jmp    27c427c
    0x27c427a: xor    eax,eax
    0x27c427c: add    rsp,0x8
    0x27c4280: pop    rbx
    0x27c4281: pop    rbp
    0x27c4282: ret
    */
    throw "TODO: reconstruct 0x27c4240";
}
// XP2 pending 0x27c42b0
const GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::GetPlotUnchecked(int iIndex) const {
    /* XP2 assembly
    0x27c42b0: mov    rcx,QWORD PTR [rdi+0x170]
    0x27c42b7: movsxd rax,esi
    0x27c42ba: lea    rax,[rax+rax*2]
    0x27c42be: shl    rax,0x5
    0x27c42c2: add    rax,rcx
    0x27c42c5: test   rcx,rcx
    0x27c42c8: cmove  rax,rcx
    0x27c42cc: ret
    */
    throw "TODO: reconstruct 0x27c42b0";
}
// XP2 pending 0x27c3d20
const GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::GetPlot(int iX, int iY) const {
    /* XP2 assembly
    0x27c3d20: push   rbp
    0x27c3d21: push   r15
    0x27c3d23: push   r14
    0x27c3d25: push   rbx
    0x27c3d26: push   rax
    0x27c3d27: mov    r15d,edx
    0x27c3d2a: mov    ebp,esi
    0x27c3d2c: mov    rbx,rdi
    0x27c3d2f: xor    eax,eax
    0x27c3d31: cmp    ebp,0xffffd8f1
    0x27c3d37: je     27c3dc0
    0x27c3d3d: cmp    r15d,0xffffd8f1
    0x27c3d44: je     27c3dc0
    0x27c3d46: mov    rdi,rbx
    0x27c3d49: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x27c3d4e: mov    r14d,eax
    0x27c3d51: mov    rdi,rbx
    0x27c3d54: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x27c3d59: movzx  edx,al
    0x27c3d5c: mov    edi,ebp
    0x27c3d5e: mov    esi,r14d
    0x27c3d61: call   1eb8410 <GameCore::Cache::Map::CoordRange(int, int, bool)@plt>
    0x27c3d66: mov    r14d,eax
    0x27c3d69: mov    rdi,rbx
    0x27c3d6c: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x27c3d71: mov    ebp,eax
    0x27c3d73: mov    rdi,rbx
    0x27c3d76: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x27c3d7b: movzx  edx,al
    0x27c3d7e: mov    edi,r15d
    0x27c3d81: mov    esi,ebp
    0x27c3d83: call   1eb8410 <GameCore::Cache::Map::CoordRange(int, int, bool)@plt>
    0x27c3d88: mov    ebp,eax
    0x27c3d8a: mov    rdi,rbx
    0x27c3d8d: mov    esi,r14d
    0x27c3d90: mov    edx,ebp
    0x27c3d92: call   1f69aa0 <GameCore::Map::IInstance::IsPlot(int, int) const@plt>
    0x27c3d97: test   al,al
    0x27c3d99: je     27c3dbe
    0x27c3d9b: mov    r15,QWORD PTR [rbx+0x170]
    0x27c3da2: mov    rdi,rbx
    0x27c3da5: mov    esi,r14d
    0x27c3da8: mov    edx,ebp
    0x27c3daa: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x27c3daf: cdqe
    0x27c3db1: lea    rax,[rax+rax*2]
    0x27c3db5: shl    rax,0x5
    0x27c3db9: add    rax,r15
    0x27c3dbc: jmp    27c3dc0
    0x27c3dbe: xor    eax,eax
    0x27c3dc0: add    rsp,0x8
    0x27c3dc4: pop    rbx
    0x27c3dc5: pop    r14
    0x27c3dc7: pop    r15
    0x27c3dc9: pop    rbp
    0x27c3dca: ret
    */
    throw "TODO: reconstruct 0x27c3d20";
}
// XP2 pending 0x27c3e80
const GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::GetPlot(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x27c3e80: push   rbp
    0x27c3e81: push   r15
    0x27c3e83: push   r14
    0x27c3e85: push   rbx
    0x27c3e86: push   rax
    0x27c3e87: mov    rbp,rsi
    0x27c3e8a: mov    r15,rdi
    0x27c3e8d: mov    ebx,DWORD PTR [rbp+0x0]
    0x27c3e90: cmp    ebx,0xffffd8f1
    0x27c3e96: je     27c3f1f
    0x27c3e9c: cmp    DWORD PTR [rbp+0x4],0xffffd8f1
    0x27c3ea3: je     27c3f1f
    0x27c3ea5: mov    rdi,r15
    0x27c3ea8: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x27c3ead: mov    r14d,eax
    0x27c3eb0: mov    rdi,r15
    0x27c3eb3: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x27c3eb8: movzx  edx,al
    0x27c3ebb: mov    edi,ebx
    0x27c3ebd: mov    esi,r14d
    0x27c3ec0: call   1eb8410 <GameCore::Cache::Map::CoordRange(int, int, bool)@plt>
    0x27c3ec5: mov    r14d,eax
    0x27c3ec8: mov    ebx,DWORD PTR [rbp+0x4]
    0x27c3ecb: mov    rdi,r15
    0x27c3ece: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x27c3ed3: mov    ebp,eax
    0x27c3ed5: mov    rdi,r15
    0x27c3ed8: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x27c3edd: movzx  edx,al
    0x27c3ee0: mov    edi,ebx
    0x27c3ee2: mov    esi,ebp
    0x27c3ee4: call   1eb8410 <GameCore::Cache::Map::CoordRange(int, int, bool)@plt>
    0x27c3ee9: mov    ebx,eax
    0x27c3eeb: mov    rdi,r15
    0x27c3eee: mov    esi,r14d
    0x27c3ef1: mov    edx,ebx
    0x27c3ef3: call   1f69aa0 <GameCore::Map::IInstance::IsPlot(int, int) const@plt>
    0x27c3ef8: test   al,al
    0x27c3efa: je     27c3f1f
    0x27c3efc: mov    rbp,QWORD PTR [r15+0x170]
    0x27c3f03: mov    rdi,r15
    0x27c3f06: mov    esi,r14d
    0x27c3f09: mov    edx,ebx
    0x27c3f0b: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x27c3f10: cdqe
    0x27c3f12: lea    rax,[rax+rax*2]
    0x27c3f16: shl    rax,0x5
    0x27c3f1a: add    rax,rbp
    0x27c3f1d: jmp    27c3f21
    0x27c3f1f: xor    eax,eax
    0x27c3f21: add    rsp,0x8
    0x27c3f25: pop    rbx
    0x27c3f26: pop    r14
    0x27c3f28: pop    r15
    0x27c3f2a: pop    rbp
    0x27c3f2b: ret
    */
    throw "TODO: reconstruct 0x27c3e80";
}
// XP2 pending 0x27c3f60
const GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::GetPlotCheckInvalid(int iX, int iY) const {
    /* XP2 assembly
    0x27c3f60: xor    eax,eax
    0x27c3f62: cmp    esi,0xffffd8f1
    0x27c3f68: je     27c3f8d
    0x27c3f6a: cmp    edx,0xffffd8f1
    0x27c3f70: je     27c3f8d
    0x27c3f72: push   rbx
    0x27c3f73: mov    rbx,QWORD PTR [rdi+0x170]
    0x27c3f7a: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x27c3f7f: cdqe
    0x27c3f81: lea    rax,[rax+rax*2]
    0x27c3f85: shl    rax,0x5
    0x27c3f89: add    rax,rbx
    0x27c3f8c: pop    rbx
    0x27c3f8d: ret
    */
    throw "TODO: reconstruct 0x27c3f60";
}
// XP2 pending 0x27c3fd0
const GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::GetPlotCheckInvalid(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x27c3fd0: mov    rax,rsi
    0x27c3fd3: mov    esi,DWORD PTR [rax]
    0x27c3fd5: cmp    esi,0xffffd8f1
    0x27c3fdb: jne    27c3fe0
    0x27c3fdd: xor    eax,eax
    0x27c3fdf: ret
    0x27c3fe0: mov    edx,DWORD PTR [rax+0x4]
    0x27c3fe3: cmp    edx,0xffffd8f1
    0x27c3fe9: jne    27c3fee
    0x27c3feb: xor    eax,eax
    0x27c3fed: ret
    0x27c3fee: push   rbx
    0x27c3fef: mov    rbx,QWORD PTR [rdi+0x170]
    0x27c3ff6: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x27c3ffb: cdqe
    0x27c3ffd: lea    rax,[rax+rax*2]
    0x27c4001: shl    rax,0x5
    0x27c4005: add    rax,rbx
    0x27c4008: pop    rbx
    0x27c4009: ret
    */
    throw "TODO: reconstruct 0x27c3fd0";
}
// XP2 pending 0x27c4030
const GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::GetPlotUnchecked(int iX, int iY) const {
    /* XP2 assembly
    0x27c4030: push   rbx
    0x27c4031: mov    rbx,QWORD PTR [rdi+0x170]
    0x27c4038: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x27c403d: cdqe
    0x27c403f: lea    rax,[rax+rax*2]
    0x27c4043: shl    rax,0x5
    0x27c4047: add    rax,rbx
    0x27c404a: pop    rbx
    0x27c404b: ret
    */
    throw "TODO: reconstruct 0x27c4030";
}
// XP2 pending 0x27c4080
const GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::GetPlotUnchecked(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x27c4080: push   rbx
    0x27c4081: mov    rbx,QWORD PTR [rdi+0x170]
    0x27c4088: mov    eax,DWORD PTR [rsi]
    0x27c408a: mov    edx,DWORD PTR [rsi+0x4]
    0x27c408d: mov    esi,eax
    0x27c408f: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x27c4094: cdqe
    0x27c4096: lea    rax,[rax+rax*2]
    0x27c409a: shl    rax,0x5
    0x27c409e: add    rax,rbx
    0x27c40a1: pop    rbx
    0x27c40a2: ret
    */
    throw "TODO: reconstruct 0x27c4080";
}
// XP2 pending 0x27c4310
int GameCore::Cache::Map::Instance::GetLandPlotCount() const {
    /* XP2 assembly
    0x27c4310: mov    eax,DWORD PTR [rdi+0x60]
    0x27c4313: ret
    */
    throw "TODO: reconstruct 0x27c4310";
}
// XP2 pending 0x27c4320
int GameCore::Cache::Map::Instance::GetOwnedPlotCount() const {
    /* XP2 assembly
    0x27c4320: mov    eax,DWORD PTR [rdi+0x64]
    0x27c4323: ret
    */
    throw "TODO: reconstruct 0x27c4320";
}
// XP2 pending 0x27c3ab0
int GameCore::Cache::Map::Instance::GetResourceCount(GameCore::ResourceTypes eIndex) const {
    /* XP2 assembly
    0x27c3ab0: push   rax
    0x27c3ab1: add    rdi,0x70
    0x27c3ab5: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x27c3aba: mov    eax,DWORD PTR [rax]
    0x27c3abc: pop    rcx
    0x27c3abd: ret
    */
    throw "TODO: reconstruct 0x27c3ab0";
}
// XP2 pending 0x27c3ac0
int GameCore::Cache::Map::Instance::GetLandResourceCount(GameCore::ResourceTypes eIndex) const {
    /* XP2 assembly
    0x27c3ac0: push   rax
    0x27c3ac1: add    rdi,0x90
    0x27c3ac8: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x27c3acd: mov    eax,DWORD PTR [rax]
    0x27c3acf: pop    rcx
    0x27c3ad0: ret
    */
    throw "TODO: reconstruct 0x27c3ac0";
}
// XP2 pending 0x27c4330
int GameCore::Cache::Map::Instance::GetNaturalWonderCount() const {
    /* XP2 assembly
    0x27c4330: mov    eax,DWORD PTR [rdi+0x68]
    0x27c4333: ret
    */
    throw "TODO: reconstruct 0x27c4330";
}
// XP2 pending 0x27c3ae0
int GameCore::Cache::Map::Instance::GetFeatureCount(GameCore::FeatureTypes eFeature) const {
    /* XP2 assembly
    0x27c3ae0: push   rbx
    0x27c3ae1: mov    ebx,esi
    0x27c3ae3: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x27c3ae8: mov    rcx,QWORD PTR [rax]
    0x27c3aeb: mov    rcx,QWORD PTR [rcx+0x140]
    0x27c3af2: mov    rdi,rax
    0x27c3af5: mov    esi,ebx
    0x27c3af7: pop    rbx
    0x27c3af8: jmp    rcx
    */
    throw "TODO: reconstruct 0x27c3ae0";
}
// XP2 pending 0x27c42d0
const GameCore::Cache::Map::UnitContainer & GameCore::Cache::Map::Instance::GetUnits() const {
    /* XP2 assembly
    0x27c42d0: lea    rax,[rdi+0xb0]
    0x27c42d7: ret
    */
    throw "TODO: reconstruct 0x27c42d0";
}
// XP2 pending 0x27c42e0
GameCore::Cache::Map::UnitContainer & GameCore::Cache::Map::Instance::EditUnits() {
    /* XP2 assembly
    0x27c42e0: lea    rax,[rdi+0xb0]
    0x27c42e7: ret
    */
    throw "TODO: reconstruct 0x27c42e0";
}
// XP2 pending 0x27c42f0
const GameCore::Cache::Map::CityContainer & GameCore::Cache::Map::Instance::GetCities() const {
    /* XP2 assembly
    0x27c42f0: lea    rax,[rdi+0x158]
    0x27c42f7: ret
    */
    throw "TODO: reconstruct 0x27c42f0";
}
// XP2 pending 0x27c4300
GameCore::Cache::Map::CityContainer & GameCore::Cache::Map::Instance::EditCities() {
    /* XP2 assembly
    0x27c4300: lea    rax,[rdi+0x158]
    0x27c4307: ret
    */
    throw "TODO: reconstruct 0x27c4300";
}
// XP2 pending 0x27c3b20
const GameCore::Map::Area::Container & GameCore::Cache::Map::Instance::GetAreas() const {
    /* XP2 assembly
    0x27c3b20: push   rax
    0x27c3b21: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x27c3b26: mov    rcx,QWORD PTR [rax]
    0x27c3b29: mov    rdi,rax
    0x27c3b2c: pop    rax
    0x27c3b2d: jmp    QWORD PTR [rcx+0xe0]
    */
    throw "TODO: reconstruct 0x27c3b20";
}
// XP2 pending 0x27c3b40
GameCore::Map::Area::Container & GameCore::Cache::Map::Instance::EditAreas() {
    /* XP2 assembly
    0x27c3b40: push   rax
    0x27c3b41: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x27c3b46: mov    rcx,QWORD PTR [rax]
    0x27c3b49: mov    rdi,rax
    0x27c3b4c: pop    rax
    0x27c3b4d: jmp    QWORD PTR [rcx+0xe8]
    */
    throw "TODO: reconstruct 0x27c3b40";
}
// XP2 pending 0x27c3b60
const GameCore::Map::Continent::ContVector & GameCore::Cache::Map::Instance::GetContinents() const {
    /* XP2 assembly
    0x27c3b60: push   rax
    0x27c3b61: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x27c3b66: mov    rcx,QWORD PTR [rax]
    0x27c3b69: mov    rdi,rax
    0x27c3b6c: pop    rax
    0x27c3b6d: jmp    QWORD PTR [rcx+0xf0]
    */
    throw "TODO: reconstruct 0x27c3b60";
}
// XP2 pending 0x27c3b80
GameCore::Map::Continent::ContVector & GameCore::Cache::Map::Instance::EditContinents() {
    /* XP2 assembly
    0x27c3b80: push   rax
    0x27c3b81: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x27c3b86: mov    rcx,QWORD PTR [rax]
    0x27c3b89: mov    rdi,rax
    0x27c3b8c: pop    rax
    0x27c3b8d: jmp    QWORD PTR [rcx+0xf8]
    */
    throw "TODO: reconstruct 0x27c3b80";
}
// XP2 pending 0x27c3ba0
const GameCore::Map::Landmass::Container & GameCore::Cache::Map::Instance::GetLandmasses() const {
    /* XP2 assembly
    0x27c3ba0: push   rax
    0x27c3ba1: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x27c3ba6: mov    rcx,QWORD PTR [rax]
    0x27c3ba9: mov    rdi,rax
    0x27c3bac: pop    rax
    0x27c3bad: jmp    QWORD PTR [rcx+0x100]
    */
    throw "TODO: reconstruct 0x27c3ba0";
}
// XP2 pending 0x27c3bc0
GameCore::Map::Landmass::Container & GameCore::Cache::Map::Instance::EditLandmasses() {
    /* XP2 assembly
    0x27c3bc0: push   rax
    0x27c3bc1: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x27c3bc6: mov    rcx,QWORD PTR [rax]
    0x27c3bc9: mov    rdi,rax
    0x27c3bcc: pop    rax
    0x27c3bcd: jmp    QWORD PTR [rcx+0x108]
    */
    throw "TODO: reconstruct 0x27c3bc0";
}
// XP2 pending 0x27c3be0
const GameCore::Map::Region::Container & GameCore::Cache::Map::Instance::GetRegions() const {
    /* XP2 assembly
    0x27c3be0: push   rax
    0x27c3be1: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x27c3be6: mov    rcx,QWORD PTR [rax]
    0x27c3be9: mov    rdi,rax
    0x27c3bec: call   QWORD PTR [rcx+0x110]
    0x27c3bf2: pop    rcx
    0x27c3bf3: ret
    */
    throw "TODO: reconstruct 0x27c3be0";
}
// XP2 pending 0x27c3c00
GameCore::Map::Region::Container & GameCore::Cache::Map::Instance::EditRegions() {
    /* XP2 assembly
    0x27c3c00: push   rax
    0x27c3c01: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x27c3c06: mov    rcx,QWORD PTR [rax]
    0x27c3c09: mov    rdi,rax
    0x27c3c0c: call   QWORD PTR [rcx+0x118]
    0x27c3c12: pop    rcx
    0x27c3c13: ret
    */
    throw "TODO: reconstruct 0x27c3c00";
}
// XP2 pending 0x27c41f0
GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::EditPlot(int iIndex) {
    /* XP2 assembly
    0x27c41f0: push   rbp
    0x27c41f1: push   rbx
    0x27c41f2: push   rax
    0x27c41f3: mov    ebp,esi
    0x27c41f5: mov    rbx,rdi
    0x27c41f8: xor    eax,eax
    0x27c41fa: test   ebp,ebp
    0x27c41fc: js     27c422c
    0x27c41fe: mov    rcx,QWORD PTR [rbx+0x170]
    0x27c4205: test   rcx,rcx
    0x27c4208: je     27c422c
    0x27c420a: mov    rdi,rbx
    0x27c420d: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x27c4212: cmp    eax,ebp
    0x27c4214: jle    27c422a
    0x27c4216: movsxd rax,ebp
    0x27c4219: lea    rax,[rax+rax*2]
    0x27c421d: shl    rax,0x5
    0x27c4221: add    rax,QWORD PTR [rbx+0x170]
    0x27c4228: jmp    27c422c
    0x27c422a: xor    eax,eax
    0x27c422c: add    rsp,0x8
    0x27c4230: pop    rbx
    0x27c4231: pop    rbp
    0x27c4232: ret
    */
    throw "TODO: reconstruct 0x27c41f0";
}
// XP2 pending 0x27c4290
GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::EditPlotUnchecked(int iIndex) {
    /* XP2 assembly
    0x27c4290: mov    rcx,QWORD PTR [rdi+0x170]
    0x27c4297: movsxd rax,esi
    0x27c429a: lea    rax,[rax+rax*2]
    0x27c429e: shl    rax,0x5
    0x27c42a2: add    rax,rcx
    0x27c42a5: test   rcx,rcx
    0x27c42a8: cmove  rax,rcx
    0x27c42ac: ret
    */
    throw "TODO: reconstruct 0x27c4290";
}
// XP2 pending 0x27c3c70
GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::EditPlot(int iX, int iY) {
    /* XP2 assembly
    0x27c3c70: push   rbp
    0x27c3c71: push   r15
    0x27c3c73: push   r14
    0x27c3c75: push   rbx
    0x27c3c76: push   rax
    0x27c3c77: mov    r15d,edx
    0x27c3c7a: mov    ebp,esi
    0x27c3c7c: mov    rbx,rdi
    0x27c3c7f: xor    eax,eax
    0x27c3c81: cmp    ebp,0xffffd8f1
    0x27c3c87: je     27c3d10
    0x27c3c8d: cmp    r15d,0xffffd8f1
    0x27c3c94: je     27c3d10
    0x27c3c96: mov    rdi,rbx
    0x27c3c99: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x27c3c9e: mov    r14d,eax
    0x27c3ca1: mov    rdi,rbx
    0x27c3ca4: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x27c3ca9: movzx  edx,al
    0x27c3cac: mov    edi,ebp
    0x27c3cae: mov    esi,r14d
    0x27c3cb1: call   1eb8410 <GameCore::Cache::Map::CoordRange(int, int, bool)@plt>
    0x27c3cb6: mov    r14d,eax
    0x27c3cb9: mov    rdi,rbx
    0x27c3cbc: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x27c3cc1: mov    ebp,eax
    0x27c3cc3: mov    rdi,rbx
    0x27c3cc6: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x27c3ccb: movzx  edx,al
    0x27c3cce: mov    edi,r15d
    0x27c3cd1: mov    esi,ebp
    0x27c3cd3: call   1eb8410 <GameCore::Cache::Map::CoordRange(int, int, bool)@plt>
    0x27c3cd8: mov    ebp,eax
    0x27c3cda: mov    rdi,rbx
    0x27c3cdd: mov    esi,r14d
    0x27c3ce0: mov    edx,ebp
    0x27c3ce2: call   1f69aa0 <GameCore::Map::IInstance::IsPlot(int, int) const@plt>
    0x27c3ce7: test   al,al
    0x27c3ce9: je     27c3d0e
    0x27c3ceb: mov    r15,QWORD PTR [rbx+0x170]
    0x27c3cf2: mov    rdi,rbx
    0x27c3cf5: mov    esi,r14d
    0x27c3cf8: mov    edx,ebp
    0x27c3cfa: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x27c3cff: cdqe
    0x27c3d01: lea    rax,[rax+rax*2]
    0x27c3d05: shl    rax,0x5
    0x27c3d09: add    rax,r15
    0x27c3d0c: jmp    27c3d10
    0x27c3d0e: xor    eax,eax
    0x27c3d10: add    rsp,0x8
    0x27c3d14: pop    rbx
    0x27c3d15: pop    r14
    0x27c3d17: pop    r15
    0x27c3d19: pop    rbp
    0x27c3d1a: ret
    */
    throw "TODO: reconstruct 0x27c3c70";
}
// XP2 pending 0x27c3dd0
GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::EditPlot(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x27c3dd0: push   rbp
    0x27c3dd1: push   r15
    0x27c3dd3: push   r14
    0x27c3dd5: push   rbx
    0x27c3dd6: push   rax
    0x27c3dd7: mov    rbp,rsi
    0x27c3dda: mov    r15,rdi
    0x27c3ddd: mov    ebx,DWORD PTR [rbp+0x0]
    0x27c3de0: cmp    ebx,0xffffd8f1
    0x27c3de6: je     27c3e6f
    0x27c3dec: cmp    DWORD PTR [rbp+0x4],0xffffd8f1
    0x27c3df3: je     27c3e6f
    0x27c3df5: mov    rdi,r15
    0x27c3df8: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x27c3dfd: mov    r14d,eax
    0x27c3e00: mov    rdi,r15
    0x27c3e03: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x27c3e08: movzx  edx,al
    0x27c3e0b: mov    edi,ebx
    0x27c3e0d: mov    esi,r14d
    0x27c3e10: call   1eb8410 <GameCore::Cache::Map::CoordRange(int, int, bool)@plt>
    0x27c3e15: mov    r14d,eax
    0x27c3e18: mov    ebx,DWORD PTR [rbp+0x4]
    0x27c3e1b: mov    rdi,r15
    0x27c3e1e: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x27c3e23: mov    ebp,eax
    0x27c3e25: mov    rdi,r15
    0x27c3e28: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x27c3e2d: movzx  edx,al
    0x27c3e30: mov    edi,ebx
    0x27c3e32: mov    esi,ebp
    0x27c3e34: call   1eb8410 <GameCore::Cache::Map::CoordRange(int, int, bool)@plt>
    0x27c3e39: mov    ebx,eax
    0x27c3e3b: mov    rdi,r15
    0x27c3e3e: mov    esi,r14d
    0x27c3e41: mov    edx,ebx
    0x27c3e43: call   1f69aa0 <GameCore::Map::IInstance::IsPlot(int, int) const@plt>
    0x27c3e48: test   al,al
    0x27c3e4a: je     27c3e6f
    0x27c3e4c: mov    rbp,QWORD PTR [r15+0x170]
    0x27c3e53: mov    rdi,r15
    0x27c3e56: mov    esi,r14d
    0x27c3e59: mov    edx,ebx
    0x27c3e5b: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x27c3e60: cdqe
    0x27c3e62: lea    rax,[rax+rax*2]
    0x27c3e66: shl    rax,0x5
    0x27c3e6a: add    rax,rbp
    0x27c3e6d: jmp    27c3e71
    0x27c3e6f: xor    eax,eax
    0x27c3e71: add    rsp,0x8
    0x27c3e75: pop    rbx
    0x27c3e76: pop    r14
    0x27c3e78: pop    r15
    0x27c3e7a: pop    rbp
    0x27c3e7b: ret
    */
    throw "TODO: reconstruct 0x27c3dd0";
}
// XP2 pending 0x27c3f30
GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::EditPlotCheckInvalid(int iX, int iY) {
    /* XP2 assembly
    0x27c3f30: xor    eax,eax
    0x27c3f32: cmp    esi,0xffffd8f1
    0x27c3f38: je     27c3f5d
    0x27c3f3a: cmp    edx,0xffffd8f1
    0x27c3f40: je     27c3f5d
    0x27c3f42: push   rbx
    0x27c3f43: mov    rbx,QWORD PTR [rdi+0x170]
    0x27c3f4a: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x27c3f4f: cdqe
    0x27c3f51: lea    rax,[rax+rax*2]
    0x27c3f55: shl    rax,0x5
    0x27c3f59: add    rax,rbx
    0x27c3f5c: pop    rbx
    0x27c3f5d: ret
    */
    throw "TODO: reconstruct 0x27c3f30";
}
// XP2 pending 0x27c3f90
GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::EditPlotCheckInvalid(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x27c3f90: mov    rax,rsi
    0x27c3f93: mov    esi,DWORD PTR [rax]
    0x27c3f95: cmp    esi,0xffffd8f1
    0x27c3f9b: jne    27c3fa0
    0x27c3f9d: xor    eax,eax
    0x27c3f9f: ret
    0x27c3fa0: mov    edx,DWORD PTR [rax+0x4]
    0x27c3fa3: cmp    edx,0xffffd8f1
    0x27c3fa9: jne    27c3fae
    0x27c3fab: xor    eax,eax
    0x27c3fad: ret
    0x27c3fae: push   rbx
    0x27c3faf: mov    rbx,QWORD PTR [rdi+0x170]
    0x27c3fb6: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x27c3fbb: cdqe
    0x27c3fbd: lea    rax,[rax+rax*2]
    0x27c3fc1: shl    rax,0x5
    0x27c3fc5: add    rax,rbx
    0x27c3fc8: pop    rbx
    0x27c3fc9: ret
    */
    throw "TODO: reconstruct 0x27c3f90";
}
// XP2 pending 0x27c4010
GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::EditPlotUnchecked(int iX, int iY) {
    /* XP2 assembly
    0x27c4010: push   rbx
    0x27c4011: mov    rbx,QWORD PTR [rdi+0x170]
    0x27c4018: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x27c401d: cdqe
    0x27c401f: lea    rax,[rax+rax*2]
    0x27c4023: shl    rax,0x5
    0x27c4027: add    rax,rbx
    0x27c402a: pop    rbx
    0x27c402b: ret
    */
    throw "TODO: reconstruct 0x27c4010";
}
// XP2 pending 0x27c4050
GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::EditPlotUnchecked(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x27c4050: push   rbx
    0x27c4051: mov    rbx,QWORD PTR [rdi+0x170]
    0x27c4058: mov    eax,DWORD PTR [rsi]
    0x27c405a: mov    edx,DWORD PTR [rsi+0x4]
    0x27c405d: mov    esi,eax
    0x27c405f: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x27c4064: cdqe
    0x27c4066: lea    rax,[rax+rax*2]
    0x27c406a: shl    rax,0x5
    0x27c406e: add    rax,rbx
    0x27c4071: pop    rbx
    0x27c4072: ret
    */
    throw "TODO: reconstruct 0x27c4050";
}
// XP2 pending 0x2799020
const GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::GetPlotFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY) const {
    /* XP2 assembly
    0x2799020: push   rbp
    0x2799021: push   r15
    0x2799023: push   r14
    0x2799025: push   rbx
    0x2799026: push   rax
    0x2799027: mov    r14d,ecx
    0x279902a: mov    ebp,edx
    0x279902c: mov    rbx,rdi
    0x279902f: mov    r15,rsp
    0x2799032: mov    rdi,r15
    0x2799035: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x279903a: mov    rdi,rbx
    0x279903d: mov    rsi,r15
    0x2799040: mov    edx,ebp
    0x2799042: mov    ecx,r14d
    0x2799045: call   1e32ec0 <GameCore::Map::IInstance::GetPlotFromDelta(GameCore::PlotCoord, int, int) const@plt>
    0x279904a: add    rsp,0x8
    0x279904e: pop    rbx
    0x279904f: pop    r14
    0x2799051: pop    r15
    0x2799053: pop    rbp
    0x2799054: ret
    */
    throw "TODO: reconstruct 0x2799020";
}
// XP2 pending 0x2799080
const GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) const {
    /* XP2 assembly
    0x2799080: push   rbp
    0x2799081: push   r15
    0x2799083: push   r14
    0x2799085: push   r12
    0x2799087: push   rbx
    0x2799088: sub    rsp,0x10
    0x279908c: mov    r14d,r8d
    0x279908f: mov    r15d,ecx
    0x2799092: mov    ebx,edx
    0x2799094: mov    rbp,rdi
    0x2799097: lea    r12,[rsp+0x8]
    0x279909c: mov    rdi,r12
    0x279909f: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x27990a4: mov    rdi,rbp
    0x27990a7: mov    rsi,r12
    0x27990aa: mov    edx,ebx
    0x27990ac: mov    ecx,r15d
    0x27990af: mov    r8d,r14d
    0x27990b2: call   1f786b0 <GameCore::Map::IInstance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int) const@plt>
    0x27990b7: add    rsp,0x10
    0x27990bb: pop    rbx
    0x27990bc: pop    r12
    0x27990be: pop    r14
    0x27990c0: pop    r15
    0x27990c2: pop    rbp
    0x27990c3: ret
    */
    throw "TODO: reconstruct 0x2799080";
}
// XP2 pending 0x27990d0
const GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::GetAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) const {
    /* XP2 assembly
    0x27990d0: jmp    1f65220 <GameCore::Map::IInstance::GetAdjacentPlot(int, int, GameCore::DirectionTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27990d0";
}
// XP2 pending 0x2796030
const GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    /* XP2 assembly
    0x2796030: jmp    1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2796030";
}
// XP2 pending 0x27c3c20
const GameCore::Cache::Game::Instance & GameCore::Cache::Map::Instance::GetParent() const {
    /* XP2 assembly
    0x27c3c20: mov    rax,QWORD PTR [rdi+0x20]
    0x27c3c24: ret
    */
    throw "TODO: reconstruct 0x27c3c20";
}
// XP2 pending 0x27c3c30
GameCore::Cache::Game::Instance & GameCore::Cache::Map::Instance::EditParent() {
    /* XP2 assembly
    0x27c3c30: mov    rax,QWORD PTR [rdi+0x20]
    0x27c3c34: ret
    */
    throw "TODO: reconstruct 0x27c3c30";
}
// XP2 pending 0x27c3120
void GameCore::Cache::Map::Instance::Initialize(const GameCore::Map::Instance * pkMap, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27c3120: push   rbp
    0x27c3121: mov    rbp,rsp
    0x27c3124: push   r15
    0x27c3126: push   r14
    0x27c3128: push   r13
    0x27c312a: push   r12
    0x27c312c: push   rbx
    0x27c312d: sub    rsp,0x28
    0x27c3131: mov    ebx,edx
    0x27c3133: mov    r15,rsi
    0x27c3136: mov    r13,rdi
    0x27c3139: lea    rsi,[r13+0x28]
    0x27c313d: mov    rdi,r15
    0x27c3140: mov    QWORD PTR [rbp-0x50],rsi
    0x27c3144: call   1f08e60 <GameCore::Cache::Map::Instance::Fill(GameCore::Map::Instance const*, GameCore::Map::Reflection::Constants1*)@plt>
    0x27c3149: lea    rsi,[r13+0x60]
    0x27c314d: xor    edx,edx
    0x27c314f: mov    rdi,r15
    0x27c3152: call   1e39d80 <GameCore::Cache::Map::Instance::Fill(GameCore::Map::Instance const*, GameCore::Map::Reflection::Counts1*, bool)@plt>
    0x27c3157: lea    rsi,[r13+0x70]
    0x27c315b: xor    edx,edx
    0x27c315d: mov    rdi,r15
    0x27c3160: call   1e16470 <GameCore::Cache::Map::Instance::Fill(GameCore::Map::Instance const*, GameCore::Map::Reflection::Resources1*, bool)@plt>
    0x27c3165: mov    eax,DWORD PTR [r13+0x30]
    0x27c3169: cmp    DWORD PTR [r13+0x168],eax
    0x27c3170: mov    QWORD PTR [rbp-0x48],r13
    0x27c3174: mov    DWORD PTR [rbp-0x2c],ebx
    0x27c3177: jne    27c330e
    0x27c317d: cmp    QWORD PTR [r13+0x170],0x0
    0x27c3185: je     27c330e
    0x27c318b: test   bl,bl
    0x27c318d: je     27c3416
    0x27c3193: lea    rdi,[r13+0x1c8]
    0x27c319a: call   1e28fe0 <GameCore::Cache::Map::CityPlots::Initialize()@plt>
    0x27c319f: cmp    DWORD PTR [r13+0x30],0x0
    0x27c31a4: jle    27c31e6
    0x27c31a6: xor    r12d,r12d
    0x27c31a9: xor    ebx,ebx
    0x27c31ab: nop    DWORD PTR [rax+rax*1+0x0]
    0x27c31b0: mov    r14,QWORD PTR [r13+0x170]
    0x27c31b7: add    r14,r12
    0x27c31ba: mov    rax,QWORD PTR [r15]
    0x27c31bd: mov    rdi,r15
    0x27c31c0: mov    esi,ebx
    0x27c31c2: call   QWORD PTR [rax+0x48]
    0x27c31c5: mov    edx,0x1
    0x27c31ca: mov    rdi,r14
    0x27c31cd: mov    rsi,rax
    0x27c31d0: call   1f5f5d0 <GameCore::Cache::Map::Plot::Instance::Initialize(GameCore::Map::Plot::Instance const*, bool)@plt>
    0x27c31d5: add    rbx,0x1
    0x27c31d9: movsxd rax,DWORD PTR [r13+0x30]
    0x27c31dd: add    r12,0x60
    0x27c31e1: cmp    rbx,rax
    0x27c31e4: jl     27c31b0
    0x27c31e6: lea    r12,[r13+0xb0]
    0x27c31ed: mov    esi,DWORD PTR [r13+0x28]
    0x27c31f1: mov    edx,DWORD PTR [r13+0x2c]
    0x27c31f5: mov    rdi,r12
    0x27c31f8: call   1f43260 <GameCore::Map::UnitContainer::Initialize(unsigned int, unsigned int)@plt>
    0x27c31fd: xor    r14d,r14d
    0x27c3200: xor    esi,esi
    0x27c3202: mov    rdi,r12
    0x27c3205: call   1fb1000 <GameCore::Map::UnitContainer::AddLayer(unsigned int)@plt>
    0x27c320a: mov    rax,QWORD PTR [r15]
    0x27c320d: mov    rdi,r15
    0x27c3210: call   QWORD PTR [rax+0xc0]
    0x27c3216: mov    rbx,rax
    0x27c3219: mov    rdi,rbx
    0x27c321c: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27c3221: test   eax,eax
    0x27c3223: jle    27c32c5
    0x27c3229: nop    DWORD PTR [rax+0x0]
    0x27c3230: mov    rdi,rbx
    0x27c3233: mov    esi,r14d
    0x27c3236: call   1f1f260 <GameCore::Map::UnitContainer::GetLayerIndexID(int) const@plt>
    0x27c323b: mov    rdi,r12
    0x27c323e: mov    esi,eax
    0x27c3240: call   1fb1000 <GameCore::Map::UnitContainer::AddLayer(unsigned int)@plt>
    0x27c3245: cmp    DWORD PTR [r13+0x2c],0x0
    0x27c324a: mov    rax,QWORD PTR [rbp-0x50]
    0x27c324e: jle    27c32b0
    0x27c3250: xor    r15d,r15d
    0x27c3253: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c3260: cmp    DWORD PTR [rax],0x0
    0x27c3263: jle    27c32a2
    0x27c3265: xor    r13d,r13d
    0x27c3268: nop    DWORD PTR [rax+rax*1+0x0]
    0x27c3270: mov    rdi,rbx
    0x27c3273: mov    esi,r13d
    0x27c3276: mov    edx,r15d
    0x27c3279: mov    ecx,r14d
    0x27c327c: call   1f9db70 <GameCore::Map::UnitContainer::GetUnitsByIndex(int, int, int) const@plt>
    0x27c3281: mov    rdi,r12
    0x27c3284: mov    esi,r13d
    0x27c3287: mov    edx,r15d
    0x27c328a: mov    rcx,rax
    0x27c328d: mov    r8d,r14d
    0x27c3290: call   1fb0390 <GameCore::Cache::Map::UnitContainer::Initialize(int, int, GameCore::Map::ComponentIDFixedVector const&, int)@plt>
    0x27c3295: mov    rax,QWORD PTR [rbp-0x50]
    0x27c3299: add    r13d,0x1
    0x27c329d: cmp    r13d,DWORD PTR [rax]
    0x27c32a0: jl     27c3270
    0x27c32a2: add    r15d,0x1
    0x27c32a6: mov    r13,QWORD PTR [rbp-0x48]
    0x27c32aa: cmp    r15d,DWORD PTR [r13+0x2c]
    0x27c32ae: jl     27c3260
    0x27c32b0: add    r14d,0x1
    0x27c32b4: mov    rdi,rbx
    0x27c32b7: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27c32bc: cmp    r14d,eax
    0x27c32bf: jl     27c3230
    0x27c32c5: lea    rbx,[r13+0x178]
    0x27c32cc: mov    edx,DWORD PTR [r13+0x28]
    0x27c32d0: mov    esi,DWORD PTR [r13+0x2c]
    0x27c32d4: imul   esi,edx
    0x27c32d7: mov    rdi,rbx
    0x27c32da: call   1f98ae0 <GameCore::Cache::Map::Player::Visibility::Manager::Initialize(unsigned int, unsigned int)@plt>
    0x27c32df: call   1fa47e0 <GameCore::Context::Globals::GetPlayerVisibility()@plt>
    0x27c32e4: movzx  edx,BYTE PTR [rbp-0x2c]
    0x27c32e8: mov    rdi,rbx
    0x27c32eb: mov    rsi,rax
    0x27c32ee: call   1ef4750 <GameCore::Cache::Map::Player::Visibility::Manager::Initialize(GameCore::Map::Player::Visibility::Manager const&, bool)@plt>
    0x27c32f3: mov    rax,QWORD PTR [r13+0x0]
    0x27c32f7: mov    rdi,r13
    0x27c32fa: add    rsp,0x28
    0x27c32fe: pop    rbx
    0x27c32ff: pop    r12
    0x27c3301: pop    r13
    0x27c3303: pop    r14
    0x27c3305: pop    r15
    0x27c3307: pop    rbp
    0x27c3308: jmp    QWORD PTR [rax+0x150]
    0x27c330e: mov    DWORD PTR [r13+0x168],eax
    0x27c3315: mov    rax,QWORD PTR [r13+0x170]
    0x27c331c: test   rax,rax
    0x27c331f: je     27c336a
    0x27c3321: lea    r14,[rax-0x8]
    0x27c3325: mov    rcx,QWORD PTR [rax-0x8]
    0x27c3329: test   rcx,rcx
    0x27c332c: je     27c3362
    0x27c332e: imul   r12,rcx,0xffffffffffffffa0
    0x27c3332: lea    rcx,[rcx+rcx*2]
    0x27c3336: shl    rcx,0x5
    0x27c333a: lea    rbx,[rax+rcx*1]
    0x27c333e: add    rbx,0xffffffffffffffa0
    0x27c3342: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c3350: mov    rdi,rbx
    0x27c3353: call   1e90dc0 <GameCore::Cache::Map::Plot::Instance::~Instance()@plt>
    0x27c3358: add    rbx,0xffffffffffffffa0
    0x27c335c: add    r12,0x60
    0x27c3360: jne    27c3350
    0x27c3362: mov    rdi,r14
    0x27c3365: call   1ed8620 <operator delete[](void*)@plt>
    0x27c336a: movsxd r13,DWORD PTR [r13+0x30]
    0x27c336e: mov    ecx,0x60
    0x27c3373: mov    rax,r13
    0x27c3376: mul    rcx
    0x27c3379: pushf
    0x27c337a: pop    rcx
    0x27c337b: add    rax,0x8
    0x27c337f: mov    rbx,0xffffffffffffffff
    0x27c3386: cmovb  rax,rbx
    0x27c338a: push   rcx
    0x27c338b: popf
    0x27c338c: cmovno rbx,rax
    0x27c3390: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27c3395: lea    rdx,[rip+0x75183f]        # 2f14bdb <typeinfo name for GameCore::Cache::Map::EventStream::Manager+0x2b>
    0x27c339c: mov    ecx,0x47
    0x27c33a1: mov    r8d,0x13
    0x27c33a7: xor    r9d,r9d
    0x27c33aa: mov    rdi,rbx
    0x27c33ad: mov    DWORD PTR [rbp-0x3c],eax
    0x27c33b0: mov    esi,eax
    0x27c33b2: call   1e80930 <operator new[](unsigned long, int, char const*, int, int, int)@plt>
    0x27c33b7: mov    QWORD PTR [rbp-0x38],rax
    0x27c33bb: mov    QWORD PTR [rax],r13
    0x27c33be: test   r13,r13
    0x27c33c1: je     27c33f8
    0x27c33c3: mov    rax,QWORD PTR [rbp-0x38]
    0x27c33c7: lea    r14,[rax-0x58]
    0x27c33cb: imul   r12,r13,0xffffffffffffffa0
    0x27c33cf: xor    ebx,ebx
    0x27c33d1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c33e0: lea    r13,[r14+0x60]
    0x27c33e4: mov    rdi,r13
    0x27c33e7: call   1f20ac0 <GameCore::Cache::Map::Plot::Instance::Instance()@plt>
    0x27c33ec: add    rbx,0xffffffffffffffa0
    0x27c33f0: mov    r14,r13
    0x27c33f3: cmp    r12,rbx
    0x27c33f6: jne    27c33e0
    0x27c33f8: mov    rax,QWORD PTR [rbp-0x38]
    0x27c33fc: add    rax,0x8
    0x27c3400: mov    r13,QWORD PTR [rbp-0x48]
    0x27c3404: mov    QWORD PTR [r13+0x170],rax
    0x27c340b: mov    ebx,DWORD PTR [rbp-0x2c]
    0x27c340e: test   bl,bl
    0x27c3410: jne    27c3193
    0x27c3416: add    rsp,0x28
    0x27c341a: pop    rbx
    0x27c341b: pop    r12
    0x27c341d: pop    r13
    0x27c341f: pop    r14
    0x27c3421: pop    r15
    0x27c3423: pop    rbp
    0x27c3424: ret
    0x27c3425: mov    r15,rax
    0x27c3428: test   rbx,rbx
    0x27c342b: je     27c3442
    0x27c342d: nop    DWORD PTR [rax]
    0x27c3430: mov    rdi,r14
    0x27c3433: call   1e90dc0 <GameCore::Cache::Map::Plot::Instance::~Instance()@plt>
    0x27c3438: add    r14,0xffffffffffffffa0
    0x27c343c: add    rbx,0x60
    0x27c3440: jne    27c3430
    0x27c3442: lea    rdx,[rip+0x751792]        # 2f14bdb <typeinfo name for GameCore::Cache::Map::EventStream::Manager+0x2b>
    0x27c3449: mov    ecx,0x47
    0x27c344e: mov    r8d,0x13
    0x27c3454: xor    r9d,r9d
    0x27c3457: mov    rdi,QWORD PTR [rbp-0x38]
    0x27c345b: mov    esi,DWORD PTR [rbp-0x3c]
    0x27c345e: call   1fa3930 <operator delete[](void*, int, char const*, int, int, int)@plt>
    0x27c3463: mov    rdi,r15
    0x27c3466: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27c3120";
}
// XP2 pending 0x27c34d0
void GameCore::Cache::Map::Instance::Uninitialize() {
    /* XP2 assembly
    0x27c34d0: push   r15
    0x27c34d2: push   r14
    0x27c34d4: push   r12
    0x27c34d6: push   rbx
    0x27c34d7: push   rax
    0x27c34d8: mov    r15,rdi
    0x27c34db: lea    rdi,[r15+0xb0]
    0x27c34e2: call   1f06d80 <GameCore::Map::UnitContainer::Uninitialize()@plt>
    0x27c34e7: lea    rdi,[r15+0x158]
    0x27c34ee: call   1f76100 <GameCore::Map::CityContainer::Uninitialize()@plt>
    0x27c34f3: lea    rdi,[r15+0x1c8]
    0x27c34fa: call   1e5a960 <GameCore::Cache::Map::CityPlots::Uninitialize()@plt>
    0x27c34ff: lea    rdi,[r15+0x178]
    0x27c3506: call   1eadb90 <GameCore::Cache::Map::Player::Visibility::Manager::Uninitialize()@plt>
    0x27c350b: mov    rax,QWORD PTR [r15+0x170]
    0x27c3512: test   rax,rax
    0x27c3515: je     27c355a
    0x27c3517: lea    r14,[rax-0x8]
    0x27c351b: mov    rcx,QWORD PTR [rax-0x8]
    0x27c351f: test   rcx,rcx
    0x27c3522: je     27c3552
    0x27c3524: imul   r12,rcx,0xffffffffffffffa0
    0x27c3528: lea    rcx,[rcx+rcx*2]
    0x27c352c: shl    rcx,0x5
    0x27c3530: lea    rbx,[rax+rcx*1]
    0x27c3534: add    rbx,0xffffffffffffffa0
    0x27c3538: nop    DWORD PTR [rax+rax*1+0x0]
    0x27c3540: mov    rdi,rbx
    0x27c3543: call   1e90dc0 <GameCore::Cache::Map::Plot::Instance::~Instance()@plt>
    0x27c3548: add    rbx,0xffffffffffffffa0
    0x27c354c: add    r12,0x60
    0x27c3550: jne    27c3540
    0x27c3552: mov    rdi,r14
    0x27c3555: call   1ed8620 <operator delete[](void*)@plt>
    0x27c355a: mov    QWORD PTR [r15+0x170],0x0
    0x27c3565: mov    DWORD PTR [r15+0x168],0x0
    0x27c3570: add    rsp,0x8
    0x27c3574: pop    rbx
    0x27c3575: pop    r12
    0x27c3577: pop    r14
    0x27c3579: pop    r15
    0x27c357b: ret
    */
    throw "TODO: reconstruct 0x27c34d0";
}
// XP2 pending 0x27c3580
void GameCore::Cache::Map::Instance::Update(const GameCore::Map::Instance * pkMap, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27c3580: push   rbp
    0x27c3581: push   r15
    0x27c3583: push   r14
    0x27c3585: push   r13
    0x27c3587: push   r12
    0x27c3589: push   rbx
    0x27c358a: sub    rsp,0x18
    0x27c358e: mov    r14d,ecx
    0x27c3591: mov    ebp,edx
    0x27c3593: mov    r15,rsi
    0x27c3596: mov    rbx,rdi
    0x27c3599: lea    rsi,[rbx+0x60]
    0x27c359d: xor    edx,edx
    0x27c359f: mov    rdi,r15
    0x27c35a2: call   1e39d80 <GameCore::Cache::Map::Instance::Fill(GameCore::Map::Instance const*, GameCore::Map::Reflection::Counts1*, bool)@plt>
    0x27c35a7: lea    rsi,[rbx+0x70]
    0x27c35ab: xor    edx,edx
    0x27c35ad: mov    rdi,r15
    0x27c35b0: call   1e16470 <GameCore::Cache::Map::Instance::Fill(GameCore::Map::Instance const*, GameCore::Map::Reflection::Resources1*, bool)@plt>
    0x27c35b5: test   ebp,ebp
    0x27c35b7: je     27c3749
    0x27c35bd: mov    DWORD PTR [rsp+0x14],ebp
    0x27c35c1: cmp    DWORD PTR [rbx+0x30],0x0
    0x27c35c5: mov    rcx,rbx
    0x27c35c8: mov    QWORD PTR [rsp+0x8],rcx
    0x27c35cd: jle    27c361b
    0x27c35cf: xor    ebp,ebp
    0x27c35d1: xor    ebx,ebx
    0x27c35d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c35e0: mov    r12,QWORD PTR [rcx+0x170]
    0x27c35e7: add    r12,rbp
    0x27c35ea: mov    rax,QWORD PTR [r15]
    0x27c35ed: mov    rdi,r15
    0x27c35f0: mov    esi,ebx
    0x27c35f2: call   QWORD PTR [rax+0x48]
    0x27c35f5: mov    edx,0x1
    0x27c35fa: mov    rdi,r12
    0x27c35fd: mov    rsi,rax
    0x27c3600: call   1f2b270 <GameCore::Cache::Map::Plot::Instance::Update(GameCore::Map::Plot::Instance const*, bool)@plt>
    0x27c3605: mov    rcx,QWORD PTR [rsp+0x8]
    0x27c360a: add    rbx,0x1
    0x27c360e: movsxd rax,DWORD PTR [rcx+0x30]
    0x27c3612: add    rbp,0x60
    0x27c3616: cmp    rbx,rax
    0x27c3619: jl     27c35e0
    0x27c361b: mov    rax,QWORD PTR [r15]
    0x27c361e: mov    rdi,r15
    0x27c3621: call   QWORD PTR [rax+0xc0]
    0x27c3627: mov    r13,rax
    0x27c362a: mov    rdi,r13
    0x27c362d: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27c3632: test   eax,eax
    0x27c3634: jle    27c36e3
    0x27c363a: mov    rax,QWORD PTR [rsp+0x8]
    0x27c363f: lea    r15,[rax+0xb0]
    0x27c3646: xor    ebp,ebp
    0x27c3648: movzx  ebx,r14b
    0x27c364c: nop    DWORD PTR [rax+0x0]
    0x27c3650: mov    rdi,r13
    0x27c3653: mov    esi,ebp
    0x27c3655: call   1f1f260 <GameCore::Map::UnitContainer::GetLayerIndexID(int) const@plt>
    0x27c365a: mov    rdi,r15
    0x27c365d: mov    esi,eax
    0x27c365f: call   1fb1000 <GameCore::Map::UnitContainer::AddLayer(unsigned int)@plt>
    0x27c3664: mov    rax,QWORD PTR [rsp+0x8]
    0x27c3669: cmp    DWORD PTR [rax+0x2c],0x0
    0x27c366d: jle    27c36d0
    0x27c366f: xor    r14d,r14d
    0x27c3672: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c3680: cmp    DWORD PTR [rax+0x28],0x0
    0x27c3684: jle    27c36c6
    0x27c3686: xor    r12d,r12d
    0x27c3689: nop    DWORD PTR [rax+0x0]
    0x27c3690: mov    rdi,r13
    0x27c3693: mov    esi,r12d
    0x27c3696: mov    edx,r14d
    0x27c3699: mov    ecx,ebp
    0x27c369b: call   1f9db70 <GameCore::Map::UnitContainer::GetUnitsByIndex(int, int, int) const@plt>
    0x27c36a0: mov    rdi,r15
    0x27c36a3: mov    esi,r12d
    0x27c36a6: mov    edx,r14d
    0x27c36a9: mov    rcx,rax
    0x27c36ac: mov    r8d,ebp
    0x27c36af: mov    r9d,ebx
    0x27c36b2: call   1fb31e0 <GameCore::Cache::Map::UnitContainer::Update(int, int, GameCore::Map::ComponentIDFixedVector const&, int, bool)@plt>
    0x27c36b7: mov    rax,QWORD PTR [rsp+0x8]
    0x27c36bc: add    r12d,0x1
    0x27c36c0: cmp    r12d,DWORD PTR [rax+0x28]
    0x27c36c4: jl     27c3690
    0x27c36c6: add    r14d,0x1
    0x27c36ca: cmp    r14d,DWORD PTR [rax+0x2c]
    0x27c36ce: jl     27c3680
    0x27c36d0: add    ebp,0x1
    0x27c36d3: mov    rdi,r13
    0x27c36d6: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27c36db: cmp    ebp,eax
    0x27c36dd: jl     27c3650
    0x27c36e3: mov    rbp,QWORD PTR [rsp+0x8]
    0x27c36e8: lea    rbx,[rbp+0x178]
    0x27c36ef: call   1fa47e0 <GameCore::Context::Globals::GetPlayerVisibility()@plt>
    0x27c36f4: movzx  edx,BYTE PTR [rsp+0x14]
    0x27c36f9: mov    rdi,rbx
    0x27c36fc: mov    rsi,rax
    0x27c36ff: call   1efc690 <GameCore::Cache::Map::Player::Visibility::Manager::Update(GameCore::Map::Player::Visibility::Manager const&, bool)@plt>
    0x27c3704: add    rbp,0x8
    0x27c3708: mov    rdi,rbp
    0x27c370b: call   1e9d7c0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentCount() const@plt>
    0x27c3710: test   eax,eax
    0x27c3712: je     27c3749
    0x27c3714: xor    ebx,ebx
    0x27c3716: cs nop WORD PTR [rax+rax*1+0x0]
    0x27c3720: mov    rdi,rbp
    0x27c3723: mov    esi,ebx
    0x27c3725: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x27c372a: mov    rcx,QWORD PTR [rax]
    0x27c372d: mov    esi,0x1
    0x27c3732: xor    edx,edx
    0x27c3734: mov    rdi,rax
    0x27c3737: call   QWORD PTR [rcx+0x60]
    0x27c373a: add    ebx,0x1
    0x27c373d: mov    rdi,rbp
    0x27c3740: call   1e9d7c0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentCount() const@plt>
    0x27c3745: cmp    ebx,eax
    0x27c3747: jb     27c3720
    0x27c3749: add    rsp,0x18
    0x27c374d: pop    rbx
    0x27c374e: pop    r12
    0x27c3750: pop    r13
    0x27c3752: pop    r14
    0x27c3754: pop    r15
    0x27c3756: pop    rbp
    0x27c3757: ret
    */
    throw "TODO: reconstruct 0x27c3580";
}
// XP2 pending 0x27c3760
void GameCore::Cache::Map::Instance::Update(const GameCore::Cache::Map::EventStream::PlotEntry & kEventData, const GameCore::Cache::Map::Plot::Instance & kPlot) {
    /* XP2 assembly
    0x27c3760: push   rbp
    0x27c3761: push   r15
    0x27c3763: push   r14
    0x27c3765: push   r13
    0x27c3767: push   r12
    0x27c3769: push   rbx
    0x27c376a: push   rax
    0x27c376b: mov    rbx,rdx
    0x27c376e: mov    r12,rsi
    0x27c3771: mov    r14,rdi
    0x27c3774: mov    rdi,rbx
    0x27c3777: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x27c377c: mov    ebp,eax
    0x27c377e: movsx  r15d,WORD PTR [r12+0x1c]
    0x27c3784: cmp    ebp,r15d
    0x27c3787: jne    27c37e1
    0x27c3789: cmp    ebp,0xffffffff
    0x27c378c: je     27c386c
    0x27c3792: movzx  r12d,WORD PTR [r12+0x1e]
    0x27c3798: mov    rdi,rbx
    0x27c379b: call   1fb90e0 <GameCore::Map::Plot::Instance::GetResourceCount() const@plt>
    0x27c37a0: sub    r12d,eax
    0x27c37a3: je     27c386c
    0x27c37a9: lea    rdi,[r14+0x70]
    0x27c37ad: mov    esi,ebp
    0x27c37af: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x27c37b4: add    DWORD PTR [rax],r12d
    0x27c37b7: mov    rdi,rbx
    0x27c37ba: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x27c37bf: test   al,al
    0x27c37c1: jne    27c386c
    0x27c37c7: add    r14,0x90
    0x27c37ce: mov    rdi,r14
    0x27c37d1: mov    esi,r15d
    0x27c37d4: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x27c37d9: add    DWORD PTR [rax],r12d
    0x27c37dc: jmp    27c386c
    0x27c37e1: cmp    ebp,0xffffffff
    0x27c37e4: je     27c3827
    0x27c37e6: mov    rdi,rbx
    0x27c37e9: call   1fb90e0 <GameCore::Map::Plot::Instance::GetResourceCount() const@plt>
    0x27c37ee: mov    r13d,eax
    0x27c37f1: lea    rdi,[r14+0x70]
    0x27c37f5: mov    esi,ebp
    0x27c37f7: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x27c37fc: sub    DWORD PTR [rax],r13d
    0x27c37ff: mov    rdi,rbx
    0x27c3802: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x27c3807: test   al,al
    0x27c3809: jne    27c3827
    0x27c380b: mov    rdi,rbx
    0x27c380e: call   1fb90e0 <GameCore::Map::Plot::Instance::GetResourceCount() const@plt>
    0x27c3813: mov    r13d,eax
    0x27c3816: lea    rdi,[r14+0x90]
    0x27c381d: mov    esi,ebp
    0x27c381f: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x27c3824: sub    DWORD PTR [rax],r13d
    0x27c3827: movzx  eax,r15w
    0x27c382b: cmp    eax,0xffff
    0x27c3830: je     27c386c
    0x27c3832: movzx  ebp,WORD PTR [r12+0x1e]
    0x27c3838: lea    rdi,[r14+0x70]
    0x27c383c: mov    esi,r15d
    0x27c383f: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x27c3844: add    DWORD PTR [rax],ebp
    0x27c3846: mov    rdi,rbx
    0x27c3849: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x27c384e: test   al,al
    0x27c3850: jne    27c386c
    0x27c3852: movzx  ebx,WORD PTR [r12+0x1e]
    0x27c3858: add    r14,0x90
    0x27c385f: mov    rdi,r14
    0x27c3862: mov    esi,r15d
    0x27c3865: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x27c386a: add    DWORD PTR [rax],ebx
    0x27c386c: add    rsp,0x8
    0x27c3870: pop    rbx
    0x27c3871: pop    r12
    0x27c3873: pop    r13
    0x27c3875: pop    r14
    0x27c3877: pop    r15
    0x27c3879: pop    rbp
    0x27c387a: ret
    */
    throw "TODO: reconstruct 0x27c3760";
}
// XP2 pending 0x27c3880
void GameCore::Cache::Map::Instance::Update(const GameCore::Cache::City::EventStream::Entry & kEventEntry) {
    /* XP2 assembly
    0x27c3880: push   r14
    0x27c3882: push   rbx
    0x27c3883: push   rax
    0x27c3884: mov    rbx,rsi
    0x27c3887: cmp    DWORD PTR [rbx],0x1
    0x27c388a: jne    27c38c4
    0x27c388c: mov    rax,QWORD PTR [rdi]
    0x27c388f: lea    rsi,[rbx+0xc]
    0x27c3893: call   QWORD PTR [rax+0x70]
    0x27c3896: test   rax,rax
    0x27c3899: je     27c38c4
    0x27c389b: mov    rcx,QWORD PTR [rax]
    0x27c389e: mov    rdi,rax
    0x27c38a1: call   QWORD PTR [rcx+0x40]
    0x27c38a4: mov    r14,rax
    0x27c38a7: mov    esi,DWORD PTR [rbx+0x20]
    0x27c38aa: mov    rdi,r14
    0x27c38ad: call   1e13cc0 <GameCore::Map::Plot::CityAttributes::SetPlayer(GameCore::PlayerTypes)@plt>
    0x27c38b2: mov    esi,DWORD PTR [rbx+0x8]
    0x27c38b5: mov    rdi,r14
    0x27c38b8: add    rsp,0x8
    0x27c38bc: pop    rbx
    0x27c38bd: pop    r14
    0x27c38bf: jmp    1eea8e0 <GameCore::Map::Plot::CityAttributes::SetOwningCity(unsigned int)@plt>
    0x27c38c4: add    rsp,0x8
    0x27c38c8: pop    rbx
    0x27c38c9: pop    r14
    0x27c38cb: ret
    */
    throw "TODO: reconstruct 0x27c3880";
}
// XP2 pending 0x27c38d0
void GameCore::Cache::Map::Instance::Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry) {
    /* XP2 assembly
    0x27c38d0: push   r14
    0x27c38d2: push   rbx
    0x27c38d3: push   rax
    0x27c38d4: mov    rbx,rsi
    0x27c38d7: mov    eax,DWORD PTR [rbx]
    0x27c38d9: or     eax,0x2
    0x27c38dc: cmp    eax,0x2
    0x27c38df: jne    27c3919
    0x27c38e1: mov    rax,QWORD PTR [rdi]
    0x27c38e4: lea    rsi,[rbx+0x8]
    0x27c38e8: call   QWORD PTR [rax+0x70]
    0x27c38eb: test   rax,rax
    0x27c38ee: je     27c3919
    0x27c38f0: mov    rcx,QWORD PTR [rax]
    0x27c38f3: mov    rdi,rax
    0x27c38f6: call   QWORD PTR [rcx+0x40]
    0x27c38f9: mov    r14,rax
    0x27c38fc: mov    esi,DWORD PTR [rbx+0x18]
    0x27c38ff: mov    rdi,r14
    0x27c3902: call   1e13cc0 <GameCore::Map::Plot::CityAttributes::SetPlayer(GameCore::PlayerTypes)@plt>
    0x27c3907: mov    esi,DWORD PTR [rbx+0x4]
    0x27c390a: mov    rdi,r14
    0x27c390d: add    rsp,0x8
    0x27c3911: pop    rbx
    0x27c3912: pop    r14
    0x27c3914: jmp    1ecc870 <GameCore::Map::Plot::CityAttributes::SetDistrict(unsigned int)@plt>
    0x27c3919: add    rsp,0x8
    0x27c391d: pop    rbx
    0x27c391e: pop    r14
    0x27c3920: ret
    */
    throw "TODO: reconstruct 0x27c38d0";
}
// XP2 pending 0x27c3980
void GameCore::Cache::Map::Instance::InitPlots() {
    /* XP2 assembly
    0x27c3980: push   rbp
    0x27c3981: mov    rbp,rsp
    0x27c3984: push   r15
    0x27c3986: push   r14
    0x27c3988: push   r13
    0x27c398a: push   r12
    0x27c398c: push   rbx
    0x27c398d: sub    rsp,0x18
    0x27c3991: mov    r12,rdi
    0x27c3994: cmp    QWORD PTR [r12+0x170],0x0
    0x27c399d: je     27c39ae
    0x27c399f: add    rsp,0x18
    0x27c39a3: pop    rbx
    0x27c39a4: pop    r12
    0x27c39a6: pop    r13
    0x27c39a8: pop    r14
    0x27c39aa: pop    r15
    0x27c39ac: pop    rbp
    0x27c39ad: ret
    0x27c39ae: mov    rdi,r12
    0x27c39b1: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x27c39b6: test   eax,eax
    0x27c39b8: je     27c399f
    0x27c39ba: movsxd r13,eax
    0x27c39bd: mov    ecx,0x60
    0x27c39c2: mov    rax,r13
    0x27c39c5: mul    rcx
    0x27c39c8: pushf
    0x27c39c9: pop    rcx
    0x27c39ca: add    rax,0x8
    0x27c39ce: mov    rbx,0xffffffffffffffff
    0x27c39d5: cmovb  rax,rbx
    0x27c39d9: push   rcx
    0x27c39da: popf
    0x27c39db: cmovno rbx,rax
    0x27c39df: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27c39e4: lea    rdx,[rip+0x7511f0]        # 2f14bdb <typeinfo name for GameCore::Cache::Map::EventStream::Manager+0x2b>
    0x27c39eb: xor    r14d,r14d
    0x27c39ee: mov    ecx,0x118
    0x27c39f3: mov    r8d,0x33
    0x27c39f9: xor    r9d,r9d
    0x27c39fc: mov    rdi,rbx
    0x27c39ff: mov    DWORD PTR [rbp-0x2c],eax
    0x27c3a02: mov    esi,eax
    0x27c3a04: call   1e80930 <operator new[](unsigned long, int, char const*, int, int, int)@plt>
    0x27c3a09: mov    rbx,rax
    0x27c3a0c: mov    QWORD PTR [rbx],r13
    0x27c3a0f: lea    rcx,[rbx+0x8]
    0x27c3a13: mov    QWORD PTR [rbp-0x38],rcx
    0x27c3a17: mov    QWORD PTR [rbp-0x40],rbx
    0x27c3a1b: add    rbx,0xffffffffffffffa8
    0x27c3a1f: imul   r15,r13,0xffffffffffffffa0
    0x27c3a23: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c3a30: lea    r13,[rbx+0x60]
    0x27c3a34: mov    rdi,r13
    0x27c3a37: call   1f20ac0 <GameCore::Cache::Map::Plot::Instance::Instance()@plt>
    0x27c3a3c: add    r14,0xffffffffffffffa0
    0x27c3a40: mov    rbx,r13
    0x27c3a43: cmp    r15,r14
    0x27c3a46: jne    27c3a30
    0x27c3a48: mov    rax,QWORD PTR [rbp-0x38]
    0x27c3a4c: mov    QWORD PTR [r12+0x170],rax
    0x27c3a54: jmp    27c399f
    0x27c3a59: mov    r12,rax
    0x27c3a5c: test   r14,r14
    0x27c3a5f: je     27c3a82
    0x27c3a61: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c3a70: mov    rdi,rbx
    0x27c3a73: call   1e90dc0 <GameCore::Cache::Map::Plot::Instance::~Instance()@plt>
    0x27c3a78: add    rbx,0xffffffffffffffa0
    0x27c3a7c: add    r14,0x60
    0x27c3a80: jne    27c3a70
    0x27c3a82: lea    rdx,[rip+0x751152]        # 2f14bdb <typeinfo name for GameCore::Cache::Map::EventStream::Manager+0x2b>
    0x27c3a89: mov    ecx,0x118
    0x27c3a8e: mov    r8d,0x33
    0x27c3a94: xor    r9d,r9d
    0x27c3a97: mov    rdi,QWORD PTR [rbp-0x40]
    0x27c3a9b: mov    esi,DWORD PTR [rbp-0x2c]
    0x27c3a9e: call   1fa3930 <operator delete[](void*, int, char const*, int, int, int)@plt>
    0x27c3aa3: mov    rdi,r12
    0x27c3aa6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27c3980";
}
// XP2 pending 0x271c900
const GameCore::Cache::Map::Plot::Instance * GameCore::Cache::Map::Instance::GetPlotByIndex(int iIndex) const {
    /* XP2 assembly
    0x271c900: push   rbp
    0x271c901: push   rbx
    0x271c902: push   rax
    0x271c903: mov    ebp,esi
    0x271c905: mov    rbx,rdi
    0x271c908: xor    eax,eax
    0x271c90a: test   ebp,ebp
    0x271c90c: js     271c93c
    0x271c90e: mov    rcx,QWORD PTR [rbx+0x170]
    0x271c915: test   rcx,rcx
    0x271c918: je     271c93c
    0x271c91a: mov    rdi,rbx
    0x271c91d: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x271c922: cmp    eax,ebp
    0x271c924: jle    271c93a
    0x271c926: movsxd rax,ebp
    0x271c929: lea    rax,[rax+rax*2]
    0x271c92d: shl    rax,0x5
    0x271c931: add    rax,QWORD PTR [rbx+0x170]
    0x271c938: jmp    271c93c
    0x271c93a: xor    eax,eax
    0x271c93c: add    rsp,0x8
    0x271c940: pop    rbx
    0x271c941: pop    rbp
    0x271c942: ret
    */
    throw "TODO: reconstruct 0x271c900";
}
// XP2 pending 0x2722700
const GameCore::Cache::Map::Player::Visibility::Manager & GameCore::Cache::Map::Instance::GetPlayerVisibility() const {
    /* XP2 assembly
    0x2722700: lea    rax,[rdi+0x178]
    0x2722707: ret
    */
    throw "TODO: reconstruct 0x2722700";
}
// XP2 pending 0x27226f0
const GameCore::Cache::Map::Player::Visibility::Instance & GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27226f0: add    rdi,0x178
    0x27226f7: jmp    1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27226f0";
}
// XP2 pending 0x2722770
GameCore::Cache::Map::Player::Visibility::Manager & GameCore::Cache::Map::Instance::EditPlayerVisibility() {
    /* XP2 assembly
    0x2722770: lea    rax,[rdi+0x178]
    0x2722777: ret
    */
    throw "TODO: reconstruct 0x2722770";
}
// XP2 pending 0x2722760
GameCore::Cache::Map::Player::Visibility::Instance & GameCore::Cache::Map::Instance::EditPlayerVisibility(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2722760: add    rdi,0x178
    0x2722767: jmp    1ef8320 <GameCore::Cache::Map::Player::Visibility::Manager::EditVisibility(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2722760";
}
// XP2 pending 0x2799360
const GameCore::Cache::Map::CityPlots & GameCore::Cache::Map::Instance::GetCityPlots() const {
    /* XP2 assembly
    0x2799360: lea    rax,[rdi+0x1c8]
    0x2799367: ret
    */
    throw "TODO: reconstruct 0x2799360";
}
// XP2 pending 0x27c3930
void GameCore::Cache::Map::Instance::Get(GameCore::Map::Reflection::Constants1 * pkData) const {
    /* XP2 assembly
    0x27c3930: movups xmm0,XMMWORD PTR [rdi+0x28]
    0x27c3934: movups xmm1,XMMWORD PTR [rdi+0x34]
    0x27c3938: movups XMMWORD PTR [rsi+0xc],xmm1
    0x27c393c: movups XMMWORD PTR [rsi],xmm0
    0x27c393f: ret
    */
    throw "TODO: reconstruct 0x27c3930";
}
// XP2 pending 0x27c3940
void GameCore::Cache::Map::Instance::Get(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x27c3940: mov    eax,DWORD PTR [rdi+0x68]
    0x27c3943: mov    DWORD PTR [rsi+0x8],eax
    0x27c3946: mov    rax,QWORD PTR [rdi+0x60]
    0x27c394a: mov    QWORD PTR [rsi],rax
    0x27c394d: ret
    */
    throw "TODO: reconstruct 0x27c3940";
}
// XP2 pending 0x27c3950
void GameCore::Cache::Map::Instance::Get(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x27c3950: push   r14
    0x27c3952: push   rbx
    0x27c3953: push   rax
    0x27c3954: mov    rbx,rsi
    0x27c3957: lea    r14,[rdi+0x70]
    0x27c395b: lea    rsi,[rdi+0x90]
    0x27c3962: lea    rdi,[rbx+0x20]
    0x27c3966: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x27c396b: mov    rdi,rbx
    0x27c396e: mov    rsi,r14
    0x27c3971: add    rsp,0x8
    0x27c3975: pop    rbx
    0x27c3976: pop    r14
    0x27c3978: jmp    1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x27c3950";
}
// XP2 pending 0x27c3470
void GameCore::Cache::Map::Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x27c3470: movups xmm0,XMMWORD PTR [rdi+0x28]
    0x27c3474: movups xmm1,XMMWORD PTR [rdi+0x34]
    0x27c3478: movups XMMWORD PTR [rsi+0xc],xmm1
    0x27c347c: movups XMMWORD PTR [rsi],xmm0
    0x27c347f: ret
    */
    throw "TODO: reconstruct 0x27c3470";
}
// XP2 pending 0x27c3480
void GameCore::Cache::Map::Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x27c3480: mov    eax,DWORD PTR [rdi+0x108]
    0x27c3486: mov    DWORD PTR [rsi],eax
    0x27c3488: mov    eax,DWORD PTR [rdi+0x120]
    0x27c348e: mov    DWORD PTR [rsi+0x4],eax
    0x27c3491: mov    eax,DWORD PTR [rdi+0x138]
    0x27c3497: mov    DWORD PTR [rsi+0x8],eax
    0x27c349a: ret
    */
    throw "TODO: reconstruct 0x27c3480";
}
// XP2 pending 0x27c34a0
void GameCore::Cache::Map::Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x27c34a0: push   r14
    0x27c34a2: push   rbx
    0x27c34a3: push   rax
    0x27c34a4: mov    r14,rsi
    0x27c34a7: mov    rbx,rdi
    0x27c34aa: lea    rsi,[rbx+0x150]
    0x27c34b1: mov    rdi,r14
    0x27c34b4: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x27c34b9: lea    rsi,[rbx+0x180]
    0x27c34c0: lea    rdi,[r14+0x20]
    0x27c34c4: add    rsp,0x8
    0x27c34c8: pop    rbx
    0x27c34c9: pop    r14
    0x27c34cb: jmp    1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x27c34a0";
}
// XP2 pending 0x27c3c40
void GameCore::Cache::Map::Instance::RegisterComponents() {
    /* XP2 assembly
    0x27c3c40: push   rax
    0x27c3c41: call   1e579a0 <GameCore::Cache::Map::Instance::EditParent()@plt>
    0x27c3c46: mov    rdi,rax
    0x27c3c49: call   1e2e470 <GameCore::Cache::Game::Instance::EditParent()@plt>
    0x27c3c4e: mov    rcx,QWORD PTR [rax]
    0x27c3c51: mov    rcx,QWORD PTR [rcx+0xb8]
    0x27c3c58: mov    esi,0x9946ba81
    0x27c3c5d: mov    rdi,rax
    0x27c3c60: pop    rax
    0x27c3c61: jmp    rcx
    */
    throw "TODO: reconstruct 0x27c3c40";
}
#endif // XP2 scaffold
