#include "xp2/GameCore/Definition/UnitOperation.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221cfe0
void UnitOperation::SetCategoryInUI(const char * categoryInUI) {
    /* XP2 assembly
    0x221cfe0: push   r14
    0x221cfe2: push   rbx
    0x221cfe3: push   rax
    0x221cfe4: mov    rbx,rdi
    0x221cfe7: test   rsi,rsi
    0x221cfea: je     221d016
    0x221cfec: mov    r14,rsp
    0x221cfef: mov    rdi,r14
    0x221cff2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221cff7: add    rbx,0x48
    0x221cffb: mov    rdi,rbx
    0x221cffe: mov    rsi,r14
    0x221d001: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d006: mov    rdi,rsp
    0x221d009: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d00e: add    rsp,0x8
    0x221d012: pop    rbx
    0x221d013: pop    r14
    0x221d015: ret
    0x221d016: add    rbx,0x48
    0x221d01a: mov    rdi,rbx
    0x221d01d: add    rsp,0x8
    0x221d021: pop    rbx
    0x221d022: pop    r14
    0x221d024: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d029: mov    rbx,rax
    0x221d02c: mov    rdi,rsp
    0x221d02f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d034: mov    rdi,rbx
    0x221d037: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221cfe0);
}

// XP2 pending 0x221d040
void UnitOperation::SetDescription(const char * description) {
    /* XP2 assembly
    0x221d040: add    rdi,0x30
    0x221d044: test   rsi,rsi
    0x221d047: je     221d04e
    0x221d049: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221d04e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221d040);
}

// XP2 pending 0x221d060
void UnitOperation::SetDisabledHelp(const char * disabledHelp) {
    /* XP2 assembly
    0x221d060: push   r14
    0x221d062: push   rbx
    0x221d063: push   rax
    0x221d064: mov    rbx,rdi
    0x221d067: test   rsi,rsi
    0x221d06a: je     221d096
    0x221d06c: mov    r14,rsp
    0x221d06f: mov    rdi,r14
    0x221d072: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d077: add    rbx,0x58
    0x221d07b: mov    rdi,rbx
    0x221d07e: mov    rsi,r14
    0x221d081: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d086: mov    rdi,rsp
    0x221d089: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d08e: add    rsp,0x8
    0x221d092: pop    rbx
    0x221d093: pop    r14
    0x221d095: ret
    0x221d096: add    rbx,0x58
    0x221d09a: mov    rdi,rbx
    0x221d09d: add    rsp,0x8
    0x221d0a1: pop    rbx
    0x221d0a2: pop    r14
    0x221d0a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d0a9: mov    rbx,rax
    0x221d0ac: mov    rdi,rsp
    0x221d0af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d0b4: mov    rdi,rbx
    0x221d0b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221d060);
}

// XP2 pending 0x221d0c0
void UnitOperation::SetHelp(const char * help) {
    /* XP2 assembly
    0x221d0c0: push   r14
    0x221d0c2: push   rbx
    0x221d0c3: push   rax
    0x221d0c4: mov    rbx,rdi
    0x221d0c7: test   rsi,rsi
    0x221d0ca: je     221d0f6
    0x221d0cc: mov    r14,rsp
    0x221d0cf: mov    rdi,r14
    0x221d0d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d0d7: add    rbx,0x68
    0x221d0db: mov    rdi,rbx
    0x221d0de: mov    rsi,r14
    0x221d0e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d0e6: mov    rdi,rsp
    0x221d0e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d0ee: add    rsp,0x8
    0x221d0f2: pop    rbx
    0x221d0f3: pop    r14
    0x221d0f5: ret
    0x221d0f6: add    rbx,0x68
    0x221d0fa: mov    rdi,rbx
    0x221d0fd: add    rsp,0x8
    0x221d101: pop    rbx
    0x221d102: pop    r14
    0x221d104: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d109: mov    rbx,rax
    0x221d10c: mov    rdi,rsp
    0x221d10f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d114: mov    rdi,rbx
    0x221d117: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221d0c0);
}

// XP2 pending 0x221d120
void UnitOperation::SetHotkeyId(const char * hotkeyId) {
    /* XP2 assembly
    0x221d120: push   r14
    0x221d122: push   rbx
    0x221d123: push   rax
    0x221d124: mov    rbx,rdi
    0x221d127: test   rsi,rsi
    0x221d12a: je     221d156
    0x221d12c: mov    r14,rsp
    0x221d12f: mov    rdi,r14
    0x221d132: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d137: add    rbx,0x78
    0x221d13b: mov    rdi,rbx
    0x221d13e: mov    rsi,r14
    0x221d141: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d146: mov    rdi,rsp
    0x221d149: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d14e: add    rsp,0x8
    0x221d152: pop    rbx
    0x221d153: pop    r14
    0x221d155: ret
    0x221d156: add    rbx,0x78
    0x221d15a: mov    rdi,rbx
    0x221d15d: add    rsp,0x8
    0x221d161: pop    rbx
    0x221d162: pop    r14
    0x221d164: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d169: mov    rbx,rax
    0x221d16c: mov    rdi,rsp
    0x221d16f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d174: mov    rdi,rbx
    0x221d177: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221d120);
}

// XP2 pending 0x221d180
void UnitOperation::SetIcon(const char * icon) {
    /* XP2 assembly
    0x221d180: add    rdi,0x38
    0x221d184: test   rsi,rsi
    0x221d187: je     221d18e
    0x221d189: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221d18e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221d180);
}

// XP2 pending 0x221d1a0
void UnitOperation::SetInterfaceMode(const char * interfaceMode) {
    /* XP2 assembly
    0x221d1a0: push   r14
    0x221d1a2: push   rbx
    0x221d1a3: push   rax
    0x221d1a4: mov    rbx,rdi
    0x221d1a7: test   rsi,rsi
    0x221d1aa: je     221d1d9
    0x221d1ac: mov    r14,rsp
    0x221d1af: mov    rdi,r14
    0x221d1b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d1b7: add    rbx,0x88
    0x221d1be: mov    rdi,rbx
    0x221d1c1: mov    rsi,r14
    0x221d1c4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d1c9: mov    rdi,rsp
    0x221d1cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d1d1: add    rsp,0x8
    0x221d1d5: pop    rbx
    0x221d1d6: pop    r14
    0x221d1d8: ret
    0x221d1d9: add    rbx,0x88
    0x221d1e0: mov    rdi,rbx
    0x221d1e3: add    rsp,0x8
    0x221d1e7: pop    rbx
    0x221d1e8: pop    r14
    0x221d1ea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d1ef: mov    rbx,rax
    0x221d1f2: mov    rdi,rsp
    0x221d1f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d1fa: mov    rdi,rbx
    0x221d1fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221d1a0);
}

// XP2 pending 0x221d210
void UnitOperation::SetOperationType(const char * operationType) {
    /* XP2 assembly
    0x221d210: push   r14
    0x221d212: push   rbx
    0x221d213: push   rax
    0x221d214: mov    rbx,rsi
    0x221d217: mov    r14,rdi
    0x221d21a: lea    rdi,[r14+0x40]
    0x221d21e: test   rbx,rbx
    0x221d221: je     221d235
    0x221d223: mov    rsi,rbx
    0x221d226: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221d22b: mov    rdi,rbx
    0x221d22e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221d233: jmp    221d23c
    0x221d235: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221d23a: xor    eax,eax
    0x221d23c: mov    DWORD PTR [r14+0x18],eax
    0x221d240: add    rsp,0x8
    0x221d244: pop    rbx
    0x221d245: pop    r14
    0x221d247: ret
    */
    xp2::unimplemented(0x221d210);
}

