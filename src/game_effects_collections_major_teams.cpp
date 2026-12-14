
#if 0 // XP2 scaffold
// GameEffects::Collections::MajorTeams
// XP2 pending 0x245fd10
GameEffects::Collections::MajorTeams::MajorTeams() {
    /* XP2 assembly
    0x245fd10: push   r15
    0x245fd12: push   r14
    0x245fd14: push   r12
    0x245fd16: push   rbx
    0x245fd17: push   rax
    0x245fd18: mov    rbx,rdi
    0x245fd1b: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x245fd20: mov    rax,QWORD PTR [rip+0x16b4aa9]        # 3b147d0 <vtable for GameEffects::Collections::MajorTeams+0xeb458>
    0x245fd27: add    rax,0x10
    0x245fd2b: mov    QWORD PTR [rbx],rax
    0x245fd2e: lea    r14,[rbx+0x58]
    0x245fd32: mov    rdi,r14
    0x245fd35: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245fd3a: lea    r12,[rbx+0x68]
    0x245fd3e: mov    rdi,r12
    0x245fd41: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245fd46: lea    rdi,[rbx+0x78]
    0x245fd4a: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245fd4f: add    rsp,0x8
    0x245fd53: pop    rbx
    0x245fd54: pop    r12
    0x245fd56: pop    r14
    0x245fd58: pop    r15
    0x245fd5a: ret
    0x245fd5b: mov    r15,rax
    0x245fd5e: mov    rdi,r12
    0x245fd61: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x245fd66: jmp    245fd6b
    0x245fd68: mov    r15,rax
    0x245fd6b: mov    rdi,r14
    0x245fd6e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x245fd73: jmp    245fd78
    0x245fd75: mov    r15,rax
    0x245fd78: mov    rdi,rbx
    0x245fd7b: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x245fd80: mov    rdi,r15
    0x245fd83: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245fd10";
}
// XP2 pending 0x2340850
GameEffects::Collections::MajorTeams::~MajorTeams() {
    /* XP2 assembly
    0x2340850: push   r15
    0x2340852: push   r14
    0x2340854: push   r12
    0x2340856: push   rbx
    0x2340857: push   rax
    0x2340858: mov    r12,rdi
    0x234085b: mov    rax,QWORD PTR [rip+0x17d3f6e]        # 3b147d0 <vtable for GameEffects::Collections::MajorTeams+0xeb458>
    0x2340862: add    rax,0x10
    0x2340866: mov    QWORD PTR [r12],rax
    0x234086a: lea    r14,[r12+0x68]
    0x234086f: mov    rdi,r14
    0x2340872: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2340877: lea    r15,[r12+0x58]
    0x234087c: mov    rdi,r15
    0x234087f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2340884: lea    rbx,[r12+0x78]
    0x2340889: mov    rdi,rbx
    0x234088c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2340891: mov    rdi,rbx
    0x2340894: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340899: mov    rdi,r14
    0x234089c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23408a1: mov    rdi,r15
    0x23408a4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23408a9: mov    rdi,r12
    0x23408ac: add    rsp,0x8
    0x23408b0: pop    rbx
    0x23408b1: pop    r12
    0x23408b3: pop    r14
    0x23408b5: pop    r15
    0x23408b7: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x23408bc: mov    rbx,rax
    0x23408bf: lea    rdi,[r12+0x78]
    0x23408c4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23408c9: mov    rdi,r14
    0x23408cc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23408d1: lea    rdi,[r12+0x58]
    0x23408d6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23408db: mov    rdi,r12
    0x23408de: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x23408e3: mov    rdi,rbx
    0x23408e6: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2340850";
}
// XP2 pending 0x23408f0
GameEffects::Collections::MajorTeams::~MajorTeams() {
    /* XP2 assembly
    0x23408f0: push   rbx
    0x23408f1: mov    rbx,rdi
    0x23408f4: call   1f9b710 <GameEffects::Collections::MajorTeams::~MajorTeams()@plt>
    0x23408f9: mov    rdi,rbx
    0x23408fc: pop    rbx
    0x23408fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23408f0";
}
// XP2 pending 0x2340920
void GameEffects::Collections::MajorTeams::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2340920: ret
    */
    throw "TODO: reconstruct 0x2340920";
}
#endif // XP2 scaffold
