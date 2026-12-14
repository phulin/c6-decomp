#include "GameCore/Definition/discussion.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2038dd0
const GameCore::Definition::EmergencyAlliance * Discussion::GetEmergencyReference() const {
    /* XP2 assembly
    0x2038dd0: mov    rax,QWORD PTR [rdi+0x70]
    0x2038dd4: ret
    */
    ::xp2::unimplemented(0x2038dd0);
}

// XP2 pending 0x203bba0
const GameCore::Definition::CongressAiChangeReferenceCollection & Discussion::GetAiChangeCollectionReference() const {
    /* XP2 assembly
    0x203bba0: lea    rax,[rdi+0x58]
    0x203bba4: ret
    */
    ::xp2::unimplemented(0x203bba0);
}

// XP2 pending 0x210e4b0
int32_t Discussion::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210e4b0: mov    eax,DWORD PTR [rdi+0x10]
    0x210e4b3: ret
    */
    ::xp2::unimplemented(0x210e4b0);
}

// XP2 pending 0x21f45b0
void Discussion::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f45b0: add    rdi,0x28
    0x21f45b4: test   rsi,rsi
    0x21f45b7: je     21f45be
    0x21f45b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f45be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f45b0);
}

// XP2 pending 0x21f45d0
void Discussion::SetDiscussionType(const char * discussionType) {
    /* XP2 assembly
    0x21f45d0: push   r14
    0x21f45d2: push   rbx
    0x21f45d3: push   rax
    0x21f45d4: mov    rbx,rsi
    0x21f45d7: mov    r14,rdi
    0x21f45da: lea    rdi,[r14+0x30]
    0x21f45de: test   rbx,rbx
    0x21f45e1: je     21f45f5
    0x21f45e3: mov    rsi,rbx
    0x21f45e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f45eb: mov    rdi,rbx
    0x21f45ee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f45f3: jmp    21f45fc
    0x21f45f5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f45fa: xor    eax,eax
    0x21f45fc: mov    DWORD PTR [r14+0x18],eax
    0x21f4600: add    rsp,0x8
    0x21f4604: pop    rbx
    0x21f4605: pop    r14
    0x21f4607: ret
    */
    ::xp2::unimplemented(0x21f45d0);
}

// XP2 pending 0x21f4610
void Discussion::SetEmergencyType(const char * emergencyType) {
    /* XP2 assembly
    0x21f4610: push   r15
    0x21f4612: push   r14
    0x21f4614: push   rbx
    0x21f4615: sub    rsp,0x10
    0x21f4619: mov    rbx,rsi
    0x21f461c: mov    r14,rdi
    0x21f461f: test   rbx,rbx
    0x21f4622: je     21f4654
    0x21f4624: lea    r15,[rsp+0x8]
    0x21f4629: mov    rdi,r15
    0x21f462c: mov    rsi,rbx
    0x21f462f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f4634: lea    rdi,[r14+0x48]
    0x21f4638: mov    rsi,r15
    0x21f463b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f4640: lea    rdi,[rsp+0x8]
    0x21f4645: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f464a: mov    rdi,rbx
    0x21f464d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f4652: jmp    21f465f
    0x21f4654: lea    rdi,[r14+0x48]
    0x21f4658: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f465d: xor    eax,eax
    0x21f465f: mov    DWORD PTR [r14+0x20],eax
    0x21f4663: add    rsp,0x10
    0x21f4667: pop    rbx
    0x21f4668: pop    r14
    0x21f466a: pop    r15
    0x21f466c: ret
    0x21f466d: mov    rbx,rax
    0x21f4670: lea    rdi,[rsp+0x8]
    0x21f4675: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f467a: mov    rdi,rbx
    0x21f467d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f4610);
}

// XP2 pending 0x21f4690
void Discussion::SetName(const char * name) {
    /* XP2 assembly
    0x21f4690: add    rdi,0x38
    0x21f4694: test   rsi,rsi
    0x21f4697: je     21f469e
    0x21f4699: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f469e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f4690);
}

// XP2 pending 0x21f46b0
void Discussion::SetProposalType(const char * proposalType) {
    /* XP2 assembly
    0x21f46b0: push   r14
    0x21f46b2: push   rbx
    0x21f46b3: push   rax
    0x21f46b4: mov    rbx,rsi
    0x21f46b7: mov    r14,rdi
    0x21f46ba: lea    rdi,[r14+0x40]
    0x21f46be: test   rbx,rbx
    0x21f46c1: je     21f46d5
    0x21f46c3: mov    rsi,rbx
    0x21f46c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f46cb: mov    rdi,rbx
    0x21f46ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f46d3: jmp    21f46dc
    0x21f46d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f46da: xor    eax,eax
    0x21f46dc: mov    DWORD PTR [r14+0x1c],eax
    0x21f46e0: add    rsp,0x8
    0x21f46e4: pop    rbx
    0x21f46e5: pop    r14
    0x21f46e7: ret
    */
    ::xp2::unimplemented(0x21f46b0);
}