// XP2 pending 0x221d250
void UnitOperation::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x221d250: push   r14
    0x221d252: push   rbx
    0x221d253: push   rax
    0x221d254: mov    rbx,rdi
    0x221d257: test   rsi,rsi
    0x221d25a: je     221d289
    0x221d25c: mov    r14,rsp
    0x221d25f: mov    rdi,r14
    0x221d262: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d267: add    rbx,0x98
    0x221d26e: mov    rdi,rbx
    0x221d271: mov    rsi,r14
    0x221d274: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d279: mov    rdi,rsp
    0x221d27c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d281: add    rsp,0x8
    0x221d285: pop    rbx
    0x221d286: pop    r14
    0x221d288: ret
    0x221d289: add    rbx,0x98
    0x221d290: mov    rdi,rbx
    0x221d293: add    rsp,0x8
    0x221d297: pop    rbx
    0x221d298: pop    r14
    0x221d29a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d29f: mov    rbx,rax
    0x221d2a2: mov    rdi,rsp
    0x221d2a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d2aa: mov    rdi,rbx
    0x221d2ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221d250);
}

// XP2 pending 0x221d2c0
void UnitOperation::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x221d2c0: push   r14
    0x221d2c2: push   rbx
    0x221d2c3: push   rax
    0x221d2c4: mov    rbx,rdi
    0x221d2c7: test   rsi,rsi
    0x221d2ca: je     221d2f9
    0x221d2cc: mov    r14,rsp
    0x221d2cf: mov    rdi,r14
    0x221d2d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d2d7: add    rbx,0xa8
    0x221d2de: mov    rdi,rbx
    0x221d2e1: mov    rsi,r14
    0x221d2e4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d2e9: mov    rdi,rsp
    0x221d2ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d2f1: add    rsp,0x8
    0x221d2f5: pop    rbx
    0x221d2f6: pop    r14
    0x221d2f8: ret
    0x221d2f9: add    rbx,0xa8
    0x221d300: mov    rdi,rbx
    0x221d303: add    rsp,0x8
    0x221d307: pop    rbx
    0x221d308: pop    r14
    0x221d30a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d30f: mov    rbx,rax
    0x221d312: mov    rdi,rsp
    0x221d315: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d31a: mov    rdi,rbx
    0x221d31d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221d2c0);
}

