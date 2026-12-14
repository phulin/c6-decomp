#include "GameCore/Definition/random_event.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208520
void RandomEvent::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2208540
void RandomEvent::SetEffectOperatorType(const char* effectOperatorType) {
    if (effectOperatorType) m_EffectOperatorType = effectOperatorType;
    else m_EffectOperatorType.reset();
    m_EffectOperatorTypeHash = effectOperatorType ? c6::initialization::MakeHash(effectOperatorType) : 0;
}

// Linux XP2 RVA 0x22085c0
void RandomEvent::SetEffectString(const char* effectString) {
    if (effectString) m_EffectString = effectString;
    else m_EffectString.reset();
}

// Linux XP2 RVA 0x2208620
void RandomEvent::SetIconLarge(const char* iconLarge) {
    if (iconLarge) m_IconLarge = iconLarge;
    else m_IconLarge.reset();
}

// Linux XP2 RVA 0x2208690
void RandomEvent::SetIconSmall(const char* iconSmall) {
    if (iconSmall) m_IconSmall = iconSmall;
    else m_IconSmall.reset();
}

// Linux XP2 RVA 0x2208700
void RandomEvent::SetLongDescription(const char* longDescription) {
    if (longDescription) m_LongDescription = longDescription;
    else m_LongDescription.reset();
}

// Linux XP2 RVA 0x2208770
void RandomEvent::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2208790
void RandomEvent::SetNaturalWonder(const char* naturalWonder) {
    if (naturalWonder) m_NaturalWonder = naturalWonder;
    else m_NaturalWonder.reset();
}

// Linux XP2 RVA 0x2208800
void RandomEvent::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? c6::initialization::MakeHash(randomEventType) : 0;
}

// XP2 pending 0x2245100
void RandomEvent::Construct() {
    /* XP2 assembly
    0x2245100: push   rbp
    0x2245101: push   r15
    0x2245103: push   r14
    0x2245105: push   r13
    0x2245107: push   r12
    0x2245109: push   rbx
    0x224510a: sub    rsp,0x28
    0x224510e: mov    rbx,rdi
    0x2245111: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245116: mov    rax,QWORD PTR [rip+0x18cb9b3]        # 3b10ad0 <vtable for GameCore::Definition::RandomEvent+0xe9e28>
    0x224511d: add    rax,0x10
    0x2245121: mov    QWORD PTR [rbx],rax
    0x2245124: lea    r14,[rbx+0x50]
    0x2245128: mov    rdi,r14
    0x224512b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245130: lea    rbp,[rbx+0x58]
    0x2245134: mov    rdi,rbp
    0x2245137: mov    QWORD PTR [rsp+0x20],r14
    0x224513c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245141: lea    r15,[rbx+0x60]
    0x2245145: mov    rdi,r15
    0x2245148: mov    QWORD PTR [rsp+0x18],rbp
    0x224514d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245152: lea    r13,[rbx+0x68]
    0x2245156: mov    rdi,r13
    0x2245159: mov    QWORD PTR [rsp+0x10],r15
    0x224515e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2245163: lea    rbp,[rbx+0x78]
    0x2245167: mov    rdi,rbp
    0x224516a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224516f: lea    r14,[rbx+0x88]
    0x2245176: mov    rdi,r14
    0x2245179: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224517e: lea    r15,[rbx+0x98]
    0x2245185: mov    rdi,r15
    0x2245188: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224518d: lea    r12,[rbx+0xa8]
    0x2245194: mov    rdi,r12
    0x2245197: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224519c: lea    rdi,[rbx+0xb8]
    0x22451a3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22451a8: lea    rdi,[rbx+0xd0]
    0x22451af: call   1f0b9d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>::DefinitionReferenceCollection()@plt>
    0x22451b4: lea    rdi,[rbx+0xe8]
    0x22451bb: call   1eafcd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>::DefinitionReferenceCollection()@plt>
    0x22451c0: lea    rdi,[rbx+0x108]
    0x22451c7: call   1f9b7d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::DefinitionReferenceCollection()@plt>
    0x22451cc: lea    rdi,[rbx+0x120]
    0x22451d3: call   1e4ee20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::DefinitionReferenceCollection()@plt>
    0x22451d8: add    rbx,0x138
    0x22451df: mov    rdi,rbx
    0x22451e2: add    rsp,0x28
    0x22451e6: pop    rbx
    0x22451e7: pop    r12
    0x22451e9: pop    r13
    0x22451eb: pop    r14
    0x22451ed: pop    r15
    0x22451ef: pop    rbp
    0x22451f0: jmp    1e58120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>::DefinitionReferenceCollection()@plt>
    0x22451f5: mov    QWORD PTR [rsp+0x8],rax
    0x22451fa: mov    rdi,r12
    0x22451fd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2245202: jmp    2245209
    0x2245204: mov    QWORD PTR [rsp+0x8],rax
    0x2245209: mov    rdi,r15
    0x224520c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2245211: jmp    2245218
    0x2245213: mov    QWORD PTR [rsp+0x8],rax
    0x2245218: mov    rdi,r14
    0x224521b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2245220: jmp    2245227
    0x2245222: mov    QWORD PTR [rsp+0x8],rax
    0x2245227: mov    rdi,rbp
    0x224522a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224522f: jmp    2245236
    0x2245231: mov    QWORD PTR [rsp+0x8],rax
    0x2245236: mov    rdi,r13
    0x2245239: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224523e: mov    rdi,QWORD PTR [rsp+0x10]
    0x2245243: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245248: mov    rdi,QWORD PTR [rsp+0x18]
    0x224524d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245252: mov    rdi,QWORD PTR [rsp+0x20]
    0x2245257: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224525c: mov    rdi,rbx
    0x224525f: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245264: mov    rdi,QWORD PTR [rsp+0x8]
    0x2245269: call   1f76d40 <_Unwind_Resume@plt>
    0x224526e: mov    QWORD PTR [rsp+0x8],rax
    0x2245273: jmp    224523e
    0x2245275: mov    QWORD PTR [rsp+0x8],rax
    0x224527a: jmp    2245248
    0x224527c: mov    QWORD PTR [rsp+0x8],rax
    0x2245281: jmp    2245252
    0x2245283: mov    QWORD PTR [rsp+0x8],rax
    0x2245288: jmp    224525c
    */
    ::xp2::unimplemented(0x2245100);
}

