#include "xp2/GameCore/Definition/NodeDefinition.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2204770
void NodeDefinition::SetDescription(const char * description) {
    /* XP2 assembly
    0x2204770: add    rdi,0x28
    0x2204774: test   rsi,rsi
    0x2204777: je     220477e
    0x2204779: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220477e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2204770);
}

// XP2 pending 0x2204790
void NodeDefinition::SetNodeType(const char * nodeType) {
    /* XP2 assembly
    0x2204790: push   r14
    0x2204792: push   rbx
    0x2204793: push   rax
    0x2204794: mov    rbx,rsi
    0x2204797: mov    r14,rdi
    0x220479a: lea    rdi,[r14+0x30]
    0x220479e: test   rbx,rbx
    0x22047a1: je     22047b5
    0x22047a3: mov    rsi,rbx
    0x22047a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22047ab: mov    rdi,rbx
    0x22047ae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22047b3: jmp    22047bc
    0x22047b5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22047ba: xor    eax,eax
    0x22047bc: mov    DWORD PTR [r14+0x18],eax
    0x22047c0: add    rsp,0x8
    0x22047c4: pop    rbx
    0x22047c5: pop    r14
    0x22047c7: ret
    */
    xp2::unimplemented(0x2204790);
}

// XP2 pending 0x2240fb0
NodeDefinition::NodeDefinition() {
    /* XP2 assembly
    0x2240fb0: push   r15
    0x2240fb2: push   r14
    0x2240fb4: push   rbx
    0x2240fb5: mov    rbx,rdi
    0x2240fb8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2240fbd: mov    rax,QWORD PTR [rip+0x18cb984]        # 3b0c948 <vtable for GameCore::Definition::NodeDefinition+0xe63a0>
    0x2240fc4: add    rax,0x10
    0x2240fc8: mov    QWORD PTR [rbx],rax
    0x2240fcb: lea    r14,[rbx+0x28]
    0x2240fcf: mov    rdi,r14
    0x2240fd2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240fd7: lea    rdi,[rbx+0x30]
    0x2240fdb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240fe0: pop    rbx
    0x2240fe1: pop    r14
    0x2240fe3: pop    r15
    0x2240fe5: ret
    0x2240fe6: mov    r15,rax
    0x2240fe9: mov    rdi,r14
    0x2240fec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240ff1: jmp    2240ff6
    0x2240ff3: mov    r15,rax
    0x2240ff6: mov    rdi,rbx
    0x2240ff9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2240ffe: mov    rdi,r15
    0x2241001: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2240fb0);
}

// XP2 pending 0x2241010
void NodeDefinition::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2241010: mov    DWORD PTR [rdi+0x10],esi
    0x2241013: ret
    */
    xp2::unimplemented(0x2241010);
}

// XP2 pending 0x2241020
void NodeDefinition::SetNodeId(int32_t nodeId) {
    /* XP2 assembly
    0x2241020: mov    DWORD PTR [rdi+0x1c],esi
    0x2241023: ret
    */
    xp2::unimplemented(0x2241020);
}

// XP2 pending 0x2241030
void NodeDefinition::SetShapeId(int32_t shapeId) {
    /* XP2 assembly
    0x2241030: mov    DWORD PTR [rdi+0x20],esi
    0x2241033: ret
    */
    xp2::unimplemented(0x2241030);
}

// XP2 pending 0x227e6f0
// XP2 pending 0x227e720
NodeDefinition::~NodeDefinition() {
    /* XP2 assembly
    0x227e6f0: push   rbx
    0x227e6f1: mov    rbx,rdi
    0x227e6f4: mov    rax,QWORD PTR [rip+0x188e24d]        # 3b0c948 <vtable for GameCore::Definition::NodeDefinition+0xe63a0>
    0x227e6fb: add    rax,0x10
    0x227e6ff: mov    QWORD PTR [rbx],rax
    0x227e702: lea    rdi,[rbx+0x30]
    0x227e706: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e70b: lea    rdi,[rbx+0x28]
    0x227e70f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e714: mov    rdi,rbx
    0x227e717: pop    rbx
    0x227e718: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e720: push   rbx
    0x227e721: mov    rbx,rdi
    0x227e724: call   1f90eb0 <GameCore::Definition::NodeDefinition::~NodeDefinition()@plt>
    0x227e729: mov    rdi,rbx
    0x227e72c: pop    rbx
    0x227e72d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e6f0);
}

// XP2 pending 0x22edca0
void NodeDefinition::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22edca0: mov    DWORD PTR [rdi+0x14],esi
    0x22edca3: ret
    */
    xp2::unimplemented(0x22edca0);
}

// XP2 pending 0x22ee1d0
uint32_t NodeDefinition::GetTypeHash() const {
    /* XP2 assembly
    0x22ee1d0: mov    eax,DWORD PTR [rdi+0x18]
    0x22ee1d3: ret
    */
    xp2::unimplemented(0x22ee1d0);
}

// XP2 pending 0x231d340
void NodeDefinition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d340: push   r14
    0x231d342: push   rbx
    0x231d343: push   rax
    0x231d344: mov    r14,rsi
    0x231d347: mov    rbx,rdi
    0x231d34a: call   1f4ef90 <GameCore::Definition::NodeDefinition::GetTypeName() const@plt>
    0x231d34f: mov    rdi,rbx
    0x231d352: mov    rsi,r14
    0x231d355: mov    rdx,rax
    0x231d358: add    rsp,0x8
    0x231d35c: pop    rbx
    0x231d35d: pop    r14
    0x231d35f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231d340);
}

// XP2 pending 0x231d370
const char * NodeDefinition::GetTypeName() const {
    /* XP2 assembly
    0x231d370: add    rdi,0x30
    0x231d374: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231d370);
}

// XP2 pending 0x26b8600
const char * NodeDefinition::GetNodeType() const {
    /* XP2 assembly
    0x26b8600: add    rdi,0x30
    0x26b8604: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26b8600);
}

// XP2 pending 0x26ef090
uint32_t NodeDefinition::GetCollectionIndex() const {
    /* XP2 assembly
    0x26ef090: mov    eax,DWORD PTR [rdi+0x14]
    0x26ef093: ret
    */
    xp2::unimplemented(0x26ef090);
}

} // namespace xp2::GameCore::Definition
