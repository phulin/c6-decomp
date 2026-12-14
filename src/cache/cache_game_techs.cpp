
#if 0 // XP2 scaffold
// GameCore::Cache::Game::Techs
// XP2 pending 0x2769ed0
GameCore::Cache::Game::Techs::Techs() {
    /* XP2 assembly
    0x2769ed0: jmp    1f2fcd0 <GameCore::Cache::Game::Techs::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2769ed0";
}
// XP2 pending 0x2769ee0
GameCore::Cache::Game::Techs::~Techs() {
    /* XP2 assembly
    0x2769ee0: jmp    1e0e290 <GameCore::Cache::Game::Techs::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2769ee0";
}
// XP2 pending 0x2769f00
void GameCore::Cache::Game::Techs::Initialize(const GameCore::Game::Techs * pkGameTechs, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2769f00: mov    rax,rdi
    0x2769f03: xor    edx,edx
    0x2769f05: mov    rdi,rsi
    0x2769f08: mov    rsi,rax
    0x2769f0b: jmp    1f82f30 <GameCore::Cache::Game::Techs::Fill(GameCore::Game::Techs const*, GameCore::Cache::Game::Techs::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2769f00";
}
// XP2 pending 0x2769fe0
void GameCore::Cache::Game::Techs::Uninitialize() {
    /* XP2 assembly
    0x2769fe0: ret
    */
    throw "TODO: reconstruct 0x2769fe0";
}
// XP2 pending 0x2769ff0
void GameCore::Cache::Game::Techs::Update(const GameCore::Game::Techs * pkGameTechs, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2769ff0: push   r14
    0x2769ff2: push   rbx
    0x2769ff3: push   rax
    0x2769ff4: mov    rbx,rsi
    0x2769ff7: mov    r14,rdi
    0x2769ffa: test   ecx,ecx
    0x2769ffc: je     276a006
    0x2769ffe: mov    rdi,rbx
    0x276a001: call   1f6e930 <GameCore::Cache::Game::Techs::Check(GameCore::Game::Techs const*, GameCore::Cache::Game::Techs::Values const&)@plt>
    0x276a006: xor    edx,edx
    0x276a008: mov    rdi,rbx
    0x276a00b: mov    rsi,r14
    0x276a00e: add    rsp,0x8
    0x276a012: pop    rbx
    0x276a013: pop    r14
    0x276a015: jmp    1f82f30 <GameCore::Cache::Game::Techs::Fill(GameCore::Game::Techs const*, GameCore::Cache::Game::Techs::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2769ff0";
}
// XP2 pending 0x276a070
bool GameCore::Cache::Game::Techs::HasTech(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x276a070: push   rax
    0x276a071: call   1e7e100 <GameCore::Cache::Game::Techs::GetTechNode(GameCore::TechTypes) const@plt>
    0x276a076: test   rax,rax
    0x276a079: setne  al
    0x276a07c: pop    rcx
    0x276a07d: ret
    */
    throw "TODO: reconstruct 0x276a070";
}
// XP2 pending 0x276a0d0
uint GameCore::Cache::Game::Techs::GetNumTechs() const {
    /* XP2 assembly
    0x276a0d0: push   rax
    0x276a0d1: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x276a0d6: mov    rdi,rax
    0x276a0d9: pop    rax
    0x276a0da: jmp    1e4c6d0 <GameCore::Game::Techs::GetNumTechs() const@plt>
    */
    throw "TODO: reconstruct 0x276a0d0";
}
// XP2 pending 0x276a0e0
int GameCore::Cache::Game::Techs::GetTechCost(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x276a0e0: push   rbx
    0x276a0e1: mov    ebx,esi
    0x276a0e3: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x276a0e8: mov    edx,0x1
    0x276a0ed: mov    rdi,rax
    0x276a0f0: mov    esi,ebx
    0x276a0f2: pop    rbx
    0x276a0f3: jmp    1f4cff0 <GameCore::Game::Techs::GetTechCost(GameCore::TechTypes, bool) const@plt>
    */
    throw "TODO: reconstruct 0x276a0e0";
}
// XP2 pending 0x276a100
const GameCore::Cache::Game::TechList & GameCore::Cache::Game::Techs::GetTechPrerequisites(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x276a100: push   rbx
    0x276a101: mov    ebx,esi
    0x276a103: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x276a108: mov    rdi,rax
    0x276a10b: mov    esi,ebx
    0x276a10d: call   1e47180 <GameCore::Game::Techs::GetTechPrerequisites(GameCore::TechTypes) const@plt>
    0x276a112: pop    rbx
    0x276a113: ret
    */
    throw "TODO: reconstruct 0x276a100";
}
// XP2 pending 0x276a120
const GameCore::Cache::Game::TechList & GameCore::Cache::Game::Techs::GetActiveTechs() const {
    /* XP2 assembly
    0x276a120: push   rax
    0x276a121: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x276a126: mov    rdi,rax
    0x276a129: call   1e95950 <GameCore::Game::Techs::GetActiveTechs() const@plt>
    0x276a12e: pop    rcx
    0x276a12f: ret
    */
    throw "TODO: reconstruct 0x276a120";
}
// XP2 pending 0x276a0c0
const GameCore::Cache::Game::Techs::TechNodeList & GameCore::Cache::Game::Techs::GetActiveTechNodes() const {
    /* XP2 assembly
    0x276a0c0: mov    rax,rdi
    0x276a0c3: ret
    */
    throw "TODO: reconstruct 0x276a0c0";
}
// XP2 pending 0x2769f10
void GameCore::Cache::Game::Techs::Fill(const GameCore::Game::Techs * pkGameTechs, GameCore::Cache::Game::Techs::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2769f10: push   rbp
    0x2769f11: push   r15
    0x2769f13: push   r14
    0x2769f15: push   r13
    0x2769f17: push   r12
    0x2769f19: push   rbx
    0x2769f1a: push   rax
    0x2769f1b: mov    rbx,rsi
    0x2769f1e: mov    r14,rdi
    0x2769f21: test   r14,r14
    0x2769f24: je     2769fc5
    0x2769f2a: mov    rdi,r14
    0x2769f2d: call   1e4c6d0 <GameCore::Game::Techs::GetNumTechs() const@plt>
    0x2769f32: mov    rdi,rbx
    0x2769f35: mov    esi,eax
    0x2769f37: call   1f33460 <eastl::vector<GameCore::GameTechs::Reflection::TechNode1, eastl::allocator>::resize(unsigned int)@plt>
    0x2769f3c: mov    rdi,rbx
    0x2769f3f: call   1e7d340 <eastl::vector<GameCore::GameTechs::Reflection::TechNode1, eastl::allocator>::data()@plt>
    0x2769f44: mov    r15,rax
    0x2769f47: mov    rdi,r14
    0x2769f4a: call   1e2f8d0 <GameCore::Game::Techs::begin() const@plt>
    0x2769f4f: mov    rbx,rax
    0x2769f52: mov    rdi,r14
    0x2769f55: call   1ebbc70 <GameCore::Game::Techs::end() const@plt>
    0x2769f5a: mov    r12,rax
    0x2769f5d: cmp    rbx,r12
    0x2769f60: je     2769fc5
    0x2769f62: mov    r13,rsp
    0x2769f65: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2769f70: mov    esi,DWORD PTR [rbx]
    0x2769f72: mov    rdi,r14
    0x2769f75: call   1ef58f0 <GameCore::Game::Techs::GetTechNode(GameCore::TechTypes) const@plt>
    0x2769f7a: mov    rbp,rax
    0x2769f7d: test   rbp,rbp
    0x2769f80: je     2769fbc
    0x2769f82: mov    rdi,rbp
    0x2769f85: call   1eeedc0 <GameCore::Game::TechNode::GetType() const@plt>
    0x2769f8a: mov    DWORD PTR [r15],eax
    0x2769f8d: mov    rdi,r13
    0x2769f90: mov    rsi,rbp
    0x2769f93: call   1e27ed0 <GameCore::Game::TechNode::GetCost() const@plt>
    0x2769f98: lea    rdi,[r15+0x4]
    0x2769f9c: mov    rsi,r13
    0x2769f9f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2769fa4: mov    rdi,rbp
    0x2769fa7: call   1f13aa0 <GameCore::Game::TechNode::GetPrereqs() const@plt>
    0x2769fac: lea    rdi,[r15+0x8]
    0x2769fb0: mov    rsi,rax
    0x2769fb3: call   1e872e0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator=(eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    0x2769fb8: add    r15,0x28
    0x2769fbc: add    rbx,0x4
    0x2769fc0: cmp    r12,rbx
    0x2769fc3: jne    2769f70
    0x2769fc5: add    rsp,0x8
    0x2769fc9: pop    rbx
    0x2769fca: pop    r12
    0x2769fcc: pop    r13
    0x2769fce: pop    r14
    0x2769fd0: pop    r15
    0x2769fd2: pop    rbp
    0x2769fd3: ret
    */
    throw "TODO: reconstruct 0x2769f10";
}
// XP2 pending 0x276a020
void GameCore::Cache::Game::Techs::Check(const GameCore::Game::Techs * pkGameTechs, const GameCore::Cache::Game::Techs::Values & kValues) {
    /* XP2 assembly
    0x276a020: push   r14
    0x276a022: push   rbx
    0x276a023: sub    rsp,0x28
    0x276a027: mov    rbx,rdi
    0x276a02a: lea    r14,[rsp+0x8]
    0x276a02f: mov    rdi,r14
    0x276a032: call   1f2fcd0 <GameCore::Cache::Game::Techs::Values::Values()@plt>
    0x276a037: xor    edx,edx
    0x276a039: mov    rdi,rbx
    0x276a03c: mov    rsi,r14
    0x276a03f: call   1f82f30 <GameCore::Cache::Game::Techs::Fill(GameCore::Game::Techs const*, GameCore::Cache::Game::Techs::Values&, bool)@plt>
    0x276a044: lea    rdi,[rsp+0x8]
    0x276a049: call   1e0e290 <GameCore::Cache::Game::Techs::Values::~Values()@plt>
    0x276a04e: add    rsp,0x28
    0x276a052: pop    rbx
    0x276a053: pop    r14
    0x276a055: ret
    0x276a056: mov    rbx,rax
    0x276a059: lea    rdi,[rsp+0x8]
    0x276a05e: call   1e0e290 <GameCore::Cache::Game::Techs::Values::~Values()@plt>
    0x276a063: mov    rdi,rbx
    0x276a066: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x276a020";
}
// XP2 pending 0x276a080
const GameCore::Cache::Game::Techs::TechNode * GameCore::Cache::Game::Techs::GetTechNode(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x276a080: push   rbp
    0x276a081: push   r14
    0x276a083: push   rbx
    0x276a084: mov    ebx,esi
    0x276a086: mov    r14,rdi
    0x276a089: cmp    ebx,0xffffffff
    0x276a08c: je     276a0b5
    0x276a08e: mov    edi,ebx
    0x276a090: call   1f8f060 <GameCore::Types::GetIndex(GameCore::TechTypes)@plt>
    0x276a095: mov    ebp,eax
    0x276a097: test   ebp,ebp
    0x276a099: js     276a0b5
    0x276a09b: mov    rdi,r14
    0x276a09e: call   1ed25f0 <eastl::vector<GameCore::GameTechs::Reflection::TechNode1, eastl::allocator>::size() const@plt>
    0x276a0a3: cmp    ebp,eax
    0x276a0a5: jge    276a0b5
    0x276a0a7: mov    rdi,r14
    0x276a0aa: mov    esi,ebp
    0x276a0ac: call   1ee3c80 <eastl::vector<GameCore::GameTechs::Reflection::TechNode1, eastl::allocator>::at(unsigned int) const@plt>
    0x276a0b1: cmp    DWORD PTR [rax],ebx
    0x276a0b3: je     276a0b7
    0x276a0b5: xor    eax,eax
    0x276a0b7: pop    rbx
    0x276a0b8: pop    r14
    0x276a0ba: pop    rbp
    0x276a0bb: ret
    */
    throw "TODO: reconstruct 0x276a080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Techs::Values
// XP2 pending 0x276a130
GameCore::Cache::Game::Techs::Values::Values() {
    /* XP2 assembly
    0x276a130: jmp    1e2b9c0 <eastl::vector<GameCore::GameTechs::Reflection::TechNode1, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x276a130";
}
// XP2 pending 0x276a140
GameCore::Cache::Game::Techs::Values::~Values() {
    /* XP2 assembly
    0x276a140: jmp    1ebbbd0 <eastl::vector<GameCore::GameTechs::Reflection::TechNode1, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x276a140";
}
// XP2 pending 0x2769ef0
bool GameCore::Cache::Game::Techs::Values::operator==(const GameCore::Cache::Game::Techs::Values & rhs) const {
    /* XP2 assembly
    0x2769ef0: jmp    1fad910 <bool eastl::operator==<GameCore::GameTechs::Reflection::TechNode1, eastl::allocator>(eastl::vector<GameCore::GameTechs::Reflection::TechNode1, eastl::allocator> const&, eastl::vector<GameCore::GameTechs::Reflection::TechNode1, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x2769ef0";
}
#endif // XP2 scaffold
