#include "xp2/GameCore/Diplomacy/Deal/Item/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

// XP2 pending 0x2c71d80
// XP2 pending 0x2c71da0
Instance::~Instance() {
    /* XP2 assembly
    0x2c71d80: mov    rax,QWORD PTR [rip+0xeacad9]        # 3b1e860 <vtable for GameCore::Diplomacy::Deal::Item::Instance+0x34018>
    0x2c71d87: add    rax,0x10
    0x2c71d8b: mov    QWORD PTR [rdi],rax
    0x2c71d8e: add    rdi,0x30
    0x2c71d92: jmp    1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    */
    /* XP2 assembly
    0x2c71da0: ud2
    */
    xp2::unimplemented(0x2c71d80);
}

// XP2 pending 0x2c72520
const char * Instance::GetSubTypeID(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c72520: test   rsi,rsi
    0x2c72523: je     2c72528
    0x2c72525: mov    BYTE PTR [rsi],0x0
    0x2c72528: mov    rax,rsi
    0x2c7252b: ret
    */
    xp2::unimplemented(0x2c72520);
}

// XP2 pending 0x2c72530
const char * Instance::GetSubTypeNameID(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c72530: test   rsi,rsi
    0x2c72533: je     2c72538
    0x2c72535: mov    BYTE PTR [rsi],0x0
    0x2c72538: mov    rax,rsi
    0x2c7253b: ret
    */
    xp2::unimplemented(0x2c72530);
}

// XP2 pending 0x2c72540
const char * Instance::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c72540: test   rsi,rsi
    0x2c72543: je     2c72548
    0x2c72545: mov    BYTE PTR [rsi],0x0
    0x2c72548: mov    rax,rsi
    0x2c7254b: ret
    */
    xp2::unimplemented(0x2c72540);
}

// XP2 pending 0x2c72550
const char * Instance::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c72550: test   rsi,rsi
    0x2c72553: je     2c72558
    0x2c72555: mov    BYTE PTR [rsi],0x0
    0x2c72558: mov    rax,rsi
    0x2c7255b: ret
    */
    xp2::unimplemented(0x2c72550);
}

