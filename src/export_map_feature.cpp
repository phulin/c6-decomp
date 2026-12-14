
#if 0 // XP2 scaffold
// GameCore::Exports::MapFeature
// XP2 pending 0x2c8ad60
GameCore::Exports::MapFeature::MapFeature(GameCore::Map::Feature::Instance kFeature) {
    /* XP2 assembly
    0x2c8ad60: push   r14
    0x2c8ad62: push   rbx
    0x2c8ad63: push   rax
    0x2c8ad64: mov    r14,rsi
    0x2c8ad67: mov    rbx,rdi
    0x2c8ad6a: call   1ec7740 <GameCore::Interfaces::IMapFeature1::IMapFeature1()@plt>
    0x2c8ad6f: mov    rax,QWORD PTR [rip+0xe7eeaa]        # 3b09c20 <vtable for GameCore::Exports::MapFeature+0x1b8c0>
    0x2c8ad76: add    rax,0x10
    0x2c8ad7a: mov    QWORD PTR [rbx],rax
    0x2c8ad7d: mov    QWORD PTR [rbx+0x8],r14
    0x2c8ad81: mov    DWORD PTR [rbx+0x10],0x1
    0x2c8ad88: add    rsp,0x8
    0x2c8ad8c: pop    rbx
    0x2c8ad8d: pop    r14
    0x2c8ad8f: ret
    */
    throw "TODO: reconstruct 0x2c8ad60";
}
// XP2 pending 0x2c8ad90
GameCore::Exports::MapFeature::~MapFeature() {
    /* XP2 assembly
    0x2c8ad90: ret
    */
    throw "TODO: reconstruct 0x2c8ad90";
}
// XP2 pending 0x2c8ada0
void * GameCore::Exports::MapFeature::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8ada0: push   r15
    0x2c8ada2: push   r14
    0x2c8ada4: push   rbx
    0x2c8ada5: mov    r15,rdx
    0x2c8ada8: mov    rbx,rsi
    0x2c8adab: mov    r14,rdi
    0x2c8adae: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8adb3: mov    rcx,rdx
    0x2c8adb6: mov    rdi,rbx
    0x2c8adb9: mov    rsi,r15
    0x2c8adbc: mov    rdx,rax
    0x2c8adbf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8adc4: test   al,al
    0x2c8adc6: jne    2c8ade2
    0x2c8adc8: call   1ee5550 <GameCore::Interfaces::IMapFeature1::GetInterfaceId()@plt>
    0x2c8adcd: mov    rcx,rdx
    0x2c8add0: mov    rdi,rbx
    0x2c8add3: mov    rsi,r15
    0x2c8add6: mov    rdx,rax
    0x2c8add9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8adde: test   al,al
    0x2c8ade0: je     2c8adec
    0x2c8ade2: mov    rdi,r14
    0x2c8ade5: call   1f75a30 <GameCore::Exports::MapFeature::IncrementReference()@plt>
    0x2c8adea: jmp    2c8adef
    0x2c8adec: xor    r14d,r14d
    0x2c8adef: mov    rax,r14
    0x2c8adf2: pop    rbx
    0x2c8adf3: pop    r14
    0x2c8adf5: pop    r15
    0x2c8adf7: ret
    */
    throw "TODO: reconstruct 0x2c8ada0";
}
// XP2 pending 0x2c8ae10
GameCore::FeatureTypes GameCore::Exports::MapFeature::GetType() const {
    /* XP2 assembly
    0x2c8ae10: push   rbx
    0x2c8ae11: mov    rbx,rdi
    0x2c8ae14: add    rbx,0x8
    0x2c8ae18: mov    rdi,rbx
    0x2c8ae1b: call   1ede2b0 <GameCore::Map::Feature::Instance::IsValid() const@plt>
    0x2c8ae20: test   al,al
    0x2c8ae22: je     2c8ae2d
    0x2c8ae24: mov    rdi,rbx
    0x2c8ae27: pop    rbx
    0x2c8ae28: jmp    1e375d0 <GameCore::Map::Feature::Instance::GetType() const@plt>
    0x2c8ae2d: mov    eax,0xffffffff
    0x2c8ae32: pop    rbx
    0x2c8ae33: ret
    */
    throw "TODO: reconstruct 0x2c8ae10";
}
// XP2 pending 0x2c8ae40
GameCore::DirectionTypes GameCore::Exports::MapFeature::GetDirection() const {
    /* XP2 assembly
    0x2c8ae40: push   rbx
    0x2c8ae41: mov    rbx,rdi
    0x2c8ae44: add    rbx,0x8
    0x2c8ae48: mov    rdi,rbx
    0x2c8ae4b: call   1ede2b0 <GameCore::Map::Feature::Instance::IsValid() const@plt>
    0x2c8ae50: test   al,al
    0x2c8ae52: je     2c8ae5d
    0x2c8ae54: mov    rdi,rbx
    0x2c8ae57: pop    rbx
    0x2c8ae58: jmp    1e4f5b0 <GameCore::Map::Feature::Instance::GetDirection() const@plt>
    0x2c8ae5d: mov    eax,0xffffffff
    0x2c8ae62: pop    rbx
    0x2c8ae63: ret
    */
    throw "TODO: reconstruct 0x2c8ae40";
}
// XP2 pending 0x2c8ae70
const GameCore::Interfaces::IFeatureLayout1 * GameCore::Exports::MapFeature::GetFeatureLayout() const {
    /* XP2 assembly
    0x2c8ae70: push   r14
    0x2c8ae72: push   rbx
    0x2c8ae73: push   rax
    0x2c8ae74: mov    rbx,rdi
    0x2c8ae77: add    rbx,0x8
    0x2c8ae7b: mov    rdi,rbx
    0x2c8ae7e: call   1ede2b0 <GameCore::Map::Feature::Instance::IsValid() const@plt>
    0x2c8ae83: test   al,al
    0x2c8ae85: je     2c8aeb1
    0x2c8ae87: mov    rdi,rbx
    0x2c8ae8a: call   1f8dde0 <GameCore::Map::Feature::Instance::GetLayout() const@plt>
    0x2c8ae8f: mov    r14,rax
    0x2c8ae92: test   r14,r14
    0x2c8ae95: je     2c8aeb1
    0x2c8ae97: mov    edi,0x18
    0x2c8ae9c: call   1f90420 <GameCore::Exports::FeatureLayout::operator new(unsigned long)@plt>
    0x2c8aea1: mov    rbx,rax
    0x2c8aea4: mov    rdi,rbx
    0x2c8aea7: mov    rsi,r14
    0x2c8aeaa: call   1f6b420 <GameCore::Exports::FeatureLayout::FeatureLayout(GameCore::Map::FeatureLayout*)@plt>
    0x2c8aeaf: jmp    2c8aeb3
    0x2c8aeb1: xor    ebx,ebx
    0x2c8aeb3: mov    rax,rbx
    0x2c8aeb6: add    rsp,0x8
    0x2c8aeba: pop    rbx
    0x2c8aebb: pop    r14
    0x2c8aebd: ret
    0x2c8aebe: mov    r14,rax
    0x2c8aec1: mov    rdi,rbx
    0x2c8aec4: call   1fb0bf0 <GameCore::Exports::FeatureLayout::operator delete(void*)@plt>
    0x2c8aec9: mov    rdi,r14
    0x2c8aecc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8ae70";
}
// XP2 pending 0x2c8aee0
const GameCore::Interfaces::IMapFeature1::PropertyMap & GameCore::Exports::MapFeature::GetProperties() const {
    /* XP2 assembly
    0x2c8aee0: push   rbx
    0x2c8aee1: mov    rbx,rdi
    0x2c8aee4: add    rbx,0x8
    0x2c8aee8: mov    rdi,rbx
    0x2c8aeeb: call   1ede2b0 <GameCore::Map::Feature::Instance::IsValid() const@plt>
    0x2c8aef0: test   al,al
    0x2c8aef2: je     2c8aefd
    0x2c8aef4: mov    rdi,rbx
    0x2c8aef7: pop    rbx
    0x2c8aef8: jmp    1f087a0 <GameCore::Map::Feature::Instance::GetProperties() const@plt>
    0x2c8aefd: lea    rax,[rip+0xf7be5c]        # 3c06d60 <GameCore::Exports::ms_kEmptyProperties>
    0x2c8af04: pop    rbx
    0x2c8af05: ret
    */
    throw "TODO: reconstruct 0x2c8aee0";
}
// XP2 pending 0x2c8ae00
void GameCore::Exports::MapFeature::Destroy() {
    /* XP2 assembly
    0x2c8ae00: jmp    1f013a0 <GameCore::Exports::MapFeature::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8ae00";
}
// XP2 pending 0x2c8af50
unsigned int GameCore::Exports::MapFeature::IncrementReference() {
    /* XP2 assembly
    0x2c8af50: mov    eax,DWORD PTR [rdi+0x10]
    0x2c8af53: add    eax,0x1
    0x2c8af56: mov    DWORD PTR [rdi+0x10],eax
    0x2c8af59: ret
    */
    throw "TODO: reconstruct 0x2c8af50";
}
// XP2 pending 0x2c8af60
unsigned int GameCore::Exports::MapFeature::DecrementReference() {
    /* XP2 assembly
    0x2c8af60: mov    eax,DWORD PTR [rdi+0x10]
    0x2c8af63: cmp    eax,0x1
    0x2c8af66: jne    2c8af75
    0x2c8af68: push   rax
    0x2c8af69: call   1f8d2a0 <GameCore::Exports::MapFeature::operator delete(void*)@plt>
    0x2c8af6e: xor    eax,eax
    0x2c8af70: add    rsp,0x8
    0x2c8af74: ret
    0x2c8af75: add    eax,0xffffffff
    0x2c8af78: mov    DWORD PTR [rdi+0x10],eax
    0x2c8af7b: ret
    */
    throw "TODO: reconstruct 0x2c8af60";
}
// XP2 pending 0x2c8ad40
void GameCore::Exports::MapFeature::operator delete(void * p) {
    /* XP2 assembly
    0x2c8ad40: push   rax
    0x2c8ad41: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8ad46: pop    rax
    0x2c8ad47: ret
    0x2c8ad48: mov    rdi,rax
    0x2c8ad4b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8ad40";
}
// XP2 pending 0x2c8ad50
void * GameCore::Exports::MapFeature::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8ad50: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8ad50";
}
#endif // XP2 scaffold