// XP2 pending 0x221d330
void UnitOperation::SetSound(const char * sound) {
    /* XP2 assembly
    0x221d330: push   r14
    0x221d332: push   rbx
    0x221d333: push   rax
    0x221d334: mov    rbx,rdi
    0x221d337: test   rsi,rsi
    0x221d33a: je     221d369
    0x221d33c: mov    r14,rsp
    0x221d33f: mov    rdi,r14
    0x221d342: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d347: add    rbx,0xb8
    0x221d34e: mov    rdi,rbx
    0x221d351: mov    rsi,r14
    0x221d354: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d359: mov    rdi,rsp
    0x221d35c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d361: add    rsp,0x8
    0x221d365: pop    rbx
    0x221d366: pop    r14
    0x221d368: ret
    0x221d369: add    rbx,0xb8
    0x221d370: mov    rdi,rbx
    0x221d373: add    rsp,0x8
    0x221d377: pop    rbx
    0x221d378: pop    r14
    0x221d37a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d37f: mov    rbx,rax
    0x221d382: mov    rdi,rsp
    0x221d385: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d38a: mov    rdi,rbx
    0x221d38d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221d330);
}

// XP2 pending 0x221d3a0
void UnitOperation::SetTargetDistrict(const char * targetDistrict) {
    /* XP2 assembly
    0x221d3a0: push   r14
    0x221d3a2: push   rbx
    0x221d3a3: push   rax
    0x221d3a4: mov    rbx,rdi
    0x221d3a7: test   rsi,rsi
    0x221d3aa: je     221d3d9
    0x221d3ac: mov    r14,rsp
    0x221d3af: mov    rdi,r14
    0x221d3b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d3b7: add    rbx,0xc8
    0x221d3be: mov    rdi,rbx
    0x221d3c1: mov    rsi,r14
    0x221d3c4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d3c9: mov    rdi,rsp
    0x221d3cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d3d1: add    rsp,0x8
    0x221d3d5: pop    rbx
    0x221d3d6: pop    r14
    0x221d3d8: ret
    0x221d3d9: add    rbx,0xc8
    0x221d3e0: mov    rdi,rbx
    0x221d3e3: add    rsp,0x8
    0x221d3e7: pop    rbx
    0x221d3e8: pop    r14
    0x221d3ea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d3ef: mov    rbx,rax
    0x221d3f2: mov    rdi,rsp
    0x221d3f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d3fa: mov    rdi,rbx
    0x221d3fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221d3a0);
}

// XP2 pending 0x2275be0
UnitOperation::UnitOperation() {
    /* XP2 assembly
    0x2275be0: push   rbp
    0x2275be1: push   r15
    0x2275be3: push   r14
    0x2275be5: push   r13
    0x2275be7: push   r12
    0x2275be9: push   rbx
    0x2275bea: sub    rsp,0x38
    0x2275bee: mov    r12,rdi
    0x2275bf1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2275bf6: mov    rax,QWORD PTR [rip+0x18a7e43]        # 3b1da40 <vtable for GameCore::Definition::UnitOperation+0xf5a98>
    0x2275bfd: add    rax,0x10
    0x2275c01: mov    QWORD PTR [r12],rax
    0x2275c05: lea    rbp,[r12+0x30]
    0x2275c0a: mov    rdi,rbp
    0x2275c0d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275c12: lea    r15,[r12+0x38]
    0x2275c17: mov    rdi,r15
    0x2275c1a: mov    QWORD PTR [rsp+0x30],rbp
    0x2275c1f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275c24: lea    r13,[r12+0x40]
    0x2275c29: mov    rdi,r13
    0x2275c2c: mov    QWORD PTR [rsp+0x28],r15
    0x2275c31: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275c36: lea    rbx,[r12+0x48]
    0x2275c3b: mov    rdi,rbx
    0x2275c3e: mov    QWORD PTR [rsp+0x20],r13
    0x2275c43: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275c48: lea    r14,[r12+0x58]
    0x2275c4d: mov    rdi,r14
    0x2275c50: mov    QWORD PTR [rsp+0x18],rbx
    0x2275c55: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275c5a: lea    rbp,[r12+0x68]
    0x2275c5f: mov    rdi,rbp
    0x2275c62: mov    QWORD PTR [rsp+0x10],r14
    0x2275c67: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275c6c: lea    rbx,[r12+0x78]
    0x2275c71: mov    rdi,rbx
    0x2275c74: mov    QWORD PTR [rsp+0x8],rbp
    0x2275c79: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275c7e: mov    QWORD PTR [rsp],rbx
    0x2275c82: lea    rbx,[r12+0x88]
    0x2275c8a: mov    rdi,rbx
    0x2275c8d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275c92: lea    r13,[r12+0x98]
    0x2275c9a: mov    rdi,r13
    0x2275c9d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275ca2: lea    rbp,[r12+0xa8]
    0x2275caa: mov    rdi,rbp
    0x2275cad: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275cb2: lea    r14,[r12+0xb8]
    0x2275cba: mov    rdi,r14
    0x2275cbd: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275cc2: lea    rdi,[r12+0xc8]
    0x2275cca: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275ccf: add    rsp,0x38
    0x2275cd3: pop    rbx
    0x2275cd4: pop    r12
    0x2275cd6: pop    r13
    0x2275cd8: pop    r14
    0x2275cda: pop    r15
    0x2275cdc: pop    rbp
    0x2275cdd: ret
    0x2275cde: mov    r15,rax
    0x2275ce1: mov    rdi,r14
    0x2275ce4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275ce9: jmp    2275cee
    0x2275ceb: mov    r15,rax
    0x2275cee: mov    rdi,rbp
    0x2275cf1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275cf6: jmp    2275cfb
    0x2275cf8: mov    r15,rax
    0x2275cfb: mov    rdi,r13
    0x2275cfe: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275d03: jmp    2275d08
    0x2275d05: mov    r15,rax
    0x2275d08: mov    rdi,rbx
    0x2275d0b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275d10: jmp    2275d15
    0x2275d12: mov    r15,rax
    0x2275d15: mov    rdi,QWORD PTR [rsp]
    0x2275d19: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275d1e: mov    rdi,QWORD PTR [rsp+0x8]
    0x2275d23: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275d28: mov    rdi,QWORD PTR [rsp+0x10]
    0x2275d2d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275d32: mov    rdi,QWORD PTR [rsp+0x18]
    0x2275d37: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275d3c: mov    rdi,QWORD PTR [rsp+0x20]
    0x2275d41: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2275d46: mov    rdi,QWORD PTR [rsp+0x28]
    0x2275d4b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2275d50: mov    rdi,QWORD PTR [rsp+0x30]
    0x2275d55: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2275d5a: mov    rdi,r12
    0x2275d5d: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2275d62: mov    rdi,r15
    0x2275d65: call   1f76d40 <_Unwind_Resume@plt>
    0x2275d6a: mov    r15,rax
    0x2275d6d: jmp    2275d1e
    0x2275d6f: mov    r15,rax
    0x2275d72: jmp    2275d28
    0x2275d74: mov    r15,rax
    0x2275d77: jmp    2275d32
    0x2275d79: mov    r15,rax
    0x2275d7c: jmp    2275d3c
    0x2275d7e: mov    r15,rax
    0x2275d81: jmp    2275d46
    0x2275d83: mov    r15,rax
    0x2275d86: jmp    2275d50
    0x2275d88: mov    r15,rax
    0x2275d8b: jmp    2275d5a
    */
    xp2::unimplemented(0x2275be0);
}

