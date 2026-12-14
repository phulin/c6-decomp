#include "xp2/GameCore/WorldBuilder/Mod/LocalizationStringTable.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

// XP2 pending 0x2d465b0
const xp2::Type<"GameCore::WorldBuilder::Mod::LocalizationStringTable::List"> & LocalizationStringTable::GetLanguages() const {
    /* XP2 assembly
    0x2d465b0: lea    rax,[rdi+0x8]
    0x2d465b4: ret
    */
    xp2::unimplemented(0x2d465b0);
}

// XP2 pending 0x2d67980
LocalizationStringTable::LocalizationStringTable() {
    /* XP2 assembly
    0x2d67980: push   rbx
    0x2d67981: mov    rbx,rdi
    0x2d67984: call   1f4a720 <GameCore::WorldBuilder::Mod::CommonData::CommonData()@plt>
    0x2d67989: lea    rax,[rbx+0x8]
    0x2d6798d: mov    QWORD PTR [rbx+0x8],rax
    0x2d67991: mov    QWORD PTR [rbx+0x10],rax
    0x2d67995: mov    QWORD PTR [rbx+0x18],0x0
    0x2d6799d: pop    rbx
    0x2d6799e: ret
    */
    xp2::unimplemented(0x2d67980);
}

// XP2 pending 0x2d679a0
bool LocalizationStringTable::Add(const char * pszLocale, const char * pszID, const char * pszString) {
    /* XP2 assembly
    0x2d679a0: push   r15
    0x2d679a2: push   r14
    0x2d679a4: push   r13
    0x2d679a6: push   r12
    0x2d679a8: push   rbx
    0x2d679a9: sub    rsp,0x20
    0x2d679ad: mov    r14,rcx
    0x2d679b0: mov    r15,rdx
    0x2d679b3: mov    r13,rsi
    0x2d679b6: mov    rbx,rdi
    0x2d679b9: call   1e3fee0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::FindLocale(char const*)@plt>
    0x2d679be: lea    r12,[rbx+0x8]
    0x2d679c2: cmp    rax,r12
    0x2d679c5: je     2d679ee
    0x2d679c7: add    rax,0x10
    0x2d679cb: mov    rdi,rax
    0x2d679ce: mov    rsi,r15
    0x2d679d1: mov    rdx,r14
    0x2d679d4: call   1e91790 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::Add(char const*, char const*)@plt>
    0x2d679d9: test   al,al
    0x2d679db: je     2d67a4c
    0x2d679dd: mov    esi,0x1
    0x2d679e2: mov    rdi,rbx
    0x2d679e5: call   1eac660 <GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool)@plt>
    0x2d679ea: mov    cl,0x1
    0x2d679ec: jmp    2d67a4e
    0x2d679ee: test   r13,r13
    0x2d679f1: je     2d67a4c
    0x2d679f3: cmp    BYTE PTR [r13+0x0],0x0
    0x2d679f8: je     2d67a4c
    0x2d679fa: mov    esi,0x1
    0x2d679ff: mov    rdi,rbx
    0x2d67a02: call   1eac660 <GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool)@plt>
    0x2d67a07: mov    rbx,rsp
    0x2d67a0a: mov    rdi,rbx
    0x2d67a0d: call   1e4ab90 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::LocalizationLanguageTable()@plt>
    0x2d67a12: mov    rdi,r12
    0x2d67a15: mov    rsi,rbx
    0x2d67a18: call   1e6b9f0 <std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::push_back(GameCore::WorldBuilder::Mod::LocalizationLanguageTable&&)@plt>
    0x2d67a1d: mov    rdi,rsp
    0x2d67a20: call   1e26b50 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::~LocalizationLanguageTable()@plt>
    0x2d67a25: mov    rdi,QWORD PTR [r12]
    0x2d67a29: add    rdi,0x10
    0x2d67a2d: mov    rsi,r13
    0x2d67a30: call   1e35910 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::SetLocale(char const*)@plt>
    0x2d67a35: mov    rdi,QWORD PTR [r12]
    0x2d67a39: add    rdi,0x10
    0x2d67a3d: mov    rsi,r15
    0x2d67a40: mov    rdx,r14
    0x2d67a43: call   1e91790 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::Add(char const*, char const*)@plt>
    0x2d67a48: mov    ecx,eax
    0x2d67a4a: jmp    2d67a4e
    0x2d67a4c: xor    ecx,ecx
    0x2d67a4e: mov    eax,ecx
    0x2d67a50: add    rsp,0x20
    0x2d67a54: pop    rbx
    0x2d67a55: pop    r12
    0x2d67a57: pop    r13
    0x2d67a59: pop    r14
    0x2d67a5b: pop    r15
    0x2d67a5d: ret
    0x2d67a5e: mov    rbx,rax
    0x2d67a61: mov    rdi,rsp
    0x2d67a64: call   1e26b50 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::~LocalizationLanguageTable()@plt>
    0x2d67a69: mov    rdi,rbx
    0x2d67a6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d679a0);
}

// XP2 pending 0x2d67a80
xp2::Type<"std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::iterator"> LocalizationStringTable::FindLocale(const char * pszLocale) {
    /* XP2 assembly
    0x2d67a80: push   r15
    0x2d67a82: push   r14
    0x2d67a84: push   r12
    0x2d67a86: push   rbx
    0x2d67a87: push   rax
    0x2d67a88: mov    r15,rsi
    0x2d67a8b: mov    r14,rdi
    0x2d67a8e: test   r15,r15
    0x2d67a91: je     2d67adb
    0x2d67a93: cmp    BYTE PTR [r15],0x0
    0x2d67a97: je     2d67adb
    0x2d67a99: lea    r12,[r14+0x8]
    0x2d67a9d: mov    rbx,QWORD PTR [r14+0x10]
    0x2d67aa1: cmp    r12,rbx
    0x2d67aa4: jne    2d67ab9
    0x2d67aa6: jmp    2d67adb
    0x2d67aa8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d67ab0: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d67ab4: cmp    r12,rbx
    0x2d67ab7: je     2d67adb
    0x2d67ab9: lea    rdi,[rbx+0x10]
    0x2d67abd: call   1e71ad0 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::GetLocale() const@plt>
    0x2d67ac2: mov    rdi,rax
    0x2d67ac5: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d67aca: mov    rdi,rax
    0x2d67acd: mov    rsi,r15
    0x2d67ad0: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2d67ad5: test   eax,eax
    0x2d67ad7: jne    2d67ab0
    0x2d67ad9: jmp    2d67ae2
    0x2d67adb: add    r14,0x8
    0x2d67adf: mov    rbx,r14
    0x2d67ae2: mov    rax,rbx
    0x2d67ae5: add    rsp,0x8
    0x2d67ae9: pop    rbx
    0x2d67aea: pop    r12
    0x2d67aec: pop    r14
    0x2d67aee: pop    r15
    0x2d67af0: ret
    */
    xp2::unimplemented(0x2d67a80);
}

