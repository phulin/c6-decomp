
#if 0 // XP2 scaffold
// GameCore::Cache::Map::Player::Visibility::Instance
// XP2 pending 0x27f4cb0
GameCore::Cache::Map::Player::Visibility::Instance::Instance() {
    /* XP2 assembly
    0x27f4cb0: mov    DWORD PTR [rdi+0x4],0x0
    0x27f4cb7: mov    QWORD PTR [rdi+0x18],0x0
    0x27f4cbf: add    rdi,0x20
    0x27f4cc3: jmp    1f193d0 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x27f4cb0";
}
// XP2 pending 0x27f4cd0
GameCore::Cache::Map::Player::Visibility::Instance::~Instance() {
    /* XP2 assembly
    0x27f4cd0: push   rbx
    0x27f4cd1: mov    rbx,rdi
    0x27f4cd4: call   1edb8e0 <GameCore::Cache::Map::Player::Visibility::Instance::Destroy()@plt>
    0x27f4cd9: add    rbx,0x20
    0x27f4cdd: mov    rdi,rbx
    0x27f4ce0: pop    rbx
    0x27f4ce1: jmp    1fa19a0 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27f4cd0";
}
// XP2 pending 0x27f4d20
void GameCore::Cache::Map::Player::Visibility::Instance::Initialize(uint uiPlotCount, uint uiGridWidth) {
    /* XP2 assembly
    0x27f4d20: push   rbp
    0x27f4d21: push   r14
    0x27f4d23: push   rbx
    0x27f4d24: mov    ebp,edx
    0x27f4d26: mov    r14d,esi
    0x27f4d29: mov    rbx,rdi
    0x27f4d2c: mov    eax,DWORD PTR [rbx+0x4]
    0x27f4d2f: test   eax,eax
    0x27f4d31: je     27f4d40
    0x27f4d33: cmp    eax,r14d
    0x27f4d36: je     27f4d40
    0x27f4d38: mov    rdi,rbx
    0x27f4d3b: call   1edb8e0 <GameCore::Cache::Map::Player::Visibility::Instance::Destroy()@plt>
    0x27f4d40: mov    DWORD PTR [rbx+0x4],r14d
    0x27f4d44: mov    DWORD PTR [rbx+0x8],ebp
    0x27f4d47: test   ebp,ebp
    0x27f4d49: je     27f4d54
    0x27f4d4b: xor    edx,edx
    0x27f4d4d: mov    eax,r14d
    0x27f4d50: div    ebp
    0x27f4d52: jmp    27f4d56
    0x27f4d54: xor    eax,eax
    0x27f4d56: mov    DWORD PTR [rbx+0xc],eax
    0x27f4d59: lea    rdi,[rbx+0x20]
    0x27f4d5d: call   1f96f40 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::clear()@plt>
    0x27f4d62: mov    esi,0x11351026
    0x27f4d67: mov    rdi,rbx
    0x27f4d6a: call   1e51760 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayer(unsigned int)@plt>
    0x27f4d6f: mov    QWORD PTR [rbx+0x10],rax
    0x27f4d73: cmp    DWORD PTR [rbx+0x4],0x0
    0x27f4d77: je     27f4dbd
    0x27f4d79: cmp    QWORD PTR [rbx+0x18],0x0
    0x27f4d7e: jne    27f4dab
    0x27f4d80: mov    ebp,r14d
    0x27f4d83: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27f4d88: lea    rdx,[rip+0x720a48]        # 2f157d7 <typeinfo name for GameCore::Cache::PlayerTreasury::EventStream::Manager+0x37>
    0x27f4d8f: mov    ecx,0x83
    0x27f4d94: mov    r8d,0x33
    0x27f4d9a: xor    r9d,r9d
    0x27f4d9d: mov    rdi,rbp
    0x27f4da0: mov    esi,eax
    0x27f4da2: call   1e80930 <operator new[](unsigned long, int, char const*, int, int, int)@plt>
    0x27f4da7: mov    QWORD PTR [rbx+0x18],rax
    0x27f4dab: mov    rdi,QWORD PTR [rbx+0x18]
    0x27f4daf: mov    edx,r14d
    0x27f4db2: xor    esi,esi
    0x27f4db4: pop    rbx
    0x27f4db5: pop    r14
    0x27f4db7: pop    rbp
    0x27f4db8: jmp    1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x27f4dbd: pop    rbx
    0x27f4dbe: pop    r14
    0x27f4dc0: pop    rbp
    0x27f4dc1: ret
    */
    throw "TODO: reconstruct 0x27f4d20";
}
// XP2 pending 0x27f4cf0
void GameCore::Cache::Map::Player::Visibility::Instance::Destroy() {
    /* XP2 assembly
    0x27f4cf0: push   rbx
    0x27f4cf1: mov    rbx,rdi
    0x27f4cf4: lea    rdi,[rbx+0x20]
    0x27f4cf8: call   1f96f40 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::clear()@plt>
    0x27f4cfd: mov    rdi,QWORD PTR [rbx+0x18]
    0x27f4d01: test   rdi,rdi
    0x27f4d04: je     27f4d0b
    0x27f4d06: call   1ed8620 <operator delete[](void*)@plt>
    0x27f4d0b: mov    QWORD PTR [rbx+0x18],0x0
    0x27f4d13: mov    DWORD PTR [rbx+0x4],0x0
    0x27f4d1a: pop    rbx
    0x27f4d1b: ret
    */
    throw "TODO: reconstruct 0x27f4cf0";
}
// XP2 pending 0x27f4a10
void GameCore::Cache::Map::Player::Visibility::Instance::Initialize(const GameCore::Map::Player::Visibility::Instance * pkVisibility, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27f4a10: push   r15
    0x27f4a12: push   r14
    0x27f4a14: push   r12
    0x27f4a16: push   rbx
    0x27f4a17: push   rax
    0x27f4a18: mov    r14,rsi
    0x27f4a1b: mov    r15,rdi
    0x27f4a1e: mov    rdi,r14
    0x27f4a21: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x27f4a26: mov    DWORD PTR [r15],eax
    0x27f4a29: mov    rdx,QWORD PTR [r15+0x18]
    0x27f4a2d: mov    ecx,DWORD PTR [r15+0x4]
    0x27f4a31: mov    esi,0x1
    0x27f4a36: mov    rdi,r14
    0x27f4a39: call   1e93f50 <GameCore::Cache::Map::Player::Visibility::Instance::FillRevealedCache(GameCore::Map::Player::Visibility::Instance const*, GameCore::Map::Player::Visibility::VisibilityGroup, bool*, unsigned int)@plt>
    0x27f4a3e: lea    r12,[r15+0x20]
    0x27f4a42: mov    rdi,r12
    0x27f4a45: call   1f60c00 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::size() const@plt>
    0x27f4a4a: test   eax,eax
    0x27f4a4c: je     27f4a85
    0x27f4a4e: xor    ebx,ebx
    0x27f4a50: mov    rdi,r12
    0x27f4a53: mov    rsi,rbx
    0x27f4a56: call   1e7e500 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27f4a5b: mov    rcx,QWORD PTR [rax+0x10]
    0x27f4a5f: mov    r8d,DWORD PTR [r15+0x4]
    0x27f4a63: mov    esi,0x1
    0x27f4a68: mov    rdi,r14
    0x27f4a6b: mov    edx,ebx
    0x27f4a6d: call   1e04fe0 <GameCore::Cache::Map::Player::Visibility::Instance::FillLayerCache(GameCore::Map::Player::Visibility::Instance const*, GameCore::Map::Player::Visibility::VisibilityGroup, unsigned int, short*, unsigned int)@plt>
    0x27f4a72: add    rbx,0x1
    0x27f4a76: mov    rdi,r12
    0x27f4a79: call   1f60c00 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::size() const@plt>
    0x27f4a7e: mov    eax,eax
    0x27f4a80: cmp    rbx,rax
    0x27f4a83: jb     27f4a50
    0x27f4a85: add    rsp,0x8
    0x27f4a89: pop    rbx
    0x27f4a8a: pop    r12
    0x27f4a8c: pop    r14
    0x27f4a8e: pop    r15
    0x27f4a90: ret
    */
    throw "TODO: reconstruct 0x27f4a10";
}
// XP2 pending 0x27f4ba0
void GameCore::Cache::Map::Player::Visibility::Instance::Update(const GameCore::Map::Player::Visibility::Instance * pkVisibility, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f4ba0: push   r15
    0x27f4ba2: push   r14
    0x27f4ba4: push   r12
    0x27f4ba6: push   rbx
    0x27f4ba7: push   rax
    0x27f4ba8: mov    r14,rsi
    0x27f4bab: mov    r15,rdi
    0x27f4bae: mov    rdx,QWORD PTR [r15+0x18]
    0x27f4bb2: mov    ecx,DWORD PTR [r15+0x4]
    0x27f4bb6: mov    esi,0x1
    0x27f4bbb: mov    rdi,r14
    0x27f4bbe: call   1e93f50 <GameCore::Cache::Map::Player::Visibility::Instance::FillRevealedCache(GameCore::Map::Player::Visibility::Instance const*, GameCore::Map::Player::Visibility::VisibilityGroup, bool*, unsigned int)@plt>
    0x27f4bc3: lea    r12,[r15+0x20]
    0x27f4bc7: mov    rdi,r12
    0x27f4bca: call   1f60c00 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::size() const@plt>
    0x27f4bcf: test   eax,eax
    0x27f4bd1: je     27f4c15
    0x27f4bd3: xor    ebx,ebx
    0x27f4bd5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27f4be0: mov    rdi,r12
    0x27f4be3: mov    rsi,rbx
    0x27f4be6: call   1e7e500 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27f4beb: mov    rcx,QWORD PTR [rax+0x10]
    0x27f4bef: mov    r8d,DWORD PTR [r15+0x4]
    0x27f4bf3: mov    esi,0x1
    0x27f4bf8: mov    rdi,r14
    0x27f4bfb: mov    edx,ebx
    0x27f4bfd: call   1e04fe0 <GameCore::Cache::Map::Player::Visibility::Instance::FillLayerCache(GameCore::Map::Player::Visibility::Instance const*, GameCore::Map::Player::Visibility::VisibilityGroup, unsigned int, short*, unsigned int)@plt>
    0x27f4c02: add    rbx,0x1
    0x27f4c06: mov    rdi,r12
    0x27f4c09: call   1f60c00 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::size() const@plt>
    0x27f4c0e: mov    eax,eax
    0x27f4c10: cmp    rbx,rax
    0x27f4c13: jb     27f4be0
    0x27f4c15: add    rsp,0x8
    0x27f4c19: pop    rbx
    0x27f4c1a: pop    r12
    0x27f4c1c: pop    r14
    0x27f4c1e: pop    r15
    0x27f4c20: ret
    */
    throw "TODO: reconstruct 0x27f4ba0";
}
// XP2 pending 0x2c918d0
bool GameCore::Cache::Map::Player::Visibility::Instance::IsValid(int iX, int iY) const {
    /* XP2 assembly
    0x2c918d0: cmp    DWORD PTR [rdi+0x8],esi
    0x2c918d3: jbe    2c918dc
    0x2c918d5: cmp    DWORD PTR [rdi+0xc],edx
    0x2c918d8: seta   al
    0x2c918db: ret
    0x2c918dc: xor    eax,eax
    0x2c918de: ret
    */
    throw "TODO: reconstruct 0x2c918d0";
}
// XP2 pending 0x2c91890
bool GameCore::Cache::Map::Player::Visibility::Instance::IsValid(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x2c91890: mov    eax,DWORD PTR [rsi]
    0x2c91892: cmp    eax,DWORD PTR [rdi+0x8]
    0x2c91895: jae    2c918a1
    0x2c91897: mov    eax,DWORD PTR [rsi+0x4]
    0x2c9189a: cmp    eax,DWORD PTR [rdi+0xc]
    0x2c9189d: setb   al
    0x2c918a0: ret
    0x2c918a1: xor    eax,eax
    0x2c918a3: ret
    */
    throw "TODO: reconstruct 0x2c91890";
}
// XP2 pending 0x2c91900
bool GameCore::Cache::Map::Player::Visibility::Instance::IsValid(uint uiPlotIndex) const {
    /* XP2 assembly
    0x2c91900: mov    eax,DWORD PTR [rdi+0xc]
    0x2c91903: imul   eax,DWORD PTR [rdi+0x8]
    0x2c91907: cmp    eax,esi
    0x2c91909: seta   al
    0x2c9190c: ret
    */
    throw "TODO: reconstruct 0x2c91900";
}
// XP2 pending 0x2799f40
bool GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(uint uiPlotIndex) const {
    /* XP2 assembly
    0x2799f40: mov    rax,QWORD PTR [rdi+0x18]
    0x2799f44: mov    ecx,esi
    0x2799f46: mov    al,BYTE PTR [rax+rcx*1]
    0x2799f49: ret
    */
    throw "TODO: reconstruct 0x2799f40";
}
// XP2 pending 0x27aa860
bool GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(const GameCore::PlotCoord & kCoord) const {
    /* XP2 assembly
    0x27aa860: mov    rax,QWORD PTR [rdi+0x18]
    0x27aa864: mov    ecx,DWORD PTR [rdi+0x8]
    0x27aa867: imul   ecx,DWORD PTR [rsi+0x4]
    0x27aa86b: add    ecx,DWORD PTR [rsi]
    0x27aa86d: mov    al,BYTE PTR [rax+rcx*1]
    0x27aa870: ret
    */
    throw "TODO: reconstruct 0x27aa860";
}
// XP2 pending 0x2799390
bool GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(int iX, int iY) const {
    /* XP2 assembly
    0x2799390: mov    rax,QWORD PTR [rdi+0x18]
    0x2799394: imul   edx,DWORD PTR [rdi+0x8]
    0x2799398: add    edx,esi
    0x279939a: mov    al,BYTE PTR [rax+rdx*1]
    0x279939d: ret
    */
    throw "TODO: reconstruct 0x2799390";
}
// XP2 pending 0x27f5f40
GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType GameCore::Cache::Map::Player::Visibility::Instance::GetVisibilityCount(uint uiPlotIndex) const {
    /* XP2 assembly
    0x27f5f40: mov    rdi,QWORD PTR [rdi+0x10]
    0x27f5f44: jmp    1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x27f5f40";
}
// XP2 pending 0x2799f20
bool GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(uint uiPlotIndex) const {
    /* XP2 assembly
    0x2799f20: push   rax
    0x2799f21: mov    rdi,QWORD PTR [rdi+0x10]
    0x2799f25: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x2799f2a: test   ax,ax
    0x2799f2d: setg   al
    0x2799f30: pop    rcx
    0x2799f31: ret
    */
    throw "TODO: reconstruct 0x2799f20";
}
// XP2 pending 0x27aa840
bool GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(const GameCore::PlotCoord & kCoord) const {
    /* XP2 assembly
    0x27aa840: push   rax
    0x27aa841: mov    rax,QWORD PTR [rdi+0x10]
    0x27aa845: mov    ecx,DWORD PTR [rdi+0x8]
    0x27aa848: imul   ecx,DWORD PTR [rsi+0x4]
    0x27aa84c: add    ecx,DWORD PTR [rsi]
    0x27aa84e: mov    rdi,rax
    0x27aa851: mov    esi,ecx
    0x27aa853: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x27aa858: test   ax,ax
    0x27aa85b: setg   al
    0x27aa85e: pop    rcx
    0x27aa85f: ret
    */
    throw "TODO: reconstruct 0x27aa840";
}
// XP2 pending 0x2799370
bool GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(int iX, int iY) const {
    /* XP2 assembly
    0x2799370: push   rax
    0x2799371: mov    rax,QWORD PTR [rdi+0x10]
    0x2799375: imul   edx,DWORD PTR [rdi+0x8]
    0x2799379: add    esi,edx
    0x279937b: mov    rdi,rax
    0x279937e: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x2799383: test   ax,ax
    0x2799386: setg   al
    0x2799389: pop    rcx
    0x279938a: ret
    */
    throw "TODO: reconstruct 0x2799370";
}
// XP2 pending 0x27f4f60
bool GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(const GameCore::Cache::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x27f4f60: push   rbp
    0x27f4f61: push   r15
    0x27f4f63: push   r14
    0x27f4f65: push   rbx
    0x27f4f66: push   rax
    0x27f4f67: mov    rbx,rsi
    0x27f4f6a: mov    r14,rdi
    0x27f4f6d: test   rbx,rbx
    0x27f4f70: je     27f501f
    0x27f4f76: mov    rbp,rsp
    0x27f4f79: mov    rdi,rbp
    0x27f4f7c: mov    rsi,rbx
    0x27f4f7f: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27f4f84: mov    rdi,rbp
    0x27f4f87: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x27f4f8c: test   al,al
    0x27f4f8e: je     27f501f
    0x27f4f94: mov    rbp,rsp
    0x27f4f97: mov    rdi,rbp
    0x27f4f9a: mov    rsi,rbx
    0x27f4f9d: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27f4fa2: mov    rdi,r14
    0x27f4fa5: mov    rsi,rbp
    0x27f4fa8: call   1e5e0a0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x27f4fad: test   al,al
    0x27f4faf: je     27f501f
    0x27f4fb1: call   1eaab40 <GameCore::Cache::Map::Player::Visibility::Manager::GetInstance()@plt>
    0x27f4fb6: mov    rbp,rax
    0x27f4fb9: mov    rdi,rbx
    0x27f4fbc: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x27f4fc1: cmp    eax,DWORD PTR [r14]
    0x27f4fc4: je     27f4ffb
    0x27f4fc6: mov    rdi,rbx
    0x27f4fc9: call   1fb9378 <GameCore::Cache::Unit::Instance::HasHiddenVisibility() const@plt>
    0x27f4fce: test   al,al
    0x27f4fd0: je     27f4ffb
    0x27f4fd2: mov    r15,rsp
    0x27f4fd5: mov    rdi,r15
    0x27f4fd8: mov    rsi,rbx
    0x27f4fdb: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27f4fe0: xor    esi,esi
    0x27f4fe2: mov    rdi,rbp
    0x27f4fe5: call   1fa6d70 <GameCore::Cache::Map::Player::Visibility::Manager::GetHiddenVisibilityLayerIndex(GameCore::HiddenVisibilityTypes) const@plt>
    0x27f4fea: mov    rdi,r14
    0x27f4fed: mov    rsi,r15
    0x27f4ff0: mov    edx,eax
    0x27f4ff2: call   1e1dd30 <GameCore::Cache::Map::Player::Visibility::Instance::IsLayerIndexVisible(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x27f4ff7: test   al,al
    0x27f4ff9: je     27f501f
    0x27f4ffb: mov    rdi,rbx
    0x27f4ffe: call   1ef5e80 <GameCore::Cache::Unit::Instance::GetDefinition() const@plt>
    0x27f5003: mov    rdi,rax
    0x27f5006: call   1ea2960 <GameCore::Definition::Unit::IsTeamVisibility() const@plt>
    0x27f500b: mov    bpl,0x1
    0x27f500e: test   al,al
    0x27f5010: je     27f5021
    0x27f5012: mov    rdi,rbx
    0x27f5015: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x27f501a: cmp    eax,DWORD PTR [r14]
    0x27f501d: je     27f5021
    0x27f501f: xor    ebp,ebp
    0x27f5021: mov    eax,ebp
    0x27f5023: add    rsp,0x8
    0x27f5027: pop    rbx
    0x27f5028: pop    r14
    0x27f502a: pop    r15
    0x27f502c: pop    rbp
    0x27f502d: ret
    */
    throw "TODO: reconstruct 0x27f4f60";
}
// XP2 pending 0x27aa8d0
GameCore::RevealedState GameCore::Cache::Map::Player::Visibility::Instance::GetRevealedState(uint uiPlotIndex) const {
    /* XP2 assembly
    0x27aa8d0: push   rbp
    0x27aa8d1: push   rbx
    0x27aa8d2: push   rax
    0x27aa8d3: mov    ebp,esi
    0x27aa8d5: mov    rbx,rdi
    0x27aa8d8: call   1e7c3d0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    0x27aa8dd: mov    ecx,eax
    0x27aa8df: mov    eax,0x2
    0x27aa8e4: test   cl,cl
    0x27aa8e6: jne    27aa8f5
    0x27aa8e8: mov    rdi,rbx
    0x27aa8eb: mov    esi,ebp
    0x27aa8ed: call   1f2bdf0 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x27aa8f2: movzx  eax,al
    0x27aa8f5: add    rsp,0x8
    0x27aa8f9: pop    rbx
    0x27aa8fa: pop    rbp
    0x27aa8fb: ret
    */
    throw "TODO: reconstruct 0x27aa8d0";
}
// XP2 pending 0x27aa880
GameCore::RevealedState GameCore::Cache::Map::Player::Visibility::Instance::GetRevealedState(const GameCore::PlotCoord & kCoord) const {
    /* XP2 assembly
    0x27aa880: mov    eax,DWORD PTR [rdi+0x8]
    0x27aa883: imul   eax,DWORD PTR [rsi+0x4]
    0x27aa887: add    eax,DWORD PTR [rsi]
    0x27aa889: mov    esi,eax
    0x27aa88b: jmp    1f5f190 <GameCore::Cache::Map::Player::Visibility::Instance::GetRevealedState(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x27aa880";
}
// XP2 pending 0x2c91930
GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType GameCore::Cache::Map::Player::Visibility::Instance::GetVisibilityCount(uint uiPlotIndex, uint uiLayerID) const {
    /* XP2 assembly
    0x2c91930: push   rbx
    0x2c91931: mov    ebx,esi
    0x2c91933: mov    esi,edx
    0x2c91935: call   1f0c140 <GameCore::Cache::Map::Player::Visibility::Instance::FindLayer(unsigned int) const@plt>
    0x2c9193a: test   rax,rax
    0x2c9193d: je     2c9194a
    0x2c9193f: mov    rdi,rax
    0x2c91942: mov    esi,ebx
    0x2c91944: pop    rbx
    0x2c91945: jmp    1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x2c9194a: xor    eax,eax
    0x2c9194c: pop    rbx
    0x2c9194d: ret
    */
    throw "TODO: reconstruct 0x2c91930";
}
// XP2 pending 0x27aa890
const GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType * GameCore::Cache::Map::Player::Visibility::Instance::GetLayerEntry(uint uiPlotIndex, uint uiLayerID) const {
    /* XP2 assembly
    0x27aa890: push   rbx
    0x27aa891: mov    ebx,esi
    0x27aa893: mov    esi,edx
    0x27aa895: call   1f0c140 <GameCore::Cache::Map::Player::Visibility::Instance::FindLayer(unsigned int) const@plt>
    0x27aa89a: test   rax,rax
    0x27aa89d: je     27aa8aa
    0x27aa89f: mov    rdi,rax
    0x27aa8a2: mov    esi,ebx
    0x27aa8a4: pop    rbx
    0x27aa8a5: jmp    1f0bac0 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetEntry(unsigned int) const@plt>
    0x27aa8aa: xor    eax,eax
    0x27aa8ac: pop    rbx
    0x27aa8ad: ret
    */
    throw "TODO: reconstruct 0x27aa890";
}
// XP2 pending 0x27f4e90
GameCore::Cache::Map::Player::Visibility::Instance::Layer & GameCore::Cache::Map::Player::Visibility::Instance::AddLayer(uint uiLayerID) {
    /* XP2 assembly
    0x27f4e90: push   rax
    0x27f4e91: call   1e51760 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayer(unsigned int)@plt>
    0x27f4e96: pop    rcx
    0x27f4e97: ret
    */
    throw "TODO: reconstruct 0x27f4e90";
}
// XP2 pending 0x27f4ea0
bool GameCore::Cache::Map::Player::Visibility::Instance::IsLayerVisible(uint uiPlotIndex, uint uiLayerID) const {
    /* XP2 assembly
    0x27f4ea0: push   rbx
    0x27f4ea1: mov    ebx,esi
    0x27f4ea3: mov    esi,edx
    0x27f4ea5: call   1f0c140 <GameCore::Cache::Map::Player::Visibility::Instance::FindLayer(unsigned int) const@plt>
    0x27f4eaa: test   rax,rax
    0x27f4ead: je     27f4ec1
    0x27f4eaf: mov    rdi,rax
    0x27f4eb2: mov    esi,ebx
    0x27f4eb4: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x27f4eb9: test   ax,ax
    0x27f4ebc: setg   al
    0x27f4ebf: jmp    27f4ec3
    0x27f4ec1: xor    eax,eax
    0x27f4ec3: pop    rbx
    0x27f4ec4: ret
    */
    throw "TODO: reconstruct 0x27f4ea0";
}
// XP2 pending 0x2c91920
bool GameCore::Cache::Map::Player::Visibility::Instance::IsLayerVisible(int iX, int iY, uint uiLayerID) const {
    /* XP2 assembly
    0x2c91920: imul   edx,DWORD PTR [rdi+0x8]
    0x2c91924: add    esi,edx
    0x2c91926: mov    edx,ecx
    0x2c91928: jmp    1e53780 <GameCore::Cache::Map::Player::Visibility::Instance::IsLayerVisible(unsigned int, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c91920";
}
// XP2 pending 0x27f4f20
bool GameCore::Cache::Map::Player::Visibility::Instance::IsLayerIndexVisible(uint uiPlotIndex, uint uiLayerIndex) const {
    /* XP2 assembly
    0x27f4f20: push   rbp
    0x27f4f21: push   r14
    0x27f4f23: push   rbx
    0x27f4f24: mov    ebp,edx
    0x27f4f26: mov    r14d,esi
    0x27f4f29: mov    rbx,rdi
    0x27f4f2c: add    rbx,0x20
    0x27f4f30: mov    rdi,rbx
    0x27f4f33: call   1f60c00 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::size() const@plt>
    0x27f4f38: cmp    eax,ebp
    0x27f4f3a: jbe    27f4f59
    0x27f4f3c: mov    esi,ebp
    0x27f4f3e: mov    rdi,rbx
    0x27f4f41: call   1e6b200 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::operator[](unsigned long) const@plt>
    0x27f4f46: mov    rdi,rax
    0x27f4f49: mov    esi,r14d
    0x27f4f4c: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x27f4f51: test   ax,ax
    0x27f4f54: setg   al
    0x27f4f57: jmp    27f4f5b
    0x27f4f59: xor    eax,eax
    0x27f4f5b: pop    rbx
    0x27f4f5c: pop    r14
    0x27f4f5e: pop    rbp
    0x27f4f5f: ret
    */
    throw "TODO: reconstruct 0x27f4f20";
}
// XP2 pending 0x27f5300
bool GameCore::Cache::Map::Player::Visibility::Instance::IsLayerIndexVisible(const GameCore::PlotCoord & kCoord, uint uiLayerIndex) const {
    /* XP2 assembly
    0x27f5300: mov    eax,DWORD PTR [rdi+0x8]
    0x27f5303: imul   eax,DWORD PTR [rsi+0x4]
    0x27f5307: add    eax,DWORD PTR [rsi]
    0x27f5309: mov    esi,eax
    0x27f530b: jmp    1fb3020 <GameCore::Cache::Map::Player::Visibility::Instance::IsLayerIndexVisible(unsigned int, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x27f5300";
}
// XP2 pending 0x27f5f50
uint GameCore::Cache::Map::Player::Visibility::Instance::GetLayerCount() const {
    /* XP2 assembly
    0x27f5f50: add    rdi,0x20
    0x27f5f54: jmp    1f60c00 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x27f5f50";
}
// XP2 pending 0x27f5f60
uint GameCore::Cache::Map::Player::Visibility::Instance::GetLayerIndexID(uint uiIndex) const {
    /* XP2 assembly
    0x27f5f60: push   rbp
    0x27f5f61: push   rbx
    0x27f5f62: push   rax
    0x27f5f63: mov    ebp,esi
    0x27f5f65: mov    rbx,rdi
    0x27f5f68: add    rbx,0x20
    0x27f5f6c: mov    rdi,rbx
    0x27f5f6f: call   1f60c00 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::size() const@plt>
    0x27f5f74: mov    ecx,eax
    0x27f5f76: mov    eax,0xffffffff
    0x27f5f7b: cmp    ecx,ebp
    0x27f5f7d: jbe    27f5f8b
    0x27f5f7f: mov    esi,ebp
    0x27f5f81: mov    rdi,rbx
    0x27f5f84: call   1e6b200 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::operator[](unsigned long) const@plt>
    0x27f5f89: mov    eax,DWORD PTR [rax]
    0x27f5f8b: add    rsp,0x8
    0x27f5f8f: pop    rbx
    0x27f5f90: pop    rbp
    0x27f5f91: ret
    */
    throw "TODO: reconstruct 0x27f5f60";
}
// XP2 pending 0x27f4aa0
void GameCore::Cache::Map::Player::Visibility::Instance::FillRevealedCache(const GameCore::Map::Player::Visibility::Instance * pkVisibility, GameCore::Map::Player::Visibility::VisibilityGroup eGroup, bool * pkBuffer, uint uiBufferElementSize) {
    /* XP2 assembly
    0x27f4aa0: push   r14
    0x27f4aa2: push   rbx
    0x27f4aa3: push   rax
    0x27f4aa4: mov    r14,rdx
    0x27f4aa7: mov    ebx,DWORD PTR [rdi+0xb8]
    0x27f4aad: cmp    ebx,ecx
    0x27f4aaf: cmovae ebx,ecx
    0x27f4ab2: call   1ea61f0 <GameCore::Map::Player::Visibility::Instance::GetGroupRevealedStateArray(GameCore::Map::Player::Visibility::VisibilityGroup) const@plt>
    0x27f4ab7: mov    rdi,rax
    0x27f4aba: call   1f02b50 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x27f4abf: mov    rdi,r14
    0x27f4ac2: mov    rsi,rax
    0x27f4ac5: mov    rdx,rbx
    0x27f4ac8: add    rsp,0x8
    0x27f4acc: pop    rbx
    0x27f4acd: pop    r14
    0x27f4acf: jmp    1e25e30 <memcpy@plt>
    */
    throw "TODO: reconstruct 0x27f4aa0";
}
// XP2 pending 0x27f4ae0
void GameCore::Cache::Map::Player::Visibility::Instance::FillLayerCache(const GameCore::Map::Player::Visibility::Instance * pkVisibility, GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiLayerIndex, GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType * pkBuffer, uint uiBufferSize) {
    /* XP2 assembly
    0x27f4ae0: push   rbp
    0x27f4ae1: push   r15
    0x27f4ae3: push   r14
    0x27f4ae5: push   r13
    0x27f4ae7: push   r12
    0x27f4ae9: push   rbx
    0x27f4aea: push   rax
    0x27f4aeb: mov    r14d,r8d
    0x27f4aee: mov    r15,rcx
    0x27f4af1: mov    r12d,edx
    0x27f4af4: mov    ebx,esi
    0x27f4af6: mov    r13,rdi
    0x27f4af9: test   r15,r15
    0x27f4afc: je     27f4b88
    0x27f4b02: mov    rdi,r13
    0x27f4b05: mov    esi,ebx
    0x27f4b07: mov    edx,r12d
    0x27f4b0a: call   1e73ed0 <GameCore::Map::Player::Visibility::Instance::GetLayerIndex(GameCore::Map::Player::Visibility::VisibilityGroup, unsigned int) const@plt>
    0x27f4b0f: mov    rbp,rax
    0x27f4b12: test   rbp,rbp
    0x27f4b15: je     27f4b2a
    0x27f4b17: mov    rdi,rbp
    0x27f4b1a: call   1e50040 <GameCore::Map::Player::Visibility::Instance::Layer::IsInitialized() const@plt>
    0x27f4b1f: cmp    ebx,0x1
    0x27f4b22: jne    27f4b44
    0x27f4b24: test   al,al
    0x27f4b26: je     27f4b2f
    0x27f4b28: jmp    27f4b44
    0x27f4b2a: cmp    ebx,0x1
    0x27f4b2d: jne    27f4b88
    0x27f4b2f: xor    esi,esi
    0x27f4b31: mov    rdi,r13
    0x27f4b34: mov    edx,r12d
    0x27f4b37: call   1e73ed0 <GameCore::Map::Player::Visibility::Instance::GetLayerIndex(GameCore::Map::Player::Visibility::VisibilityGroup, unsigned int) const@plt>
    0x27f4b3c: mov    rbp,rax
    0x27f4b3f: test   rbp,rbp
    0x27f4b42: je     27f4b88
    0x27f4b44: mov    rdi,rbp
    0x27f4b47: call   1e50040 <GameCore::Map::Player::Visibility::Instance::Layer::IsInitialized() const@plt>
    0x27f4b4c: test   al,al
    0x27f4b4e: je     27f4b88
    0x27f4b50: mov    rdi,rbp
    0x27f4b53: call   1ef2510 <GameCore::Map::Player::Visibility::Instance::Layer::GetSize() const@plt>
    0x27f4b58: cmp    eax,r14d
    0x27f4b5b: jae    27f4b68
    0x27f4b5d: mov    rdi,rbp
    0x27f4b60: call   1ef2510 <GameCore::Map::Player::Visibility::Instance::Layer::GetSize() const@plt>
    0x27f4b65: mov    r14d,eax
    0x27f4b68: mov    rsi,QWORD PTR [rbp+0x10]
    0x27f4b6c: mov    edx,r14d
    0x27f4b6f: add    rdx,rdx
    0x27f4b72: mov    rdi,r15
    0x27f4b75: add    rsp,0x8
    0x27f4b79: pop    rbx
    0x27f4b7a: pop    r12
    0x27f4b7c: pop    r13
    0x27f4b7e: pop    r14
    0x27f4b80: pop    r15
    0x27f4b82: pop    rbp
    0x27f4b83: jmp    1e25e30 <memcpy@plt>
    0x27f4b88: add    rsp,0x8
    0x27f4b8c: pop    rbx
    0x27f4b8d: pop    r12
    0x27f4b8f: pop    r13
    0x27f4b91: pop    r14
    0x27f4b93: pop    r15
    0x27f4b95: pop    rbp
    0x27f4b96: ret
    */
    throw "TODO: reconstruct 0x27f4ae0";
}
// XP2 pending 0x27f4dd0
GameCore::Cache::Map::Player::Visibility::Instance::Layer & GameCore::Cache::Map::Player::Visibility::Instance::GetLayer(uint uiLayerID) {
    /* XP2 assembly
    0x27f4dd0: push   rbp
    0x27f4dd1: push   r15
    0x27f4dd3: push   r14
    0x27f4dd5: push   rbx
    0x27f4dd6: sub    rsp,0x18
    0x27f4dda: mov    ebp,esi
    0x27f4ddc: mov    r14,rdi
    0x27f4ddf: lea    r15,[r14+0x20]
    0x27f4de3: mov    rdi,r15
    0x27f4de6: call   1e83cc0 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::begin()@plt>
    0x27f4deb: mov    rbx,rax
    0x27f4dee: jmp    27f4df4
    0x27f4df0: add    rbx,0x18
    0x27f4df4: mov    rdi,r15
    0x27f4df7: call   1ee0e40 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::end()@plt>
    0x27f4dfc: cmp    rbx,rax
    0x27f4dff: je     27f4e07
    0x27f4e01: cmp    DWORD PTR [rbx],ebp
    0x27f4e03: jne    27f4df0
    0x27f4e05: jmp    27f4e62
    0x27f4e07: mov    rbx,rsp
    0x27f4e0a: mov    rdi,rbx
    0x27f4e0d: mov    esi,ebp
    0x27f4e0f: call   1f140e0 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::Layer(unsigned int)@plt>
    0x27f4e14: mov    rdi,r15
    0x27f4e17: mov    rsi,rbx
    0x27f4e1a: call   1e35ef0 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::push_back(GameCore::Cache::Map::Player::Visibility::Instance::Layer&&)@plt>
    0x27f4e1f: mov    rdi,rsp
    0x27f4e22: call   1f20f80 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::~Layer()@plt>
    0x27f4e27: mov    rdi,r15
    0x27f4e2a: call   1f60c00 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::size() const@plt>
    0x27f4e2f: mov    ebx,eax
    0x27f4e31: add    ebx,0xffffffff
    0x27f4e34: mov    rdi,r15
    0x27f4e37: call   1f08b90 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::back()@plt>
    0x27f4e3c: mov    DWORD PTR [rax+0x4],ebx
    0x27f4e3f: mov    rdi,r15
    0x27f4e42: call   1f08b90 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::back()@plt>
    0x27f4e47: mov    esi,DWORD PTR [r14+0x4]
    0x27f4e4b: mov    edx,DWORD PTR [r14+0x8]
    0x27f4e4f: mov    rdi,rax
    0x27f4e52: call   1f35860 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::Initialize(unsigned int, unsigned int)@plt>
    0x27f4e57: mov    rdi,r15
    0x27f4e5a: call   1f08b90 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::back()@plt>
    0x27f4e5f: mov    rbx,rax
    0x27f4e62: mov    rax,rbx
    0x27f4e65: add    rsp,0x18
    0x27f4e69: pop    rbx
    0x27f4e6a: pop    r14
    0x27f4e6c: pop    r15
    0x27f4e6e: pop    rbp
    0x27f4e6f: ret
    0x27f4e70: mov    rbx,rax
    0x27f4e73: mov    rdi,rsp
    0x27f4e76: call   1f20f80 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::~Layer()@plt>
    0x27f4e7b: mov    rdi,rbx
    0x27f4e7e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27f4dd0";
}
// XP2 pending 0x27f5f10
const GameCore::Cache::Map::Player::Visibility::Instance::Layer * GameCore::Cache::Map::Player::Visibility::Instance::GetLayerIndex(uint uiLayerIndex) const {
    /* XP2 assembly
    0x27f5f10: push   rbp
    0x27f5f11: push   rbx
    0x27f5f12: push   rax
    0x27f5f13: mov    ebp,esi
    0x27f5f15: mov    rbx,rdi
    0x27f5f18: add    rbx,0x20
    0x27f5f1c: mov    rdi,rbx
    0x27f5f1f: call   1f60c00 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::size() const@plt>
    0x27f5f24: cmp    eax,ebp
    0x27f5f26: jbe    27f5f34
    0x27f5f28: mov    esi,ebp
    0x27f5f2a: mov    rdi,rbx
    0x27f5f2d: call   1e6b200 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::operator[](unsigned long) const@plt>
    0x27f5f32: jmp    27f5f36
    0x27f5f34: xor    eax,eax
    0x27f5f36: add    rsp,0x8
    0x27f5f3a: pop    rbx
    0x27f5f3b: pop    rbp
    0x27f5f3c: ret
    */
    throw "TODO: reconstruct 0x27f5f10";
}
// XP2 pending 0x27f4ed0
const GameCore::Cache::Map::Player::Visibility::Instance::Layer * GameCore::Cache::Map::Player::Visibility::Instance::FindLayer(uint uiLayerID) const {
    /* XP2 assembly
    0x27f4ed0: push   rbp
    0x27f4ed1: push   r14
    0x27f4ed3: push   rbx
    0x27f4ed4: mov    r14d,esi
    0x27f4ed7: mov    rbp,rdi
    0x27f4eda: add    rbp,0x20
    0x27f4ede: mov    rdi,rbp
    0x27f4ee1: call   1e58fa0 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::begin() const@plt>
    0x27f4ee6: mov    rbx,rax
    0x27f4ee9: jmp    27f4ef4
    0x27f4eeb: nop    DWORD PTR [rax+rax*1+0x0]
    0x27f4ef0: add    rbx,0x18
    0x27f4ef4: mov    rdi,rbp
    0x27f4ef7: call   1e1c0e0 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::end() const@plt>
    0x27f4efc: cmp    rbx,rax
    0x27f4eff: je     27f4f08
    0x27f4f01: cmp    DWORD PTR [rbx],r14d
    0x27f4f04: jne    27f4ef0
    0x27f4f06: jmp    27f4f0a
    0x27f4f08: xor    ebx,ebx
    0x27f4f0a: mov    rax,rbx
    0x27f4f0d: pop    rbx
    0x27f4f0e: pop    r14
    0x27f4f10: pop    rbp
    0x27f4f11: ret
    */
    throw "TODO: reconstruct 0x27f4ed0";
}
// XP2 pending 0x27f5030
GameCore::Cache::Map::Player::Visibility::Instance::Layer * GameCore::Cache::Map::Player::Visibility::Instance::FindLayer(uint uiLayerID) {
    /* XP2 assembly
    0x27f5030: push   rbp
    0x27f5031: push   r14
    0x27f5033: push   rbx
    0x27f5034: mov    r14d,esi
    0x27f5037: mov    rbp,rdi
    0x27f503a: add    rbp,0x20
    0x27f503e: mov    rdi,rbp
    0x27f5041: call   1e83cc0 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::begin()@plt>
    0x27f5046: mov    rbx,rax
    0x27f5049: jmp    27f5054
    0x27f504b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27f5050: add    rbx,0x18
    0x27f5054: mov    rdi,rbp
    0x27f5057: call   1ee0e40 <Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >::end()@plt>
    0x27f505c: cmp    rbx,rax
    0x27f505f: je     27f5068
    0x27f5061: cmp    DWORD PTR [rbx],r14d
    0x27f5064: jne    27f5050
    0x27f5066: jmp    27f506a
    0x27f5068: xor    ebx,ebx
    0x27f506a: mov    rax,rbx
    0x27f506d: pop    rbx
    0x27f506e: pop    r14
    0x27f5070: pop    rbp
    0x27f5071: ret
    */
    throw "TODO: reconstruct 0x27f5030";
}
// XP2 pending 0x27bdae0
void GameCore::Cache::Map::Player::Visibility::Instance::SetRevealed(uint uiPlotIndex, bool bState) {
    /* XP2 assembly
    0x27bdae0: mov    rax,QWORD PTR [rdi+0x18]
    0x27bdae4: mov    ecx,esi
    0x27bdae6: mov    BYTE PTR [rax+rcx*1],dl
    0x27bdae9: ret
    */
    throw "TODO: reconstruct 0x27bdae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::Player::Visibility::Instance::Layer
// XP2 pending 0x27f5290
GameCore::Cache::Map::Player::Visibility::Instance::Layer::Layer(uint id) {
    /* XP2 assembly
    0x27f5290: mov    DWORD PTR [rdi],esi
    0x27f5292: mov    eax,0xffffffff
    0x27f5297: mov    QWORD PTR [rdi+0x4],rax
    0x27f529b: mov    QWORD PTR [rdi+0x10],0x0
    0x27f52a3: ret
    */
    throw "TODO: reconstruct 0x27f5290";
}
// XP2 pending 0x27f49d0
GameCore::Cache::Map::Player::Visibility::Instance::Layer::~Layer() {
    /* XP2 assembly
    0x27f49d0: jmp    1ee1590 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::Destroy()@plt>
    */
    throw "TODO: reconstruct 0x27f49d0";
}
// XP2 pending 0x27f4c30
void GameCore::Cache::Map::Player::Visibility::Instance::Layer::Initialize(uint uiPlotCount, uint uiGridWidth) {
    /* XP2 assembly
    0x27f4c30: push   rbp
    0x27f4c31: push   r14
    0x27f4c33: push   rbx
    0x27f4c34: mov    r14d,edx
    0x27f4c37: mov    ebp,esi
    0x27f4c39: mov    rbx,rdi
    0x27f4c3c: cmp    DWORD PTR [rbx+0x8],ebp
    0x27f4c3f: je     27f4c49
    0x27f4c41: mov    rdi,rbx
    0x27f4c44: call   1ee1590 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::Destroy()@plt>
    0x27f4c49: mov    DWORD PTR [rbx+0x8],ebp
    0x27f4c4c: mov    DWORD PTR [rbx+0xc],r14d
    0x27f4c50: test   ebp,ebp
    0x27f4c52: je     27f4c9d
    0x27f4c54: cmp    QWORD PTR [rbx+0x10],0x0
    0x27f4c59: jne    27f4c89
    0x27f4c5b: mov    r14d,ebp
    0x27f4c5e: add    r14,r14
    0x27f4c61: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27f4c66: lea    rdx,[rip+0x720b6a]        # 2f157d7 <typeinfo name for GameCore::Cache::PlayerTreasury::EventStream::Manager+0x37>
    0x27f4c6d: mov    ecx,0x59
    0x27f4c72: mov    r8d,0x33
    0x27f4c78: xor    r9d,r9d
    0x27f4c7b: mov    rdi,r14
    0x27f4c7e: mov    esi,eax
    0x27f4c80: call   1e80930 <operator new[](unsigned long, int, char const*, int, int, int)@plt>
    0x27f4c85: mov    QWORD PTR [rbx+0x10],rax
    0x27f4c89: mov    rdi,QWORD PTR [rbx+0x10]
    0x27f4c8d: mov    edx,ebp
    0x27f4c8f: add    rdx,rdx
    0x27f4c92: xor    esi,esi
    0x27f4c94: pop    rbx
    0x27f4c95: pop    r14
    0x27f4c97: pop    rbp
    0x27f4c98: jmp    1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x27f4c9d: pop    rbx
    0x27f4c9e: pop    r14
    0x27f4ca0: pop    rbp
    0x27f4ca1: ret
    */
    throw "TODO: reconstruct 0x27f4c30";
}
// XP2 pending 0x27f49e0
void GameCore::Cache::Map::Player::Visibility::Instance::Layer::Destroy() {
    /* XP2 assembly
    0x27f49e0: push   rbx
    0x27f49e1: mov    rbx,rdi
    0x27f49e4: mov    rdi,QWORD PTR [rbx+0x10]
    0x27f49e8: test   rdi,rdi
    0x27f49eb: je     27f49f2
    0x27f49ed: call   1ed8620 <operator delete[](void*)@plt>
    0x27f49f2: mov    QWORD PTR [rbx+0x10],0x0
    0x27f49fa: mov    DWORD PTR [rbx+0x8],0x0
    0x27f4a01: pop    rbx
    0x27f4a02: ret
    */
    throw "TODO: reconstruct 0x27f49e0";
}
// XP2 pending 0x27f5e70
uint GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetIndex() const {
    /* XP2 assembly
    0x27f5e70: mov    eax,DWORD PTR [rdi+0x4]
    0x27f5e73: ret
    */
    throw "TODO: reconstruct 0x27f5e70";
}
// XP2 pending 0x2799700
GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(uint uiPlotIndex) const {
    /* XP2 assembly
    0x2799700: mov    rax,QWORD PTR [rdi+0x10]
    0x2799704: mov    ecx,esi
    0x2799706: movzx  eax,WORD PTR [rax+rcx*2]
    0x279970a: ret
    */
    throw "TODO: reconstruct 0x2799700";
}
// XP2 pending 0x27bdad0
void GameCore::Cache::Map::Player::Visibility::Instance::Layer::SetCount(uint uiPlotIndex, GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType eValue) {
    /* XP2 assembly
    0x27bdad0: mov    rax,QWORD PTR [rdi+0x10]
    0x27bdad4: mov    ecx,esi
    0x27bdad6: mov    WORD PTR [rax+rcx*2],dx
    0x27bdada: ret
    */
    throw "TODO: reconstruct 0x27bdad0";
}
// XP2 pending 0x27aa900
const GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType * GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetEntry(uint uiPlotIndex) const {
    /* XP2 assembly
    0x27aa900: mov    eax,esi
    0x27aa902: add    rax,rax
    0x27aa905: add    rax,QWORD PTR [rdi+0x10]
    0x27aa909: ret
    */
    throw "TODO: reconstruct 0x27aa900";
}
#endif // XP2 scaffold