// XP2 pending 0x2275d90
void UnitOperation::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2275d90: mov    DWORD PTR [rdi+0x10],esi
    0x2275d93: ret
    */
    xp2::unimplemented(0x2275d90);
}

// XP2 pending 0x2275da0
void UnitOperation::SetBaseProbability(int32_t baseProbability) {
    /* XP2 assembly
    0x2275da0: mov    DWORD PTR [rdi+0x1c],esi
    0x2275da3: ret
    */
    xp2::unimplemented(0x2275da0);
}

// XP2 pending 0x2275db0
void UnitOperation::SetEnemyLevelProbChange(int32_t enemyLevelProbChange) {
    /* XP2 assembly
    0x2275db0: mov    DWORD PTR [rdi+0x20],esi
    0x2275db3: ret
    */
    xp2::unimplemented(0x2275db0);
}

// XP2 pending 0x2275dc0
void UnitOperation::SetEnemyProbChange(int32_t enemyProbChange) {
    /* XP2 assembly
    0x2275dc0: mov    DWORD PTR [rdi+0x24],esi
    0x2275dc3: ret
    */
    xp2::unimplemented(0x2275dc0);
}

// XP2 pending 0x2275dd0
void UnitOperation::SetIsHoldCycling(bool holdCycling) {
    /* XP2 assembly
    0x2275dd0: mov    al,BYTE PTR [rdi+0xd8]
    0x2275dd6: and    al,0xfe
    0x2275dd8: or     al,sil
    0x2275ddb: mov    BYTE PTR [rdi+0xd8],al
    0x2275de1: ret
    */
    xp2::unimplemented(0x2275dd0);
}

