#include "xp2/GameCore/Diplomacy/Deal/Item/Favor.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

// XP2 pending 0x2c702b0
const char * Favor::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c702b0: push   rbx
    0x2c702b1: mov    rbx,rsi
    0x2c702b4: test   rbx,rbx
    0x2c702b7: je     2c702ce
    0x2c702b9: lea    rax,[rip+0x189df5]        # 2dfa0b5 <_fini+0xe1>
    0x2c702c0: mov    rdi,rbx
    0x2c702c3: mov    rsi,rdx
    0x2c702c6: mov    rdx,rax
    0x2c702c9: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c702ce: mov    rax,rbx
    0x2c702d1: pop    rbx
    0x2c702d2: ret
    */
    xp2::unimplemented(0x2c702b0);
}

// XP2 pending 0x2c702e0
const char * Favor::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c702e0: push   rbx
    0x2c702e1: mov    rbx,rsi
    0x2c702e4: test   rbx,rbx
    0x2c702e7: je     2c702fe
    0x2c702e9: lea    rax,[rip+0x305656]        # 2f75946 <typeinfo name for GameCore::Diplomacy::Deal::Item::Cities+0xa6>
    0x2c702f0: mov    rdi,rbx
    0x2c702f3: mov    rsi,rdx
    0x2c702f6: mov    rdx,rax
    0x2c702f9: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c702fe: mov    rax,rbx
    0x2c70301: pop    rbx
    0x2c70302: ret
    */
    xp2::unimplemented(0x2c702e0);
}

// XP2 pending 0x2c70400
const char * Favor::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c70400: push   rbx
    0x2c70401: mov    rbx,rsi
    0x2c70404: test   rbx,rbx
    0x2c70407: je     2c70421
    0x2c70409: mov    BYTE PTR [rbx],0x0
    0x2c7040c: lea    rax,[rip+0x2f100f]        # 2f61422 <RecycledIDContainerVersion_Current+0xc2>
    0x2c70413: mov    rdi,rbx
    0x2c70416: mov    rsi,rdx
    0x2c70419: mov    rdx,rax
    0x2c7041c: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c70421: mov    rax,rbx
    0x2c70424: pop    rbx
    0x2c70425: ret
    */
    xp2::unimplemented(0x2c70400);
}

// XP2 pending 0x2c70450
Favor::~Favor() {
    /* XP2 assembly
    0x2c70450: push   rbx
    0x2c70451: mov    rbx,rdi
    0x2c70454: call   1faca80 <GameCore::Diplomacy::Deal::Item::Instance::~Instance()@plt>
    0x2c70459: mov    rdi,rbx
    0x2c7045c: pop    rbx
    0x2c7045d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c70450);
}

} // namespace xp2::GameCore::Diplomacy::Deal::Item
