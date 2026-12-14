#include "c6/definition/definition_i_properties.hpp"
#include "c6/plot_yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26411d0
IProperties::IProperties() = default;

// Linux XP2 RVA 0x26411f0
IProperties::~IProperties() = default;

void* IProperties::operator new(std::size_t size) { return ::operator new(size); }
void IProperties::operator delete(void* storage) noexcept { ::operator delete(storage); }

// Linux XP2 RVA 0x2641210
void IProperties::operator delete(IProperties* object, std::destroying_delete_t) noexcept {
    std::destroy_at(object);
    ::operator delete(object);
}

// Linux XP2 RVA 0x2641230
const Property& IProperties::GetProperty(std::uint32_t id) const {
    static const Property empty{};
    return m_pkProperties ? m_pkProperties->GetProperty(id) : empty;
}

// Linux XP2 RVA 0x2641250
const Property* IProperties::FindProperty(std::uint32_t id) const {
    return m_pkProperties ? m_pkProperties->FindProperty(id) : nullptr;
}

} // namespace GameCore::Definition

#if 0 // XP2 scaffold
// GameCore::Definition::IProperties
// XP2 pending 0x2641270
void GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1 * pQuery, const char * szKeyName) {
    /* XP2 assembly
    0x2641270: push   rbp
    0x2641271: push   r15
    0x2641273: push   r14
    0x2641275: push   r13
    0x2641277: push   r12
    0x2641279: push   rbx
    0x264127a: push   rax
    0x264127b: mov    rbx,rsi
    0x264127e: mov    r14,rdi
    0x2641281: test   rdx,rdx
    0x2641284: je     2641438
    0x264128a: cmp    BYTE PTR [rdx],0x0
    0x264128d: je     2641438
    0x2641293: mov    rax,QWORD PTR [rbx]
    0x2641296: mov    esi,0x1
    0x264129b: mov    ecx,0x1
    0x26412a0: mov    rdi,rbx
    0x26412a3: call   QWORD PTR [rax+0x58]
    0x26412a6: jmp    26412b9
    0x26412a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26412b0: mov    esi,r15d
    0x26412b3: call   QWORD PTR [rax+0x88]
    0x26412b9: mov    rax,QWORD PTR [rbx]
    0x26412bc: mov    rdi,rbx
    0x26412bf: call   QWORD PTR [rax+0x20]
    0x26412c2: test   al,al
    0x26412c4: je     264142f
    0x26412ca: mov    rax,QWORD PTR [rbx]
    0x26412cd: xor    esi,esi
    0x26412cf: mov    rdi,rbx
    0x26412d2: call   QWORD PTR [rax+0xe8]
    0x26412d8: mov    rbp,rax
    0x26412db: mov    rax,QWORD PTR [rbx]
    0x26412de: mov    esi,0x1
    0x26412e3: mov    rdi,rbx
    0x26412e6: call   QWORD PTR [rax+0xe8]
    0x26412ec: mov    r12,rax
    0x26412ef: test   rbp,rbp
    0x26412f2: je     26412b9
    0x26412f4: test   r12,r12
    0x26412f7: je     26412b9
    0x26412f9: cmp    QWORD PTR [r14+0x8],0x0
    0x26412fe: jne    2641348
    0x2641300: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2641305: mov    r15d,eax
    0x2641308: mov    edi,0x48
    0x264130d: mov    ecx,0x7b
    0x2641312: mov    r8d,0x33
    0x2641318: xor    r9d,r9d
    0x264131b: mov    esi,r15d
    0x264131e: lea    rdx,[rip+0x8aca99]        # 2eeddbe <typeinfo name for GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, unsigned int>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(unsigned int))::{lambda(unsigned int)#1}+0x6e>
    0x2641325: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x264132a: mov    r13,rax
    0x264132d: lea    rdi,[rip+0x15c02bc]        # 3c015f0 <GameCore::Definition::ms_kProperyManagerAccessor>
    0x2641334: call   1f51750 <GameCore::Definition::PropertyManagerAccessor::Get()@plt>
    0x2641339: mov    rdi,r13
    0x264133c: mov    rsi,rax
    0x264133f: call   1f2c8a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap(Data::TypedVariantManager*)@plt>
    0x2641344: mov    QWORD PTR [r14+0x8],r13
    0x2641348: mov    rdi,QWORD PTR [r14+0x8]
    0x264134c: mov    rax,QWORD PTR [rdi]
    0x264134f: call   QWORD PTR [rax+0x20]
    0x2641352: mov    rdi,rax
    0x2641355: mov    rsi,rbp
    0x2641358: call   1f2c5c0 <Data::VariantManager::RegisterKey(char const*)@plt>
    0x264135d: mov    r15d,eax
    0x2641360: mov    rdi,r12
    0x2641363: lea    rsi,[rip+0x85bbd0]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x264136a: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x264136f: test   eax,eax
    0x2641371: je     26413ce
    0x2641373: mov    rdi,r12
    0x2641376: lea    rsi,[rip+0x857d73]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x264137d: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2641382: test   eax,eax
    0x2641384: je     26413df
    0x2641386: mov    BYTE PTR [rsp+0x7],0x0
    0x264138b: mov    rdi,r12
    0x264138e: lea    rsi,[rsp+0x7]
    0x2641393: call   2641480 <GameCore::Definition::IsNumber(char const*, bool*)>
    0x2641398: test   al,al
    0x264139a: je     26413ed
    0x264139c: cmp    BYTE PTR [rsp+0x7],0x0
    0x26413a1: mov    rbp,QWORD PTR [r14+0x8]
    0x26413a5: je     2641405
    0x26413a7: mov    rax,QWORD PTR [rbp+0x0]
    0x26413ab: mov    r13,QWORD PTR [rax+0xa0]
    0x26413b2: xor    esi,esi
    0x26413b4: mov    rdi,r12
    0x26413b7: call   1f46540 <Platform::strtod(char const*, char**)@plt>
    0x26413bc: cvtsd2ss xmm0,xmm0
    0x26413c0: mov    rdi,rbp
    0x26413c3: mov    esi,r15d
    0x26413c6: call   r13
    0x26413c9: jmp    26412b9
    0x26413ce: mov    rdi,QWORD PTR [r14+0x8]
    0x26413d2: mov    rax,QWORD PTR [rdi]
    0x26413d5: mov    edx,0x1
    0x26413da: jmp    26412b0
    0x26413df: mov    rdi,QWORD PTR [r14+0x8]
    0x26413e3: mov    rax,QWORD PTR [rdi]
    0x26413e6: xor    edx,edx
    0x26413e8: jmp    26412b0
    0x26413ed: mov    rdi,QWORD PTR [r14+0x8]
    0x26413f1: mov    rax,QWORD PTR [rdi]
    0x26413f4: mov    esi,r15d
    0x26413f7: mov    rdx,r12
    0x26413fa: call   QWORD PTR [rax+0xb8]
    0x2641400: jmp    26412b9
    0x2641405: mov    rax,QWORD PTR [rbp+0x0]
    0x2641409: mov    r13,QWORD PTR [rax+0x90]
    0x2641410: xor    esi,esi
    0x2641412: mov    edx,0xa
    0x2641417: mov    rdi,r12
    0x264141a: call   1f3d7d0 <Platform::strtol(char const*, char**, int)@plt>
    0x264141f: mov    rdi,rbp
    0x2641422: mov    esi,r15d
    0x2641425: mov    edx,eax
    0x2641427: call   r13
    0x264142a: jmp    26412b9
    0x264142f: mov    rax,QWORD PTR [rbx]
    0x2641432: mov    rdi,rbx
    0x2641435: call   QWORD PTR [rax+0x38]
    0x2641438: add    rsp,0x8
    0x264143c: pop    rbx
    0x264143d: pop    r12
    0x264143f: pop    r13
    0x2641441: pop    r14
    0x2641443: pop    r15
    0x2641445: pop    rbp
    0x2641446: ret
    0x2641447: mov    rbx,rax
    0x264144a: lea    rdx,[rip+0x8ac96d]        # 2eeddbe <typeinfo name for GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, unsigned int>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(unsigned int))::{lambda(unsigned int)#1}+0x6e>
    0x2641451: mov    ecx,0x7b
    0x2641456: mov    r8d,0x33
    0x264145c: xor    r9d,r9d
    0x264145f: mov    rdi,r13
    0x2641462: mov    esi,r15d
    0x2641465: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x264146a: mov    rdi,rbx
    0x264146d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2641270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PropertyManagerAccessor
// XP2 pending 0x2641510
GameCore::Definition::PropertyManagerAccessor::PropertyManagerAccessor() {
    /* XP2 assembly
    0x2641510: mov    QWORD PTR [rdi],0x0
    0x2641517: ret
    */
    throw "TODO: reconstruct 0x2641510";
}
// XP2 pending 0x2641140
GameCore::Definition::PropertyManagerAccessor::~PropertyManagerAccessor() {
    /* XP2 assembly
    0x2641140: mov    rdi,QWORD PTR [rdi]
    0x2641143: test   rdi,rdi
    0x2641146: je     264114e
    0x2641148: mov    rax,QWORD PTR [rdi]
    0x264114b: jmp    QWORD PTR [rax+0x8]
    0x264114e: ret
    */
    throw "TODO: reconstruct 0x2641140";
}
// XP2 pending 0x2641150
GameCore::Definition::PropertyManager * GameCore::Definition::PropertyManagerAccessor::Get() {
    /* XP2 assembly
    0x2641150: push   rbp
    0x2641151: push   r14
    0x2641153: push   rbx
    0x2641154: mov    rbx,rdi
    0x2641157: cmp    QWORD PTR [rbx],0x0
    0x264115b: jne    2641195
    0x264115d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2641162: mov    r14d,eax
    0x2641165: lea    rdx,[rip+0x8acc52]        # 2eeddbe <typeinfo name for GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, unsigned int>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(unsigned int))::{lambda(unsigned int)#1}+0x6e>
    0x264116c: mov    edi,0x80
    0x2641171: mov    ecx,0x1e
    0x2641176: mov    r8d,0x33
    0x264117c: xor    r9d,r9d
    0x264117f: mov    esi,r14d
    0x2641182: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2641187: mov    rbp,rax
    0x264118a: mov    rdi,rbp
    0x264118d: call   1f18200 <Data::TypedVariantManager::TypedVariantManager()@plt>
    0x2641192: mov    QWORD PTR [rbx],rbp
    0x2641195: mov    rax,QWORD PTR [rbx]
    0x2641198: pop    rbx
    0x2641199: pop    r14
    0x264119b: pop    rbp
    0x264119c: ret
    0x264119d: mov    rbx,rax
    0x26411a0: lea    rdx,[rip+0x8acc17]        # 2eeddbe <typeinfo name for GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, unsigned int>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(unsigned int))::{lambda(unsigned int)#1}+0x6e>
    0x26411a7: mov    ecx,0x1e
    0x26411ac: mov    r8d,0x33
    0x26411b2: xor    r9d,r9d
    0x26411b5: mov    rdi,rbp
    0x26411b8: mov    esi,r14d
    0x26411bb: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x26411c0: mov    rdi,rbx
    0x26411c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2641150";
}
#endif // XP2 scaffold
