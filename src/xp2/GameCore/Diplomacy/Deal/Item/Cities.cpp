#include "xp2/GameCore/Diplomacy/Deal/Item/Cities.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

// XP2 pending 0x2c6e5c0
// XP2 pending 0x2c6e5d0
Cities::~Cities() {
    /* XP2 assembly
    0x2c6e5c0: jmp    1faca80 <GameCore::Diplomacy::Deal::Item::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x2c6e5d0: push   rbx
    0x2c6e5d1: mov    rbx,rdi
    0x2c6e5d4: call   1f6bf40 <GameCore::Diplomacy::Deal::Item::Cities::~Cities()@plt>
    0x2c6e5d9: mov    rdi,rbx
    0x2c6e5dc: pop    rbx
    0x2c6e5dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c6e5c0);
}

// XP2 pending 0x2c6e970
const char * Cities::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c6e970: push   r15
    0x2c6e972: push   r14
    0x2c6e974: push   r12
    0x2c6e976: push   rbx
    0x2c6e977: push   rax
    0x2c6e978: mov    r14,rdx
    0x2c6e97b: mov    rbx,rsi
    0x2c6e97e: mov    r15,rdi
    0x2c6e981: test   rbx,rbx
    0x2c6e984: je     2c6e9eb
    0x2c6e986: mov    BYTE PTR [rbx],0x0
    0x2c6e989: mov    rdi,r15
    0x2c6e98c: call   1f52a80 <GameCore::Diplomacy::Deal::Item::Cities::GetCity() const@plt>
    0x2c6e991: test   rax,rax
    0x2c6e994: je     2c6e9d9
    0x2c6e996: mov    rcx,QWORD PTR [rax]
    0x2c6e999: mov    rdi,rax
    0x2c6e99c: call   QWORD PTR [rcx+0x30]
    0x2c6e99f: mov    r12,rax
    0x2c6e9a2: mov    rax,QWORD PTR [r15]
    0x2c6e9a5: mov    rdi,r15
    0x2c6e9a8: call   QWORD PTR [rax+0x18]
    0x2c6e9ab: cmp    eax,0x1
    0x2c6e9ae: lea    rax,[rip+0x306da3]        # 2f75758 <typeinfo name for GameCore::Diplomacy::Deal::Item::Captive+0x28>
    0x2c6e9b5: lea    r8,[rip+0x306da2]        # 2f7575e <typeinfo name for GameCore::Diplomacy::Deal::Item::Captive+0x2e>
    0x2c6e9bc: cmove  r8,rax
    0x2c6e9c0: lea    rdx,[rip+0x18c3a2]        # 2dfad69 <_fini+0xd95>
    0x2c6e9c7: xor    eax,eax
    0x2c6e9c9: mov    rdi,rbx
    0x2c6e9cc: mov    rsi,r14
    0x2c6e9cf: mov    rcx,r12
    0x2c6e9d2: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2c6e9d7: jmp    2c6e9eb
    0x2c6e9d9: lea    rdx,[rip+0x2e44a1]        # 2f52e81 <typeinfo name for GameCore::Game::Religion+0x1d1>
    0x2c6e9e0: mov    rdi,rbx
    0x2c6e9e3: mov    rsi,r14
    0x2c6e9e6: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6e9eb: mov    rax,rbx
    0x2c6e9ee: add    rsp,0x8
    0x2c6e9f2: pop    rbx
    0x2c6e9f3: pop    r12
    0x2c6e9f5: pop    r14
    0x2c6e9f7: pop    r15
    0x2c6e9f9: ret
    */
    xp2::unimplemented(0x2c6e970);
}

// XP2 pending 0x2c6f800
const char * Cities::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c6f800: push   rbx
    0x2c6f801: mov    rbx,rsi
    0x2c6f804: test   rbx,rbx
    0x2c6f807: je     2c6f821
    0x2c6f809: mov    BYTE PTR [rbx],0x0
    0x2c6f80c: lea    rax,[rip+0x1bbd24]        # 2e2b537 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x377>
    0x2c6f813: mov    rdi,rbx
    0x2c6f816: mov    rsi,rdx
    0x2c6f819: mov    rdx,rax
    0x2c6f81c: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6f821: mov    rax,rbx
    0x2c6f824: pop    rbx
    0x2c6f825: ret
    */
    xp2::unimplemented(0x2c6f800);
}

