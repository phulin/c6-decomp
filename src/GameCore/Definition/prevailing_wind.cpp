#include "GameCore/Definition/prevailing_wind.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2205c70
void PrevailingWind::SetDirectionType(const char * directionType) {
    /* XP2 assembly
    0x2205c70: add    rdi,0x28
    0x2205c74: test   rsi,rsi
    0x2205c77: je     2205c7e
    0x2205c79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2205c7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2205c70);
}

// XP2 pending 0x2241f40
void PrevailingWind::Construct() {
    /* XP2 assembly
    0x2241f40: push   r14
    0x2241f42: push   rbx
    0x2241f43: push   rax
    0x2241f44: mov    rbx,rdi
    0x2241f47: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241f4c: mov    rax,QWORD PTR [rip+0x18cee95]        # 3b10de8 <vtable for GameCore::Definition::PrevailingWind+0xea640>
    0x2241f53: add    rax,0x10
    0x2241f57: mov    QWORD PTR [rbx],rax
    0x2241f5a: lea    rdi,[rbx+0x28]
    0x2241f5e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2241f63: add    rsp,0x8
    0x2241f67: pop    rbx
    0x2241f68: pop    r14
    0x2241f6a: ret
    0x2241f6b: mov    r14,rax
    0x2241f6e: mov    rdi,rbx
    0x2241f71: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241f76: mov    rdi,r14
    0x2241f79: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2241f40);
}

// XP2 pending 0x2241f80
void PrevailingWind::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2241f80: mov    DWORD PTR [rdi+0x10],esi
    0x2241f83: ret
    */
    ::xp2::unimplemented(0x2241f80);
}

// XP2 pending 0x2241f90
void PrevailingWind::SetMaximumLatitude(int32_t maximumLatitude) {
    /* XP2 assembly
    0x2241f90: mov    DWORD PTR [rdi+0x18],esi
    0x2241f93: ret
    */
    ::xp2::unimplemented(0x2241f90);
}

// XP2 pending 0x2241fa0
void PrevailingWind::SetMinimumLatitude(int32_t minimumLatitude) {
    /* XP2 assembly
    0x2241fa0: mov    DWORD PTR [rdi+0x1c],esi
    0x2241fa3: ret
    */
    ::xp2::unimplemented(0x2241fa0);
}

// XP2 pending 0x2241fb0
void PrevailingWind::SetWeight(int32_t weight) {
    /* XP2 assembly
    0x2241fb0: mov    DWORD PTR [rdi+0x20],esi
    0x2241fb3: ret
    */
    ::xp2::unimplemented(0x2241fb0);
}

// XP2 pending 0x227ea40
// XP2 pending 0x227ea70
void PrevailingWind::Destruct() {
    /* XP2 assembly
    0x227ea40: push   rbx
    0x227ea41: mov    rbx,rdi
    0x227ea44: mov    rax,QWORD PTR [rip+0x189239d]        # 3b10de8 <vtable for GameCore::Definition::PrevailingWind+0xea640>
    0x227ea4b: add    rax,0x10
    0x227ea4f: mov    QWORD PTR [rbx],rax
    0x227ea52: lea    rdi,[rbx+0x28]
    0x227ea56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ea5b: mov    rdi,rbx
    0x227ea5e: pop    rbx
    0x227ea5f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ea70: push   rbx
    0x227ea71: mov    rbx,rdi
    0x227ea74: call   1f7c0c0 <GameCore::Definition::PrevailingWind::~PrevailingWind()@plt>
    0x227ea79: mov    rdi,rbx
    0x227ea7c: pop    rbx
    0x227ea7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227ea40);
}

// XP2 pending 0x22f0e30
void PrevailingWind::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f0e30: mov    DWORD PTR [rdi+0x14],esi
    0x22f0e33: ret
    */
    ::xp2::unimplemented(0x22f0e30);
}

// XP2 pending 0x231d550
void PrevailingWind::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d550: ret
    */
    ::xp2::unimplemented(0x231d550);
}

} // namespace GameCore::Definition
