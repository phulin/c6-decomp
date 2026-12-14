
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerainOfX
// XP2 pending 0x2386de0
GameEffects::Requirements::PlayerIsSuzerainOfX::~PlayerIsSuzerainOfX() {
    /* XP2 assembly
    0x2386de0: push   r15
    0x2386de2: push   r14
    0x2386de4: push   rbx
    0x2386de5: mov    rbx,rdi
    0x2386de8: mov    rax,QWORD PTR [rip+0x1797971]        # 3b1e760 <vtable for GameEffects::Requirements::PlayerIsSuzerainOfX+0xf10b0>
    0x2386def: add    rax,0x10
    0x2386df3: mov    QWORD PTR [rbx],rax
    0x2386df6: lea    r14,[rbx+0x88]
    0x2386dfd: mov    rdi,r14
    0x2386e00: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2386e05: lea    rdi,[rbx+0x98]
    0x2386e0c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2386e11: mov    rdi,r14
    0x2386e14: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2386e19: mov    rdi,rbx
    0x2386e1c: pop    rbx
    0x2386e1d: pop    r14
    0x2386e1f: pop    r15
    0x2386e21: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2386e26: mov    r15,rax
    0x2386e29: lea    rdi,[rbx+0x98]
    0x2386e30: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2386e35: mov    rdi,r14
    0x2386e38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2386e3d: mov    rdi,rbx
    0x2386e40: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2386e45: mov    rdi,r15
    0x2386e48: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2386de0";
}
// XP2 pending 0x2386e50
GameEffects::Requirements::PlayerIsSuzerainOfX::~PlayerIsSuzerainOfX() {
    /* XP2 assembly
    0x2386e50: push   rbx
    0x2386e51: mov    rbx,rdi
    0x2386e54: call   1ed48f0 <GameEffects::Requirements::PlayerIsSuzerainOfX::~PlayerIsSuzerainOfX()@plt>
    0x2386e59: mov    rdi,rbx
    0x2386e5c: pop    rbx
    0x2386e5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2386e50";
}
// XP2 pending 0x2386cc0
void GameEffects::Requirements::PlayerIsSuzerainOfX::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2386cc0: ret
    */
    throw "TODO: reconstruct 0x2386cc0";
}
#endif // XP2 scaffold