// XP2 pending 0x2c726a0
void Instance::MakeLoggingDescription(char * pszBuffer, unsigned int uiBufferSize) {
    /* XP2 assembly
    0x2c726a0: push   rbp
    0x2c726a1: push   r15
    0x2c726a3: push   r14
    0x2c726a5: push   r13
    0x2c726a7: push   r12
    0x2c726a9: push   rbx
    0x2c726aa: sub    rsp,0x478
    0x2c726b1: mov    r15d,edx
    0x2c726b4: mov    r12,rsi
    0x2c726b7: mov    rbx,rdi
    0x2c726ba: test   r12,r12
    0x2c726bd: je     2c728de
    0x2c726c3: test   r15d,r15d
    0x2c726c6: je     2c728de
    0x2c726cc: lea    rbp,[rsp+0xc8]
    0x2c726d4: mov    rdi,rbp
    0x2c726d7: call   1e194c0 <String::Buffer<128u, (String::Encoding)0>::Buffer()@plt>
    0x2c726dc: mov    rax,QWORD PTR [rbx]
    0x2c726df: mov    r14,QWORD PTR [rax+0x28]
    0x2c726e3: lea    rdi,[rsp+0x10]
    0x2c726e8: mov    rsi,rbp
    0x2c726eb: call   1f62550 <String::Buffer<128u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2c726f0: lea    rdi,[rsp+0x10]
    0x2c726f5: call   1e6eff0 <String::Buffer<128u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2c726fa: mov    rbp,rax
    0x2c726fd: lea    rdi,[rsp+0xc8]
    0x2c72705: call   1f070c0 <String::Buffer<128u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2c7270a: mov    rdi,rbx
    0x2c7270d: mov    rsi,rbp
    0x2c72710: mov    rdx,rax
    0x2c72713: call   r14
    0x2c72716: lea    rdi,[rsp+0x10]
    0x2c7271b: call   1f819b0 <String::Buffer<128u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2c72720: lea    rdi,[rsp+0x38]
    0x2c72725: call   1e194c0 <String::Buffer<128u, (String::Encoding)0>::Buffer()@plt>
    0x2c7272a: mov    rax,QWORD PTR [rbx]
    0x2c7272d: mov    r14,QWORD PTR [rax+0x68]
    0x2c72731: lea    rdi,[rsp+0x8]
    0x2c72736: lea    rsi,[rsp+0x38]
    0x2c7273b: call   1f62550 <String::Buffer<128u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2c72740: lea    rdi,[rsp+0x8]
    0x2c72745: call   1e6eff0 <String::Buffer<128u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2c7274a: mov    rbp,rax
    0x2c7274d: lea    rdi,[rsp+0x38]
    0x2c72752: call   1f070c0 <String::Buffer<128u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2c72757: mov    rdi,rbx
    0x2c7275a: mov    rsi,rbp
    0x2c7275d: mov    rdx,rax
    0x2c72760: call   r14
    0x2c72763: lea    rdi,[rsp+0x8]
    0x2c72768: call   1f819b0 <String::Buffer<128u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2c7276d: lea    rdi,[rsp+0x158]
    0x2c72775: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2c7277a: mov    rax,QWORD PTR [rbx]
    0x2c7277d: mov    r14,QWORD PTR [rax+0xb0]
    0x2c72784: mov    rdi,rsp
    0x2c72787: lea    rsi,[rsp+0x158]
    0x2c7278f: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2c72794: mov    QWORD PTR [rsp+0x28],r12
    0x2c72799: mov    rdi,rsp
    0x2c7279c: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2c727a1: mov    rbp,rax
    0x2c727a4: lea    rdi,[rsp+0x158]
    0x2c727ac: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2c727b1: mov    rdi,rbx
    0x2c727b4: mov    rsi,rbp
    0x2c727b7: mov    rdx,rax
    0x2c727ba: call   r14
    0x2c727bd: mov    rdi,rsp
    0x2c727c0: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2c727c5: lea    rdi,[rsp+0x268]
    0x2c727cd: call   1f31aa0 <String::Buffer<512u, (String::Encoding)0>::Buffer()@plt>
    0x2c727d2: mov    rdi,rbx
    0x2c727d5: call   1fb9520 <GameCore::Diplomacy::Deal::Item::Instance::GetID() const@plt>
    0x2c727da: mov    DWORD PTR [rsp+0x24],eax
    0x2c727de: mov    rdi,rbx
    0x2c727e1: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2c727e6: mov    DWORD PTR [rsp+0x20],eax
    0x2c727ea: mov    rdi,rbx
    0x2c727ed: call   1eee650 <GameCore::Diplomacy::Deal::Item::Instance::GetToPlayer() const@plt>
    0x2c727f2: mov    DWORD PTR [rsp+0x1c],eax
    0x2c727f6: lea    rdi,[rsp+0x158]
    0x2c727fe: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c72803: mov    QWORD PTR [rsp+0x30],rax
    0x2c72808: mov    rax,QWORD PTR [rbx]
    0x2c7280b: mov    rdi,rbx
    0x2c7280e: call   QWORD PTR [rax+0x18]
    0x2c72811: mov    r13d,eax
    0x2c72814: lea    rdi,[rsp+0xc8]
    0x2c7281c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c72821: mov    r14,rax
    0x2c72824: lea    rdi,[rsp+0x38]
    0x2c72829: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c7282e: mov    rbp,rax
    0x2c72831: mov    rax,QWORD PTR [rbx]
    0x2c72834: mov    rdi,rbx
    0x2c72837: call   QWORD PTR [rax+0x38]
    0x2c7283a: mov    r12d,eax
    0x2c7283d: mov    rdi,rbx
    0x2c72840: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2c72845: mov    ebx,eax
    0x2c72847: sub    rsp,0x8
    0x2c7284b: lea    rsi,[rip+0x30334e]        # 2f75ba0 <typeinfo name for GameCore::Diplomacy::Deal::Item::GreatWork+0x60>
    0x2c72852: lea    rdi,[rsp+0x270]
    0x2c7285a: mov    eax,0x0
    0x2c7285f: mov    edx,DWORD PTR [rsp+0x2c]
    0x2c72863: mov    ecx,DWORD PTR [rsp+0x28]
    0x2c72867: mov    r8d,DWORD PTR [rsp+0x24]
    0x2c7286c: mov    r9,QWORD PTR [rsp+0x38]
    0x2c72871: push   rbx
    0x2c72872: push   r12
    0x2c72874: push   rbp
    0x2c72875: push   r14
    0x2c72877: push   r13
    0x2c72879: call   1f80140 <String::Buffer<512u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c7287e: add    rsp,0x30
    0x2c72882: lea    rdi,[rsp+0x268]
    0x2c7288a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c7288f: mov    edx,r15d
    0x2c72892: mov    rdi,QWORD PTR [rsp+0x28]
    0x2c72897: mov    rsi,rax
    0x2c7289a: call   1fa44e0 <Platform::strncpy(char*, char const*, unsigned long)@plt>
    0x2c7289f: add    r15d,0xffffffff
    0x2c728a3: mov    rax,QWORD PTR [rsp+0x28]
    0x2c728a8: mov    BYTE PTR [rax+r15*1],0x0
    0x2c728ad: lea    rdi,[rsp+0x268]
    0x2c728b5: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c728ba: lea    rdi,[rsp+0x158]
    0x2c728c2: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c728c7: lea    rdi,[rsp+0x38]
    0x2c728cc: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c728d1: lea    rdi,[rsp+0xc8]
    0x2c728d9: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c728de: add    rsp,0x478
    0x2c728e5: pop    rbx
    0x2c728e6: pop    r12
    0x2c728e8: pop    r13
    0x2c728ea: pop    r14
    0x2c728ec: pop    r15
    0x2c728ee: pop    rbp
    0x2c728ef: ret
    0x2c728f0: mov    rbx,rax
    0x2c728f3: jmp    2c72949
    0x2c728f5: mov    rbx,rax
    0x2c728f8: mov    rdi,rsp
    0x2c728fb: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2c72900: jmp    2c72949
    0x2c72902: mov    rbx,rax
    0x2c72905: jmp    2c72949
    0x2c72907: mov    rbx,rax
    0x2c7290a: jmp    2c72956
    0x2c7290c: mov    rbx,rax
    0x2c7290f: lea    rdi,[rsp+0x8]
    0x2c72914: call   1f819b0 <String::Buffer<128u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2c72919: jmp    2c72956
    0x2c7291b: mov    rbx,rax
    0x2c7291e: jmp    2c72956
    0x2c72920: mov    rbx,rax
    0x2c72923: jmp    2c72960
    0x2c72925: mov    rbx,rax
    0x2c72928: lea    rdi,[rsp+0x10]
    0x2c7292d: call   1f819b0 <String::Buffer<128u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2c72932: jmp    2c72960
    0x2c72934: mov    rbx,rax
    0x2c72937: jmp    2c72960
    0x2c72939: mov    rbx,rax
    0x2c7293c: lea    rdi,[rsp+0x268]
    0x2c72944: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c72949: lea    rdi,[rsp+0x158]
    0x2c72951: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c72956: lea    rdi,[rsp+0x38]
    0x2c7295b: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c72960: lea    rdi,[rsp+0xc8]
    0x2c72968: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c7296d: mov    rdi,rbx
    0x2c72970: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c726a0);
}

} // namespace xp2::GameCore::Diplomacy::Deal::Item
