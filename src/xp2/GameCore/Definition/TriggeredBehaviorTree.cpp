#include "xp2/GameCore/Definition/TriggeredBehaviorTree.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2112140
const GameCore::Definition::AiEvent * TriggeredBehaviorTree::GetEventReference() const {
    /* XP2 assembly
    0x2112140: mov    rax,QWORD PTR [rdi+0x50]
    0x2112144: ret
    */
    xp2::unimplemented(0x2112140);
}

// XP2 pending 0x2112160
int32_t TriggeredBehaviorTree::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2112160: mov    eax,DWORD PTR [rdi+0x10]
    0x2112163: ret
    */
    xp2::unimplemented(0x2112160);
}

// XP2 pending 0x21124b0
const char * TriggeredBehaviorTree::GetTreeName() const {
    /* XP2 assembly
    0x21124b0: add    rdi,0x30
    0x21124b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x21124b0);
}

// XP2 pending 0x21124c0
const char * TriggeredBehaviorTree::GetOperationName() const {
    /* XP2 assembly
    0x21124c0: push   rbx
    0x21124c1: mov    rbx,rdi
    0x21124c4: add    rbx,0x40
    0x21124c8: mov    rdi,rbx
    0x21124cb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x21124d0: test   al,al
    0x21124d2: je     21124e5
    0x21124d4: mov    rdi,rbx
    0x21124d7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x21124dc: mov    rdi,rax
    0x21124df: pop    rbx
    0x21124e0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21124e5: xor    eax,eax
    0x21124e7: pop    rbx
    0x21124e8: ret
    */
    xp2::unimplemented(0x21124c0);
}

// XP2 pending 0x21124f0
int32_t TriggeredBehaviorTree::GetPriority() const {
    /* XP2 assembly
    0x21124f0: mov    eax,DWORD PTR [rdi+0x20]
    0x21124f3: ret
    */
    xp2::unimplemented(0x21124f0);
}

// XP2 pending 0x221a4a0
void TriggeredBehaviorTree::SetAIEvent(const char * aIEvent) {
    /* XP2 assembly
    0x221a4a0: push   r14
    0x221a4a2: push   rbx
    0x221a4a3: push   rax
    0x221a4a4: mov    rbx,rsi
    0x221a4a7: mov    r14,rdi
    0x221a4aa: lea    rdi,[r14+0x28]
    0x221a4ae: test   rbx,rbx
    0x221a4b1: je     221a4c5
    0x221a4b3: mov    rsi,rbx
    0x221a4b6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221a4bb: mov    rdi,rbx
    0x221a4be: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a4c3: jmp    221a4cc
    0x221a4c5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221a4ca: xor    eax,eax
    0x221a4cc: mov    DWORD PTR [r14+0x18],eax
    0x221a4d0: add    rsp,0x8
    0x221a4d4: pop    rbx
    0x221a4d5: pop    r14
    0x221a4d7: ret
    */
    xp2::unimplemented(0x221a4a0);
}

// XP2 pending 0x221a4e0
void TriggeredBehaviorTree::SetOperationName(const char * operationName) {
    /* XP2 assembly
    0x221a4e0: push   r14
    0x221a4e2: push   rbx
    0x221a4e3: push   rax
    0x221a4e4: mov    rbx,rdi
    0x221a4e7: test   rsi,rsi
    0x221a4ea: je     221a516
    0x221a4ec: mov    r14,rsp
    0x221a4ef: mov    rdi,r14
    0x221a4f2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221a4f7: add    rbx,0x40
    0x221a4fb: mov    rdi,rbx
    0x221a4fe: mov    rsi,r14
    0x221a501: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221a506: mov    rdi,rsp
    0x221a509: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221a50e: add    rsp,0x8
    0x221a512: pop    rbx
    0x221a513: pop    r14
    0x221a515: ret
    0x221a516: add    rbx,0x40
    0x221a51a: mov    rdi,rbx
    0x221a51d: add    rsp,0x8
    0x221a521: pop    rbx
    0x221a522: pop    r14
    0x221a524: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221a529: mov    rbx,rax
    0x221a52c: mov    rdi,rsp
    0x221a52f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221a534: mov    rdi,rbx
    0x221a537: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221a4e0);
}

// XP2 pending 0x221a540
void TriggeredBehaviorTree::SetTreeName(const char * treeName) {
    /* XP2 assembly
    0x221a540: add    rdi,0x30
    0x221a544: test   rsi,rsi
    0x221a547: je     221a54e
    0x221a549: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221a54e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221a540);
}

// XP2 pending 0x221a560
void TriggeredBehaviorTree::SetTriggerType(const char * triggerType) {
    /* XP2 assembly
    0x221a560: push   r14
    0x221a562: push   rbx
    0x221a563: push   rax
    0x221a564: mov    rbx,rsi
    0x221a567: mov    r14,rdi
    0x221a56a: lea    rdi,[r14+0x38]
    0x221a56e: test   rbx,rbx
    0x221a571: je     221a585
    0x221a573: mov    rsi,rbx
    0x221a576: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221a57b: mov    rdi,rbx
    0x221a57e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a583: jmp    221a58c
    0x221a585: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221a58a: xor    eax,eax
    0x221a58c: mov    DWORD PTR [r14+0x1c],eax
    0x221a590: add    rsp,0x8
    0x221a594: pop    rbx
    0x221a595: pop    r14
    0x221a597: ret
    */
    xp2::unimplemented(0x221a560);
}

