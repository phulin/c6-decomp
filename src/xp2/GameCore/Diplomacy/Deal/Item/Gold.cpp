#include "xp2/GameCore/Diplomacy/Deal/Item/Gold.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

// XP2 pending 0x2c70bf0
const char * Gold::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c70bf0: push   rbx
    0x2c70bf1: mov    rbx,rsi
    0x2c70bf4: test   rbx,rbx
    0x2c70bf7: je     2c70c0e
    0x2c70bf9: lea    rax,[rip+0x304e0e]        # 2f75a0e <typeinfo name for GameCore::Diplomacy::Deal::Item::Favor+0x9e>
    0x2c70c00: mov    rdi,rbx
    0x2c70c03: mov    rsi,rdx
    0x2c70c06: mov    rdx,rax
    0x2c70c09: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c70c0e: mov    rax,rbx
    0x2c70c11: pop    rbx
    0x2c70c12: ret
    */
    xp2::unimplemented(0x2c70bf0);
}

// XP2 pending 0x2c70c20
const char * Gold::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c70c20: push   rbx
    0x2c70c21: mov    rbx,rsi
    0x2c70c24: test   rbx,rbx
    0x2c70c27: je     2c70c3e
    0x2c70c29: lea    rax,[rip+0x304de9]        # 2f75a19 <typeinfo name for GameCore::Diplomacy::Deal::Item::Favor+0xa9>
    0x2c70c30: mov    rdi,rbx
    0x2c70c33: mov    rsi,rdx
    0x2c70c36: mov    rdx,rax
    0x2c70c39: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c70c3e: mov    rax,rbx
    0x2c70c41: pop    rbx
    0x2c70c42: ret
    */
    xp2::unimplemented(0x2c70c20);
}

// XP2 pending 0x2c70e10
const char * Gold::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c70e10: push   rbx
    0x2c70e11: mov    rbx,rsi
    0x2c70e14: test   rbx,rbx
    0x2c70e17: je     2c70e31
    0x2c70e19: mov    BYTE PTR [rbx],0x0
    0x2c70e1c: lea    rax,[rip+0x31b708]        # 2f8c52b <rapidjson::internal::Pow10(int)::e+0xa1b>
    0x2c70e23: mov    rdi,rbx
    0x2c70e26: mov    rsi,rdx
    0x2c70e29: mov    rdx,rax
    0x2c70e2c: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c70e31: mov    rax,rbx
    0x2c70e34: pop    rbx
    0x2c70e35: ret
    */
    xp2::unimplemented(0x2c70e10);
}

// XP2 pending 0x2c70ec0
Gold::~Gold() {
    /* XP2 assembly
    0x2c70ec0: push   rbx
    0x2c70ec1: mov    rbx,rdi
    0x2c70ec4: call   1faca80 <GameCore::Diplomacy::Deal::Item::Instance::~Instance()@plt>
    0x2c70ec9: mov    rdi,rbx
    0x2c70ecc: pop    rbx
    0x2c70ecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c70ec0);
}

} // namespace xp2::GameCore::Diplomacy::Deal::Item