// XP2 pending 0x2c6f830
const char * Cities::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c6f830: push   r15
    0x2c6f832: push   r14
    0x2c6f834: push   rbx
    0x2c6f835: sub    rsp,0x100
    0x2c6f83c: mov    r14,rdx
    0x2c6f83f: mov    r15,rsi
    0x2c6f842: mov    rbx,rdi
    0x2c6f845: test   r15,r15
    0x2c6f848: je     2c6f9dc
    0x2c6f84e: mov    BYTE PTR [r15],0x0
    0x2c6f852: mov    rax,QWORD PTR [rbx]
    0x2c6f855: mov    rdi,rbx
    0x2c6f858: call   QWORD PTR [rax+0x18]
    0x2c6f85b: test   eax,eax
    0x2c6f85d: je     2c6f871
    0x2c6f85f: mov    rax,QWORD PTR [rbx]
    0x2c6f862: mov    rdi,rbx
    0x2c6f865: call   QWORD PTR [rax+0x18]
    0x2c6f868: cmp    eax,0x2
    0x2c6f86b: jne    2c6f91a
    0x2c6f871: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c6f876: mov    esi,DWORD PTR [rbx+0x28]
    0x2c6f879: mov    rdi,rax
    0x2c6f87c: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2c6f881: test   al,al
    0x2c6f883: je     2c6f91a
    0x2c6f889: mov    rdi,rbx
    0x2c6f88c: call   1f52a80 <GameCore::Diplomacy::Deal::Item::Cities::GetCity() const@plt>
    0x2c6f891: mov    rbx,rax
    0x2c6f894: test   rbx,rbx
    0x2c6f897: je     2c6f9dc
    0x2c6f89d: mov    esi,0x1
    0x2c6f8a2: mov    rdi,rbx
    0x2c6f8a5: call   1e0fb90 <GameCore::City::Instance::IsOccupied(bool) const@plt>
    0x2c6f8aa: test   al,al
    0x2c6f8ac: je     2c6f9c5
    0x2c6f8b2: mov    rdi,rsp
    0x2c6f8b5: call   1eeb740 <Localization::String::String()@plt>
    0x2c6f8ba: lea    rsi,[rip+0x305f2f]        # 2f757f0 <typeinfo name for GameCore::Diplomacy::Deal::Item::Captive+0xc0>
    0x2c6f8c1: lea    rdi,[rsp+0x80]
    0x2c6f8c9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c6f8ce: mov    rdi,rsp
    0x2c6f8d1: lea    rsi,[rsp+0x80]
    0x2c6f8d9: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2c6f8de: lea    rdi,[rsp+0x80]
    0x2c6f8e6: call   1e2f960 <Localization::String::~String()@plt>
    0x2c6f8eb: mov    rax,QWORD PTR [rbx]
    0x2c6f8ee: mov    rdi,rbx
    0x2c6f8f1: call   QWORD PTR [rax+0x30]
    0x2c6f8f4: mov    rdi,rsp
    0x2c6f8f7: mov    rsi,rax
    0x2c6f8fa: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c6f8ff: mov    rdi,rsp
    0x2c6f902: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c6f907: mov    rdi,r15
    0x2c6f90a: mov    rsi,r14
    0x2c6f90d: mov    rdx,rax
    0x2c6f910: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6f915: jmp    2c6f9bb
    0x2c6f91a: mov    rax,QWORD PTR [rbx]
    0x2c6f91d: mov    rdi,rbx
    0x2c6f920: call   QWORD PTR [rax+0x18]
    0x2c6f923: cmp    eax,0x1
    0x2c6f926: jne    2c6f9dc
    0x2c6f92c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c6f931: mov    esi,DWORD PTR [rbx+0x2c]
    0x2c6f934: mov    rdi,rax
    0x2c6f937: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2c6f93c: test   al,al
    0x2c6f93e: je     2c6f9dc
    0x2c6f944: mov    rdi,rbx
    0x2c6f947: call   1f52a80 <GameCore::Diplomacy::Deal::Item::Cities::GetCity() const@plt>
    0x2c6f94c: mov    rbx,rax
    0x2c6f94f: test   rbx,rbx
    0x2c6f952: je     2c6f9dc
    0x2c6f958: mov    rdi,rsp
    0x2c6f95b: call   1eeb740 <Localization::String::String()@plt>
    0x2c6f960: lea    rsi,[rip+0x305ecf]        # 2f75836 <typeinfo name for GameCore::Diplomacy::Deal::Item::Captive+0x106>
    0x2c6f967: lea    rdi,[rsp+0x80]
    0x2c6f96f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c6f974: mov    rdi,rsp
    0x2c6f977: lea    rsi,[rsp+0x80]
    0x2c6f97f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2c6f984: lea    rdi,[rsp+0x80]
    0x2c6f98c: call   1e2f960 <Localization::String::~String()@plt>
    0x2c6f991: mov    rax,QWORD PTR [rbx]
    0x2c6f994: mov    rdi,rbx
    0x2c6f997: call   QWORD PTR [rax+0x30]
    0x2c6f99a: mov    rdi,rsp
    0x2c6f99d: mov    rsi,rax
    0x2c6f9a0: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c6f9a5: mov    rdi,rsp
    0x2c6f9a8: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c6f9ad: mov    rdi,r15
    0x2c6f9b0: mov    rsi,r14
    0x2c6f9b3: mov    rdx,rax
    0x2c6f9b6: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6f9bb: mov    rdi,rsp
    0x2c6f9be: call   1e2f960 <Localization::String::~String()@plt>
    0x2c6f9c3: jmp    2c6f9dc
    0x2c6f9c5: mov    rax,QWORD PTR [rbx]
    0x2c6f9c8: mov    rdi,rbx
    0x2c6f9cb: call   QWORD PTR [rax+0x30]
    0x2c6f9ce: mov    rdi,r15
    0x2c6f9d1: mov    rsi,r14
    0x2c6f9d4: mov    rdx,rax
    0x2c6f9d7: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6f9dc: mov    rax,r15
    0x2c6f9df: add    rsp,0x100
    0x2c6f9e6: pop    rbx
    0x2c6f9e7: pop    r14
    0x2c6f9e9: pop    r15
    0x2c6f9eb: ret
    0x2c6f9ec: jmp    2c6f9f0
    0x2c6f9ee: jmp    2c6fa06
    0x2c6f9f0: mov    rbx,rax
    0x2c6f9f3: lea    rdi,[rsp+0x80]
    0x2c6f9fb: call   1e2f960 <Localization::String::~String()@plt>
    0x2c6fa00: jmp    2c6fa09
    0x2c6fa02: jmp    2c6fa06
    0x2c6fa04: jmp    2c6fa06
    0x2c6fa06: mov    rbx,rax
    0x2c6fa09: mov    rdi,rsp
    0x2c6fa0c: call   1e2f960 <Localization::String::~String()@plt>
    0x2c6fa11: mov    rdi,rbx
    0x2c6fa14: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c6f830);
}

} // namespace xp2::GameCore::Diplomacy::Deal::Item