// XP2 pending 0x222e170
void Discussion::Construct() {
    /* XP2 assembly
    0x222e170: push   rbp
    0x222e171: push   r15
    0x222e173: push   r14
    0x222e175: push   r13
    0x222e177: push   r12
    0x222e179: push   rbx
    0x222e17a: push   rax
    0x222e17b: mov    rbx,rdi
    0x222e17e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222e183: mov    rax,QWORD PTR [rip+0x18ec3fe]        # 3b1a588 <vtable for GameCore::Definition::Discussion+0xf5da0>
    0x222e18a: add    rax,0x10
    0x222e18e: mov    QWORD PTR [rbx],rax
    0x222e191: lea    r14,[rbx+0x28]
    0x222e195: mov    rdi,r14
    0x222e198: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e19d: lea    r15,[rbx+0x30]
    0x222e1a1: mov    rdi,r15
    0x222e1a4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e1a9: lea    r13,[rbx+0x38]
    0x222e1ad: mov    rdi,r13
    0x222e1b0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e1b5: lea    rbp,[rbx+0x40]
    0x222e1b9: mov    rdi,rbp
    0x222e1bc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e1c1: lea    rdi,[rbx+0x48]
    0x222e1c5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e1ca: add    rbx,0x58
    0x222e1ce: mov    rdi,rbx
    0x222e1d1: add    rsp,0x8
    0x222e1d5: pop    rbx
    0x222e1d6: pop    r12
    0x222e1d8: pop    r13
    0x222e1da: pop    r14
    0x222e1dc: pop    r15
    0x222e1de: pop    rbp
    0x222e1df: jmp    1e0ac60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::DefinitionReferenceCollection()@plt>
    0x222e1e4: mov    r12,rax
    0x222e1e7: mov    rdi,rbp
    0x222e1ea: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e1ef: jmp    222e1f4
    0x222e1f1: mov    r12,rax
    0x222e1f4: mov    rdi,r13
    0x222e1f7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e1fc: jmp    222e201
    0x222e1fe: mov    r12,rax
    0x222e201: mov    rdi,r15
    0x222e204: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e209: jmp    222e20e
    0x222e20b: mov    r12,rax
    0x222e20e: mov    rdi,r14
    0x222e211: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e216: jmp    222e21b
    0x222e218: mov    r12,rax
    0x222e21b: mov    rdi,rbx
    0x222e21e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222e223: mov    rdi,r12
    0x222e226: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222e170);
}

// XP2 pending 0x222e230
void Discussion::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222e230: mov    DWORD PTR [rdi+0x10],esi
    0x222e233: ret
    */
    ::xp2::unimplemented(0x222e230);
}

