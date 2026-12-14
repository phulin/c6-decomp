
#if 0 // XP2 scaffold
// GameCore::Player::Operations::HandlerEntry
// XP2 pending 0x2b598f0
GameCore::Player::Operations::HandlerEntry::HandlerEntry() {
    /* XP2 assembly
    0x2b598f0: push   rbx
    0x2b598f1: mov    rbx,rdi
    0x2b598f4: lea    rdi,[rbx+0x8]
    0x2b598f8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2b598fd: mov    QWORD PTR [rbx+0x30],0x0
    0x2b59905: pop    rbx
    0x2b59906: ret
    */
    throw "TODO: reconstruct 0x2b598f0";
}
// XP2 pending 0x2b59a30
GameCore::Player::Operations::HandlerEntry & GameCore::Player::Operations::HandlerEntry::operator=(const GameCore::Player::Operations::HandlerEntry &) {
    /* XP2 assembly
    0x2b59a30: push   r14
    0x2b59a32: push   rbx
    0x2b59a33: push   rax
    0x2b59a34: mov    rbx,rsi
    0x2b59a37: mov    r14,rdi
    0x2b59a3a: mov    eax,DWORD PTR [rbx]
    0x2b59a3c: mov    DWORD PTR [r14],eax
    0x2b59a3f: lea    rdi,[r14+0x8]
    0x2b59a43: lea    rsi,[rbx+0x8]
    0x2b59a47: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2b59a4c: lea    rdi,[r14+0x10]
    0x2b59a50: add    rbx,0x10
    0x2b59a54: mov    rsi,rbx
    0x2b59a57: call   1e0f020 <std::__1::function<GameCore::Player::Operations::BaseHandler* ()>::operator=(std::__1::function<GameCore::Player::Operations::BaseHandler* ()> const&)@plt>
    0x2b59a5c: mov    rax,r14
    0x2b59a5f: add    rsp,0x8
    0x2b59a63: pop    rbx
    0x2b59a64: pop    r14
    0x2b59a66: ret
    */
    throw "TODO: reconstruct 0x2b59a30";
}
// XP2 pending 0x2b59a70
GameCore::Player::Operations::HandlerEntry::~HandlerEntry() {
    /* XP2 assembly
    0x2b59a70: push   rbx
    0x2b59a71: mov    rbx,rdi
    0x2b59a74: lea    rdi,[rbx+0x10]
    0x2b59a78: call   1fa4130 <std::__1::function<GameCore::Player::Operations::BaseHandler* ()>::~function()@plt>
    0x2b59a7d: add    rbx,0x8
    0x2b59a81: mov    rdi,rbx
    0x2b59a84: pop    rbx
    0x2b59a85: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2b59a70";
}
#endif // XP2 scaffold