// XP2 pending 0x2d67b00
bool LocalizationStringTable::Remove(const char * pszLocale, const char * pszID) {
    /* XP2 assembly
    0x2d67b00: push   r14
    0x2d67b02: push   rbx
    0x2d67b03: push   rax
    0x2d67b04: mov    r14,rdx
    0x2d67b07: mov    rbx,rdi
    0x2d67b0a: call   1e3fee0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::FindLocale(char const*)@plt>
    0x2d67b0f: lea    rcx,[rbx+0x8]
    0x2d67b13: cmp    rax,rcx
    0x2d67b16: je     2d67b3c
    0x2d67b18: add    rax,0x10
    0x2d67b1c: mov    rdi,rax
    0x2d67b1f: mov    rsi,r14
    0x2d67b22: call   1f32350 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::Remove(char const*)@plt>
    0x2d67b27: test   al,al
    0x2d67b29: je     2d67b3c
    0x2d67b2b: mov    esi,0x1
    0x2d67b30: mov    rdi,rbx
    0x2d67b33: call   1eac660 <GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool)@plt>
    0x2d67b38: mov    al,0x1
    0x2d67b3a: jmp    2d67b3e
    0x2d67b3c: xor    eax,eax
    0x2d67b3e: add    rsp,0x8
    0x2d67b42: pop    rbx
    0x2d67b43: pop    r14
    0x2d67b45: ret
    */
    xp2::unimplemented(0x2d67b00);
}

// XP2 pending 0x2d67b50
void LocalizationStringTable::Clear() {
    /* XP2 assembly
    0x2d67b50: add    rdi,0x8
    0x2d67b54: jmp    1ee8280 <std::__1::__list_imp<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::clear()@plt>
    */
    xp2::unimplemented(0x2d67b50);
}

// XP2 pending 0x2d67b60
const char * LocalizationStringTable::Find(const char * pszLocale, const char * pszID) const {
    /* XP2 assembly
    0x2d67b60: push   r14
    0x2d67b62: push   rbx
    0x2d67b63: push   rax
    0x2d67b64: mov    r14,rdx
    0x2d67b67: mov    rbx,rdi
    0x2d67b6a: call   1f50af0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::FindLocale(char const*) const@plt>
    0x2d67b6f: add    rbx,0x8
    0x2d67b73: cmp    rax,rbx
    0x2d67b76: je     2d67b8e
    0x2d67b78: add    rax,0x10
    0x2d67b7c: mov    rdi,rax
    0x2d67b7f: mov    rsi,r14
    0x2d67b82: add    rsp,0x8
    0x2d67b86: pop    rbx
    0x2d67b87: pop    r14
    0x2d67b89: jmp    1e9d810 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::Find(char const*) const@plt>
    0x2d67b8e: xor    eax,eax
    0x2d67b90: add    rsp,0x8
    0x2d67b94: pop    rbx
    0x2d67b95: pop    r14
    0x2d67b97: ret
    */
    xp2::unimplemented(0x2d67b60);
}