// XP2 pending 0x227abc0
// XP2 pending 0x227ac20
void Discussion::Destruct() {
    /* XP2 assembly
    0x227abc0: push   rbx
    0x227abc1: mov    rbx,rdi
    0x227abc4: mov    rax,QWORD PTR [rip+0x189f9bd]        # 3b1a588 <vtable for GameCore::Definition::Discussion+0xf5da0>
    0x227abcb: add    rax,0x10
    0x227abcf: mov    QWORD PTR [rbx],rax
    0x227abd2: lea    rdi,[rbx+0x58]
    0x227abd6: call   1f52a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::~DefinitionReferenceCollection()@plt>
    0x227abdb: lea    rdi,[rbx+0x48]
    0x227abdf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227abe4: lea    rdi,[rbx+0x40]
    0x227abe8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227abed: lea    rdi,[rbx+0x38]
    0x227abf1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227abf6: lea    rdi,[rbx+0x30]
    0x227abfa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227abff: lea    rdi,[rbx+0x28]
    0x227ac03: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ac08: mov    rdi,rbx
    0x227ac0b: pop    rbx
    0x227ac0c: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ac20: push   rbx
    0x227ac21: mov    rbx,rdi
    0x227ac24: call   1ea6da0 <GameCore::Definition::Discussion::~Discussion()@plt>
    0x227ac29: mov    rdi,rbx
    0x227ac2c: pop    rbx
    0x227ac2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227abc0);
}

// XP2 pending 0x228d0b0
void Discussion::SetAiChangeCollectionReference(GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    /* XP2 assembly
    0x228d0b0: add    rdi,0x58
    0x228d0b4: jmp    1e7c4f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>&&)@plt>
    */
    ::xp2::unimplemented(0x228d0b0);
}

// XP2 pending 0x228d1d0
void Discussion::SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference) {
    /* XP2 assembly
    0x228d1d0: mov    QWORD PTR [rdi+0x70],rsi
    0x228d1d4: ret
    */
    ::xp2::unimplemented(0x228d1d0);
}

// XP2 pending 0x22c2350
void Discussion::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c2350: mov    DWORD PTR [rdi+0x14],esi
    0x22c2353: ret
    */
    ::xp2::unimplemented(0x22c2350);
}

// XP2 pending 0x231b9f0
void Discussion::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b9f0: push   r14
    0x231b9f2: push   rbx
    0x231b9f3: push   rax
    0x231b9f4: mov    r14,rsi
    0x231b9f7: mov    rbx,rdi
    0x231b9fa: call   1f62e10 <GameCore::Definition::Discussion::GetTypeName() const@plt>
    0x231b9ff: mov    rdi,rbx
    0x231ba02: mov    rsi,r14
    0x231ba05: mov    rdx,rax
    0x231ba08: add    rsp,0x8
    0x231ba0c: pop    rbx
    0x231ba0d: pop    r14
    0x231ba0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b9f0);
}

// XP2 pending 0x231ba20
const char * Discussion::GetTypeName() const {
    /* XP2 assembly
    0x231ba20: add    rdi,0x30
    0x231ba24: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231ba20);
}

// XP2 pending 0x27ba890
uint32_t Discussion::GetProposalTypeHash() const {
    /* XP2 assembly
    0x27ba890: mov    eax,DWORD PTR [rdi+0x1c]
    0x27ba893: ret
    */
    ::xp2::unimplemented(0x27ba890);
}

// XP2 pending 0x27ba8b0
const char * Discussion::GetName() const {
    /* XP2 assembly
    0x27ba8b0: add    rdi,0x38
    0x27ba8b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x27ba8b0);
}

// XP2 pending 0x27ba8d0
const char * Discussion::GetDescription() const {
    /* XP2 assembly
    0x27ba8d0: add    rdi,0x28
    0x27ba8d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x27ba8d0);
}

// XP2 pending 0x2c4feb0
const char * Discussion::GetDiscussionType() const {
    /* XP2 assembly
    0x2c4feb0: add    rdi,0x30
    0x2c4feb4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2c4feb0);
}

} // namespace GameCore::Definition
