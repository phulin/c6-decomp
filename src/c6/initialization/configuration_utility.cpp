#include "c6/initialization/configuration_utility.hpp"

namespace c6::initialization {

// Linux XP2 RVA 0x28ec460
plot_yield::Property* ConfigurationUtility::SetDefaultValue(plot_yield::PropertyMap& values,
                                                          std::uint32_t key, std::int32_t value,
                                                          bool force) {
    auto [it, inserted] = values.try_emplace(key);
    if (inserted || force) it->second.Set(value);
    return &it->second;
}

} // namespace c6::initialization

namespace c6::initialization {

// XP2 pending 0x28ec4c0
::xp2::Type<"Data::TypedVariant"> * ConfigurationUtility::SetDefaultValue(::xp2::Type<"Data::TypedVariantMap"> * pkMap, ::xp2::Type<"Data::VariantKey"> key, unsigned int uiValue, bool bForce) {
    /* XP2 assembly
    0x28ec4c0: push   rbp
    0x28ec4c1: push   r15
    0x28ec4c3: push   r14
    0x28ec4c5: push   r12
    0x28ec4c7: push   rbx
    0x28ec4c8: mov    r15d,ecx
    0x28ec4cb: mov    r14d,edx
    0x28ec4ce: mov    r12d,esi
    0x28ec4d1: mov    rbp,rdi
    0x28ec4d4: mov    rax,QWORD PTR [rbp+0x0]
    0x28ec4d8: call   QWORD PTR [rax+0x68]
    0x28ec4db: mov    rbx,rax
    0x28ec4de: test   rbx,rbx
    0x28ec4e1: je     28ec4ff
    0x28ec4e3: test   r15b,r15b
    0x28ec4e6: je     28ec4f3
    0x28ec4e8: mov    rdi,rbx
    0x28ec4eb: mov    esi,r14d
    0x28ec4ee: call   1f4bc90 <Data::TypedVariant::Set(unsigned int)@plt>
    0x28ec4f3: mov    rax,rbx
    0x28ec4f6: pop    rbx
    0x28ec4f7: pop    r12
    0x28ec4f9: pop    r14
    0x28ec4fb: pop    r15
    0x28ec4fd: pop    rbp
    0x28ec4fe: ret
    0x28ec4ff: mov    rax,QWORD PTR [rbp+0x0]
    0x28ec503: mov    rax,QWORD PTR [rax+0x98]
    0x28ec50a: mov    rdi,rbp
    0x28ec50d: mov    esi,r12d
    0x28ec510: mov    edx,r14d
    0x28ec513: pop    rbx
    0x28ec514: pop    r12
    0x28ec516: pop    r14
    0x28ec518: pop    r15
    0x28ec51a: pop    rbp
    0x28ec51b: jmp    rax
    */
    ::xp2::unimplemented(0x28ec4c0);
}

// XP2 pending 0x28ec520
::xp2::Type<"Data::TypedVariant"> * ConfigurationUtility::SetDefaultValue(::xp2::Type<"Data::TypedVariantMap"> * pkMap, ::xp2::Type<"Data::VariantKey"> key, float fValue, bool bForce) {
    /* XP2 assembly
    0x28ec520: push   rbp
    0x28ec521: push   r15
    0x28ec523: push   r14
    0x28ec525: push   rbx
    0x28ec526: push   rax
    0x28ec527: mov    r14d,edx
    0x28ec52a: movss  DWORD PTR [rsp+0x4],xmm0
    0x28ec530: mov    r15d,esi
    0x28ec533: mov    rbp,rdi
    0x28ec536: mov    rax,QWORD PTR [rbp+0x0]
    0x28ec53a: call   QWORD PTR [rax+0x68]
    0x28ec53d: mov    rbx,rax
    0x28ec540: test   rbx,rbx
    0x28ec543: je     28ec566
    0x28ec545: movss  xmm0,DWORD PTR [rsp+0x4]
    0x28ec54b: test   r14b,r14b
    0x28ec54e: je     28ec558
    0x28ec550: mov    rdi,rbx
    0x28ec553: call   1f82d10 <Data::TypedVariant::Set(float)@plt>
    0x28ec558: mov    rax,rbx
    0x28ec55b: add    rsp,0x8
    0x28ec55f: pop    rbx
    0x28ec560: pop    r14
    0x28ec562: pop    r15
    0x28ec564: pop    rbp
    0x28ec565: ret
    0x28ec566: mov    rax,QWORD PTR [rbp+0x0]
    0x28ec56a: mov    rax,QWORD PTR [rax+0xa0]
    0x28ec571: mov    rdi,rbp
    0x28ec574: mov    esi,r15d
    0x28ec577: movss  xmm0,DWORD PTR [rsp+0x4]
    0x28ec57d: add    rsp,0x8
    0x28ec581: pop    rbx
    0x28ec582: pop    r14
    0x28ec584: pop    r15
    0x28ec586: pop    rbp
    0x28ec587: jmp    rax
    */
    ::xp2::unimplemented(0x28ec520);
}

} // namespace c6::initialization
