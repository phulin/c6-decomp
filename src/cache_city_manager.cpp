
#if 0 // XP2 scaffold
// GameCore::Cache::City::Manager
// XP2 pending 0x271c100
const GameCore::Cache::City::Instance * GameCore::Cache::City::Manager::GetCity(const GameCore::Player::ComponentID & kCityID) {
    /* XP2 assembly
    0x271c100: push   r14
    0x271c102: push   rbx
    0x271c103: push   rax
    0x271c104: mov    rbx,rdi
    0x271c107: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x271c10c: test   al,al
    0x271c10e: je     271c161
    0x271c110: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x271c115: mov    r14,rax
    0x271c118: mov    rdi,rbx
    0x271c11b: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x271c120: mov    rdi,r14
    0x271c123: mov    esi,eax
    0x271c125: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x271c12a: test   al,al
    0x271c12c: je     271c161
    0x271c12e: mov    rdi,rbx
    0x271c131: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x271c136: mov    edi,eax
    0x271c138: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x271c13d: mov    rdi,rax
    0x271c140: call   1e060e0 <GameCore::Cache::Player::Instance::GetCities() const@plt>
    0x271c145: mov    r14,rax
    0x271c148: mov    rdi,rbx
    0x271c14b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x271c150: mov    rdi,r14
    0x271c153: mov    esi,eax
    0x271c155: add    rsp,0x8
    0x271c159: pop    rbx
    0x271c15a: pop    r14
    0x271c15c: jmp    1e0f920 <GameCore::Cache::Player::Cities::Find(unsigned int) const@plt>
    0x271c161: xor    eax,eax
    0x271c163: add    rsp,0x8
    0x271c167: pop    rbx
    0x271c168: pop    r14
    0x271c16a: ret
    */
    throw "TODO: reconstruct 0x271c100";
}
// XP2 pending 0x271c170
const GameCore::Cache::City::Instance * GameCore::Cache::City::Manager::GetCityAt(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x271c170: push   r14
    0x271c172: push   rbx
    0x271c173: push   rax
    0x271c174: mov    rbx,rdi
    0x271c177: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x271c17c: test   al,al
    0x271c17e: je     271c1df
    0x271c180: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x271c185: mov    rcx,QWORD PTR [rax]
    0x271c188: mov    rdi,rax
    0x271c18b: call   QWORD PTR [rcx+0xd0]
    0x271c191: mov    r14,rsp
    0x271c194: mov    rdi,r14
    0x271c197: mov    rsi,rax
    0x271c19a: mov    rdx,rbx
    0x271c19d: call   1e1a5f0 <GameCore::Map::CityContainer::GetCity(GameCore::PlotCoord const&) const@plt>
    0x271c1a2: mov    rdi,r14
    0x271c1a5: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x271c1aa: test   al,al
    0x271c1ac: je     271c1df
    0x271c1ae: mov    r14,rsp
    0x271c1b1: mov    rdi,r14
    0x271c1b4: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x271c1b9: mov    edi,eax
    0x271c1bb: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x271c1c0: mov    rdi,rax
    0x271c1c3: call   1e060e0 <GameCore::Cache::Player::Instance::GetCities() const@plt>
    0x271c1c8: mov    rbx,rax
    0x271c1cb: mov    rdi,r14
    0x271c1ce: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x271c1d3: mov    rdi,rbx
    0x271c1d6: mov    esi,eax
    0x271c1d8: call   1e0f920 <GameCore::Cache::Player::Cities::Find(unsigned int) const@plt>
    0x271c1dd: jmp    271c1e1
    0x271c1df: xor    eax,eax
    0x271c1e1: add    rsp,0x8
    0x271c1e5: pop    rbx
    0x271c1e6: pop    r14
    0x271c1e8: ret
    */
    throw "TODO: reconstruct 0x271c170";
}
// XP2 pending 0x271c1f0
const GameCore::Cache::District::Instance * GameCore::Cache::City::Manager::GetDistrict(const GameCore::Player::ComponentID & kDistrictID) {
    /* XP2 assembly
    0x271c1f0: push   r14
    0x271c1f2: push   rbx
    0x271c1f3: push   rax
    0x271c1f4: mov    rbx,rdi
    0x271c1f7: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x271c1fc: test   al,al
    0x271c1fe: je     271c251
    0x271c200: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x271c205: mov    r14,rax
    0x271c208: mov    rdi,rbx
    0x271c20b: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x271c210: mov    rdi,r14
    0x271c213: mov    esi,eax
    0x271c215: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x271c21a: test   al,al
    0x271c21c: je     271c251
    0x271c21e: mov    rdi,rbx
    0x271c221: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x271c226: mov    edi,eax
    0x271c228: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x271c22d: mov    rdi,rax
    0x271c230: call   1ede8c0 <GameCore::Cache::Player::Instance::GetDistricts() const@plt>
    0x271c235: mov    r14,rax
    0x271c238: mov    rdi,rbx
    0x271c23b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x271c240: mov    rdi,r14
    0x271c243: mov    esi,eax
    0x271c245: add    rsp,0x8
    0x271c249: pop    rbx
    0x271c24a: pop    r14
    0x271c24c: jmp    1ec0720 <GameCore::Cache::Player::Districts::Find(unsigned int) const@plt>
    0x271c251: xor    eax,eax
    0x271c253: add    rsp,0x8
    0x271c257: pop    rbx
    0x271c258: pop    r14
    0x271c25a: ret
    */
    throw "TODO: reconstruct 0x271c1f0";
}
// XP2 pending 0x271c260
const GameCore::Cache::District::Instance * GameCore::Cache::City::Manager::GetDistrictAt(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x271c260: push   r14
    0x271c262: push   rbx
    0x271c263: push   rax
    0x271c264: mov    rbx,rdi
    0x271c267: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x271c26c: test   al,al
    0x271c26e: je     271c2cf
    0x271c270: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x271c275: mov    rcx,QWORD PTR [rax]
    0x271c278: mov    rdi,rax
    0x271c27b: call   QWORD PTR [rcx+0xd0]
    0x271c281: mov    r14,rsp
    0x271c284: mov    rdi,r14
    0x271c287: mov    rsi,rax
    0x271c28a: mov    rdx,rbx
    0x271c28d: call   1e53cf0 <GameCore::Map::CityContainer::GetDistrict(GameCore::PlotCoord const&) const@plt>
    0x271c292: mov    rdi,r14
    0x271c295: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x271c29a: test   al,al
    0x271c29c: je     271c2cf
    0x271c29e: mov    r14,rsp
    0x271c2a1: mov    rdi,r14
    0x271c2a4: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x271c2a9: mov    edi,eax
    0x271c2ab: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x271c2b0: mov    rdi,rax
    0x271c2b3: call   1ede8c0 <GameCore::Cache::Player::Instance::GetDistricts() const@plt>
    0x271c2b8: mov    rbx,rax
    0x271c2bb: mov    rdi,r14
    0x271c2be: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x271c2c3: mov    rdi,rbx
    0x271c2c6: mov    esi,eax
    0x271c2c8: call   1ec0720 <GameCore::Cache::Player::Districts::Find(unsigned int) const@plt>
    0x271c2cd: jmp    271c2d1
    0x271c2cf: xor    eax,eax
    0x271c2d1: add    rsp,0x8
    0x271c2d5: pop    rbx
    0x271c2d6: pop    r14
    0x271c2d8: ret
    */
    throw "TODO: reconstruct 0x271c260";
}
// XP2 pending 0x271c2e0
const GameCore::Cache::District::Instance * GameCore::Cache::City::Manager::GetDistrictAt(uint uiPlotIndex) {
    /* XP2 assembly
    0x271c2e0: push   r14
    0x271c2e2: push   rbx
    0x271c2e3: push   rax
    0x271c2e4: mov    ebx,edi
    0x271c2e6: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x271c2eb: mov    rcx,QWORD PTR [rax]
    0x271c2ee: mov    rdi,rax
    0x271c2f1: call   QWORD PTR [rcx+0xd0]
    0x271c2f7: mov    r14,rsp
    0x271c2fa: mov    rdi,r14
    0x271c2fd: mov    rsi,rax
    0x271c300: mov    edx,ebx
    0x271c302: call   1ec11a0 <GameCore::Map::CityContainer::GetDistrict(unsigned int) const@plt>
    0x271c307: mov    rdi,r14
    0x271c30a: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x271c30f: test   al,al
    0x271c311: je     271c362
    0x271c313: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x271c318: mov    rbx,rax
    0x271c31b: mov    rdi,rsp
    0x271c31e: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x271c323: mov    rdi,rbx
    0x271c326: mov    esi,eax
    0x271c328: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x271c32d: test   al,al
    0x271c32f: je     271c362
    0x271c331: mov    r14,rsp
    0x271c334: mov    rdi,r14
    0x271c337: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x271c33c: mov    edi,eax
    0x271c33e: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x271c343: mov    rdi,rax
    0x271c346: call   1ede8c0 <GameCore::Cache::Player::Instance::GetDistricts() const@plt>
    0x271c34b: mov    rbx,rax
    0x271c34e: mov    rdi,r14
    0x271c351: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x271c356: mov    rdi,rbx
    0x271c359: mov    esi,eax
    0x271c35b: call   1ec0720 <GameCore::Cache::Player::Districts::Find(unsigned int) const@plt>
    0x271c360: jmp    271c364
    0x271c362: xor    eax,eax
    0x271c364: add    rsp,0x8
    0x271c368: pop    rbx
    0x271c369: pop    r14
    0x271c36b: ret
    */
    throw "TODO: reconstruct 0x271c2e0";
}
// XP2 pending 0x271c370
const GameCore::Cache::Map::Plot::CityAttributes & GameCore::Cache::City::Manager::GetAttributes(const GameCore::Cache::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x271c370: push   rax
    0x271c371: test   rdi,rdi
    0x271c374: je     271c37e
    0x271c376: mov    rax,QWORD PTR [rdi]
    0x271c379: call   QWORD PTR [rax+0x38]
    0x271c37c: pop    rcx
    0x271c37d: ret
    0x271c37e: lea    rax,[rip+0x14e3943]        # 3bffcc8 <vtable for GameCore::Map::Plot::CityAttributes+0x11d978>
    0x271c385: pop    rcx
    0x271c386: ret
    */
    throw "TODO: reconstruct 0x271c370";
}
// XP2 pending 0x271c390
const GameCore::Cache::Map::Plot::CityAttributes & GameCore::Cache::City::Manager::GetAttributes(int iPlotIndex) {
    /* XP2 assembly
    0x271c390: push   rbx
    0x271c391: mov    ebx,edi
    0x271c393: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x271c398: mov    rdi,rax
    0x271c39b: mov    esi,ebx
    0x271c39d: call   1e70180 <GameCore::Cache::Map::Instance::GetPlotByIndex(int) const@plt>
    0x271c3a2: test   rax,rax
    0x271c3a5: je     271c3b2
    0x271c3a7: mov    rcx,QWORD PTR [rax]
    0x271c3aa: mov    rdi,rax
    0x271c3ad: call   QWORD PTR [rcx+0x38]
    0x271c3b0: pop    rbx
    0x271c3b1: ret
    0x271c3b2: lea    rax,[rip+0x14e390f]        # 3bffcc8 <vtable for GameCore::Map::Plot::CityAttributes+0x11d978>
    0x271c3b9: pop    rbx
    0x271c3ba: ret
    */
    throw "TODO: reconstruct 0x271c390";
}
// XP2 pending 0x271c3c0
const GameCore::Cache::Map::Plot::CityAttributes & GameCore::Cache::City::Manager::GetAttributes(int x, int y) {
    /* XP2 assembly
    0x271c3c0: push   rbp
    0x271c3c1: push   rbx
    0x271c3c2: push   rax
    0x271c3c3: mov    ebx,esi
    0x271c3c5: mov    ebp,edi
    0x271c3c7: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x271c3cc: mov    rdi,rax
    0x271c3cf: mov    esi,ebp
    0x271c3d1: mov    edx,ebx
    0x271c3d3: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x271c3d8: mov    edi,eax
    0x271c3da: call   1e059b0 <GameCore::Cache::City::Manager::GetAttributes(int)@plt>
    0x271c3df: add    rsp,0x8
    0x271c3e3: pop    rbx
    0x271c3e4: pop    rbp
    0x271c3e5: ret
    */
    throw "TODO: reconstruct 0x271c3c0";
}
// XP2 pending 0x271c3f0
const GameCore::Cache::Map::Plot::CityAttributes & GameCore::Cache::City::Manager::GetAttributes(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x271c3f0: push   rbx
    0x271c3f1: mov    rbx,rdi
    0x271c3f4: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x271c3f9: mov    rdi,rax
    0x271c3fc: mov    rsi,rbx
    0x271c3ff: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x271c404: mov    edi,eax
    0x271c406: call   1e059b0 <GameCore::Cache::City::Manager::GetAttributes(int)@plt>
    0x271c40b: pop    rbx
    0x271c40c: ret
    */
    throw "TODO: reconstruct 0x271c3f0";
}
// XP2 pending 0x271c410
int GameCore::Cache::City::Manager::GetCityIndexFromPlot(const GameCore::Player::ComponentID & kCityID, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x271c410: push   rbp
    0x271c411: push   r15
    0x271c413: push   r14
    0x271c415: push   r13
    0x271c417: push   r12
    0x271c419: push   rbx
    0x271c41a: sub    rsp,0x18
    0x271c41e: mov    r14,rsi
    0x271c421: call   1eae990 <GameCore::Cache::City::Manager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x271c426: mov    rbx,rax
    0x271c429: test   rbx,rbx
    0x271c42c: je     271c497
    0x271c42e: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x271c433: mov    r15,rax
    0x271c436: lea    r12,[rsp+0x10]
    0x271c43b: mov    rdi,r12
    0x271c43e: mov    rsi,rbx
    0x271c441: call   1f3aca0 <GameCore::Cache::City::Instance::GetLocation() const@plt>
    0x271c446: lea    r13,[rsp+0x8]
    0x271c44b: mov    rdi,r13
    0x271c44e: mov    rsi,r14
    0x271c451: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x271c456: mov    rdi,r15
    0x271c459: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x271c45e: mov    r14d,eax
    0x271c461: mov    rdi,r15
    0x271c464: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x271c469: mov    ebp,eax
    0x271c46b: mov    rdi,r15
    0x271c46e: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x271c473: mov    ebx,eax
    0x271c475: mov    rdi,r15
    0x271c478: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x271c47d: movzx  r8d,bl
    0x271c481: movzx  r9d,al
    0x271c485: mov    rdi,r12
    0x271c488: mov    rsi,r13
    0x271c48b: mov    edx,r14d
    0x271c48e: mov    ecx,ebp
    0x271c490: call   1ea1280 <GameCore::City::CityHexspace::GetCityIndexFromPlot(GameCore::PlotCoord, GameCore::PlotCoord, int, int, bool, bool)@plt>
    0x271c495: jmp    271c49c
    0x271c497: mov    eax,0xffffffff
    0x271c49c: add    rsp,0x18
    0x271c4a0: pop    rbx
    0x271c4a1: pop    r12
    0x271c4a3: pop    r13
    0x271c4a5: pop    r14
    0x271c4a7: pop    r15
    0x271c4a9: pop    rbp
    0x271c4aa: ret
    */
    throw "TODO: reconstruct 0x271c410";
}
#endif // XP2 scaffold
