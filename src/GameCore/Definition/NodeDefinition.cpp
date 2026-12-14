#include "GameCore/Definition/NodeDefinition.hpp"

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x2240fb0
NodeDefinition::NodeDefinition() = default;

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

// Linux XP2 RVA 0x227e6f0
// Linux XP2 RVA 0x227e720
NodeDefinition::~NodeDefinition() = default;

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

} // namespace GameCore::Definition
