#include "xp2/GameCore/Diplomacy/Deal/Item/Resources.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

// XP2 pending 0x2c72d70
Resources::~Resources() {
    /* XP2 assembly
    0x2c72d70: push   rbx
    0x2c72d71: mov    rbx,rdi
    0x2c72d74: call   1e8f270 <GameCore::Diplomacy::Deal::Item::Resources::~Resources()@plt>
    0x2c72d79: mov    rdi,rbx
    0x2c72d7c: pop    rbx
    0x2c72d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c72d70);
}

// XP2 pending 0x2c72f50
const char * Resources::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c72f50: push   rbp
    0x2c72f51: push   r14
    0x2c72f53: push   rbx
    0x2c72f54: mov    r14,rdx
    0x2c72f57: mov    rbx,rsi
    0x2c72f5a: test   rbx,rbx
    0x2c72f5d: je     2c72fb0
    0x2c72f5f: mov    BYTE PTR [rbx],0x0
    0x2c72f62: call   1e57f20 <GameCore::Diplomacy::Deal::Item::Resources::GetResource() const@plt>
    0x2c72f67: mov    ebp,eax
    0x2c72f69: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c72f6e: mov    rdi,rax
    0x2c72f71: mov    esi,ebp
    0x2c72f73: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x2c72f78: test   rax,rax
    0x2c72f7b: je     2c72f95
    0x2c72f7d: mov    rdi,rax
    0x2c72f80: call   1f7d910 <GameCore::Definition::Resource::GetResourceType() const@plt>
    0x2c72f85: mov    rdi,rbx
    0x2c72f88: mov    rsi,r14
    0x2c72f8b: mov    rdx,rax
    0x2c72f8e: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c72f93: jmp    2c72fb0
    0x2c72f95: cmp    ebp,0xffffffff
    0x2c72f98: je     2c72fb8
    0x2c72f9a: lea    rdx,[rip+0x302cb4]        # 2f75c55 <typeinfo name for GameCore::Diplomacy::Deal::Item::Instance+0x35>
    0x2c72fa1: xor    eax,eax
    0x2c72fa3: mov    rdi,rbx
    0x2c72fa6: mov    rsi,r14
    0x2c72fa9: mov    ecx,ebp
    0x2c72fab: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2c72fb0: mov    rax,rbx
    0x2c72fb3: pop    rbx
    0x2c72fb4: pop    r14
    0x2c72fb6: pop    rbp
    0x2c72fb7: ret
    0x2c72fb8: lea    rdx,[rip+0x302c8a]        # 2f75c49 <typeinfo name for GameCore::Diplomacy::Deal::Item::Instance+0x29>
    0x2c72fbf: mov    rdi,rbx
    0x2c72fc2: mov    rsi,r14
    0x2c72fc5: jmp    2c72f8e
    */
    xp2::unimplemented(0x2c72f50);
}

// XP2 pending 0x2c73780
const char * Resources::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c73780: push   r14
    0x2c73782: push   rbx
    0x2c73783: push   rax
    0x2c73784: mov    r14,rdx
    0x2c73787: mov    rbx,rsi
    0x2c7378a: test   rbx,rbx
    0x2c7378d: je     2c737b1
    0x2c7378f: mov    BYTE PTR [rbx],0x0
    0x2c73792: call   1e57f20 <GameCore::Diplomacy::Deal::Item::Resources::GetResource() const@plt>
    0x2c73797: mov    edi,eax
    0x2c73799: call   1e3bf90 <GameCore::Types::GetName(GameCore::ResourceTypes)@plt>
    0x2c7379e: test   rax,rax
    0x2c737a1: je     2c737b1
    0x2c737a3: mov    rdi,rbx
    0x2c737a6: mov    rsi,r14
    0x2c737a9: mov    rdx,rax
    0x2c737ac: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c737b1: mov    rax,rbx
    0x2c737b4: add    rsp,0x8
    0x2c737b8: pop    rbx
    0x2c737b9: pop    r14
    0x2c737bb: ret
    */
    xp2::unimplemented(0x2c73780);
}

// XP2 pending 0x2c737c0
const char * Resources::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c737c0: push   r14
    0x2c737c2: push   rbx
    0x2c737c3: push   rax
    0x2c737c4: mov    r14,rdx
    0x2c737c7: mov    rbx,rsi
    0x2c737ca: test   rbx,rbx
    0x2c737cd: je     2c737f1
    0x2c737cf: mov    BYTE PTR [rbx],0x0
    0x2c737d2: call   1e57f20 <GameCore::Diplomacy::Deal::Item::Resources::GetResource() const@plt>
    0x2c737d7: mov    edi,eax
    0x2c737d9: call   1f2a070 <GameCore::Types::GetDisplayName(GameCore::ResourceTypes)@plt>
    0x2c737de: test   rax,rax
    0x2c737e1: je     2c737f1
    0x2c737e3: mov    rdi,rbx
    0x2c737e6: mov    rsi,r14
    0x2c737e9: mov    rdx,rax
    0x2c737ec: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c737f1: mov    rax,rbx
    0x2c737f4: add    rsp,0x8
    0x2c737f8: pop    rbx
    0x2c737f9: pop    r14
    0x2c737fb: ret
    */
    xp2::unimplemented(0x2c737c0);
}

} // namespace xp2::GameCore::Diplomacy::Deal::Item
