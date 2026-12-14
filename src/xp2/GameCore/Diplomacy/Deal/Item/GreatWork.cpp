#include "xp2/GameCore/Diplomacy/Deal/Item/GreatWork.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

// XP2 pending 0x2c71110
// XP2 pending 0x2c71120
GreatWork::~GreatWork() {
    /* XP2 assembly
    0x2c71110: jmp    1faca80 <GameCore::Diplomacy::Deal::Item::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x2c71120: push   rbx
    0x2c71121: mov    rbx,rdi
    0x2c71124: call   1f37910 <GameCore::Diplomacy::Deal::Item::GreatWork::~GreatWork()@plt>
    0x2c71129: mov    rdi,rbx
    0x2c7112c: pop    rbx
    0x2c7112d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c71110);
}

// XP2 pending 0x2c71b40
const char * GreatWork::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c71b40: push   r15
    0x2c71b42: push   r14
    0x2c71b44: push   r12
    0x2c71b46: push   rbx
    0x2c71b47: push   rax
    0x2c71b48: mov    r14,rdx
    0x2c71b4b: mov    rbx,rsi
    0x2c71b4e: mov    r15,rdi
    0x2c71b51: test   rbx,rbx
    0x2c71b54: je     2c71ba2
    0x2c71b56: mov    BYTE PTR [rbx],0x0
    0x2c71b59: mov    rdi,r15
    0x2c71b5c: call   1f083e0 <GameCore::Diplomacy::Deal::Item::GreatWork::GetGreatWorkIndex() const@plt>
    0x2c71b61: cmp    eax,0xffffffff
    0x2c71b64: je     2c71ba2
    0x2c71b66: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2c71b6b: mov    rdi,rax
    0x2c71b6e: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2c71b73: mov    r12,rax
    0x2c71b76: mov    rdi,r15
    0x2c71b79: call   1f083e0 <GameCore::Diplomacy::Deal::Item::GreatWork::GetGreatWorkIndex() const@plt>
    0x2c71b7e: mov    rdi,r12
    0x2c71b81: mov    esi,eax
    0x2c71b83: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2c71b88: mov    edi,DWORD PTR [rax]
    0x2c71b8a: call   1f872c0 <GameCore::Types::GetName(GameCore::GreatWorkTypes)@plt>
    0x2c71b8f: test   rax,rax
    0x2c71b92: je     2c71ba2
    0x2c71b94: mov    rdi,rbx
    0x2c71b97: mov    rsi,r14
    0x2c71b9a: mov    rdx,rax
    0x2c71b9d: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c71ba2: mov    rax,rbx
    0x2c71ba5: add    rsp,0x8
    0x2c71ba9: pop    rbx
    0x2c71baa: pop    r12
    0x2c71bac: pop    r14
    0x2c71bae: pop    r15
    0x2c71bb0: ret
    */
    xp2::unimplemented(0x2c71b40);
}

// XP2 pending 0x2c71bc0
const char * GreatWork::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c71bc0: push   r15
    0x2c71bc2: push   r14
    0x2c71bc4: push   r12
    0x2c71bc6: push   rbx
    0x2c71bc7: push   rax
    0x2c71bc8: mov    r14,rdx
    0x2c71bcb: mov    rbx,rsi
    0x2c71bce: mov    r15,rdi
    0x2c71bd1: test   rbx,rbx
    0x2c71bd4: je     2c71c15
    0x2c71bd6: mov    BYTE PTR [rbx],0x0
    0x2c71bd9: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2c71bde: mov    rdi,rax
    0x2c71be1: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2c71be6: mov    r12,rax
    0x2c71be9: mov    rdi,r15
    0x2c71bec: call   1f083e0 <GameCore::Diplomacy::Deal::Item::GreatWork::GetGreatWorkIndex() const@plt>
    0x2c71bf1: mov    rdi,r12
    0x2c71bf4: mov    esi,eax
    0x2c71bf6: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2c71bfb: mov    edi,DWORD PTR [rax]
    0x2c71bfd: call   1ed9320 <GameCore::Types::GetDisplayName(GameCore::GreatWorkTypes)@plt>
    0x2c71c02: test   rax,rax
    0x2c71c05: je     2c71c15
    0x2c71c07: mov    rdi,rbx
    0x2c71c0a: mov    rsi,r14
    0x2c71c0d: mov    rdx,rax
    0x2c71c10: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c71c15: mov    rax,rbx
    0x2c71c18: add    rsp,0x8
    0x2c71c1c: pop    rbx
    0x2c71c1d: pop    r12
    0x2c71c1f: pop    r14
    0x2c71c21: pop    r15
    0x2c71c23: ret
    */
    xp2::unimplemented(0x2c71bc0);
}

// XP2 pending 0x2c71c30
const char * GreatWork::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c71c30: push   rbx
    0x2c71c31: mov    rbx,rsi
    0x2c71c34: test   rbx,rbx
    0x2c71c37: je     2c71c51
    0x2c71c39: mov    BYTE PTR [rbx],0x0
    0x2c71c3c: lea    rax,[rip+0x303ed4]        # 2f75b17 <typeinfo name for GameCore::Diplomacy::Deal::Item::Gold+0xd7>
    0x2c71c43: mov    rdi,rbx
    0x2c71c46: mov    rsi,rdx
    0x2c71c49: mov    rdx,rax
    0x2c71c4c: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c71c51: mov    rax,rbx
    0x2c71c54: pop    rbx
    0x2c71c55: ret
    */
    xp2::unimplemented(0x2c71c30);
}

} // namespace xp2::GameCore::Diplomacy::Deal::Item
