#include "GameCore/GameHistoryManager/Reflection/Moment1.hpp"

namespace GameCore::GameHistoryManager::Reflection {

// XP2 pending 0x275e360
bool Moment1::operator!=(const GameCore::GameHistoryManager::Reflection::Moment1 & rhs) const {
    /* XP2 assembly
    0x275e360: push   rax
    0x275e361: call   1f53220 <GameCore::GameHistoryManager::Reflection::Moment1::operator==(GameCore::GameHistoryManager::Reflection::Moment1 const&) const@plt>
    0x275e366: xor    al,0x1
    0x275e368: pop    rcx
    0x275e369: ret
    */
    xp2::unimplemented(0x275e360);
}

// XP2 pending 0x275ec40
bool Moment1::operator==(const GameCore::GameHistoryManager::Reflection::Moment1 & rhs) const {
    /* XP2 assembly
    0x275ec40: push   r14
    0x275ec42: push   rbx
    0x275ec43: push   rax
    0x275ec44: mov    r14,rsi
    0x275ec47: mov    rbx,rdi
    0x275ec4a: mov    eax,DWORD PTR [rbx+0x18]
    0x275ec4d: cmp    eax,DWORD PTR [r14+0x18]
    0x275ec51: jne    275ecb2
    0x275ec53: mov    eax,DWORD PTR [rbx+0x1c]
    0x275ec56: cmp    eax,DWORD PTR [r14+0x1c]
    0x275ec5a: jne    275ecb2
    0x275ec5c: mov    eax,DWORD PTR [rbx]
    0x275ec5e: cmp    eax,DWORD PTR [r14]
    0x275ec61: jne    275ecb2
    0x275ec63: mov    eax,DWORD PTR [rbx+0x4]
    0x275ec66: cmp    eax,DWORD PTR [r14+0x4]
    0x275ec6a: jne    275ecb2
    0x275ec6c: lea    rdi,[rbx+0x8]
    0x275ec70: lea    rsi,[r14+0x8]
    0x275ec74: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x275ec79: test   al,al
    0x275ec7b: je     275ecb2
    0x275ec7d: mov    eax,DWORD PTR [rbx+0x10]
    0x275ec80: cmp    eax,DWORD PTR [r14+0x10]
    0x275ec84: jne    275ecb2
    0x275ec86: mov    eax,DWORD PTR [rbx+0x14]
    0x275ec89: cmp    eax,DWORD PTR [r14+0x14]
    0x275ec8d: jne    275ecb2
    0x275ec8f: mov    al,BYTE PTR [rbx+0x20]
    0x275ec92: cmp    al,BYTE PTR [r14+0x20]
    0x275ec96: jne    275ecb2
    0x275ec98: add    rbx,0x28
    0x275ec9c: add    r14,0x28
    0x275eca0: mov    rdi,rbx
    0x275eca3: mov    rsi,r14
    0x275eca6: add    rsp,0x8
    0x275ecaa: pop    rbx
    0x275ecab: pop    r14
    0x275ecad: jmp    1f634e0 <bool eastl::operator==<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>(eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator> const&, eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator> const&)@plt>
    0x275ecb2: xor    eax,eax
    0x275ecb4: add    rsp,0x8
    0x275ecb8: pop    rbx
    0x275ecb9: pop    r14
    0x275ecbb: ret
    */
    xp2::unimplemented(0x275ec40);
}

} // namespace GameCore::GameHistoryManager::Reflection
