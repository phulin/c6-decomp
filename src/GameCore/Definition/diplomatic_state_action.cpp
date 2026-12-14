#include "GameCore/Definition/diplomatic_state_action.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f35c0
void DiplomaticStateAction::SetTransitionToState(const char * transitionToState) {
    /* XP2 assembly
    0x21f35c0: push   r14
    0x21f35c2: push   rbx
    0x21f35c3: push   rax
    0x21f35c4: mov    rbx,rdi
    0x21f35c7: test   rsi,rsi
    0x21f35ca: je     21f35f6
    0x21f35cc: mov    r14,rsp
    0x21f35cf: mov    rdi,r14
    0x21f35d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f35d7: add    rbx,0x28
    0x21f35db: mov    rdi,rbx
    0x21f35de: mov    rsi,r14
    0x21f35e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f35e6: mov    rdi,rsp
    0x21f35e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f35ee: add    rsp,0x8
    0x21f35f2: pop    rbx
    0x21f35f3: pop    r14
    0x21f35f5: ret
    0x21f35f6: add    rbx,0x28
    0x21f35fa: mov    rdi,rbx
    0x21f35fd: add    rsp,0x8
    0x21f3601: pop    rbx
    0x21f3602: pop    r14
    0x21f3604: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f3609: mov    rbx,rax
    0x21f360c: mov    rdi,rsp
    0x21f360f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f3614: mov    rdi,rbx
    0x21f3617: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f35c0);
}

// XP2 pending 0x222ce20
void DiplomaticStateAction::Construct() {
    /* XP2 assembly
    0x222ce20: push   r14
    0x222ce22: push   rbx
    0x222ce23: push   rax
    0x222ce24: mov    rbx,rdi
    0x222ce27: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222ce2c: mov    rax,QWORD PTR [rip+0x18e41fd]        # 3b11030 <vtable for GameCore::Definition::DiplomaticStateAction+0xeca08>
    0x222ce33: add    rax,0x10
    0x222ce37: mov    QWORD PTR [rbx],rax
    0x222ce3a: lea    rdi,[rbx+0x28]
    0x222ce3e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222ce43: add    rsp,0x8
    0x222ce47: pop    rbx
    0x222ce48: pop    r14
    0x222ce4a: ret
    0x222ce4b: mov    r14,rax
    0x222ce4e: mov    rdi,rbx
    0x222ce51: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222ce56: mov    rdi,r14
    0x222ce59: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222ce20);
}

// XP2 pending 0x227a930
// XP2 pending 0x227a960
void DiplomaticStateAction::Destruct() {
    /* XP2 assembly
    0x227a930: push   rbx
    0x227a931: mov    rbx,rdi
    0x227a934: mov    rax,QWORD PTR [rip+0x18966f5]        # 3b11030 <vtable for GameCore::Definition::DiplomaticStateAction+0xeca08>
    0x227a93b: add    rax,0x10
    0x227a93f: mov    QWORD PTR [rbx],rax
    0x227a942: lea    rdi,[rbx+0x28]
    0x227a946: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a94b: mov    rdi,rbx
    0x227a94e: pop    rbx
    0x227a94f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a960: push   rbx
    0x227a961: mov    rbx,rdi
    0x227a964: call   1f81ab0 <GameCore::Definition::DiplomaticStateAction::~DiplomaticStateAction()@plt>
    0x227a969: mov    rdi,rbx
    0x227a96c: pop    rbx
    0x227a96d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a930);
}

// XP2 pending 0x231b8f0
void DiplomaticStateAction::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b8f0: ret
    */
    ::xp2::unimplemented(0x231b8f0);
}

} // namespace GameCore::Definition
