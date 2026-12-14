
#if 0 // XP2 scaffold
// GameCore::Cache::Player::Cities
// XP2 pending 0x27c8fe0
GameCore::Cache::Player::Cities::Cities(GameCore::Cache::Player::Instance * pkParent) {
    /* XP2 assembly
    0x27c8fe0: mov    QWORD PTR [rdi],rsi
    0x27c8fe3: add    rdi,0x8
    0x27c8fe7: jmp    1ee9bc0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::ReflectedIDContainer()@plt>
    */
    throw "TODO: reconstruct 0x27c8fe0";
}
// XP2 pending 0x27c8ff0
GameCore::Cache::Player::Cities::~Cities() {
    /* XP2 assembly
    0x27c8ff0: add    rdi,0x8
    0x27c8ff4: jmp    1e20d60 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::~ReflectedIDContainer()@plt>
    */
    throw "TODO: reconstruct 0x27c8ff0";
}
// XP2 pending 0x27c9000
void GameCore::Cache::Player::Cities::Initialize(const GameCore::Player::Cities * pkPlayerCities, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27c9000: push   rbp
    0x27c9001: push   r15
    0x27c9003: push   r14
    0x27c9005: push   r12
    0x27c9007: push   rbx
    0x27c9008: sub    rsp,0x10
    0x27c900c: mov    ebp,edx
    0x27c900e: mov    rbx,rsi
    0x27c9011: mov    r14,rdi
    0x27c9014: mov    rdi,rbx
    0x27c9017: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x27c901c: mov    QWORD PTR [rsp+0x8],rax
    0x27c9021: mov    rdi,rbx
    0x27c9024: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x27c9029: mov    QWORD PTR [rsp],rax
    0x27c902d: mov    rdi,rsp
    0x27c9030: lea    rsi,[rsp+0x8]
    0x27c9035: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27c903a: test   al,al
    0x27c903c: je     27c9092
    0x27c903e: add    r14,0x8
    0x27c9042: mov    rbx,rsp
    0x27c9045: movzx  r12d,bpl
    0x27c9049: lea    r15,[rsp+0x8]
    0x27c904e: xchg   ax,ax
    0x27c9050: mov    rdi,rbx
    0x27c9053: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x27c9058: mov    rbp,rax
    0x27c905b: mov    rdi,rbp
    0x27c905e: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x27c9063: mov    rdi,r14
    0x27c9066: mov    esi,eax
    0x27c9068: call   1e05d20 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::AddAt(unsigned int)@plt>
    0x27c906d: mov    rdi,rax
    0x27c9070: mov    rsi,rbp
    0x27c9073: mov    edx,r12d
    0x27c9076: call   1f1bb10 <GameCore::Cache::City::Instance::Initialize(GameCore::City::Instance const*, bool)@plt>
    0x27c907b: mov    rdi,rbx
    0x27c907e: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x27c9083: mov    rdi,rbx
    0x27c9086: mov    rsi,r15
    0x27c9089: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27c908e: test   al,al
    0x27c9090: jne    27c9050
    0x27c9092: add    rsp,0x10
    0x27c9096: pop    rbx
    0x27c9097: pop    r12
    0x27c9099: pop    r14
    0x27c909b: pop    r15
    0x27c909d: pop    rbp
    0x27c909e: ret
    */
    throw "TODO: reconstruct 0x27c9000";
}
// XP2 pending 0x27c90a0
void GameCore::Cache::Player::Cities::Uninitialize() {
    /* XP2 assembly
    0x27c90a0: add    rdi,0x8
    0x27c90a4: jmp    1e91850 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::Clear()@plt>
    */
    throw "TODO: reconstruct 0x27c90a0";
}
// XP2 pending 0x27c90b0
void GameCore::Cache::Player::Cities::Update(const GameCore::Player::Cities * pkPlayerCities, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27c90b0: push   rbp
    0x27c90b1: push   r15
    0x27c90b3: push   r14
    0x27c90b5: push   r13
    0x27c90b7: push   r12
    0x27c90b9: push   rbx
    0x27c90ba: sub    rsp,0x18
    0x27c90be: mov    r14d,ecx
    0x27c90c1: mov    r15d,edx
    0x27c90c4: mov    r12,rsi
    0x27c90c7: mov    r13,rdi
    0x27c90ca: add    r13,0x8
    0x27c90ce: mov    rdi,r13
    0x27c90d1: call   1e5bbe0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x27c90d6: test   eax,eax
    0x27c90d8: jle    27c9121
    0x27c90da: xor    ebp,ebp
    0x27c90dc: nop    DWORD PTR [rax+0x0]
    0x27c90e0: mov    rdi,r13
    0x27c90e3: mov    esi,ebp
    0x27c90e5: call   1f3aeb0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::GetAtIndex(unsigned int) const@plt>
    0x27c90ea: test   rax,rax
    0x27c90ed: je     27c9112
    0x27c90ef: mov    rdi,rax
    0x27c90f2: call   1fb88a0 <GameCore::Cache::City::Instance::GetID() const@plt>
    0x27c90f7: mov    ebx,eax
    0x27c90f9: mov    rdi,r12
    0x27c90fc: mov    esi,ebx
    0x27c90fe: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x27c9103: test   rax,rax
    0x27c9106: jne    27c9112
    0x27c9108: mov    rdi,r13
    0x27c910b: mov    esi,ebx
    0x27c910d: call   1e2c400 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::Remove(unsigned int)@plt>
    0x27c9112: add    ebp,0x1
    0x27c9115: mov    rdi,r13
    0x27c9118: call   1e5bbe0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x27c911d: cmp    ebp,eax
    0x27c911f: jl     27c90e0
    0x27c9121: mov    rdi,r12
    0x27c9124: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x27c9129: mov    QWORD PTR [rsp+0x10],rax
    0x27c912e: mov    rdi,r12
    0x27c9131: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x27c9136: mov    QWORD PTR [rsp+0x8],rax
    0x27c913b: lea    rdi,[rsp+0x10]
    0x27c9140: lea    rsi,[rsp+0x8]
    0x27c9145: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27c914a: test   al,al
    0x27c914c: je     27c91a5
    0x27c914e: lea    rbp,[rsp+0x10]
    0x27c9153: movzx  r15d,r15b
    0x27c9157: movzx  r14d,r14b
    0x27c915b: lea    r12,[rsp+0x8]
    0x27c9160: mov    rdi,rbp
    0x27c9163: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x27c9168: mov    rbx,rax
    0x27c916b: mov    rdi,rbx
    0x27c916e: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x27c9173: mov    rdi,r13
    0x27c9176: mov    esi,eax
    0x27c9178: call   1e05d20 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::AddAt(unsigned int)@plt>
    0x27c917d: mov    rdi,rax
    0x27c9180: mov    rsi,rbx
    0x27c9183: mov    edx,r15d
    0x27c9186: mov    ecx,r14d
    0x27c9189: call   1f35ae0 <GameCore::Cache::City::Instance::Update(GameCore::City::Instance const*, bool, bool)@plt>
    0x27c918e: mov    rdi,rbp
    0x27c9191: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x27c9196: mov    rdi,rbp
    0x27c9199: mov    rsi,r12
    0x27c919c: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27c91a1: test   al,al
    0x27c91a3: jne    27c9160
    0x27c91a5: add    rsp,0x18
    0x27c91a9: pop    rbx
    0x27c91aa: pop    r12
    0x27c91ac: pop    r13
    0x27c91ae: pop    r14
    0x27c91b0: pop    r15
    0x27c91b2: pop    rbp
    0x27c91b3: ret
    */
    throw "TODO: reconstruct 0x27c90b0";
}
// XP2 pending 0x27c91c0
void GameCore::Cache::Player::Cities::Update(const GameCore::Cache::City::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27c91c0: push   rbp
    0x27c91c1: push   rbx
    0x27c91c2: push   rax
    0x27c91c3: mov    ebp,edx
    0x27c91c5: mov    rbx,rsi
    0x27c91c8: mov    eax,DWORD PTR [rbx]
    0x27c91ca: cmp    eax,0x3
    0x27c91cd: je     27c91e7
    0x27c91cf: cmp    eax,0x2
    0x27c91d2: je     27c9209
    0x27c91d4: cmp    eax,0x1
    0x27c91d7: jne    27c922b
    0x27c91d9: add    rdi,0x8
    0x27c91dd: mov    esi,DWORD PTR [rbx+0x8]
    0x27c91e0: call   1e05d20 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::AddAt(unsigned int)@plt>
    0x27c91e5: jmp    27c91f8
    0x27c91e7: add    rdi,0x8
    0x27c91eb: mov    esi,DWORD PTR [rbx+0x8]
    0x27c91ee: call   1ec1fc0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    0x27c91f3: test   rax,rax
    0x27c91f6: je     27c9215
    0x27c91f8: movzx  edx,bpl
    0x27c91fc: mov    rdi,rax
    0x27c91ff: mov    rsi,rbx
    0x27c9202: call   1f3fce0 <GameCore::Cache::City::Instance::Update(GameCore::Cache::City::EventStream::Entry const&, bool)@plt>
    0x27c9207: jmp    27c9215
    0x27c9209: add    rdi,0x8
    0x27c920d: mov    esi,DWORD PTR [rbx+0x8]
    0x27c9210: call   1e2c400 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::Remove(unsigned int)@plt>
    0x27c9215: call   1e95ed0 <GameCore::Cache::Context::EditMap()@plt>
    0x27c921a: mov    rdi,rax
    0x27c921d: mov    rsi,rbx
    0x27c9220: add    rsp,0x8
    0x27c9224: pop    rbx
    0x27c9225: pop    rbp
    0x27c9226: jmp    1e96580 <GameCore::Cache::Map::Instance::Update(GameCore::Cache::City::EventStream::Entry const&)@plt>
    0x27c922b: add    rsp,0x8
    0x27c922f: pop    rbx
    0x27c9230: pop    rbp
    0x27c9231: ret
    */
    throw "TODO: reconstruct 0x27c91c0";
}
// XP2 pending 0x27c9240
void GameCore::Cache::Player::Cities::Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27c9240: push   rbp
    0x27c9241: push   rbx
    0x27c9242: push   rax
    0x27c9243: mov    ebp,edx
    0x27c9245: mov    rbx,rsi
    0x27c9248: add    rdi,0x8
    0x27c924c: mov    esi,DWORD PTR [rbx+0x4]
    0x27c924f: call   1ec1fc0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    0x27c9254: test   rax,rax
    0x27c9257: je     27c926e
    0x27c9259: movzx  edx,bpl
    0x27c925d: mov    rdi,rax
    0x27c9260: mov    rsi,rbx
    0x27c9263: add    rsp,0x8
    0x27c9267: pop    rbx
    0x27c9268: pop    rbp
    0x27c9269: jmp    1f36dd0 <GameCore::Cache::City::Instance::Update(GameCore::Cache::CityBuildings::EventStream::Entry const&, bool)@plt>
    0x27c926e: add    rsp,0x8
    0x27c9272: pop    rbx
    0x27c9273: pop    rbp
    0x27c9274: ret
    */
    throw "TODO: reconstruct 0x27c9240";
}
// XP2 pending 0x27c9280
void GameCore::Cache::Player::Cities::Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27c9280: push   rbp
    0x27c9281: push   rbx
    0x27c9282: push   rax
    0x27c9283: mov    ebp,edx
    0x27c9285: mov    rbx,rsi
    0x27c9288: add    rdi,0x8
    0x27c928c: mov    esi,DWORD PTR [rbx+0x4]
    0x27c928f: call   1ec1fc0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    0x27c9294: test   rax,rax
    0x27c9297: je     27c92ae
    0x27c9299: movzx  edx,bpl
    0x27c929d: mov    rdi,rax
    0x27c92a0: mov    rsi,rbx
    0x27c92a3: add    rsp,0x8
    0x27c92a7: pop    rbx
    0x27c92a8: pop    rbp
    0x27c92a9: jmp    1ea4b60 <GameCore::Cache::City::Instance::Update(GameCore::Cache::CityBuildQueue::EventStream::Entry const&, bool)@plt>
    0x27c92ae: add    rsp,0x8
    0x27c92b2: pop    rbx
    0x27c92b3: pop    rbp
    0x27c92b4: ret
    */
    throw "TODO: reconstruct 0x27c9280";
}
// XP2 pending 0x27c92c0
void GameCore::Cache::Player::Cities::Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27c92c0: push   rbp
    0x27c92c1: push   rbx
    0x27c92c2: push   rax
    0x27c92c3: mov    ebp,edx
    0x27c92c5: mov    rbx,rsi
    0x27c92c8: add    rdi,0x8
    0x27c92cc: mov    esi,DWORD PTR [rbx+0x4]
    0x27c92cf: call   1ec1fc0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    0x27c92d4: test   rax,rax
    0x27c92d7: je     27c92ee
    0x27c92d9: movzx  edx,bpl
    0x27c92dd: mov    rdi,rax
    0x27c92e0: mov    rsi,rbx
    0x27c92e3: add    rsp,0x8
    0x27c92e7: pop    rbx
    0x27c92e8: pop    rbp
    0x27c92e9: jmp    1f7d6c0 <GameCore::Cache::City::Instance::Update(GameCore::Cache::CityCitizens::EventStream::Entry const&, bool)@plt>
    0x27c92ee: add    rsp,0x8
    0x27c92f2: pop    rbx
    0x27c92f3: pop    rbp
    0x27c92f4: ret
    */
    throw "TODO: reconstruct 0x27c92c0";
}
// XP2 pending 0x27c9300
GameCore::Cache::City::Instance * GameCore::Cache::Player::Cities::Find(GameCore::IDType id) const {
    /* XP2 assembly
    0x27c9300: add    rdi,0x8
    0x27c9304: jmp    1ec1fc0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x27c9300";
}
// XP2 pending 0x27c9990
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator GameCore::Cache::Player::Cities::Begin() const {
    /* XP2 assembly
    0x27c9990: add    rdi,0x8
    0x27c9994: jmp    1e893b0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::Begin() const@plt>
    */
    throw "TODO: reconstruct 0x27c9990";
}
// XP2 pending 0x27c9980
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator GameCore::Cache::Player::Cities::End() const {
    /* XP2 assembly
    0x27c9980: add    rdi,0x8
    0x27c9984: jmp    1e0da50 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::End() const@plt>
    */
    throw "TODO: reconstruct 0x27c9980";
}
// XP2 pending 0x2c8d7c0
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator GameCore::Cache::Player::Cities::cbegin() const {
    /* XP2 assembly
    0x2c8d7c0: jmp    1e71040 <GameCore::Cache::Player::Cities::Begin() const@plt>
    */
    throw "TODO: reconstruct 0x2c8d7c0";
}
// XP2 pending 0x2c8d7d0
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator GameCore::Cache::Player::Cities::cend() const {
    /* XP2 assembly
    0x2c8d7d0: jmp    1e5f300 <GameCore::Cache::Player::Cities::End() const@plt>
    */
    throw "TODO: reconstruct 0x2c8d7d0";
}
// XP2 pending 0x2c8d780
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator GameCore::Cache::Player::Cities::begin() const {
    /* XP2 assembly
    0x2c8d780: jmp    1f67750 <GameCore::Cache::Player::Cities::cbegin() const@plt>
    */
    throw "TODO: reconstruct 0x2c8d780";
}
// XP2 pending 0x2c8d790
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator GameCore::Cache::Player::Cities::end() const {
    /* XP2 assembly
    0x2c8d790: jmp    1e44460 <GameCore::Cache::Player::Cities::cend() const@plt>
    */
    throw "TODO: reconstruct 0x2c8d790";
}
// XP2 pending 0x27c6dc0
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator GameCore::Cache::Player::Cities::begin() {
    /* XP2 assembly
    0x27c6dc0: add    rdi,0x8
    0x27c6dc4: jmp    1ea46b0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::Begin()@plt>
    */
    throw "TODO: reconstruct 0x27c6dc0";
}
// XP2 pending 0x27c6dd0
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator GameCore::Cache::Player::Cities::end() {
    /* XP2 assembly
    0x27c6dd0: add    rdi,0x8
    0x27c6dd4: jmp    1e00590 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::End()@plt>
    */
    throw "TODO: reconstruct 0x27c6dd0";
}
// XP2 pending 0x279f270
const GameCore::Cache::Player::Cities::CityList & GameCore::Cache::Player::Cities::GetList() const {
    /* XP2 assembly
    0x279f270: lea    rax,[rdi+0x8]
    0x279f274: ret
    */
    throw "TODO: reconstruct 0x279f270";
}
// XP2 pending 0x27c9310
GameCore::Cache::City::Instance * GameCore::Cache::Player::Cities::GetCapitalCity() const {
    /* XP2 assembly
    0x27c9310: push   r15
    0x27c9312: push   r14
    0x27c9314: push   rbx
    0x27c9315: sub    rsp,0x10
    0x27c9319: mov    rbx,rdi
    0x27c931c: call   1e5f300 <GameCore::Cache::Player::Cities::End() const@plt>
    0x27c9321: mov    QWORD PTR [rsp+0x8],rax
    0x27c9326: mov    rdi,rbx
    0x27c9329: call   1e71040 <GameCore::Cache::Player::Cities::Begin() const@plt>
    0x27c932e: mov    QWORD PTR [rsp],rax
    0x27c9332: mov    rdi,rsp
    0x27c9335: lea    rsi,[rsp+0x8]
    0x27c933a: call   1e58a70 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator!=(ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27c933f: test   al,al
    0x27c9341: je     27c937d
    0x27c9343: mov    rbx,rsp
    0x27c9346: lea    r15,[rsp+0x8]
    0x27c934b: xor    r14d,r14d
    0x27c934e: xchg   ax,ax
    0x27c9350: mov    rdi,rbx
    0x27c9353: call   1e61a50 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator->()@plt>
    0x27c9358: mov    rdi,rax
    0x27c935b: call   1fb8838 <GameCore::Cache::City::Instance::IsCapital() const@plt>
    0x27c9360: test   al,al
    0x27c9362: jne    27c9382
    0x27c9364: mov    rdi,rbx
    0x27c9367: call   1eda7d0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x27c936c: mov    rdi,rbx
    0x27c936f: mov    rsi,r15
    0x27c9372: call   1e58a70 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator!=(ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27c9377: test   al,al
    0x27c9379: jne    27c9350
    0x27c937b: jmp    27c938d
    0x27c937d: xor    r14d,r14d
    0x27c9380: jmp    27c938d
    0x27c9382: mov    rdi,rsp
    0x27c9385: call   1f2f3a0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator*()@plt>
    0x27c938a: mov    r14,rax
    0x27c938d: mov    rax,r14
    0x27c9390: add    rsp,0x10
    0x27c9394: pop    rbx
    0x27c9395: pop    r14
    0x27c9397: pop    r15
    0x27c9399: ret
    */
    throw "TODO: reconstruct 0x27c9310";
}
// XP2 pending 0x27c93a0
GameCore::Cache::City::Instance * GameCore::Cache::Player::Cities::GetNextCapturedCity() const {
    /* XP2 assembly
    0x27c93a0: push   rbx
    0x27c93a1: mov    rbx,rdi
    0x27c93a4: mov    rdi,QWORD PTR [rbx]
    0x27c93a7: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27c93ac: mov    edi,eax
    0x27c93ae: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27c93b3: mov    rdi,rax
    0x27c93b6: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x27c93bb: mov    rdi,rax
    0x27c93be: call   1efd760 <GameCore::Player::Cities::GetNextCapturedCityID() const@plt>
    0x27c93c3: cmp    eax,0xffffffff
    0x27c93c6: je     27c93d3
    0x27c93c8: mov    rdi,rbx
    0x27c93cb: mov    esi,eax
    0x27c93cd: pop    rbx
    0x27c93ce: jmp    1e0f920 <GameCore::Cache::Player::Cities::Find(unsigned int) const@plt>
    0x27c93d3: xor    eax,eax
    0x27c93d5: pop    rbx
    0x27c93d6: ret
    */
    throw "TODO: reconstruct 0x27c93a0";
}
// XP2 pending 0x27c93e0
GameCore::Cache::City::Instance * GameCore::Cache::Player::Cities::GetNextRebelledCity() const {
    /* XP2 assembly
    0x27c93e0: push   rbx
    0x27c93e1: mov    rbx,rdi
    0x27c93e4: mov    rdi,QWORD PTR [rbx]
    0x27c93e7: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27c93ec: mov    edi,eax
    0x27c93ee: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27c93f3: mov    rdi,rax
    0x27c93f6: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x27c93fb: mov    rdi,rax
    0x27c93fe: call   1f6c5e0 <GameCore::Player::Cities::GetNextRebelledCityID() const@plt>
    0x27c9403: cmp    eax,0xffffffff
    0x27c9406: je     27c9413
    0x27c9408: mov    rdi,rbx
    0x27c940b: mov    esi,eax
    0x27c940d: pop    rbx
    0x27c940e: jmp    1e0f920 <GameCore::Cache::Player::Cities::Find(unsigned int) const@plt>
    0x27c9413: xor    eax,eax
    0x27c9415: pop    rbx
    0x27c9416: ret
    */
    throw "TODO: reconstruct 0x27c93e0";
}
// XP2 pending 0x27c9420
GameCore::Cache::City::Instance * GameCore::Cache::Player::Cities::GetFirstRangedAttackCity() const {
    /* XP2 assembly
    0x27c9420: push   rbx
    0x27c9421: mov    rbx,rdi
    0x27c9424: mov    rdi,QWORD PTR [rbx]
    0x27c9427: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27c942c: mov    edi,eax
    0x27c942e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27c9433: mov    rdi,rax
    0x27c9436: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x27c943b: mov    rdi,rax
    0x27c943e: call   1f5eb10 <GameCore::Player::Cities::GetFirstRangedAttackCityID() const@plt>
    0x27c9443: cmp    eax,0xffffffff
    0x27c9446: je     27c9453
    0x27c9448: mov    rdi,rbx
    0x27c944b: mov    esi,eax
    0x27c944d: pop    rbx
    0x27c944e: jmp    1e0f920 <GameCore::Cache::Player::Cities::Find(unsigned int) const@plt>
    0x27c9453: xor    eax,eax
    0x27c9455: pop    rbx
    0x27c9456: ret
    */
    throw "TODO: reconstruct 0x27c9420";
}
// XP2 pending 0x27c9460
const GameCore::Cache::City::Instance * GameCore::Cache::Player::Cities::FindClosest(const GameCore::PlotCoord kFromLocation, int * piDistance) const {
    /* XP2 assembly
    0x27c9460: push   rbp
    0x27c9461: push   r15
    0x27c9463: push   r14
    0x27c9465: push   r13
    0x27c9467: push   r12
    0x27c9469: push   rbx
    0x27c946a: sub    rsp,0x28
    0x27c946e: mov    r15,rdx
    0x27c9471: mov    r14,rsi
    0x27c9474: mov    rbp,rdi
    0x27c9477: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x27c947c: mov    rbx,rax
    0x27c947f: mov    rdi,rbx
    0x27c9482: mov    rsi,r14
    0x27c9485: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x27c948a: test   al,al
    0x27c948c: je     27c955a
    0x27c9492: mov    QWORD PTR [rsp+0x8],r15
    0x27c9497: lea    r15,[rsp+0x20]
    0x27c949c: mov    rdi,r15
    0x27c949f: call   1e29760 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::const_iterator()@plt>
    0x27c94a4: mov    rdi,rbp
    0x27c94a7: call   1e71040 <GameCore::Cache::Player::Cities::Begin() const@plt>
    0x27c94ac: mov    QWORD PTR [rsp],rax
    0x27c94b0: mov    rsi,rsp
    0x27c94b3: mov    rdi,r15
    0x27c94b6: call   1e5b5b0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator=(ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27c94bb: mov    rdi,rbp
    0x27c94be: call   1e5f300 <GameCore::Cache::Player::Cities::End() const@plt>
    0x27c94c3: mov    QWORD PTR [rsp],rax
    0x27c94c7: mov    rsi,rsp
    0x27c94ca: mov    rdi,r15
    0x27c94cd: call   1e58a70 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator!=(ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27c94d2: test   al,al
    0x27c94d4: je     27c9569
    0x27c94da: mov    QWORD PTR [rsp+0x18],rbx
    0x27c94df: mov    r12d,0x7fffffff
    0x27c94e5: xor    ebx,ebx
    0x27c94e7: lea    r13,[rsp+0x20]
    0x27c94ec: mov    QWORD PTR [rsp+0x10],r14
    0x27c94f1: mov    r14,rsp
    0x27c94f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c9500: mov    rdi,r13
    0x27c9503: call   1f2f3a0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator*()@plt>
    0x27c9508: mov    r15,rax
    0x27c950b: mov    rdi,r14
    0x27c950e: mov    rsi,r15
    0x27c9511: call   1f3aca0 <GameCore::Cache::City::Instance::GetLocation() const@plt>
    0x27c9516: mov    rdi,QWORD PTR [rsp+0x18]
    0x27c951b: mov    rsi,QWORD PTR [rsp+0x10]
    0x27c9520: mov    rdx,r14
    0x27c9523: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x27c9528: cmp    eax,r12d
    0x27c952b: cmovle r12d,eax
    0x27c952f: cmovl  rbx,r15
    0x27c9533: xor    esi,esi
    0x27c9535: mov    rdi,r13
    0x27c9538: call   1eaffa0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator++(int)@plt>
    0x27c953d: mov    rdi,rbp
    0x27c9540: call   1e5f300 <GameCore::Cache::Player::Cities::End() const@plt>
    0x27c9545: mov    QWORD PTR [rsp],rax
    0x27c9549: mov    rdi,r13
    0x27c954c: mov    rsi,r14
    0x27c954f: call   1e58a70 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator!=(ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27c9554: test   al,al
    0x27c9556: jne    27c9500
    0x27c9558: jmp    27c9571
    0x27c955a: mov    r12d,0x7fffffff
    0x27c9560: xor    ebx,ebx
    0x27c9562: test   r15,r15
    0x27c9565: jne    27c957b
    0x27c9567: jmp    27c957e
    0x27c9569: mov    r12d,0x7fffffff
    0x27c956f: xor    ebx,ebx
    0x27c9571: mov    r15,QWORD PTR [rsp+0x8]
    0x27c9576: test   r15,r15
    0x27c9579: je     27c957e
    0x27c957b: mov    DWORD PTR [r15],r12d
    0x27c957e: mov    rax,rbx
    0x27c9581: add    rsp,0x28
    0x27c9585: pop    rbx
    0x27c9586: pop    r12
    0x27c9588: pop    r13
    0x27c958a: pop    r14
    0x27c958c: pop    r15
    0x27c958e: pop    rbp
    0x27c958f: ret
    */
    throw "TODO: reconstruct 0x27c9460";
}
// XP2 pending 0x27c9590
bool GameCore::Cache::Player::Cities::IsCityWithinRange(const GameCore::PlotCoord kFromLocation, int iRange) const {
    /* XP2 assembly
    0x27c9590: push   rbp
    0x27c9591: push   r15
    0x27c9593: push   r14
    0x27c9595: push   r13
    0x27c9597: push   r12
    0x27c9599: push   rbx
    0x27c959a: sub    rsp,0x18
    0x27c959e: mov    r14d,edx
    0x27c95a1: mov    r12,rsi
    0x27c95a4: mov    r15,rdi
    0x27c95a7: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x27c95ac: mov    r13,rax
    0x27c95af: mov    rdi,r13
    0x27c95b2: mov    rsi,r12
    0x27c95b5: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x27c95ba: test   al,al
    0x27c95bc: je     27c966c
    0x27c95c2: lea    rbx,[rsp+0x10]
    0x27c95c7: mov    rdi,rbx
    0x27c95ca: call   1e29760 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::const_iterator()@plt>
    0x27c95cf: mov    rdi,r15
    0x27c95d2: call   1e71040 <GameCore::Cache::Player::Cities::Begin() const@plt>
    0x27c95d7: mov    QWORD PTR [rsp+0x8],rax
    0x27c95dc: lea    rsi,[rsp+0x8]
    0x27c95e1: mov    rdi,rbx
    0x27c95e4: call   1e5b5b0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator=(ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27c95e9: mov    rdi,r15
    0x27c95ec: call   1e5f300 <GameCore::Cache::Player::Cities::End() const@plt>
    0x27c95f1: mov    QWORD PTR [rsp+0x8],rax
    0x27c95f6: lea    rsi,[rsp+0x8]
    0x27c95fb: mov    rdi,rbx
    0x27c95fe: call   1e58a70 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator!=(ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27c9603: test   al,al
    0x27c9605: je     27c966c
    0x27c9607: lea    rbx,[rsp+0x10]
    0x27c960c: lea    rbp,[rsp+0x8]
    0x27c9611: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c9620: mov    rdi,rbx
    0x27c9623: call   1f2f3a0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator*()@plt>
    0x27c9628: mov    rdi,rbp
    0x27c962b: mov    rsi,rax
    0x27c962e: call   1f3aca0 <GameCore::Cache::City::Instance::GetLocation() const@plt>
    0x27c9633: mov    rdi,r13
    0x27c9636: mov    rsi,r12
    0x27c9639: mov    rdx,rbp
    0x27c963c: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x27c9641: cmp    eax,r14d
    0x27c9644: jle    27c967d
    0x27c9646: xor    esi,esi
    0x27c9648: mov    rdi,rbx
    0x27c964b: call   1eaffa0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator++(int)@plt>
    0x27c9650: mov    rdi,r15
    0x27c9653: call   1e5f300 <GameCore::Cache::Player::Cities::End() const@plt>
    0x27c9658: mov    QWORD PTR [rsp+0x8],rax
    0x27c965d: mov    rdi,rbx
    0x27c9660: mov    rsi,rbp
    0x27c9663: call   1e58a70 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator!=(ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27c9668: test   al,al
    0x27c966a: jne    27c9620
    0x27c966c: xor    eax,eax
    0x27c966e: add    rsp,0x18
    0x27c9672: pop    rbx
    0x27c9673: pop    r12
    0x27c9675: pop    r13
    0x27c9677: pop    r14
    0x27c9679: pop    r15
    0x27c967b: pop    rbp
    0x27c967c: ret
    0x27c967d: mov    al,0x1
    0x27c967f: jmp    27c966e
    */
    throw "TODO: reconstruct 0x27c9590";
}
#endif // XP2 scaffold
