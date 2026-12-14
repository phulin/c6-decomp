#include "xp2/GameCore/Rules/Players/Instance.hpp"

namespace xp2::GameCore::Rules::Players {

// XP2 pending 0x2bf1380
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bf1380: mov    al,0x1
    0x2bf1382: cmp    esi,0xe6f44243
    0x2bf1388: je     2bf138e
    0x2bf138a: test   esi,esi
    0x2bf138c: jne    2bf138f
    0x2bf138e: ret
    0x2bf138f: xor    eax,eax
    0x2bf1391: ret
    */
    xp2::unimplemented(0x2bf1380);
}

// XP2 pending 0x2bf13a0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bf13a0: cmp    esi,0xe6f44243
    0x2bf13a6: sete   al
    0x2bf13a9: ret
    */
    xp2::unimplemented(0x2bf13a0);
}

// XP2 pending 0x2bf13b0
Instance::Instance() {
    /* XP2 assembly
    0x2bf13b0: push   rbx
    0x2bf13b1: mov    rbx,rdi
    0x2bf13b4: call   1eb0dc0 <GameCore::Rules::Players::Shared::Instance::Instance()@plt>
    0x2bf13b9: mov    rdi,rbx
    0x2bf13bc: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2bf13c1: mov    rax,QWORD PTR [rip+0xf21868]        # 3b12c30 <vtable for GameCore::Rules::Players::Instance+0x2eea0>
    0x2bf13c8: add    rax,0x10
    0x2bf13cc: mov    QWORD PTR [rbx],rax
    0x2bf13cf: mov    DWORD PTR [rbx+0x8],0x0
    0x2bf13d6: pop    rbx
    0x2bf13d7: ret
    */
    xp2::unimplemented(0x2bf13b0);
}

// XP2 pending 0x2bf13e0
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bf13e0: lea    rax,[rdi+0x8]
    0x2bf13e4: mov    rdi,rsi
    0x2bf13e7: mov    rsi,rax
    0x2bf13ea: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x2bf13e0);
}

// XP2 pending 0x2bf13f0
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bf13f0: ret
    */
    xp2::unimplemented(0x2bf13f0);
}

// XP2 pending 0x2bf1420
void Instance::Uninitialize() {
    /* XP2 assembly
    0x2bf1420: mov    rdi,QWORD PTR [rip+0x1015391]        # 3c067b8 <GameCore::Rules::Players::ms_pkInstance>
    0x2bf1427: test   rdi,rdi
    0x2bf142a: je     2bf1437
    0x2bf142c: push   rax
    0x2bf142d: mov    rax,QWORD PTR [rdi]
    0x2bf1430: call   QWORD PTR [rax+0x8]
    0x2bf1433: add    rsp,0x8
    0x2bf1437: mov    QWORD PTR [rip+0x1015376],0x0        # 3c067b8 <GameCore::Rules::Players::ms_pkInstance>
    0x2bf1442: ret
    */
    xp2::unimplemented(0x2bf1420);
}

// XP2 pending 0x2bf18f0
xp2::Type<"Localization::String"> Instance::GetWarmongerLevel(int iWarmongerPoints) {
    /* XP2 assembly
    0x2bf18f0: push   rbp
    0x2bf18f1: push   r15
    0x2bf18f3: push   r14
    0x2bf18f5: push   r13
    0x2bf18f7: push   r12
    0x2bf18f9: push   rbx
    0x2bf18fa: sub    rsp,0x88
    0x2bf1901: mov    r15d,edx
    0x2bf1904: mov    r14,rdi
    0x2bf1907: lea    rdi,[rsp+0x8]
    0x2bf190c: call   1eeb740 <Localization::String::String()@plt>
    0x2bf1911: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2bf1916: mov    rbp,rax
    0x2bf1919: mov    rdi,rbp
    0x2bf191c: call   1eb91c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin() const@plt>
    0x2bf1921: mov    rbx,rax
    0x2bf1924: mov    rdi,rbp
    0x2bf1927: call   1e848a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end() const@plt>
    0x2bf192c: mov    r13,rax
    0x2bf192f: cmp    rbx,r13
    0x2bf1932: je     2bf196c
    0x2bf1934: lea    r12,[rsp+0x8]
    0x2bf1939: nop    DWORD PTR [rax+0x0]
    0x2bf1940: mov    rbp,QWORD PTR [rbx]
    0x2bf1943: mov    rdi,rbp
    0x2bf1946: call   1e27460 <GameCore::Definition::Era::GetWarmongerPoints() const@plt>
    0x2bf194b: cmp    eax,r15d
    0x2bf194e: jge    2bf197b
    0x2bf1950: mov    rdi,rbp
    0x2bf1953: call   1eb0410 <GameCore::Definition::Era::GetWarmongerLevelDescription() const@plt>
    0x2bf1958: mov    rdi,r12
    0x2bf195b: mov    rsi,rax
    0x2bf195e: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x2bf1963: add    rbx,0x8
    0x2bf1967: cmp    r13,rbx
    0x2bf196a: jne    2bf1940
    0x2bf196c: lea    rsi,[rsp+0x8]
    0x2bf1971: mov    rdi,r14
    0x2bf1974: call   1f16c20 <Localization::String::String(Localization::String&&)@plt>
    0x2bf1979: jmp    2bf198e
    0x2bf197b: mov    rdi,rbp
    0x2bf197e: call   1eb0410 <GameCore::Definition::Era::GetWarmongerLevelDescription() const@plt>
    0x2bf1983: mov    rdi,r14
    0x2bf1986: mov    rsi,rax
    0x2bf1989: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2bf198e: lea    rdi,[rsp+0x8]
    0x2bf1993: call   1e2f960 <Localization::String::~String()@plt>
    0x2bf1998: mov    rax,r14
    0x2bf199b: add    rsp,0x88
    0x2bf19a2: pop    rbx
    0x2bf19a3: pop    r12
    0x2bf19a5: pop    r13
    0x2bf19a7: pop    r14
    0x2bf19a9: pop    r15
    0x2bf19ab: pop    rbp
    0x2bf19ac: ret
    0x2bf19ad: jmp    2bf19b1
    0x2bf19af: jmp    2bf19b1
    0x2bf19b1: mov    rbx,rax
    0x2bf19b4: lea    rdi,[rsp+0x8]
    0x2bf19b9: call   1e2f960 <Localization::String::~String()@plt>
    0x2bf19be: mov    rdi,rbx
    0x2bf19c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bf18f0);
}

// XP2 pending 0x2bf2000
Instance::~Instance() {
    /* XP2 assembly
    0x2bf2000: push   rbx
    0x2bf2001: mov    rbx,rdi
    0x2bf2004: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bf2009: mov    rdi,rbx
    0x2bf200c: pop    rbx
    0x2bf200d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2bf2000);
}

} // namespace xp2::GameCore::Rules::Players