// XP2 pending 0x2275df0
void UnitOperation::SetLevelProbChange(int32_t levelProbChange) {
    /* XP2 assembly
    0x2275df0: mov    DWORD PTR [rdi+0x28],esi
    0x2275df3: ret
    */
    xp2::unimplemented(0x2275df0);
}

// XP2 pending 0x2275e00
void UnitOperation::SetIsOffensive(bool offensive) {
    /* XP2 assembly
    0x2275e00: mov    al,BYTE PTR [rdi+0xd8]
    0x2275e06: add    sil,sil
    0x2275e09: and    al,0xfd
    0x2275e0b: or     al,sil
    0x2275e0e: mov    BYTE PTR [rdi+0xd8],al
    0x2275e14: ret
    */
    xp2::unimplemented(0x2275e00);
}

// XP2 pending 0x2275e20
void UnitOperation::SetTurns(int32_t turns) {
    /* XP2 assembly
    0x2275e20: mov    DWORD PTR [rdi+0x2c],esi
    0x2275e23: ret
    */
    xp2::unimplemented(0x2275e20);
}

// XP2 pending 0x2275e30
void UnitOperation::SetIsVisibleInUI(bool visibleInUI) {
    /* XP2 assembly
    0x2275e30: mov    al,BYTE PTR [rdi+0xd8]
    0x2275e36: shl    sil,0x2
    0x2275e3a: and    al,0xfb
    0x2275e3c: or     al,sil
    0x2275e3f: mov    BYTE PTR [rdi+0xd8],al
    0x2275e45: ret
    */
    xp2::unimplemented(0x2275e30);
}

