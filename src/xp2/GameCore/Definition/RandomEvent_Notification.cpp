#include "xp2/GameCore/Definition/RandomEvent_Notification.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22094d0
void RandomEvent_Notification::SetNotificationType(const char * notificationType) {
    /* XP2 assembly
    0x22094d0: push   r14
    0x22094d2: push   rbx
    0x22094d3: push   rax
    0x22094d4: mov    rbx,rsi
    0x22094d7: mov    r14,rdi
    0x22094da: lea    rdi,[r14+0x38]
    0x22094de: test   rbx,rbx
    0x22094e1: je     22094f5
    0x22094e3: mov    rsi,rbx
    0x22094e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22094eb: mov    rdi,rbx
    0x22094ee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22094f3: jmp    22094fc
    0x22094f5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22094fa: xor    eax,eax
    0x22094fc: mov    DWORD PTR [r14+0x18],eax
    0x2209500: add    rsp,0x8
    0x2209504: pop    rbx
    0x2209505: pop    r14
    0x2209507: ret
    */
    xp2::unimplemented(0x22094d0);
}

// XP2 pending 0x2209510
void RandomEvent_Notification::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2209510: push   r14
    0x2209512: push   rbx
    0x2209513: push   rax
    0x2209514: mov    rbx,rsi
    0x2209517: mov    r14,rdi
    0x220951a: lea    rdi,[r14+0x40]
    0x220951e: test   rbx,rbx
    0x2209521: je     2209535
    0x2209523: mov    rsi,rbx
    0x2209526: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220952b: mov    rdi,rbx
    0x220952e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209533: jmp    220953c
    0x2209535: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220953a: xor    eax,eax
    0x220953c: mov    DWORD PTR [r14+0x1c],eax
    0x2209540: add    rsp,0x8
    0x2209544: pop    rbx
    0x2209545: pop    r14
    0x2209547: ret
    */
    xp2::unimplemented(0x2209510);
}

// XP2 pending 0x2209550
void RandomEvent_Notification::SetSummary(const char * summary) {
    /* XP2 assembly
    0x2209550: add    rdi,0x48
    0x2209554: test   rsi,rsi
    0x2209557: je     220955e
    0x2209559: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220955e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2209550);
}

// XP2 pending 0x2209570
void RandomEvent_Notification::SetTitle(const char * title) {
    /* XP2 assembly
    0x2209570: add    rdi,0x50
    0x2209574: test   rsi,rsi
    0x2209577: je     220957e
    0x2209579: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220957e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2209570);
}

// XP2 pending 0x2245ee0
RandomEvent_Notification::RandomEvent_Notification() {
    /* XP2 assembly
    0x2245ee0: push   r15
    0x2245ee2: push   r14
    0x2245ee4: push   r13
    0x2245ee6: push   r12
    0x2245ee8: push   rbx
    0x2245ee9: mov    rbx,rdi
    0x2245eec: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245ef1: mov    rax,QWORD PTR [rip+0x18dbc10]        # 3b21b08 <vtable for GameCore::Definition::RandomEvent_Notification+0xface0>
    0x2245ef8: add    rax,0x10
    0x2245efc: mov    QWORD PTR [rbx],rax
    0x2245eff: lea    rdi,[rbx+0x20]
    0x2245f03: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245f08: lea    rdi,[rbx+0x28]
    0x2245f0c: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245f11: lea    rdi,[rbx+0x30]
    0x2245f15: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245f1a: lea    r14,[rbx+0x38]
    0x2245f1e: mov    rdi,r14
    0x2245f21: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245f26: lea    r15,[rbx+0x40]
    0x2245f2a: mov    rdi,r15
    0x2245f2d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245f32: lea    r13,[rbx+0x48]
    0x2245f36: mov    rdi,r13
    0x2245f39: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245f3e: lea    rdi,[rbx+0x50]
    0x2245f42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245f47: pop    rbx
    0x2245f48: pop    r12
    0x2245f4a: pop    r13
    0x2245f4c: pop    r14
    0x2245f4e: pop    r15
    0x2245f50: ret
    0x2245f51: mov    r12,rax
    0x2245f54: mov    rdi,r13
    0x2245f57: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245f5c: jmp    2245f61
    0x2245f5e: mov    r12,rax
    0x2245f61: mov    rdi,r15
    0x2245f64: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245f69: jmp    2245f6e
    0x2245f6b: mov    r12,rax
    0x2245f6e: mov    rdi,r14
    0x2245f71: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245f76: jmp    2245f7b
    0x2245f78: mov    r12,rax
    0x2245f7b: mov    rdi,rbx
    0x2245f7e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245f83: mov    rdi,r12
    0x2245f86: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2245ee0);
}

// XP2 pending 0x2245f90
void RandomEvent_Notification::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2245f90: mov    DWORD PTR [rdi+0x10],esi
    0x2245f93: ret
    */
    xp2::unimplemented(0x2245f90);
}

// XP2 pending 0x2245fa0
void RandomEvent_Notification::SetCompilationRadius(const xp2::Type<"GameCore::Optional<int>"> & compilationRadius) {
    /* XP2 assembly
    0x2245fa0: add    rdi,0x20
    0x2245fa4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x2245fa0);
}

// XP2 pending 0x2245fb0
void RandomEvent_Notification::SetMaxTurn(const xp2::Type<"GameCore::Optional<int>"> & maxTurn) {
    /* XP2 assembly
    0x2245fb0: add    rdi,0x28
    0x2245fb4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x2245fb0);
}

// XP2 pending 0x2245fc0
void RandomEvent_Notification::SetMinTurn(const xp2::Type<"GameCore::Optional<int>"> & minTurn) {
    /* XP2 assembly
    0x2245fc0: add    rdi,0x30
    0x2245fc4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x2245fc0);
}

// XP2 pending 0x227f720
// XP2 pending 0x227f760
RandomEvent_Notification::~RandomEvent_Notification() {
    /* XP2 assembly
    0x227f720: push   rbx
    0x227f721: mov    rbx,rdi
    0x227f724: mov    rax,QWORD PTR [rip+0x18a23dd]        # 3b21b08 <vtable for GameCore::Definition::RandomEvent_Notification+0xface0>
    0x227f72b: add    rax,0x10
    0x227f72f: mov    QWORD PTR [rbx],rax
    0x227f732: lea    rdi,[rbx+0x50]
    0x227f736: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f73b: lea    rdi,[rbx+0x48]
    0x227f73f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f744: lea    rdi,[rbx+0x40]
    0x227f748: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f74d: lea    rdi,[rbx+0x38]
    0x227f751: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f756: mov    rdi,rbx
    0x227f759: pop    rbx
    0x227f75a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f760: push   rbx
    0x227f761: mov    rbx,rdi
    0x227f764: call   1fa6070 <GameCore::Definition::RandomEvent_Notification::~RandomEvent_Notification()@plt>
    0x227f769: mov    rdi,rbx
    0x227f76c: pop    rbx
    0x227f76d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227f720);
}

// XP2 pending 0x22f9f40
void RandomEvent_Notification::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f9f40: mov    DWORD PTR [rdi+0x14],esi
    0x22f9f43: ret
    */
    xp2::unimplemented(0x22f9f40);
}

// XP2 pending 0x231db10
void RandomEvent_Notification::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231db10: ret
    */
    xp2::unimplemented(0x231db10);
}

} // namespace xp2::GameCore::Definition
