#include "xp2/GameCore/Definition/Strategy_Priority.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21dd5d0
const char * Strategy_Priority::GetListType() const {
    /* XP2 assembly
    0x21dd5d0: add    rdi,0x18
    0x21dd5d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x21dd5d0);
}

// XP2 pending 0x2219060
void Strategy_Priority::SetListType(const char * listType) {
    /* XP2 assembly
    0x2219060: add    rdi,0x18
    0x2219064: test   rsi,rsi
    0x2219067: je     221906e
    0x2219069: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221906e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2219060);
}

// XP2 pending 0x2219080
void Strategy_Priority::SetStrategyType(const char * strategyType) {
    /* XP2 assembly
    0x2219080: add    rdi,0x20
    0x2219084: test   rsi,rsi
    0x2219087: je     221908e
    0x2219089: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221908e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2219080);
}

// XP2 pending 0x2270660
Strategy_Priority::Strategy_Priority() {
    /* XP2 assembly
    0x2270660: push   r15
    0x2270662: push   r14
    0x2270664: push   rbx
    0x2270665: mov    rbx,rdi
    0x2270668: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227066d: mov    rax,QWORD PTR [rip+0x18ae43c]        # 3b1eab0 <vtable for GameCore::Definition::Strategy_Priority+0xf7108>
    0x2270674: add    rax,0x10
    0x2270678: mov    QWORD PTR [rbx],rax
    0x227067b: lea    r14,[rbx+0x18]
    0x227067f: mov    rdi,r14
    0x2270682: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2270687: lea    rdi,[rbx+0x20]
    0x227068b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2270690: pop    rbx
    0x2270691: pop    r14
    0x2270693: pop    r15
    0x2270695: ret
    0x2270696: mov    r15,rax
    0x2270699: mov    rdi,r14
    0x227069c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22706a1: jmp    22706a6
    0x22706a3: mov    r15,rax
    0x22706a6: mov    rdi,rbx
    0x22706a9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22706ae: mov    rdi,r15
    0x22706b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2270660);
}

// XP2 pending 0x22706c0
void Strategy_Priority::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22706c0: mov    DWORD PTR [rdi+0x10],esi
    0x22706c3: ret
    */
    xp2::unimplemented(0x22706c0);
}

// XP2 pending 0x2280960
// XP2 pending 0x2280990
Strategy_Priority::~Strategy_Priority() {
    /* XP2 assembly
    0x2280960: push   rbx
    0x2280961: mov    rbx,rdi
    0x2280964: mov    rax,QWORD PTR [rip+0x189e145]        # 3b1eab0 <vtable for GameCore::Definition::Strategy_Priority+0xf7108>
    0x228096b: add    rax,0x10
    0x228096f: mov    QWORD PTR [rbx],rax
    0x2280972: lea    rdi,[rbx+0x20]
    0x2280976: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228097b: lea    rdi,[rbx+0x18]
    0x228097f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280984: mov    rdi,rbx
    0x2280987: pop    rbx
    0x2280988: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280990: push   rbx
    0x2280991: mov    rbx,rdi
    0x2280994: call   1f14f00 <GameCore::Definition::Strategy_Priority::~Strategy_Priority()@plt>
    0x2280999: mov    rdi,rbx
    0x228099c: pop    rbx
    0x228099d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280960);
}

// XP2 pending 0x2308d40
void Strategy_Priority::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2308d40: mov    DWORD PTR [rdi+0x14],esi
    0x2308d43: ret
    */
    xp2::unimplemented(0x2308d40);
}

// XP2 pending 0x231e770
void Strategy_Priority::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e770: ret
    */
    xp2::unimplemented(0x231e770);
}

// XP2 pending 0x2321750
int32_t Strategy_Priority::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2321750: mov    eax,DWORD PTR [rdi+0x10]
    0x2321753: ret
    */
    xp2::unimplemented(0x2321750);
}

} // namespace xp2::GameCore::Definition
