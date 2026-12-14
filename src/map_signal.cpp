
#if 0 // XP2 scaffold
// GameCore::Message::Handle
// XP2 pending 0x200d9c0
size_t c6::initialization::MessageHandle::get() const {
    /* XP2 assembly
    0x200d9c0: mov    rax,QWORD PTR [rdi]
    0x200d9c3: ret
    */
    throw "TODO: reconstruct 0x200d9c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x268ea20
void c6::initialization::MapInitializedSignal::EnsureRing() {
    /* XP2 assembly
    0x268ea20: push   rbp
    0x268ea21: push   r14
    0x268ea23: push   rbx
    0x268ea24: sub    rsp,0x30
    0x268ea28: mov    rbx,rdi
    0x268ea2b: cmp    QWORD PTR [rbx+0x8],0x0
    0x268ea30: jne    268ea97
    0x268ea32: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x268ea37: mov    r14d,eax
    0x268ea3a: lea    rdx,[rip+0x76d1f4]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x268ea41: mov    edi,0x50
    0x268ea46: mov    ecx,0x94
    0x268ea4b: mov    r8d,0x33
    0x268ea51: xor    r9d,r9d
    0x268ea54: mov    esi,r14d
    0x268ea57: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x268ea5c: mov    rbp,rax
    0x268ea5f: mov    QWORD PTR [rsp+0x20],0x0
    0x268ea68: mov    rsi,rsp
    0x268ea6b: mov    rdi,rbp
    0x268ea6e: call   1fa3290 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Map::Instance*)> const&)@plt>
    0x268ea73: mov    QWORD PTR [rbx+0x8],rbp
    0x268ea77: mov    rdi,rsp
    0x268ea7a: call   1ea5240 <std::__1::function<void (GameCore::Map::Instance*)>::~function()@plt>
    0x268ea7f: mov    rdi,QWORD PTR [rbx+0x8]
    0x268ea83: call   1ebec80 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x268ea88: mov    rax,QWORD PTR [rbx+0x8]
    0x268ea8c: mov    QWORD PTR [rax],rax
    0x268ea8f: mov    rax,QWORD PTR [rbx+0x8]
    0x268ea93: mov    QWORD PTR [rax+0x8],rax
    0x268ea97: add    rsp,0x30
    0x268ea9b: pop    rbx
    0x268ea9c: pop    r14
    0x268ea9e: pop    rbp
    0x268ea9f: ret
    0x268eaa0: mov    rbx,rax
    0x268eaa3: mov    rdi,rsp
    0x268eaa6: call   1ea5240 <std::__1::function<void (GameCore::Map::Instance*)>::~function()@plt>
    0x268eaab: lea    rdx,[rip+0x76d183]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x268eab2: mov    ecx,0x94
    0x268eab7: mov    r8d,0x33
    0x268eabd: xor    r9d,r9d
    0x268eac0: mov    rdi,rbp
    0x268eac3: mov    esi,r14d
    0x268eac6: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x268eacb: mov    rdi,rbx
    0x268eace: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x268ea20";
}
// XP2 pending 0x268e970
c6::initialization::MapInitializedSignal::ProtoSignal(const c6::initialization::MapInitializedSignal::CallbackFunction method) {
    /* XP2 assembly
    0x268e970: push   r14
    0x268e972: push   rbx
    0x268e973: push   rax
    0x268e974: mov    r14,rsi
    0x268e977: mov    rbx,rdi
    0x268e97a: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x268e97f: mov    rax,QWORD PTR [rip+0x148059a]        # 3b0ef20 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5d8a8>
    0x268e986: add    rax,0x10
    0x268e98a: mov    QWORD PTR [rbx],rax
    0x268e98d: mov    QWORD PTR [rbx+0x8],0x0
    0x268e995: mov    DWORD PTR [rbx+0x10],0x0
    0x268e99c: cmp    QWORD PTR [r14+0x20],0x0
    0x268e9a1: je     268e9bb
    0x268e9a3: mov    rdi,rbx
    0x268e9a6: call   1f8bd50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x268e9ab: mov    rdi,QWORD PTR [rbx+0x8]
    0x268e9af: add    rdi,0x10
    0x268e9b3: mov    rsi,r14
    0x268e9b6: call   1e72f90 <std::__1::function<void (GameCore::Map::Instance*)>::operator=(std::__1::function<void (GameCore::Map::Instance*)> const&)@plt>
    0x268e9bb: add    rsp,0x8
    0x268e9bf: pop    rbx
    0x268e9c0: pop    r14
    0x268e9c2: ret
    */
    throw "TODO: reconstruct 0x268e970";
}
// XP2 pending 0x266c0e0
c6::initialization::MapInitializedSignal::~ProtoSignal() {
    /* XP2 assembly
    0x266c0e0: push   rbx
    0x266c0e1: mov    rbx,rdi
    0x266c0e4: mov    rax,QWORD PTR [rip+0x14a2e35]        # 3b0ef20 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5d8a8>
    0x266c0eb: add    rax,0x10
    0x266c0ef: mov    QWORD PTR [rbx],rax
    0x266c0f2: cmp    QWORD PTR [rbx+0x8],0x0
    0x266c0f7: jne    266c108
    0x266c0f9: jmp    266c122
    0x266c0fb: nop    DWORD PTR [rax+rax*1+0x0]
    0x266c100: mov    rdi,rax
    0x266c103: call   1f14c40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266c108: mov    rdi,QWORD PTR [rbx+0x8]
    0x266c10c: mov    rax,QWORD PTR [rdi]
    0x266c10f: cmp    rax,rdi
    0x266c112: jne    266c100
    0x266c114: call   1e7fdb0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266c119: mov    rdi,QWORD PTR [rbx+0x8]
    0x266c11d: call   1e7fdb0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266c122: pop    rbx
    0x266c123: ret
    0x266c124: mov    rdi,rax
    0x266c127: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266c0e0";
}
#endif // XP2 scaffold
