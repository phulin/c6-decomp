#include "xp2/GameCore/WorldBuilder/ValueEntry.hpp"

namespace xp2::GameCore::WorldBuilder {

// XP2 pending 0x2d40330
const xp2::Type<"Data::TypedVariant"> & ValueEntry::GetValue() const {
    /* XP2 assembly
    0x2d40330: lea    rax,[rdi+0x8]
    0x2d40334: ret
    */
    xp2::unimplemented(0x2d40330);
}

// XP2 pending 0x2d5cc00
bool ValueEntry::IsValid() const {
    /* XP2 assembly
    0x2d5cc00: mov    al,BYTE PTR [rdi+0x20]
    0x2d5cc03: ret
    */
    xp2::unimplemented(0x2d5cc00);
}

// XP2 pending 0x2d66fa0
const char * ValueEntry::GetName() const {
    /* XP2 assembly
    0x2d66fa0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x2d66fa0);
}

// XP2 pending 0x2d749b0
ValueEntry::ValueEntry() {
    /* XP2 assembly
    0x2d749b0: push   r14
    0x2d749b2: push   rbx
    0x2d749b3: push   rax
    0x2d749b4: mov    rbx,rdi
    0x2d749b7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2d749bc: lea    rdi,[rbx+0x8]
    0x2d749c0: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d749c5: mov    BYTE PTR [rbx+0x20],0x0
    0x2d749c9: add    rsp,0x8
    0x2d749cd: pop    rbx
    0x2d749ce: pop    r14
    0x2d749d0: ret
    0x2d749d1: mov    r14,rax
    0x2d749d4: mov    rdi,rbx
    0x2d749d7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d749dc: mov    rdi,r14
    0x2d749df: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d749b0);
}

// XP2 pending 0x2d749f0
ValueEntry::ValueEntry(GameCore::WorldBuilder::ValueEntry && rhs) {
    /* XP2 assembly
    0x2d749f0: push   r15
    0x2d749f2: push   r14
    0x2d749f4: push   rbx
    0x2d749f5: mov    rbx,rsi
    0x2d749f8: mov    r14,rdi
    0x2d749fb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2d74a00: lea    r15,[r14+0x8]
    0x2d74a04: mov    rdi,r15
    0x2d74a07: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d74a0c: mov    al,BYTE PTR [rbx+0x20]
    0x2d74a0f: mov    BYTE PTR [r14+0x20],al
    0x2d74a13: mov    rdi,r14
    0x2d74a16: mov    rsi,rbx
    0x2d74a19: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2d74a1e: lea    rsi,[rbx+0x8]
    0x2d74a22: mov    rdi,r15
    0x2d74a25: call   1ee18e0 <Data::TypedVariant::operator=(Data::TypedVariant&&)@plt>
    0x2d74a2a: mov    BYTE PTR [rbx+0x20],0x0
    0x2d74a2e: pop    rbx
    0x2d74a2f: pop    r14
    0x2d74a31: pop    r15
    0x2d74a33: ret
    0x2d74a34: mov    rbx,rax
    0x2d74a37: jmp    2d74a44
    0x2d74a39: mov    rbx,rax
    0x2d74a3c: mov    rdi,r15
    0x2d74a3f: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d74a44: mov    rdi,r14
    0x2d74a47: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d74a4c: mov    rdi,rbx
    0x2d74a4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d749f0);
}

// XP2 pending 0x2d74a60
GameCore::WorldBuilder::ValueEntry & ValueEntry::operator=(GameCore::WorldBuilder::ValueEntry && rhs) {
    /* XP2 assembly
    0x2d74a60: push   r14
    0x2d74a62: push   rbx
    0x2d74a63: push   rax
    0x2d74a64: mov    rbx,rsi
    0x2d74a67: mov    r14,rdi
    0x2d74a6a: mov    al,BYTE PTR [rbx+0x20]
    0x2d74a6d: mov    BYTE PTR [r14+0x20],al
    0x2d74a71: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2d74a76: lea    rsi,[rbx+0x8]
    0x2d74a7a: lea    rdi,[r14+0x8]
    0x2d74a7e: call   1ee18e0 <Data::TypedVariant::operator=(Data::TypedVariant&&)@plt>
    0x2d74a83: mov    BYTE PTR [rbx+0x20],0x0
    0x2d74a87: mov    rax,r14
    0x2d74a8a: add    rsp,0x8
    0x2d74a8e: pop    rbx
    0x2d74a8f: pop    r14
    0x2d74a91: ret
    */
    xp2::unimplemented(0x2d74a60);
}

// XP2 pending 0x2d74aa0
ValueEntry::~ValueEntry() {
    /* XP2 assembly
    0x2d74aa0: push   r14
    0x2d74aa2: push   rbx
    0x2d74aa3: push   rax
    0x2d74aa4: mov    r14,rdi
    0x2d74aa7: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d74aac: lea    rbx,[r14+0x8]
    0x2d74ab0: mov    rdi,rax
    0x2d74ab3: mov    rsi,rbx
    0x2d74ab6: call   1f165c0 <Data::TypedVariantManager::DestroyVariant(Data::TypedVariant&)@plt>
    0x2d74abb: mov    rdi,rbx
    0x2d74abe: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d74ac3: mov    rdi,r14
    0x2d74ac6: add    rsp,0x8
    0x2d74aca: pop    rbx
    0x2d74acb: pop    r14
    0x2d74acd: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d74ad2: mov    rbx,rax
    0x2d74ad5: lea    rdi,[r14+0x8]
    0x2d74ad9: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d74ade: mov    rdi,r14
    0x2d74ae1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d74ae6: mov    rdi,rbx
    0x2d74ae9: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2d74aa0);
}

// XP2 pending 0x2d74af0
void ValueEntry::SetName(const char * pszName) {
    /* XP2 assembly
    0x2d74af0: test   rsi,rsi
    0x2d74af3: je     2d74afa
    0x2d74af5: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2d74afa: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2d74af0);
}

// XP2 pending 0x2d74b00
void ValueEntry::SetValue(xp2::Type<"Data::TypedVariant"> && kValue) {
    /* XP2 assembly
    0x2d74b00: push   rbx
    0x2d74b01: mov    rbx,rdi
    0x2d74b04: lea    rdi,[rbx+0x8]
    0x2d74b08: call   1ee18e0 <Data::TypedVariant::operator=(Data::TypedVariant&&)@plt>
    0x2d74b0d: mov    BYTE PTR [rbx+0x20],0x1
    0x2d74b11: pop    rbx
    0x2d74b12: ret
    */
    xp2::unimplemented(0x2d74b00);
}

// XP2 pending 0x2d74b20
void ValueEntry::SetValue(const char * pszString) {
    /* XP2 assembly
    0x2d74b20: push   r15
    0x2d74b22: push   r14
    0x2d74b24: push   rbx
    0x2d74b25: mov    r14,rsi
    0x2d74b28: mov    r15,rdi
    0x2d74b2b: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d74b30: lea    rbx,[r15+0x8]
    0x2d74b34: mov    rdi,rax
    0x2d74b37: mov    rsi,rbx
    0x2d74b3a: call   1f165c0 <Data::TypedVariantManager::DestroyVariant(Data::TypedVariant&)@plt>
    0x2d74b3f: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d74b44: mov    rdi,rax
    0x2d74b47: mov    rsi,rbx
    0x2d74b4a: mov    rdx,r14
    0x2d74b4d: call   1f8d860 <Data::TypedVariantManager::CreateVariant(Data::TypedVariant&, char const*)@plt>
    0x2d74b52: mov    BYTE PTR [r15+0x20],0x1
    0x2d74b57: pop    rbx
    0x2d74b58: pop    r14
    0x2d74b5a: pop    r15
    0x2d74b5c: ret
    */
    xp2::unimplemented(0x2d74b20);
}

// XP2 pending 0x2d74b60
void ValueEntry::Clear() {
    /* XP2 assembly
    0x2d74b60: push   rbx
    0x2d74b61: mov    rbx,rdi
    0x2d74b64: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d74b69: lea    rsi,[rbx+0x8]
    0x2d74b6d: mov    rdi,rax
    0x2d74b70: call   1f165c0 <Data::TypedVariantManager::DestroyVariant(Data::TypedVariant&)@plt>
    0x2d74b75: mov    rdi,rbx
    0x2d74b78: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2d74b7d: mov    BYTE PTR [rbx+0x20],0x0
    0x2d74b81: pop    rbx
    0x2d74b82: ret
    */
    xp2::unimplemented(0x2d74b60);
}

// XP2 pending 0x2d74b90
void ValueEntry::Copy(const GameCore::WorldBuilder::ValueEntry & kSrc) {
    /* XP2 assembly
    0x2d74b90: push   r14
    0x2d74b92: push   rbx
    0x2d74b93: push   rax
    0x2d74b94: mov    r14,rsi
    0x2d74b97: mov    rbx,rdi
    0x2d74b9a: call   1f79ca0 <GameCore::WorldBuilder::ValueEntry::Clear()@plt>
    0x2d74b9f: mov    rdi,r14
    0x2d74ba2: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d74ba7: test   al,al
    0x2d74ba9: je     2d74bd7
    0x2d74bab: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d74bb0: lea    rsi,[rbx+0x8]
    0x2d74bb4: lea    rdx,[r14+0x8]
    0x2d74bb8: mov    rdi,rax
    0x2d74bbb: call   1f0c0a0 <Data::TypedVariantManager::CreateVariant(Data::TypedVariant&, Data::TypedVariant const&)@plt>
    0x2d74bc0: mov    rdi,r14
    0x2d74bc3: call   1f90550 <GameCore::WorldBuilder::ValueEntry::GetName() const@plt>
    0x2d74bc8: mov    rdi,rbx
    0x2d74bcb: mov    rsi,rax
    0x2d74bce: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2d74bd3: mov    BYTE PTR [rbx+0x20],0x1
    0x2d74bd7: add    rsp,0x8
    0x2d74bdb: pop    rbx
    0x2d74bdc: pop    r14
    0x2d74bde: ret
    */
    xp2::unimplemented(0x2d74b90);
}

} // namespace xp2::GameCore::WorldBuilder
