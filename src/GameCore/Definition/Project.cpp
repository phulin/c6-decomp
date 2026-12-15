#include "GameCore/Definition/Project.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2241fc0
void Project::Construct() {
    /* XP2 assembly
    0x2241fc0: push   rbp
    0x2241fc1: push   r15
    0x2241fc3: push   r14
    0x2241fc5: push   r13
    0x2241fc7: push   r12
    0x2241fc9: push   rbx
    0x2241fca: sub    rsp,0x48
    0x2241fce: mov    rbx,rdi
    0x2241fd1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241fd6: mov    rax,QWORD PTR [rip+0x18d617b]        # 3b18158 <vtable for GameCore::Definition::Project+0xf1970>
    0x2241fdd: add    rax,0x10
    0x2241fe1: mov    QWORD PTR [rbx],rax
    0x2241fe4: lea    rdi,[rbx+0x28]
    0x2241fe8: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2241fed: lea    rdi,[rbx+0x30]
    0x2241ff1: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2241ff6: lea    r14,[rbx+0x38]
    0x2241ffa: mov    rdi,r14
    0x2241ffd: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242002: lea    r12,[rbx+0x40]
    0x2242006: mov    rdi,r12
    0x2242009: mov    QWORD PTR [rsp+0x40],r14
    0x224200e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242013: lea    r15,[rbx+0x48]
    0x2242017: mov    rdi,r15
    0x224201a: mov    QWORD PTR [rsp+0x38],r12
    0x224201f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242024: lea    rbp,[rbx+0x50]
    0x2242028: mov    rdi,rbp
    0x224202b: mov    QWORD PTR [rsp+0x30],r15
    0x2242030: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242035: lea    r13,[rbx+0x58]
    0x2242039: mov    rdi,r13
    0x224203c: mov    QWORD PTR [rsp+0x28],rbp
    0x2242041: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2242046: lea    rdi,[rbx+0x68]
    0x224204a: mov    QWORD PTR [rsp+0x18],rdi
    0x224204f: mov    QWORD PTR [rsp+0x20],r13
    0x2242054: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2242059: lea    rbp,[rbx+0x78]
    0x224205d: mov    rdi,rbp
    0x2242060: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2242065: lea    rdi,[rbx+0x88]
    0x224206c: mov    QWORD PTR [rsp+0x8],rdi
    0x2242071: mov    QWORD PTR [rsp+0x10],rbp
    0x2242076: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224207b: lea    r13,[rbx+0x98]
    0x2242082: mov    rdi,r13
    0x2242085: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224208a: lea    rbp,[rbx+0xa8]
    0x2242091: mov    rdi,rbp
    0x2242094: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2242099: lea    r14,[rbx+0xb8]
    0x22420a0: mov    rdi,r14
    0x22420a3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22420a8: lea    r15,[rbx+0xc8]
    0x22420af: mov    rdi,r15
    0x22420b2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22420b7: lea    rdi,[rbx+0xd8]
    0x22420be: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22420c3: lea    rdi,[rbx+0xf0]
    0x22420ca: call   1e80580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::DefinitionReferenceCollection()@plt>
    0x22420cf: lea    rdi,[rbx+0x108]
    0x22420d6: call   1f24a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::DefinitionReferenceCollection()@plt>
    0x22420db: lea    rdi,[rbx+0x130]
    0x22420e2: call   1e80580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::DefinitionReferenceCollection()@plt>
    0x22420e7: add    rbx,0x168
    0x22420ee: mov    rdi,rbx
    0x22420f1: add    rsp,0x48
    0x22420f5: pop    rbx
    0x22420f6: pop    r12
    0x22420f8: pop    r13
    0x22420fa: pop    r14
    0x22420fc: pop    r15
    0x22420fe: pop    rbp
    0x22420ff: jmp    1eb1a80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>::DefinitionReferenceCollection()@plt>
    0x2242104: mov    r12,rax
    0x2242107: mov    rdi,r15
    0x224210a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224210f: jmp    2242114
    0x2242111: mov    r12,rax
    0x2242114: mov    rdi,r14
    0x2242117: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224211c: jmp    2242121
    0x224211e: mov    r12,rax
    0x2242121: mov    rdi,rbp
    0x2242124: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242129: jmp    224212e
    0x224212b: mov    r12,rax
    0x224212e: mov    rdi,r13
    0x2242131: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242136: jmp    224213b
    0x2242138: mov    r12,rax
    0x224213b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2242140: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242145: mov    rdi,QWORD PTR [rsp+0x10]
    0x224214a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224214f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2242154: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242159: mov    rdi,QWORD PTR [rsp+0x20]
    0x224215e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242163: mov    rdi,QWORD PTR [rsp+0x28]
    0x2242168: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224216d: mov    rdi,QWORD PTR [rsp+0x30]
    0x2242172: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2242177: mov    rdi,QWORD PTR [rsp+0x38]
    0x224217c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2242181: mov    rdi,QWORD PTR [rsp+0x40]
    0x2242186: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224218b: mov    rdi,rbx
    0x224218e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2242193: mov    rdi,r12
    0x2242196: call   1f76d40 <_Unwind_Resume@plt>
    0x224219b: mov    r12,rax
    0x224219e: jmp    2242145
    0x22421a0: mov    r12,rax
    0x22421a3: jmp    224214f
    0x22421a5: mov    r12,rax
    0x22421a8: jmp    2242159
    0x22421aa: mov    r12,rax
    0x22421ad: jmp    2242163
    0x22421af: mov    r12,rax
    0x22421b2: jmp    224216d
    0x22421b4: mov    r12,rax
    0x22421b7: jmp    2242177
    0x22421b9: mov    r12,rax
    0x22421bc: jmp    2242181
    0x22421be: mov    r12,rax
    0x22421c1: jmp    224218b
    */
    ::xp2::unimplemented(0x2241fc0);
}