// XP2 pending 0x2272bb0
TriggeredBehaviorTree::TriggeredBehaviorTree() {
    /* XP2 assembly
    0x2272bb0: push   r15
    0x2272bb2: push   r14
    0x2272bb4: push   r13
    0x2272bb6: push   r12
    0x2272bb8: push   rbx
    0x2272bb9: mov    rbx,rdi
    0x2272bbc: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2272bc1: mov    rax,QWORD PTR [rip+0x18a82d8]        # 3b1aea0 <vtable for GameCore::Definition::TriggeredBehaviorTree+0xf31f8>
    0x2272bc8: add    rax,0x10
    0x2272bcc: mov    QWORD PTR [rbx],rax
    0x2272bcf: lea    r14,[rbx+0x28]
    0x2272bd3: mov    rdi,r14
    0x2272bd6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272bdb: lea    r15,[rbx+0x30]
    0x2272bdf: mov    rdi,r15
    0x2272be2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272be7: lea    r13,[rbx+0x38]
    0x2272beb: mov    rdi,r13
    0x2272bee: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272bf3: lea    rdi,[rbx+0x40]
    0x2272bf7: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2272bfc: pop    rbx
    0x2272bfd: pop    r12
    0x2272bff: pop    r13
    0x2272c01: pop    r14
    0x2272c03: pop    r15
    0x2272c05: ret
    0x2272c06: mov    r12,rax
    0x2272c09: mov    rdi,r13
    0x2272c0c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272c11: jmp    2272c16
    0x2272c13: mov    r12,rax
    0x2272c16: mov    rdi,r15
    0x2272c19: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272c1e: jmp    2272c23
    0x2272c20: mov    r12,rax
    0x2272c23: mov    rdi,r14
    0x2272c26: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272c2b: jmp    2272c30
    0x2272c2d: mov    r12,rax
    0x2272c30: mov    rdi,rbx
    0x2272c33: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2272c38: mov    rdi,r12
    0x2272c3b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2272bb0);
}

// XP2 pending 0x2272c40
void TriggeredBehaviorTree::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2272c40: mov    DWORD PTR [rdi+0x10],esi
    0x2272c43: ret
    */
    xp2::unimplemented(0x2272c40);
}

// XP2 pending 0x2272c50
void TriggeredBehaviorTree::SetPriority(int32_t priority) {
    /* XP2 assembly
    0x2272c50: mov    DWORD PTR [rdi+0x20],esi
    0x2272c53: ret
    */
    xp2::unimplemented(0x2272c50);
}

// XP2 pending 0x2280fc0
// XP2 pending 0x2281000
TriggeredBehaviorTree::~TriggeredBehaviorTree() {
    /* XP2 assembly
    0x2280fc0: push   rbx
    0x2280fc1: mov    rbx,rdi
    0x2280fc4: mov    rax,QWORD PTR [rip+0x1899ed5]        # 3b1aea0 <vtable for GameCore::Definition::TriggeredBehaviorTree+0xf31f8>
    0x2280fcb: add    rax,0x10
    0x2280fcf: mov    QWORD PTR [rbx],rax
    0x2280fd2: lea    rdi,[rbx+0x40]
    0x2280fd6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280fdb: lea    rdi,[rbx+0x38]
    0x2280fdf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280fe4: lea    rdi,[rbx+0x30]
    0x2280fe8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280fed: lea    rdi,[rbx+0x28]
    0x2280ff1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280ff6: mov    rdi,rbx
    0x2280ff9: pop    rbx
    0x2280ffa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281000: push   rbx
    0x2281001: mov    rbx,rdi
    0x2281004: call   1e37430 <GameCore::Definition::TriggeredBehaviorTree::~TriggeredBehaviorTree()@plt>
    0x2281009: mov    rdi,rbx
    0x228100c: pop    rbx
    0x228100d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280fc0);
}

// XP2 pending 0x230d320
void TriggeredBehaviorTree::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x230d320: mov    DWORD PTR [rdi+0x14],esi
    0x230d323: ret
    */
    xp2::unimplemented(0x230d320);
}

// XP2 pending 0x230d850
uint32_t TriggeredBehaviorTree::GetTypeHash() const {
    /* XP2 assembly
    0x230d850: mov    eax,DWORD PTR [rdi+0x1c]
    0x230d853: ret
    */
    xp2::unimplemented(0x230d850);
}

// XP2 pending 0x231eaf0
void TriggeredBehaviorTree::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231eaf0: push   r14
    0x231eaf2: push   rbx
    0x231eaf3: push   rax
    0x231eaf4: mov    r14,rsi
    0x231eaf7: mov    rbx,rdi
    0x231eafa: call   1e03b70 <GameCore::Definition::TriggeredBehaviorTree::GetTypeName() const@plt>
    0x231eaff: mov    rdi,rbx
    0x231eb02: mov    rsi,r14
    0x231eb05: mov    rdx,rax
    0x231eb08: add    rsp,0x8
    0x231eb0c: pop    rbx
    0x231eb0d: pop    r14
    0x231eb0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231eaf0);
}

// XP2 pending 0x231eb20
const char * TriggeredBehaviorTree::GetTypeName() const {
    /* XP2 assembly
    0x231eb20: add    rdi,0x38
    0x231eb24: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231eb20);
}

// XP2 pending 0x2323700
void TriggeredBehaviorTree::SetEventReference(const GameCore::Definition::AiEvent * eventReference) {
    /* XP2 assembly
    0x2323700: mov    QWORD PTR [rdi+0x50],rsi
    0x2323704: ret
    */
    xp2::unimplemented(0x2323700);
}

// XP2 pending 0x2323780
void TriggeredBehaviorTree::SetTreeReference(const GameCore::Definition::BehaviorTree * treeReference) {
    /* XP2 assembly
    0x2323780: mov    QWORD PTR [rdi+0x58],rsi
    0x2323784: ret
    */
    xp2::unimplemented(0x2323780);
}

} // namespace xp2::GameCore::Definition