// XP2 pending 0x227f3c0
// XP2 pending 0x227f480
void RandomEvent::Destruct() {
    /* XP2 assembly
    0x227f3c0: push   rbx
    0x227f3c1: mov    rbx,rdi
    0x227f3c4: mov    rax,QWORD PTR [rip+0x1891705]        # 3b10ad0 <vtable for GameCore::Definition::RandomEvent+0xe9e28>
    0x227f3cb: add    rax,0x10
    0x227f3cf: mov    QWORD PTR [rbx],rax
    0x227f3d2: lea    rdi,[rbx+0x138]
    0x227f3d9: call   1f8fbc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>::~DefinitionReferenceCollection()@plt>
    0x227f3de: lea    rdi,[rbx+0x120]
    0x227f3e5: call   1f138a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::~DefinitionReferenceCollection()@plt>
    0x227f3ea: lea    rdi,[rbx+0x108]
    0x227f3f1: call   1f87b10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::~DefinitionReferenceCollection()@plt>
    0x227f3f6: lea    rdi,[rbx+0xe8]
    0x227f3fd: call   1e114c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>::~DefinitionReferenceCollection()@plt>
    0x227f402: lea    rdi,[rbx+0xd0]
    0x227f409: call   1e94610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>::~DefinitionReferenceCollection()@plt>
    0x227f40e: lea    rdi,[rbx+0xb8]
    0x227f415: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f41a: lea    rdi,[rbx+0xa8]
    0x227f421: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f426: lea    rdi,[rbx+0x98]
    0x227f42d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f432: lea    rdi,[rbx+0x88]
    0x227f439: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f43e: lea    rdi,[rbx+0x78]
    0x227f442: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f447: lea    rdi,[rbx+0x68]
    0x227f44b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f450: lea    rdi,[rbx+0x60]
    0x227f454: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f459: lea    rdi,[rbx+0x58]
    0x227f45d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f462: lea    rdi,[rbx+0x50]
    0x227f466: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f46b: mov    rdi,rbx
    0x227f46e: pop    rbx
    0x227f46f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f480: push   rbx
    0x227f481: mov    rbx,rdi
    0x227f484: call   1ebe710 <GameCore::Definition::RandomEvent::~RandomEvent()@plt>
    0x227f489: mov    rdi,rbx
    0x227f48c: pop    rbx
    0x227f48d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f3c0);
}

// XP2 pending 0x231d9e0
void RandomEvent::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d9e0: push   r14
    0x231d9e2: push   rbx
    0x231d9e3: push   rax
    0x231d9e4: mov    r14,rsi
    0x231d9e7: mov    rbx,rdi
    0x231d9ea: call   1f3fe90 <GameCore::Definition::RandomEvent::GetTypeName() const@plt>
    0x231d9ef: mov    rdi,rbx
    0x231d9f2: mov    rsi,r14
    0x231d9f5: mov    rdx,rax
    0x231d9f8: add    rsp,0x8
    0x231d9fc: pop    rbx
    0x231d9fd: pop    r14
    0x231d9ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d9e0);
}

} // namespace GameCore::Definition
