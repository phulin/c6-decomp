#include "xp2/GameCore/Exports/QuestsManager.hpp"

namespace xp2::GameCore::Exports {

// XP2 pending 0x2c929f0
void QuestsManager::operator delete(void * p) {
    /* XP2 assembly
    0x2c929f0: push   rax
    0x2c929f1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c929f6: pop    rax
    0x2c929f7: ret
    0x2c929f8: mov    rdi,rax
    0x2c929fb: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2c929f0);
}

// XP2 pending 0x2c92a00
void* QuestsManager::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c92a00: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    xp2::unimplemented(0x2c92a00);
}

// XP2 pending 0x2c92a10
QuestsManager::QuestsManager(GameCore::Quests::Manager * pkQuestsManager) {
    /* XP2 assembly
    0x2c92a10: push   r14
    0x2c92a12: push   rbx
    0x2c92a13: push   rax
    0x2c92a14: mov    r14,rsi
    0x2c92a17: mov    rbx,rdi
    0x2c92a1a: call   1e29d00 <GameCore::Interfaces::IQuestsManager1::IQuestsManager1()@plt>
    0x2c92a1f: mov    rax,QWORD PTR [rip+0xe78562]        # 3b0af88 <vtable for GameCore::Exports::QuestsManager+0x1ab28>
    0x2c92a26: add    rax,0x10
    0x2c92a2a: mov    QWORD PTR [rbx],rax
    0x2c92a2d: mov    QWORD PTR [rbx+0x8],r14
    0x2c92a31: mov    DWORD PTR [rbx+0x10],0x1
    0x2c92a38: add    rsp,0x8
    0x2c92a3c: pop    rbx
    0x2c92a3d: pop    r14
    0x2c92a3f: ret
    */
    xp2::unimplemented(0x2c92a10);
}

// XP2 pending 0x2c92a40
QuestsManager::~QuestsManager() {
    /* XP2 assembly
    0x2c92a40: ret
    */
    xp2::unimplemented(0x2c92a40);
}

// XP2 pending 0x2c92a50
void * QuestsManager::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c92a50: push   r15
    0x2c92a52: push   r14
    0x2c92a54: push   rbx
    0x2c92a55: mov    r15,rdx
    0x2c92a58: mov    rbx,rsi
    0x2c92a5b: mov    r14,rdi
    0x2c92a5e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c92a63: mov    rcx,rdx
    0x2c92a66: mov    rdi,rbx
    0x2c92a69: mov    rsi,r15
    0x2c92a6c: mov    rdx,rax
    0x2c92a6f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c92a74: test   al,al
    0x2c92a76: jne    2c92a92
    0x2c92a78: call   1f693e0 <GameCore::Interfaces::IQuestsManager1::GetInterfaceId()@plt>
    0x2c92a7d: mov    rcx,rdx
    0x2c92a80: mov    rdi,rbx
    0x2c92a83: mov    rsi,r15
    0x2c92a86: mov    rdx,rax
    0x2c92a89: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c92a8e: test   al,al
    0x2c92a90: je     2c92a9c
    0x2c92a92: mov    rdi,r14
    0x2c92a95: call   1f66e30 <GameCore::Exports::QuestsManager::IncrementReference()@plt>
    0x2c92a9a: jmp    2c92a9f
    0x2c92a9c: xor    r14d,r14d
    0x2c92a9f: mov    rax,r14
    0x2c92aa2: pop    rbx
    0x2c92aa3: pop    r14
    0x2c92aa5: pop    r15
    0x2c92aa7: ret
    */
    xp2::unimplemented(0x2c92a50);
}

// XP2 pending 0x2c92ab0
void QuestsManager::Destroy() {
    /* XP2 assembly
    0x2c92ab0: jmp    1fa01f0 <GameCore::Exports::QuestsManager::DecrementReference()@plt>
    */
    xp2::unimplemented(0x2c92ab0);
}

// XP2 pending 0x2c92ac0
bool QuestsManager::HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) {
    /* XP2 assembly
    0x2c92ac0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c92ac4: jmp    1fb8d08 <GameCore::Quests::Manager::HasActiveQuestFromPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const@plt>
    */
    xp2::unimplemented(0x2c92ac0);
}

// XP2 pending 0x2c92ad0
void QuestsManager::FillCache(xp2::Type<"GameCore::QuestsManager::Reflection::Constants1"> * pkData) {
    /* XP2 assembly
    0x2c92ad0: ret
    */
    xp2::unimplemented(0x2c92ad0);
}

// XP2 pending 0x2c92ae0
void QuestsManager::FillCache(xp2::Type<"GameCore::QuestsManager::Reflection::Variants1"> * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2c92ae0: ret
    */
    xp2::unimplemented(0x2c92ae0);
}

// XP2 pending 0x2c92b30
unsigned int QuestsManager::IncrementReference() {
    /* XP2 assembly
    0x2c92b30: mov    eax,DWORD PTR [rdi+0x10]
    0x2c92b33: add    eax,0x1
    0x2c92b36: mov    DWORD PTR [rdi+0x10],eax
    0x2c92b39: ret
    */
    xp2::unimplemented(0x2c92b30);
}

// XP2 pending 0x2c92b40
unsigned int QuestsManager::DecrementReference() {
    /* XP2 assembly
    0x2c92b40: mov    eax,DWORD PTR [rdi+0x10]
    0x2c92b43: cmp    eax,0x1
    0x2c92b46: jne    2c92b55
    0x2c92b48: push   rax
    0x2c92b49: call   1f433a0 <GameCore::Exports::QuestsManager::operator delete(void*)@plt>
    0x2c92b4e: xor    eax,eax
    0x2c92b50: add    rsp,0x8
    0x2c92b54: ret
    0x2c92b55: add    eax,0xffffffff
    0x2c92b58: mov    DWORD PTR [rdi+0x10],eax
    0x2c92b5b: ret
    */
    xp2::unimplemented(0x2c92b40);
}

} // namespace xp2::GameCore::Exports
