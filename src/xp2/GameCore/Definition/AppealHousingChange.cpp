#include "xp2/GameCore/Definition/AppealHousingChange.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e92d0
void AppealHousingChange::SetDescription(const char * description) {
    /* XP2 assembly
    0x21e92d0: add    rdi,0x20
    0x21e92d4: test   rsi,rsi
    0x21e92d7: je     21e92de
    0x21e92d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e92de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e92d0);
}

// XP2 pending 0x21e92f0
void AppealHousingChange::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21e92f0: add    rdi,0x28
    0x21e92f4: test   rsi,rsi
    0x21e92f7: je     21e92fe
    0x21e92f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e92fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e92f0);
}

// XP2 pending 0x2221b30
AppealHousingChange::AppealHousingChange() {
    /* XP2 assembly
    0x2221b30: push   r15
    0x2221b32: push   r14
    0x2221b34: push   rbx
    0x2221b35: mov    rbx,rdi
    0x2221b38: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2221b3d: mov    rax,QWORD PTR [rip+0x18e81c4]        # 3b09d08 <vtable for GameCore::Definition::AppealHousingChange+0xe65e0>
    0x2221b44: add    rax,0x10
    0x2221b48: mov    QWORD PTR [rbx],rax
    0x2221b4b: lea    r14,[rbx+0x20]
    0x2221b4f: mov    rdi,r14
    0x2221b52: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221b57: lea    rdi,[rbx+0x28]
    0x2221b5b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221b60: pop    rbx
    0x2221b61: pop    r14
    0x2221b63: pop    r15
    0x2221b65: ret
    0x2221b66: mov    r15,rax
    0x2221b69: mov    rdi,r14
    0x2221b6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2221b71: jmp    2221b76
    0x2221b73: mov    r15,rax
    0x2221b76: mov    rdi,rbx
    0x2221b79: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2221b7e: mov    rdi,r15
    0x2221b81: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2221b30);
}

// XP2 pending 0x2221b90
void AppealHousingChange::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2221b90: mov    DWORD PTR [rdi+0x10],esi
    0x2221b93: ret
    */
    xp2::unimplemented(0x2221b90);
}

// XP2 pending 0x2221ba0
void AppealHousingChange::SetAppealChange(int32_t appealChange) {
    /* XP2 assembly
    0x2221ba0: mov    DWORD PTR [rdi+0x18],esi
    0x2221ba3: ret
    */
    xp2::unimplemented(0x2221ba0);
}

// XP2 pending 0x2221bb0
void AppealHousingChange::SetMinimumValue(int32_t minimumValue) {
    /* XP2 assembly
    0x2221bb0: mov    DWORD PTR [rdi+0x1c],esi
    0x2221bb3: ret
    */
    xp2::unimplemented(0x2221bb0);
}

// XP2 pending 0x22786a0
// XP2 pending 0x22786d0
AppealHousingChange::~AppealHousingChange() {
    /* XP2 assembly
    0x22786a0: push   rbx
    0x22786a1: mov    rbx,rdi
    0x22786a4: mov    rax,QWORD PTR [rip+0x189165d]        # 3b09d08 <vtable for GameCore::Definition::AppealHousingChange+0xe65e0>
    0x22786ab: add    rax,0x10
    0x22786af: mov    QWORD PTR [rbx],rax
    0x22786b2: lea    rdi,[rbx+0x28]
    0x22786b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22786bb: lea    rdi,[rbx+0x20]
    0x22786bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22786c4: mov    rdi,rbx
    0x22786c7: pop    rbx
    0x22786c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22786d0: push   rbx
    0x22786d1: mov    rbx,rdi
    0x22786d4: call   1ead890 <GameCore::Definition::AppealHousingChange::~AppealHousingChange()@plt>
    0x22786d9: mov    rdi,rbx
    0x22786dc: pop    rbx
    0x22786dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22786a0);
}

// XP2 pending 0x228d990
int32_t AppealHousingChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228d990: mov    eax,DWORD PTR [rdi+0x10]
    0x228d993: ret
    */
    xp2::unimplemented(0x228d990);
}

// XP2 pending 0x22ab5a0
void AppealHousingChange::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ab5a0: mov    DWORD PTR [rdi+0x14],esi
    0x22ab5a3: ret
    */
    xp2::unimplemented(0x22ab5a0);
}

// XP2 pending 0x231acb0
void AppealHousingChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231acb0: ret
    */
    xp2::unimplemented(0x231acb0);
}

} // namespace xp2::GameCore::Definition
