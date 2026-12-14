
#if 0 // XP2 scaffold
// GameCore::Exports::CityPower
// XP2 pending 0x2c7c190
GameCore::Exports::CityPower::CityPower(GameCore::City::Power * pkPower) {
    /* XP2 assembly
    0x2c7c190: push   r14
    0x2c7c192: push   rbx
    0x2c7c193: push   rax
    0x2c7c194: mov    r14,rsi
    0x2c7c197: mov    rbx,rdi
    0x2c7c19a: call   1f1ea20 <GameCore::Interfaces::ICityPower1::ICityPower1()@plt>
    0x2c7c19f: mov    rax,QWORD PTR [rip+0xea3cf2]        # 3b1fe98 <vtable for GameCore::Exports::CityPower+0x34698>
    0x2c7c1a6: add    rax,0x10
    0x2c7c1aa: mov    QWORD PTR [rbx],rax
    0x2c7c1ad: mov    QWORD PTR [rbx+0x8],r14
    0x2c7c1b1: mov    QWORD PTR [rbx+0x10],0x0
    0x2c7c1b9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7c1c0: add    rsp,0x8
    0x2c7c1c4: pop    rbx
    0x2c7c1c5: pop    r14
    0x2c7c1c7: ret
    */
    throw "TODO: reconstruct 0x2c7c190";
}
// XP2 pending 0x2c7c1d0
GameCore::Exports::CityPower::CityPower(const GameCore::Cache::City::Power * pkPower) {
    /* XP2 assembly
    0x2c7c1d0: push   r14
    0x2c7c1d2: push   rbx
    0x2c7c1d3: push   rax
    0x2c7c1d4: mov    r14,rsi
    0x2c7c1d7: mov    rbx,rdi
    0x2c7c1da: call   1f1ea20 <GameCore::Interfaces::ICityPower1::ICityPower1()@plt>
    0x2c7c1df: mov    rax,QWORD PTR [rip+0xea3cb2]        # 3b1fe98 <vtable for GameCore::Exports::CityPower+0x34698>
    0x2c7c1e6: add    rax,0x10
    0x2c7c1ea: mov    QWORD PTR [rbx],rax
    0x2c7c1ed: mov    QWORD PTR [rbx+0x8],0x0
    0x2c7c1f5: mov    QWORD PTR [rbx+0x10],r14
    0x2c7c1f9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7c200: add    rsp,0x8
    0x2c7c204: pop    rbx
    0x2c7c205: pop    r14
    0x2c7c207: ret
    */
    throw "TODO: reconstruct 0x2c7c1d0";
}
// XP2 pending 0x2c7c210
GameCore::Exports::CityPower::~CityPower() {
    /* XP2 assembly
    0x2c7c210: ret
    */
    throw "TODO: reconstruct 0x2c7c210";
}
// XP2 pending 0x2c7c220
void * GameCore::Exports::CityPower::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7c220: push   r15
    0x2c7c222: push   r14
    0x2c7c224: push   rbx
    0x2c7c225: mov    r15,rdx
    0x2c7c228: mov    rbx,rsi
    0x2c7c22b: mov    r14,rdi
    0x2c7c22e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7c233: mov    rcx,rdx
    0x2c7c236: mov    rdi,rbx
    0x2c7c239: mov    rsi,r15
    0x2c7c23c: mov    rdx,rax
    0x2c7c23f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7c244: test   al,al
    0x2c7c246: jne    2c7c262
    0x2c7c248: call   1e081c0 <GameCore::Interfaces::ICityPower1::GetInterfaceId()@plt>
    0x2c7c24d: mov    rcx,rdx
    0x2c7c250: mov    rdi,rbx
    0x2c7c253: mov    rsi,r15
    0x2c7c256: mov    rdx,rax
    0x2c7c259: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7c25e: test   al,al
    0x2c7c260: je     2c7c26c
    0x2c7c262: mov    rdi,r14
    0x2c7c265: call   1e7f8a0 <GameCore::Exports::CityPower::IncrementReference()@plt>
    0x2c7c26a: jmp    2c7c26f
    0x2c7c26c: xor    r14d,r14d
    0x2c7c26f: mov    rax,r14
    0x2c7c272: pop    rbx
    0x2c7c273: pop    r14
    0x2c7c275: pop    r15
    0x2c7c277: ret
    */
    throw "TODO: reconstruct 0x2c7c220";
}
// XP2 pending 0x2c7c290
GameCore::FixedPoint GameCore::Exports::CityPower::GetFreePower() const {
    /* XP2 assembly
    0x2c7c290: push   rbx
    0x2c7c291: mov    rbx,rdi
    0x2c7c294: mov    rax,QWORD PTR [rsi+0x8]
    0x2c7c298: test   rax,rax
    0x2c7c29b: je     2c7c2aa
    0x2c7c29d: mov    rdi,rbx
    0x2c7c2a0: mov    rsi,rax
    0x2c7c2a3: call   1f76220 <GameCore::City::Power::GetFreePower() const@plt>
    0x2c7c2a8: jmp    2c7c2b6
    0x2c7c2aa: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c7c2ae: mov    rdi,rbx
    0x2c7c2b1: call   1fb8eb8 <GameCore::Cache::City::Power::GetFreePower() const@plt>
    0x2c7c2b6: mov    rax,rbx
    0x2c7c2b9: pop    rbx
    0x2c7c2ba: ret
    */
    throw "TODO: reconstruct 0x2c7c290";
}
// XP2 pending 0x2c7c2c0
GameCore::FixedPoint GameCore::Exports::CityPower::GetTemporaryPower() const {
    /* XP2 assembly
    0x2c7c2c0: push   rbx
    0x2c7c2c1: mov    rbx,rdi
    0x2c7c2c4: mov    rax,QWORD PTR [rsi+0x8]
    0x2c7c2c8: test   rax,rax
    0x2c7c2cb: je     2c7c2da
    0x2c7c2cd: mov    rdi,rbx
    0x2c7c2d0: mov    rsi,rax
    0x2c7c2d3: call   1ebcc00 <GameCore::City::Power::GetTemporaryPower() const@plt>
    0x2c7c2d8: jmp    2c7c2e6
    0x2c7c2da: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c7c2de: mov    rdi,rbx
    0x2c7c2e1: call   1fb8fa0 <GameCore::Cache::City::Power::GetTemporaryPower() const@plt>
    0x2c7c2e6: mov    rax,rbx
    0x2c7c2e9: pop    rbx
    0x2c7c2ea: ret
    */
    throw "TODO: reconstruct 0x2c7c2c0";
}
// XP2 pending 0x2c7c2f0
GameCore::FixedPoint GameCore::Exports::CityPower::GetRequiredPower() const {
    /* XP2 assembly
    0x2c7c2f0: push   rbx
    0x2c7c2f1: mov    rbx,rdi
    0x2c7c2f4: mov    rax,QWORD PTR [rsi+0x8]
    0x2c7c2f8: test   rax,rax
    0x2c7c2fb: je     2c7c30a
    0x2c7c2fd: mov    rdi,rbx
    0x2c7c300: mov    rsi,rax
    0x2c7c303: call   1e36230 <GameCore::City::Power::GetRequiredPower() const@plt>
    0x2c7c308: jmp    2c7c316
    0x2c7c30a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c7c30e: mov    rdi,rbx
    0x2c7c311: call   1fb9500 <GameCore::Cache::City::Power::GetRequiredPower() const@plt>
    0x2c7c316: mov    rax,rbx
    0x2c7c319: pop    rbx
    0x2c7c31a: ret
    */
    throw "TODO: reconstruct 0x2c7c2f0";
}
// XP2 pending 0x2c7c320
GameCore::FixedPoint GameCore::Exports::CityPower::GetMissingPower() const {
    /* XP2 assembly
    0x2c7c320: push   rbx
    0x2c7c321: mov    rbx,rdi
    0x2c7c324: mov    rax,QWORD PTR [rsi+0x8]
    0x2c7c328: test   rax,rax
    0x2c7c32b: je     2c7c33a
    0x2c7c32d: mov    rdi,rbx
    0x2c7c330: mov    rsi,rax
    0x2c7c333: call   1f70b80 <GameCore::City::Power::GetMissingPower() const@plt>
    0x2c7c338: jmp    2c7c346
    0x2c7c33a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c7c33e: mov    rdi,rbx
    0x2c7c341: call   1fb8820 <GameCore::Cache::City::Power::GetMissingPower() const@plt>
    0x2c7c346: mov    rax,rbx
    0x2c7c349: pop    rbx
    0x2c7c34a: ret
    */
    throw "TODO: reconstruct 0x2c7c320";
}
// XP2 pending 0x2c7c350
bool GameCore::Exports::CityPower::IsFullyPowered() const {
    /* XP2 assembly
    0x2c7c350: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7c354: test   rax,rax
    0x2c7c357: je     2c7c361
    0x2c7c359: mov    rdi,rax
    0x2c7c35c: jmp    1eda9e0 <GameCore::City::Power::IsFullyPowered() const@plt>
    0x2c7c361: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7c365: jmp    1fb9228 <GameCore::Cache::City::Power::IsFullyPowered() const@plt>
    */
    throw "TODO: reconstruct 0x2c7c350";
}
// XP2 pending 0x2c7c280
void GameCore::Exports::CityPower::Destroy() {
    /* XP2 assembly
    0x2c7c280: jmp    1e62110 <GameCore::Exports::CityPower::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c7c280";
}
// XP2 pending 0x2c7c3b0
unsigned int GameCore::Exports::CityPower::IncrementReference() {
    /* XP2 assembly
    0x2c7c3b0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7c3b3: add    eax,0x1
    0x2c7c3b6: mov    DWORD PTR [rdi+0x18],eax
    0x2c7c3b9: ret
    */
    throw "TODO: reconstruct 0x2c7c3b0";
}
// XP2 pending 0x2c7c3c0
unsigned int GameCore::Exports::CityPower::DecrementReference() {
    /* XP2 assembly
    0x2c7c3c0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7c3c3: cmp    eax,0x1
    0x2c7c3c6: jne    2c7c3d5
    0x2c7c3c8: push   rax
    0x2c7c3c9: call   1e231f0 <GameCore::Exports::CityPower::operator delete(void*)@plt>
    0x2c7c3ce: xor    eax,eax
    0x2c7c3d0: add    rsp,0x8
    0x2c7c3d4: ret
    0x2c7c3d5: add    eax,0xffffffff
    0x2c7c3d8: mov    DWORD PTR [rdi+0x18],eax
    0x2c7c3db: ret
    */
    throw "TODO: reconstruct 0x2c7c3c0";
}
// XP2 pending 0x2c7c170
void GameCore::Exports::CityPower::operator delete(void * p) {
    /* XP2 assembly
    0x2c7c170: push   rax
    0x2c7c171: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7c176: pop    rax
    0x2c7c177: ret
    0x2c7c178: mov    rdi,rax
    0x2c7c17b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c7c170";
}
// XP2 pending 0x2c7c180
void * GameCore::Exports::CityPower::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7c180: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c7c180";
}
#endif // XP2 scaffold