// XP2 pending 0x2d67ba0
xp2::Type<"std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::const_iterator"> LocalizationStringTable::FindLocale(const char * pszLocale) const {
    /* XP2 assembly
    0x2d67ba0: push   r15
    0x2d67ba2: push   r14
    0x2d67ba4: push   r12
    0x2d67ba6: push   rbx
    0x2d67ba7: push   rax
    0x2d67ba8: mov    r15,rsi
    0x2d67bab: mov    r14,rdi
    0x2d67bae: test   r15,r15
    0x2d67bb1: je     2d67bfb
    0x2d67bb3: cmp    BYTE PTR [r15],0x0
    0x2d67bb7: je     2d67bfb
    0x2d67bb9: lea    r12,[r14+0x8]
    0x2d67bbd: mov    rbx,QWORD PTR [r14+0x10]
    0x2d67bc1: cmp    r12,rbx
    0x2d67bc4: jne    2d67bd9
    0x2d67bc6: jmp    2d67bfb
    0x2d67bc8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d67bd0: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d67bd4: cmp    r12,rbx
    0x2d67bd7: je     2d67bfb
    0x2d67bd9: lea    rdi,[rbx+0x10]
    0x2d67bdd: call   1e71ad0 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::GetLocale() const@plt>
    0x2d67be2: mov    rdi,rax
    0x2d67be5: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d67bea: mov    rdi,rax
    0x2d67bed: mov    rsi,r15
    0x2d67bf0: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2d67bf5: test   eax,eax
    0x2d67bf7: jne    2d67bd0
    0x2d67bf9: jmp    2d67c02
    0x2d67bfb: add    r14,0x8
    0x2d67bff: mov    rbx,r14
    0x2d67c02: mov    rax,rbx
    0x2d67c05: add    rsp,0x8
    0x2d67c09: pop    rbx
    0x2d67c0a: pop    r12
    0x2d67c0c: pop    r14
    0x2d67c0e: pop    r15
    0x2d67c10: ret
    */
    xp2::unimplemented(0x2d67ba0);
}

// XP2 pending 0x2d67c20
bool LocalizationStringTable::SetByIndex(int iIndex, const char * pszLocale, const char * pszID, const char * pszString) {
    /* XP2 assembly
    0x2d67c20: push   rbp
    0x2d67c21: push   r15
    0x2d67c23: push   r14
    0x2d67c25: push   rbx
    0x2d67c26: push   rax
    0x2d67c27: mov    r14,r8
    0x2d67c2a: mov    r15,rcx
    0x2d67c2d: mov    ebp,esi
    0x2d67c2f: mov    rbx,rdi
    0x2d67c32: mov    rsi,rdx
    0x2d67c35: call   1e3fee0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::FindLocale(char const*)@plt>
    0x2d67c3a: add    rbx,0x8
    0x2d67c3e: cmp    rax,rbx
    0x2d67c41: je     2d67c61
    0x2d67c43: add    rax,0x10
    0x2d67c47: mov    rdi,rax
    0x2d67c4a: mov    esi,ebp
    0x2d67c4c: mov    rdx,r15
    0x2d67c4f: mov    rcx,r14
    0x2d67c52: add    rsp,0x8
    0x2d67c56: pop    rbx
    0x2d67c57: pop    r14
    0x2d67c59: pop    r15
    0x2d67c5b: pop    rbp
    0x2d67c5c: jmp    1ec5d10 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::SetByIndex(int, char const*, char const*)@plt>
    0x2d67c61: xor    eax,eax
    0x2d67c63: add    rsp,0x8
    0x2d67c67: pop    rbx
    0x2d67c68: pop    r14
    0x2d67c6a: pop    r15
    0x2d67c6c: pop    rbp
    0x2d67c6d: ret
    */
    xp2::unimplemented(0x2d67c20);
}

// XP2 pending 0x2d683a0
LocalizationStringTable::~LocalizationStringTable() {
    /* XP2 assembly
    0x2d683a0: add    rdi,0x8
    0x2d683a4: jmp    1e53500 <std::__1::__list_imp<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::~__list_imp()@plt>
    */
    xp2::unimplemented(0x2d683a0);
}

} // namespace xp2::GameCore::WorldBuilder::Mod