// XP2 pending 0x22816d0
// XP2 pending 0x2281770
UnitOperation::~UnitOperation() {
    /* XP2 assembly
    0x22816d0: push   rbx
    0x22816d1: mov    rbx,rdi
    0x22816d4: mov    rax,QWORD PTR [rip+0x189c365]        # 3b1da40 <vtable for GameCore::Definition::UnitOperation+0xf5a98>
    0x22816db: add    rax,0x10
    0x22816df: mov    QWORD PTR [rbx],rax
    0x22816e2: lea    rdi,[rbx+0xc8]
    0x22816e9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22816ee: lea    rdi,[rbx+0xb8]
    0x22816f5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22816fa: lea    rdi,[rbx+0xa8]
    0x2281701: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281706: lea    rdi,[rbx+0x98]
    0x228170d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281712: lea    rdi,[rbx+0x88]
    0x2281719: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228171e: lea    rdi,[rbx+0x78]
    0x2281722: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281727: lea    rdi,[rbx+0x68]
    0x228172b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281730: lea    rdi,[rbx+0x58]
    0x2281734: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281739: lea    rdi,[rbx+0x48]
    0x228173d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281742: lea    rdi,[rbx+0x40]
    0x2281746: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228174b: lea    rdi,[rbx+0x38]
    0x228174f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281754: lea    rdi,[rbx+0x30]
    0x2281758: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228175d: mov    rdi,rbx
    0x2281760: pop    rbx
    0x2281761: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281770: push   rbx
    0x2281771: mov    rbx,rdi
    0x2281774: call   1f23340 <GameCore::Definition::UnitOperation::~UnitOperation()@plt>
    0x2281779: mov    rdi,rbx
    0x228177c: pop    rbx
    0x228177d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22816d0);
}

// XP2 pending 0x2313ed0
void UnitOperation::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2313ed0: mov    DWORD PTR [rdi+0x14],esi
    0x2313ed3: ret
    */
    xp2::unimplemented(0x2313ed0);
}

// XP2 pending 0x231f010
void UnitOperation::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f010: push   r14
    0x231f012: push   rbx
    0x231f013: push   rax
    0x231f014: mov    r14,rsi
    0x231f017: mov    rbx,rdi
    0x231f01a: call   1ef7370 <GameCore::Definition::UnitOperation::GetTypeName() const@plt>
    0x231f01f: mov    rdi,rbx
    0x231f022: mov    rsi,r14
    0x231f025: mov    rdx,rax
    0x231f028: add    rsp,0x8
    0x231f02c: pop    rbx
    0x231f02d: pop    r14
    0x231f02f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231f010);
}

// XP2 pending 0x2324e50
int32_t UnitOperation::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2324e50: mov    eax,DWORD PTR [rdi+0x10]
    0x2324e53: ret
    */
    xp2::unimplemented(0x2324e50);
}

// XP2 pending 0x2324e70
void UnitOperation::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2324e70: mov    QWORD PTR [rdi+0xe0],rsi
    0x2324e77: ret
    */
    xp2::unimplemented(0x2324e70);
}

// XP2 pending 0x2324ea0
void UnitOperation::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2324ea0: mov    QWORD PTR [rdi+0xe8],rsi
    0x2324ea7: ret
    */
    xp2::unimplemented(0x2324ea0);
}

// XP2 pending 0x2324ed0
void UnitOperation::SetTargetDistrictReference(const GameCore::Definition::District * targetDistrictReference) {
    /* XP2 assembly
    0x2324ed0: mov    QWORD PTR [rdi+0xf0],rsi
    0x2324ed7: ret
    */
    xp2::unimplemented(0x2324ed0);
}

// XP2 pending 0x295c910
const char * UnitOperation::GetDescription() const {
    /* XP2 assembly
    0x295c910: add    rdi,0x30
    0x295c914: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x295c910);
}

} // namespace xp2::GameCore::Definition