// XP2 pending 0x227eac0
// XP2 pending 0x227eba0
void Project::Destruct() {
    /* XP2 assembly
    0x227eac0: push   rbx
    0x227eac1: mov    rbx,rdi
    0x227eac4: mov    rax,QWORD PTR [rip+0x189968d]        # 3b18158 <vtable for GameCore::Definition::Project+0xf1970>
    0x227eacb: add    rax,0x10
    0x227eacf: mov    QWORD PTR [rbx],rax
    0x227ead2: lea    rdi,[rbx+0x168]
    0x227ead9: call   1f426a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>::~DefinitionReferenceCollection()@plt>
    0x227eade: lea    rdi,[rbx+0x130]
    0x227eae5: call   1ee2d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::~DefinitionReferenceCollection()@plt>
    0x227eaea: lea    rdi,[rbx+0x108]
    0x227eaf1: call   1e252e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x227eaf6: lea    rdi,[rbx+0xf0]
    0x227eafd: call   1ee2d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::~DefinitionReferenceCollection()@plt>
    0x227eb02: lea    rdi,[rbx+0xd8]
    0x227eb09: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb0e: lea    rdi,[rbx+0xc8]
    0x227eb15: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb1a: lea    rdi,[rbx+0xb8]
    0x227eb21: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb26: lea    rdi,[rbx+0xa8]
    0x227eb2d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb32: lea    rdi,[rbx+0x98]
    0x227eb39: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb3e: lea    rdi,[rbx+0x88]
    0x227eb45: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb4a: lea    rdi,[rbx+0x78]
    0x227eb4e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb53: lea    rdi,[rbx+0x68]
    0x227eb57: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb5c: lea    rdi,[rbx+0x58]
    0x227eb60: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb65: lea    rdi,[rbx+0x50]
    0x227eb69: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227eb6e: lea    rdi,[rbx+0x48]
    0x227eb72: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227eb77: lea    rdi,[rbx+0x40]
    0x227eb7b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227eb80: lea    rdi,[rbx+0x38]
    0x227eb84: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227eb89: mov    rdi,rbx
    0x227eb8c: pop    rbx
    0x227eb8d: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227eba0: push   rbx
    0x227eba1: mov    rbx,rdi
    0x227eba4: call   1f04cc0 <GameCore::Definition::Project::~Project()@plt>
    0x227eba9: mov    rdi,rbx
    0x227ebac: pop    rbx
    0x227ebad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227eac0);
}

// XP2 pending 0x285f7a0
const GameCore::Definition::Building * Project::GetVisualBuildingReference() const {
    /* XP2 assembly
    0x285f7a0: mov    rax,QWORD PTR [rdi+0x160]
    0x285f7a7: ret
    */
    ::xp2::unimplemented(0x285f7a0);
}

} // namespace GameCore::Definition
