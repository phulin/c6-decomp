#include "GameCore/Definition/named_lake.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2203990
void NamedLake::SetName(const char * name) {
    /* XP2 assembly
    0x2203990: add    rdi,0x20
    0x2203994: test   rsi,rsi
    0x2203997: je     220399e
    0x2203999: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220399e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2203990);
}

// XP2 pending 0x22039b0
void NamedLake::SetNamedLakeType(const char * namedLakeType) {
    /* XP2 assembly
    0x22039b0: push   r14
    0x22039b2: push   rbx
    0x22039b3: push   rax
    0x22039b4: mov    rbx,rsi
    0x22039b7: mov    r14,rdi
    0x22039ba: lea    rdi,[r14+0x28]
    0x22039be: test   rbx,rbx
    0x22039c1: je     22039d5
    0x22039c3: mov    rsi,rbx
    0x22039c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22039cb: mov    rdi,rbx
    0x22039ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22039d3: jmp    22039dc
    0x22039d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22039da: xor    eax,eax
    0x22039dc: mov    DWORD PTR [r14+0x18],eax
    0x22039e0: add    rsp,0x8
    0x22039e4: pop    rbx
    0x22039e5: pop    r14
    0x22039e7: ret
    */
    ::xp2::unimplemented(0x22039b0);
}

// XP2 pending 0x223fcf0
void NamedLake::Construct() {
    /* XP2 assembly
    0x223fcf0: push   r15
    0x223fcf2: push   r14
    0x223fcf4: push   rbx
    0x223fcf5: mov    rbx,rdi
    0x223fcf8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223fcfd: mov    rax,QWORD PTR [rip+0x18cb174]        # 3b0ae78 <vtable for GameCore::Definition::NamedLake+0xe4bd0>
    0x223fd04: add    rax,0x10
    0x223fd08: mov    QWORD PTR [rbx],rax
    0x223fd0b: lea    r14,[rbx+0x20]
    0x223fd0f: mov    rdi,r14
    0x223fd12: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223fd17: lea    rdi,[rbx+0x28]
    0x223fd1b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223fd20: add    rbx,0x30
    0x223fd24: mov    rdi,rbx
    0x223fd27: pop    rbx
    0x223fd28: pop    r14
    0x223fd2a: pop    r15
    0x223fd2c: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x223fd31: mov    r15,rax
    0x223fd34: mov    rdi,r14
    0x223fd37: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223fd3c: jmp    223fd41
    0x223fd3e: mov    r15,rax
    0x223fd41: mov    rdi,rbx
    0x223fd44: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223fd49: mov    rdi,r15
    0x223fd4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223fcf0);
}

// XP2 pending 0x223fd60
void NamedLake::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223fd60: mov    DWORD PTR [rdi+0x10],esi
    0x223fd63: ret
    */
    ::xp2::unimplemented(0x223fd60);
}

// XP2 pending 0x227e2d0
// XP2 pending 0x227e310
void NamedLake::Destruct() {
    /* XP2 assembly
    0x227e2d0: push   rbx
    0x227e2d1: mov    rbx,rdi
    0x227e2d4: mov    rax,QWORD PTR [rip+0x188cb9d]        # 3b0ae78 <vtable for GameCore::Definition::NamedLake+0xe4bd0>
    0x227e2db: add    rax,0x10
    0x227e2df: mov    QWORD PTR [rbx],rax
    0x227e2e2: lea    rdi,[rbx+0x30]
    0x227e2e6: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e2eb: lea    rdi,[rbx+0x28]
    0x227e2ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e2f4: lea    rdi,[rbx+0x20]
    0x227e2f8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e2fd: mov    rdi,rbx
    0x227e300: pop    rbx
    0x227e301: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e310: push   rbx
    0x227e311: mov    rbx,rdi
    0x227e314: call   1e76560 <GameCore::Definition::NamedLake::~NamedLake()@plt>
    0x227e319: mov    rdi,rbx
    0x227e31c: pop    rbx
    0x227e31d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e2d0);
}

// XP2 pending 0x229a030
int32_t NamedLake::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a030: mov    eax,DWORD PTR [rdi+0x10]
    0x229a033: ret
    */
    ::xp2::unimplemented(0x229a030);
}

// XP2 pending 0x229a050
void NamedLake::SetLakeCivilizations(GameCore::Definition::CivilizationReferenceCollection && lakeCivilizations) {
    /* XP2 assembly
    0x229a050: add    rdi,0x30
    0x229a054: jmp    1ee3520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    ::xp2::unimplemented(0x229a050);
}

// XP2 pending 0x22e9980
void NamedLake::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e9980: mov    DWORD PTR [rdi+0x14],esi
    0x22e9983: ret
    */
    ::xp2::unimplemented(0x22e9980);
}

// XP2 pending 0x231d140
void NamedLake::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d140: push   r14
    0x231d142: push   rbx
    0x231d143: push   rax
    0x231d144: mov    r14,rsi
    0x231d147: mov    rbx,rdi
    0x231d14a: call   1f3a910 <GameCore::Definition::NamedLake::GetTypeName() const@plt>
    0x231d14f: mov    rdi,rbx
    0x231d152: mov    rsi,r14
    0x231d155: mov    rdx,rax
    0x231d158: add    rsp,0x8
    0x231d15c: pop    rbx
    0x231d15d: pop    r14
    0x231d15f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d140);
}

// XP2 pending 0x231d170
const char * NamedLake::GetTypeName() const {
    /* XP2 assembly
    0x231d170: add    rdi,0x28
    0x231d174: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231d170);
}

} // namespace GameCore::Definition
