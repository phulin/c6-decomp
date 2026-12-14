
#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x2640690
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x2640690: push   rbp
    0x2640691: push   r14
    0x2640693: push   rbx
    0x2640694: sub    rsp,0x30
    0x2640698: mov    rbx,rdi
    0x264069b: cmp    QWORD PTR [rbx+0x8],0x0
    0x26406a0: jne    2640707
    0x26406a2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x26406a7: mov    r14d,eax
    0x26406aa: lea    rdx,[rip+0x7bb584]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x26406b1: mov    edi,0x50
    0x26406b6: mov    ecx,0x94
    0x26406bb: mov    r8d,0x33
    0x26406c1: xor    r9d,r9d
    0x26406c4: mov    esi,r14d
    0x26406c7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x26406cc: mov    rbp,rax
    0x26406cf: mov    QWORD PTR [rsp+0x20],0x0
    0x26406d8: mov    rsi,rsp
    0x26406db: mov    rdi,rbp
    0x26406de: call   1f71a10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)> const&)@plt>
    0x26406e3: mov    QWORD PTR [rbx+0x8],rbp
    0x26406e7: mov    rdi,rsp
    0x26406ea: call   1e35330 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>::~function()@plt>
    0x26406ef: mov    rdi,QWORD PTR [rbx+0x8]
    0x26406f3: call   1f8ac10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x26406f8: mov    rax,QWORD PTR [rbx+0x8]
    0x26406fc: mov    QWORD PTR [rax],rax
    0x26406ff: mov    rax,QWORD PTR [rbx+0x8]
    0x2640703: mov    QWORD PTR [rax+0x8],rax
    0x2640707: add    rsp,0x30
    0x264070b: pop    rbx
    0x264070c: pop    r14
    0x264070e: pop    rbp
    0x264070f: ret
    0x2640710: mov    rbx,rax
    0x2640713: mov    rdi,rsp
    0x2640716: call   1e35330 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>::~function()@plt>
    0x264071b: lea    rdx,[rip+0x7bb513]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2640722: mov    ecx,0x94
    0x2640727: mov    r8d,0x33
    0x264072d: xor    r9d,r9d
    0x2640730: mov    rdi,rbp
    0x2640733: mov    esi,r14d
    0x2640736: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x264073b: mov    rdi,rbx
    0x264073e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2640690";
}
// XP2 pending 0x2670dc0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x2670dc0: push   r14
    0x2670dc2: push   rbx
    0x2670dc3: push   rax
    0x2670dc4: mov    r14,rsi
    0x2670dc7: mov    rbx,rdi
    0x2670dca: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x2670dcf: mov    rax,QWORD PTR [rip+0x14a4282]        # 3b15058 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x69340>
    0x2670dd6: add    rax,0x10
    0x2670dda: mov    QWORD PTR [rbx],rax
    0x2670ddd: mov    QWORD PTR [rbx+0x8],0x0
    0x2670de5: mov    DWORD PTR [rbx+0x10],0x0
    0x2670dec: cmp    QWORD PTR [r14+0x20],0x0
    0x2670df1: je     2670e0b
    0x2670df3: mov    rdi,rbx
    0x2670df6: call   1e4c890 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x2670dfb: mov    rdi,QWORD PTR [rbx+0x8]
    0x2670dff: add    rdi,0x10
    0x2670e03: mov    rsi,r14
    0x2670e06: call   1ee4e10 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>::operator=(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)> const&)@plt>
    0x2670e0b: add    rsp,0x8
    0x2670e0f: pop    rbx
    0x2670e10: pop    r14
    0x2670e12: ret
    */
    throw "TODO: reconstruct 0x2670dc0";
}
// XP2 pending 0x266ede0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x266ede0: push   rbx
    0x266ede1: mov    rbx,rdi
    0x266ede4: mov    rax,QWORD PTR [rip+0x14a626d]        # 3b15058 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x69340>
    0x266edeb: add    rax,0x10
    0x266edef: mov    QWORD PTR [rbx],rax
    0x266edf2: cmp    QWORD PTR [rbx+0x8],0x0
    0x266edf7: jne    266ee08
    0x266edf9: jmp    266ee22
    0x266edfb: nop    DWORD PTR [rax+rax*1+0x0]
    0x266ee00: mov    rdi,rax
    0x266ee03: call   1e3f3a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266ee08: mov    rdi,QWORD PTR [rbx+0x8]
    0x266ee0c: mov    rax,QWORD PTR [rdi]
    0x266ee0f: cmp    rax,rdi
    0x266ee12: jne    266ee00
    0x266ee14: call   1edc300 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266ee19: mov    rdi,QWORD PTR [rbx+0x8]
    0x266ee1d: call   1edc300 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266ee22: pop    rbx
    0x266ee23: ret
    0x266ee24: mov    rdi,rax
    0x266ee27: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266ede0";
}
// XP2 pending 0x263ddf0
GameCore::Message::Handle GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb) {
    /* XP2 assembly
    0x263ddf0: push   r15
    0x263ddf2: push   r14
    0x263ddf4: push   rbx
    0x263ddf5: mov    r14,rdx
    0x263ddf8: mov    rbx,rsi
    0x263ddfb: mov    r15,rdi
    0x263ddfe: add    DWORD PTR [rbx+0x10],0x1
    0x263de02: mov    rdi,rbx
    0x263de05: call   1e4c890 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x263de0a: mov    rdi,QWORD PTR [rbx+0x8]
    0x263de0e: mov    rsi,r14
    0x263de11: call   1ec6f80 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)> const&)@plt>
    0x263de16: mov    rdi,r15
    0x263de19: mov    rsi,rax
    0x263de1c: mov    rdx,rbx
    0x263de1f: call   1f251a0 <GameCore::Message::Handle::Handle(unsigned long, GameCore::Message::ISignal*)@plt>
    0x263de24: mov    rax,r15
    0x263de27: pop    rbx
    0x263de28: pop    r14
    0x263de2a: pop    r15
    0x263de2c: ret
    */
    throw "TODO: reconstruct 0x263ddf0";
}
// XP2 pending 0x2670e20
bool GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x2670e20: push   r14
    0x2670e22: push   rbx
    0x2670e23: push   rax
    0x2670e24: mov    r14,rdi
    0x2670e27: mov    rdi,rsi
    0x2670e2a: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x2670e2f: mov    rbx,rax
    0x2670e32: test   rbx,rbx
    0x2670e35: je     2670e56
    0x2670e37: add    DWORD PTR [r14+0x10],0xffffffff
    0x2670e3c: mov    rdi,rbx
    0x2670e3f: add    rdi,0x10
    0x2670e43: xor    esi,esi
    0x2670e45: call   1e98860 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>::operator=(decltype(nullptr))@plt>
    0x2670e4a: mov    rdi,rbx
    0x2670e4d: call   1edc300 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2670e52: mov    al,0x1
    0x2670e54: jmp    2670e58
    0x2670e56: xor    eax,eax
    0x2670e58: add    rsp,0x8
    0x2670e5c: pop    rbx
    0x2670e5d: pop    r14
    0x2670e5f: ret
    */
    throw "TODO: reconstruct 0x2670e20";
}
// XP2 pending 0x26a5810
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args, GameCore::UnitTypes args) {
    /* XP2 assembly
    0x26a5810: push   rbp
    0x26a5811: push   r15
    0x26a5813: push   r14
    0x26a5815: push   r13
    0x26a5817: push   r12
    0x26a5819: push   rbx
    0x26a581a: push   rax
    0x26a581b: mov    r14d,ecx
    0x26a581e: mov    r15d,edx
    0x26a5821: mov    r12,rsi
    0x26a5824: mov    rbp,rdi
    0x26a5827: mov    rbx,QWORD PTR [rbp+0x8]
    0x26a582b: test   rbx,rbx
    0x26a582e: je     26a588c
    0x26a5830: mov    rdi,rbx
    0x26a5833: call   1f8ac10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x26a5838: nop    DWORD PTR [rax+rax*1+0x0]
    0x26a5840: cmp    QWORD PTR [rbx+0x30],0x0
    0x26a5845: je     26a5863
    0x26a5847: lea    rdx,[rbx+0x10]
    0x26a584b: mov    rdi,rbp
    0x26a584e: mov    rsi,rsp
    0x26a5851: mov    rcx,r12
    0x26a5854: mov    r8d,r15d
    0x26a5857: mov    r9d,r14d
    0x26a585a: call   1f46e90 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)> const&, GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)@plt>
    0x26a585f: test   al,al
    0x26a5861: je     26a5881
    0x26a5863: mov    r13,QWORD PTR [rbx]
    0x26a5866: mov    rdi,r13
    0x26a5869: call   1f8ac10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x26a586e: mov    rdi,rbx
    0x26a5871: call   1edc300 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x26a5876: mov    rbx,r13
    0x26a5879: cmp    r13,QWORD PTR [rbp+0x8]
    0x26a587d: jne    26a5840
    0x26a587f: jmp    26a5884
    0x26a5881: mov    r13,rbx
    0x26a5884: mov    rdi,r13
    0x26a5887: call   1edc300 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x26a588c: mov    rdi,rsp
    0x26a588f: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x26a5894: add    rsp,0x8
    0x26a5898: pop    rbx
    0x26a5899: pop    r12
    0x26a589b: pop    r13
    0x26a589d: pop    r14
    0x26a589f: pop    r15
    0x26a58a1: pop    rbp
    0x26a58a2: ret
    */
    throw "TODO: reconstruct 0x26a5810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x26407f0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x26407f0: push   rbx
    0x26407f1: mov    rbx,rdi
    0x26407f4: lea    rdi,[rbx+0x10]
    0x26407f8: xorps  xmm0,xmm0
    0x26407fb: movaps XMMWORD PTR [rbx],xmm0
    0x26407fe: call   1f99eb0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>::function(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)> const&)@plt>
    0x2640803: mov    DWORD PTR [rbx+0x40],0x1
    0x264080a: pop    rbx
    0x264080b: ret
    */
    throw "TODO: reconstruct 0x26407f0";
}
// XP2 pending 0x26710c0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x26710c0: add    rdi,0x10
    0x26710c4: jmp    1e35330 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x26710c0";
}
// XP2 pending 0x2640810
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x2640810: add    DWORD PTR [rdi+0x40],0x1
    0x2640814: ret
    */
    throw "TODO: reconstruct 0x2640810";
}
// XP2 pending 0x2671050
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x2671050: push   rbx
    0x2671051: mov    rbx,rdi
    0x2671054: add    DWORD PTR [rbx+0x40],0xffffffff
    0x2671058: je     267105c
    0x267105a: pop    rbx
    0x267105b: ret
    0x267105c: mov    rdi,rbx
    0x267105f: call   1e3f3a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x2671064: mov    rdi,rbx
    0x2671067: call   1ed7070 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x267106c: mov    rdi,rbx
    0x267106f: pop    rbx
    0x2671070: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2671050";
}
// XP2 pending 0x2671080
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x2671080: push   rbx
    0x2671081: mov    rbx,rdi
    0x2671084: lea    rdi,[rbx+0x10]
    0x2671088: xor    esi,esi
    0x267108a: call   1e98860 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>::operator=(decltype(nullptr))@plt>
    0x267108f: mov    rax,QWORD PTR [rbx]
    0x2671092: test   rax,rax
    0x2671095: je     267109f
    0x2671097: mov    rcx,QWORD PTR [rbx+0x8]
    0x267109b: mov    QWORD PTR [rax+0x8],rcx
    0x267109f: mov    rax,QWORD PTR [rbx+0x8]
    0x26710a3: test   rax,rax
    0x26710a6: je     26710ae
    0x26710a8: mov    rcx,QWORD PTR [rbx]
    0x26710ab: mov    QWORD PTR [rax],rcx
    0x26710ae: xorps  xmm0,xmm0
    0x26710b1: movaps XMMWORD PTR [rbx],xmm0
    0x26710b4: pop    rbx
    0x26710b5: ret
    */
    throw "TODO: reconstruct 0x2671080";
}
// XP2 pending 0x2640750
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x2640750: push   rbp
    0x2640751: push   r15
    0x2640753: push   r14
    0x2640755: push   rbx
    0x2640756: push   rax
    0x2640757: mov    r15,rsi
    0x264075a: mov    rbx,rdi
    0x264075d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2640762: mov    r14d,eax
    0x2640765: lea    rdx,[rip+0x7bb4c9]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x264076c: mov    edi,0x50
    0x2640771: mov    ecx,0x75
    0x2640776: mov    r8d,0x33
    0x264077c: xor    r9d,r9d
    0x264077f: mov    esi,r14d
    0x2640782: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2640787: mov    rbp,rax
    0x264078a: mov    rdi,rbp
    0x264078d: mov    rsi,r15
    0x2640790: call   1f71a10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)> const&)@plt>
    0x2640795: mov    rax,QWORD PTR [rbx+0x8]
    0x2640799: mov    QWORD PTR [rbp+0x8],rax
    0x264079d: mov    QWORD PTR [rbp+0x0],rbx
    0x26407a1: mov    rax,QWORD PTR [rbx+0x8]
    0x26407a5: mov    QWORD PTR [rax],rbp
    0x26407a8: mov    QWORD PTR [rbx+0x8],rbp
    0x26407ac: mov    rax,rbp
    0x26407af: add    rsp,0x8
    0x26407b3: pop    rbx
    0x26407b4: pop    r14
    0x26407b6: pop    r15
    0x26407b8: pop    rbp
    0x26407b9: ret
    0x26407ba: mov    rbx,rax
    0x26407bd: lea    rdx,[rip+0x7bb471]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x26407c4: mov    ecx,0x75
    0x26407c9: mov    r8d,0x33
    0x26407cf: xor    r9d,r9d
    0x26407d2: mov    rdi,rbp
    0x26407d5: mov    esi,r14d
    0x26407d8: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x26407dd: mov    rdi,rbx
    0x26407e0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2640750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x263fd20
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x263fd20: push   rbp
    0x263fd21: push   r14
    0x263fd23: push   rbx
    0x263fd24: sub    rsp,0x30
    0x263fd28: mov    rbx,rdi
    0x263fd2b: cmp    QWORD PTR [rbx+0x8],0x0
    0x263fd30: jne    263fd97
    0x263fd32: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x263fd37: mov    r14d,eax
    0x263fd3a: lea    rdx,[rip+0x7bbef4]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x263fd41: mov    edi,0x50
    0x263fd46: mov    ecx,0x94
    0x263fd4b: mov    r8d,0x33
    0x263fd51: xor    r9d,r9d
    0x263fd54: mov    esi,r14d
    0x263fd57: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x263fd5c: mov    rbp,rax
    0x263fd5f: mov    QWORD PTR [rsp+0x20],0x0
    0x263fd68: mov    rsi,rsp
    0x263fd6b: mov    rdi,rbp
    0x263fd6e: call   1f7b800 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)> const&)@plt>
    0x263fd73: mov    QWORD PTR [rbx+0x8],rbp
    0x263fd77: mov    rdi,rsp
    0x263fd7a: call   1e4f4d0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x263fd7f: mov    rdi,QWORD PTR [rbx+0x8]
    0x263fd83: call   1eca760 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x263fd88: mov    rax,QWORD PTR [rbx+0x8]
    0x263fd8c: mov    QWORD PTR [rax],rax
    0x263fd8f: mov    rax,QWORD PTR [rbx+0x8]
    0x263fd93: mov    QWORD PTR [rax+0x8],rax
    0x263fd97: add    rsp,0x30
    0x263fd9b: pop    rbx
    0x263fd9c: pop    r14
    0x263fd9e: pop    rbp
    0x263fd9f: ret
    0x263fda0: mov    rbx,rax
    0x263fda3: mov    rdi,rsp
    0x263fda6: call   1e4f4d0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x263fdab: lea    rdx,[rip+0x7bbe83]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x263fdb2: mov    ecx,0x94
    0x263fdb7: mov    r8d,0x33
    0x263fdbd: xor    r9d,r9d
    0x263fdc0: mov    rdi,rbp
    0x263fdc3: mov    esi,r14d
    0x263fdc6: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x263fdcb: mov    rdi,rbx
    0x263fdce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x263fd20";
}
// XP2 pending 0x2670ab0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x2670ab0: push   r14
    0x2670ab2: push   rbx
    0x2670ab3: push   rax
    0x2670ab4: mov    r14,rsi
    0x2670ab7: mov    rbx,rdi
    0x2670aba: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x2670abf: mov    rax,QWORD PTR [rip+0x14a6c42]        # 3b17708 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6ba90>
    0x2670ac6: add    rax,0x10
    0x2670aca: mov    QWORD PTR [rbx],rax
    0x2670acd: mov    QWORD PTR [rbx+0x8],0x0
    0x2670ad5: mov    DWORD PTR [rbx+0x10],0x0
    0x2670adc: cmp    QWORD PTR [r14+0x20],0x0
    0x2670ae1: je     2670afb
    0x2670ae3: mov    rdi,rbx
    0x2670ae6: call   1e6b750 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x2670aeb: mov    rdi,QWORD PTR [rbx+0x8]
    0x2670aef: add    rdi,0x10
    0x2670af3: mov    rsi,r14
    0x2670af6: call   1eecf90 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)>::operator=(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)> const&)@plt>
    0x2670afb: add    rsp,0x8
    0x2670aff: pop    rbx
    0x2670b00: pop    r14
    0x2670b02: ret
    */
    throw "TODO: reconstruct 0x2670ab0";
}
// XP2 pending 0x266ee30
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x266ee30: push   rbx
    0x266ee31: mov    rbx,rdi
    0x266ee34: mov    rax,QWORD PTR [rip+0x14a88cd]        # 3b17708 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6ba90>
    0x266ee3b: add    rax,0x10
    0x266ee3f: mov    QWORD PTR [rbx],rax
    0x266ee42: cmp    QWORD PTR [rbx+0x8],0x0
    0x266ee47: jne    266ee58
    0x266ee49: jmp    266ee72
    0x266ee4b: nop    DWORD PTR [rax+rax*1+0x0]
    0x266ee50: mov    rdi,rax
    0x266ee53: call   1e60660 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266ee58: mov    rdi,QWORD PTR [rbx+0x8]
    0x266ee5c: mov    rax,QWORD PTR [rdi]
    0x266ee5f: cmp    rax,rdi
    0x266ee62: jne    266ee50
    0x266ee64: call   1e69830 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266ee69: mov    rdi,QWORD PTR [rbx+0x8]
    0x266ee6d: call   1e69830 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266ee72: pop    rbx
    0x266ee73: ret
    0x266ee74: mov    rdi,rax
    0x266ee77: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266ee30";
}
// XP2 pending 0x263dc10
GameCore::Message::Handle GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb) {
    /* XP2 assembly
    0x263dc10: push   r15
    0x263dc12: push   r14
    0x263dc14: push   rbx
    0x263dc15: mov    r14,rdx
    0x263dc18: mov    rbx,rsi
    0x263dc1b: mov    r15,rdi
    0x263dc1e: add    DWORD PTR [rbx+0x10],0x1
    0x263dc22: mov    rdi,rbx
    0x263dc25: call   1e6b750 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x263dc2a: mov    rdi,QWORD PTR [rbx+0x8]
    0x263dc2e: mov    rsi,r14
    0x263dc31: call   1f254e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)> const&)@plt>
    0x263dc36: mov    rdi,r15
    0x263dc39: mov    rsi,rax
    0x263dc3c: mov    rdx,rbx
    0x263dc3f: call   1f251a0 <GameCore::Message::Handle::Handle(unsigned long, GameCore::Message::ISignal*)@plt>
    0x263dc44: mov    rax,r15
    0x263dc47: pop    rbx
    0x263dc48: pop    r14
    0x263dc4a: pop    r15
    0x263dc4c: ret
    */
    throw "TODO: reconstruct 0x263dc10";
}
// XP2 pending 0x2670b10
bool GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x2670b10: push   r14
    0x2670b12: push   rbx
    0x2670b13: push   rax
    0x2670b14: mov    r14,rdi
    0x2670b17: mov    rdi,rsi
    0x2670b1a: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x2670b1f: mov    rbx,rax
    0x2670b22: test   rbx,rbx
    0x2670b25: je     2670b46
    0x2670b27: add    DWORD PTR [r14+0x10],0xffffffff
    0x2670b2c: mov    rdi,rbx
    0x2670b2f: add    rdi,0x10
    0x2670b33: xor    esi,esi
    0x2670b35: call   1e2f4b0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)>::operator=(decltype(nullptr))@plt>
    0x2670b3a: mov    rdi,rbx
    0x2670b3d: call   1e69830 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2670b42: mov    al,0x1
    0x2670b44: jmp    2670b48
    0x2670b46: xor    eax,eax
    0x2670b48: add    rsp,0x8
    0x2670b4c: pop    rbx
    0x2670b4d: pop    r14
    0x2670b4f: ret
    */
    throw "TODO: reconstruct 0x2670b10";
}
// XP2 pending 0x2829ae0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Barbarian::Instance * args, GameCore::TechTypes args) {
    /* XP2 assembly
    0x2829ae0: push   rbp
    0x2829ae1: push   r15
    0x2829ae3: push   r14
    0x2829ae5: push   r13
    0x2829ae7: push   r12
    0x2829ae9: push   rbx
    0x2829aea: push   rax
    0x2829aeb: mov    r14d,edx
    0x2829aee: mov    r15,rsi
    0x2829af1: mov    r13,rdi
    0x2829af4: mov    rbx,QWORD PTR [r13+0x8]
    0x2829af8: test   rbx,rbx
    0x2829afb: je     2829b59
    0x2829afd: mov    rdi,rbx
    0x2829b00: call   1eca760 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2829b05: mov    r12,rsp
    0x2829b08: nop    DWORD PTR [rax+rax*1+0x0]
    0x2829b10: cmp    QWORD PTR [rbx+0x30],0x0
    0x2829b15: je     2829b30
    0x2829b17: lea    rdx,[rbx+0x10]
    0x2829b1b: mov    rdi,r13
    0x2829b1e: mov    rsi,r12
    0x2829b21: mov    rcx,r15
    0x2829b24: mov    r8d,r14d
    0x2829b27: call   1e2ba00 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance*, GameCore::TechTypes)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)> const&, GameCore::Barbarian::Instance*, GameCore::TechTypes)@plt>
    0x2829b2c: test   al,al
    0x2829b2e: je     2829b4e
    0x2829b30: mov    rbp,QWORD PTR [rbx]
    0x2829b33: mov    rdi,rbp
    0x2829b36: call   1eca760 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2829b3b: mov    rdi,rbx
    0x2829b3e: call   1e69830 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2829b43: mov    rbx,rbp
    0x2829b46: cmp    rbp,QWORD PTR [r13+0x8]
    0x2829b4a: jne    2829b10
    0x2829b4c: jmp    2829b51
    0x2829b4e: mov    rbp,rbx
    0x2829b51: mov    rdi,rbp
    0x2829b54: call   1e69830 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2829b59: mov    rdi,rsp
    0x2829b5c: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x2829b61: add    rsp,0x8
    0x2829b65: pop    rbx
    0x2829b66: pop    r12
    0x2829b68: pop    r13
    0x2829b6a: pop    r14
    0x2829b6c: pop    r15
    0x2829b6e: pop    rbp
    0x2829b6f: ret
    */
    throw "TODO: reconstruct 0x2829ae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x263fe80
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x263fe80: push   rbx
    0x263fe81: mov    rbx,rdi
    0x263fe84: lea    rdi,[rbx+0x10]
    0x263fe88: xorps  xmm0,xmm0
    0x263fe8b: movaps XMMWORD PTR [rbx],xmm0
    0x263fe8e: call   1e84370 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)>::function(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)> const&)@plt>
    0x263fe93: mov    DWORD PTR [rbx+0x40],0x1
    0x263fe9a: pop    rbx
    0x263fe9b: ret
    */
    throw "TODO: reconstruct 0x263fe80";
}
// XP2 pending 0x2670db0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x2670db0: add    rdi,0x10
    0x2670db4: jmp    1e4f4d0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x2670db0";
}
// XP2 pending 0x263fea0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x263fea0: add    DWORD PTR [rdi+0x40],0x1
    0x263fea4: ret
    */
    throw "TODO: reconstruct 0x263fea0";
}
// XP2 pending 0x2670d40
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x2670d40: push   rbx
    0x2670d41: mov    rbx,rdi
    0x2670d44: add    DWORD PTR [rbx+0x40],0xffffffff
    0x2670d48: je     2670d4c
    0x2670d4a: pop    rbx
    0x2670d4b: ret
    0x2670d4c: mov    rdi,rbx
    0x2670d4f: call   1e60660 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x2670d54: mov    rdi,rbx
    0x2670d57: call   1e412a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x2670d5c: mov    rdi,rbx
    0x2670d5f: pop    rbx
    0x2670d60: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2670d40";
}
// XP2 pending 0x2670d70
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x2670d70: push   rbx
    0x2670d71: mov    rbx,rdi
    0x2670d74: lea    rdi,[rbx+0x10]
    0x2670d78: xor    esi,esi
    0x2670d7a: call   1e2f4b0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)>::operator=(decltype(nullptr))@plt>
    0x2670d7f: mov    rax,QWORD PTR [rbx]
    0x2670d82: test   rax,rax
    0x2670d85: je     2670d8f
    0x2670d87: mov    rcx,QWORD PTR [rbx+0x8]
    0x2670d8b: mov    QWORD PTR [rax+0x8],rcx
    0x2670d8f: mov    rax,QWORD PTR [rbx+0x8]
    0x2670d93: test   rax,rax
    0x2670d96: je     2670d9e
    0x2670d98: mov    rcx,QWORD PTR [rbx]
    0x2670d9b: mov    QWORD PTR [rax],rcx
    0x2670d9e: xorps  xmm0,xmm0
    0x2670da1: movaps XMMWORD PTR [rbx],xmm0
    0x2670da4: pop    rbx
    0x2670da5: ret
    */
    throw "TODO: reconstruct 0x2670d70";
}
// XP2 pending 0x263fde0
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x263fde0: push   rbp
    0x263fde1: push   r15
    0x263fde3: push   r14
    0x263fde5: push   rbx
    0x263fde6: push   rax
    0x263fde7: mov    r15,rsi
    0x263fdea: mov    rbx,rdi
    0x263fded: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x263fdf2: mov    r14d,eax
    0x263fdf5: lea    rdx,[rip+0x7bbe39]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x263fdfc: mov    edi,0x50
    0x263fe01: mov    ecx,0x75
    0x263fe06: mov    r8d,0x33
    0x263fe0c: xor    r9d,r9d
    0x263fe0f: mov    esi,r14d
    0x263fe12: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x263fe17: mov    rbp,rax
    0x263fe1a: mov    rdi,rbp
    0x263fe1d: mov    rsi,r15
    0x263fe20: call   1f7b800 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)> const&)@plt>
    0x263fe25: mov    rax,QWORD PTR [rbx+0x8]
    0x263fe29: mov    QWORD PTR [rbp+0x8],rax
    0x263fe2d: mov    QWORD PTR [rbp+0x0],rbx
    0x263fe31: mov    rax,QWORD PTR [rbx+0x8]
    0x263fe35: mov    QWORD PTR [rax],rbp
    0x263fe38: mov    QWORD PTR [rbx+0x8],rbp
    0x263fe3c: mov    rax,rbp
    0x263fe3f: add    rsp,0x8
    0x263fe43: pop    rbx
    0x263fe44: pop    r14
    0x263fe46: pop    r15
    0x263fe48: pop    rbp
    0x263fe49: ret
    0x263fe4a: mov    rbx,rax
    0x263fe4d: lea    rdx,[rip+0x7bbde1]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x263fe54: mov    ecx,0x75
    0x263fe59: mov    r8d,0x33
    0x263fe5f: xor    r9d,r9d
    0x263fe62: mov    rdi,rbp
    0x263fe65: mov    esi,r14d
    0x263fe68: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x263fe6d: mov    rdi,rbx
    0x263fe70: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x263fde0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x2640050
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x2640050: push   rbp
    0x2640051: push   r14
    0x2640053: push   rbx
    0x2640054: sub    rsp,0x30
    0x2640058: mov    rbx,rdi
    0x264005b: cmp    QWORD PTR [rbx+0x8],0x0
    0x2640060: jne    26400c7
    0x2640062: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2640067: mov    r14d,eax
    0x264006a: lea    rdx,[rip+0x7bbbc4]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2640071: mov    edi,0x50
    0x2640076: mov    ecx,0x94
    0x264007b: mov    r8d,0x33
    0x2640081: xor    r9d,r9d
    0x2640084: mov    esi,r14d
    0x2640087: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x264008c: mov    rbp,rax
    0x264008f: mov    QWORD PTR [rsp+0x20],0x0
    0x2640098: mov    rsi,rsp
    0x264009b: mov    rdi,rbp
    0x264009e: call   1ecbc80 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)> const&)@plt>
    0x26400a3: mov    QWORD PTR [rbx+0x8],rbp
    0x26400a7: mov    rdi,rsp
    0x26400aa: call   1f585b0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)>::~function()@plt>
    0x26400af: mov    rdi,QWORD PTR [rbx+0x8]
    0x26400b3: call   1f05010 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x26400b8: mov    rax,QWORD PTR [rbx+0x8]
    0x26400bc: mov    QWORD PTR [rax],rax
    0x26400bf: mov    rax,QWORD PTR [rbx+0x8]
    0x26400c3: mov    QWORD PTR [rax+0x8],rax
    0x26400c7: add    rsp,0x30
    0x26400cb: pop    rbx
    0x26400cc: pop    r14
    0x26400ce: pop    rbp
    0x26400cf: ret
    0x26400d0: mov    rbx,rax
    0x26400d3: mov    rdi,rsp
    0x26400d6: call   1f585b0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)>::~function()@plt>
    0x26400db: lea    rdx,[rip+0x7bbb53]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x26400e2: mov    ecx,0x94
    0x26400e7: mov    r8d,0x33
    0x26400ed: xor    r9d,r9d
    0x26400f0: mov    rdi,rbp
    0x26400f3: mov    esi,r14d
    0x26400f6: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x26400fb: mov    rdi,rbx
    0x26400fe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2640050";
}
// XP2 pending 0x2670850
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x2670850: push   r14
    0x2670852: push   rbx
    0x2670853: push   rax
    0x2670854: mov    r14,rsi
    0x2670857: mov    rbx,rdi
    0x267085a: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x267085f: mov    rax,QWORD PTR [rip+0x1497892]        # 3b080f8 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5c520>
    0x2670866: add    rax,0x10
    0x267086a: mov    QWORD PTR [rbx],rax
    0x267086d: mov    QWORD PTR [rbx+0x8],0x0
    0x2670875: mov    DWORD PTR [rbx+0x10],0x0
    0x267087c: cmp    QWORD PTR [r14+0x20],0x0
    0x2670881: je     267089b
    0x2670883: mov    rdi,rbx
    0x2670886: call   1e027a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x267088b: mov    rdi,QWORD PTR [rbx+0x8]
    0x267088f: add    rdi,0x10
    0x2670893: mov    rsi,r14
    0x2670896: call   1e38050 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)>::operator=(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)> const&)@plt>
    0x267089b: add    rsp,0x8
    0x267089f: pop    rbx
    0x26708a0: pop    r14
    0x26708a2: ret
    */
    throw "TODO: reconstruct 0x2670850";
}
// XP2 pending 0x266ee80
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x266ee80: push   rbx
    0x266ee81: mov    rbx,rdi
    0x266ee84: mov    rax,QWORD PTR [rip+0x149926d]        # 3b080f8 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5c520>
    0x266ee8b: add    rax,0x10
    0x266ee8f: mov    QWORD PTR [rbx],rax
    0x266ee92: cmp    QWORD PTR [rbx+0x8],0x0
    0x266ee97: jne    266eea8
    0x266ee99: jmp    266eec2
    0x266ee9b: nop    DWORD PTR [rax+rax*1+0x0]
    0x266eea0: mov    rdi,rax
    0x266eea3: call   1e798c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266eea8: mov    rdi,QWORD PTR [rbx+0x8]
    0x266eeac: mov    rax,QWORD PTR [rdi]
    0x266eeaf: cmp    rax,rdi
    0x266eeb2: jne    266eea0
    0x266eeb4: call   1f52a70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266eeb9: mov    rdi,QWORD PTR [rbx+0x8]
    0x266eebd: call   1f52a70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266eec2: pop    rbx
    0x266eec3: ret
    0x266eec4: mov    rdi,rax
    0x266eec7: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266ee80";
}
// XP2 pending 0x263dcb0
GameCore::Message::Handle GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb) {
    /* XP2 assembly
    0x263dcb0: push   r15
    0x263dcb2: push   r14
    0x263dcb4: push   rbx
    0x263dcb5: mov    r14,rdx
    0x263dcb8: mov    rbx,rsi
    0x263dcbb: mov    r15,rdi
    0x263dcbe: add    DWORD PTR [rbx+0x10],0x1
    0x263dcc2: mov    rdi,rbx
    0x263dcc5: call   1e027a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x263dcca: mov    rdi,QWORD PTR [rbx+0x8]
    0x263dcce: mov    rsi,r14
    0x263dcd1: call   1f38c20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)> const&)@plt>
    0x263dcd6: mov    rdi,r15
    0x263dcd9: mov    rsi,rax
    0x263dcdc: mov    rdx,rbx
    0x263dcdf: call   1f251a0 <GameCore::Message::Handle::Handle(unsigned long, GameCore::Message::ISignal*)@plt>
    0x263dce4: mov    rax,r15
    0x263dce7: pop    rbx
    0x263dce8: pop    r14
    0x263dcea: pop    r15
    0x263dcec: ret
    */
    throw "TODO: reconstruct 0x263dcb0";
}
// XP2 pending 0x26708b0
bool GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x26708b0: push   r14
    0x26708b2: push   rbx
    0x26708b3: push   rax
    0x26708b4: mov    r14,rdi
    0x26708b7: mov    rdi,rsi
    0x26708ba: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x26708bf: mov    rbx,rax
    0x26708c2: test   rbx,rbx
    0x26708c5: je     26708e6
    0x26708c7: add    DWORD PTR [r14+0x10],0xffffffff
    0x26708cc: mov    rdi,rbx
    0x26708cf: add    rdi,0x10
    0x26708d3: xor    esi,esi
    0x26708d5: call   1e024d0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)>::operator=(decltype(nullptr))@plt>
    0x26708da: mov    rdi,rbx
    0x26708dd: call   1f52a70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x26708e2: mov    al,0x1
    0x26708e4: jmp    26708e8
    0x26708e6: xor    eax,eax
    0x26708e8: add    rsp,0x8
    0x26708ec: pop    rbx
    0x26708ed: pop    r14
    0x26708ef: ret
    */
    throw "TODO: reconstruct 0x26708b0";
}
// XP2 pending 0x263d6f0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Barbarian::Instance * args, GameCore::UnitTypes args) {
    /* XP2 assembly
    0x263d6f0: push   rbp
    0x263d6f1: push   r15
    0x263d6f3: push   r14
    0x263d6f5: push   r13
    0x263d6f7: push   r12
    0x263d6f9: push   rbx
    0x263d6fa: push   rax
    0x263d6fb: mov    r14d,edx
    0x263d6fe: mov    r15,rsi
    0x263d701: mov    r13,rdi
    0x263d704: mov    rbx,QWORD PTR [r13+0x8]
    0x263d708: test   rbx,rbx
    0x263d70b: je     263d769
    0x263d70d: mov    rdi,rbx
    0x263d710: call   1f05010 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x263d715: mov    r12,rsp
    0x263d718: nop    DWORD PTR [rax+rax*1+0x0]
    0x263d720: cmp    QWORD PTR [rbx+0x30],0x0
    0x263d725: je     263d740
    0x263d727: lea    rdx,[rbx+0x10]
    0x263d72b: mov    rdi,r13
    0x263d72e: mov    rsi,r12
    0x263d731: mov    rcx,r15
    0x263d734: mov    r8d,r14d
    0x263d737: call   1f47ad0 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)> const&, GameCore::Barbarian::Instance*, GameCore::UnitTypes)@plt>
    0x263d73c: test   al,al
    0x263d73e: je     263d75e
    0x263d740: mov    rbp,QWORD PTR [rbx]
    0x263d743: mov    rdi,rbp
    0x263d746: call   1f05010 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x263d74b: mov    rdi,rbx
    0x263d74e: call   1f52a70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x263d753: mov    rbx,rbp
    0x263d756: cmp    rbp,QWORD PTR [r13+0x8]
    0x263d75a: jne    263d720
    0x263d75c: jmp    263d761
    0x263d75e: mov    rbp,rbx
    0x263d761: mov    rdi,rbp
    0x263d764: call   1f52a70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x263d769: mov    rdi,rsp
    0x263d76c: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x263d771: add    rsp,0x8
    0x263d775: pop    rbx
    0x263d776: pop    r12
    0x263d778: pop    r13
    0x263d77a: pop    r14
    0x263d77c: pop    r15
    0x263d77e: pop    rbp
    0x263d77f: ret
    */
    throw "TODO: reconstruct 0x263d6f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x26401b0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x26401b0: push   rbx
    0x26401b1: mov    rbx,rdi
    0x26401b4: lea    rdi,[rbx+0x10]
    0x26401b8: xorps  xmm0,xmm0
    0x26401bb: movaps XMMWORD PTR [rbx],xmm0
    0x26401be: call   1e6bc50 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)>::function(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)> const&)@plt>
    0x26401c3: mov    DWORD PTR [rbx+0x40],0x1
    0x26401ca: pop    rbx
    0x26401cb: ret
    */
    throw "TODO: reconstruct 0x26401b0";
}
// XP2 pending 0x263f3b0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x263f3b0: add    rdi,0x10
    0x263f3b4: jmp    1f585b0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x263f3b0";
}
// XP2 pending 0x263f2b0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x263f2b0: add    DWORD PTR [rdi+0x40],0x1
    0x263f2b4: ret
    */
    throw "TODO: reconstruct 0x263f2b0";
}
// XP2 pending 0x263f2e0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x263f2e0: push   rbx
    0x263f2e1: mov    rbx,rdi
    0x263f2e4: add    DWORD PTR [rbx+0x40],0xffffffff
    0x263f2e8: je     263f2ec
    0x263f2ea: pop    rbx
    0x263f2eb: ret
    0x263f2ec: mov    rdi,rbx
    0x263f2ef: call   1e798c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x263f2f4: mov    rdi,rbx
    0x263f2f7: call   1e202a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x263f2fc: mov    rdi,rbx
    0x263f2ff: pop    rbx
    0x263f300: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x263f2e0";
}
// XP2 pending 0x263f370
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x263f370: push   rbx
    0x263f371: mov    rbx,rdi
    0x263f374: lea    rdi,[rbx+0x10]
    0x263f378: xor    esi,esi
    0x263f37a: call   1e024d0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)>::operator=(decltype(nullptr))@plt>
    0x263f37f: mov    rax,QWORD PTR [rbx]
    0x263f382: test   rax,rax
    0x263f385: je     263f38f
    0x263f387: mov    rcx,QWORD PTR [rbx+0x8]
    0x263f38b: mov    QWORD PTR [rax+0x8],rcx
    0x263f38f: mov    rax,QWORD PTR [rbx+0x8]
    0x263f393: test   rax,rax
    0x263f396: je     263f39e
    0x263f398: mov    rcx,QWORD PTR [rbx]
    0x263f39b: mov    QWORD PTR [rax],rcx
    0x263f39e: xorps  xmm0,xmm0
    0x263f3a1: movaps XMMWORD PTR [rbx],xmm0
    0x263f3a4: pop    rbx
    0x263f3a5: ret
    */
    throw "TODO: reconstruct 0x263f370";
}
// XP2 pending 0x2640110
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x2640110: push   rbp
    0x2640111: push   r15
    0x2640113: push   r14
    0x2640115: push   rbx
    0x2640116: push   rax
    0x2640117: mov    r15,rsi
    0x264011a: mov    rbx,rdi
    0x264011d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2640122: mov    r14d,eax
    0x2640125: lea    rdx,[rip+0x7bbb09]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x264012c: mov    edi,0x50
    0x2640131: mov    ecx,0x75
    0x2640136: mov    r8d,0x33
    0x264013c: xor    r9d,r9d
    0x264013f: mov    esi,r14d
    0x2640142: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2640147: mov    rbp,rax
    0x264014a: mov    rdi,rbp
    0x264014d: mov    rsi,r15
    0x2640150: call   1ecbc80 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)> const&)@plt>
    0x2640155: mov    rax,QWORD PTR [rbx+0x8]
    0x2640159: mov    QWORD PTR [rbp+0x8],rax
    0x264015d: mov    QWORD PTR [rbp+0x0],rbx
    0x2640161: mov    rax,QWORD PTR [rbx+0x8]
    0x2640165: mov    QWORD PTR [rax],rbp
    0x2640168: mov    QWORD PTR [rbx+0x8],rbp
    0x264016c: mov    rax,rbp
    0x264016f: add    rsp,0x8
    0x2640173: pop    rbx
    0x2640174: pop    r14
    0x2640176: pop    r15
    0x2640178: pop    rbp
    0x2640179: ret
    0x264017a: mov    rbx,rax
    0x264017d: lea    rdx,[rip+0x7bbab1]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2640184: mov    ecx,0x75
    0x2640189: mov    r8d,0x33
    0x264018f: xor    r9d,r9d
    0x2640192: mov    rdi,rbp
    0x2640195: mov    esi,r14d
    0x2640198: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x264019d: mov    rdi,rbx
    0x26401a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2640110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x268b470
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x268b470: push   rbp
    0x268b471: push   r14
    0x268b473: push   rbx
    0x268b474: sub    rsp,0x30
    0x268b478: mov    rbx,rdi
    0x268b47b: cmp    QWORD PTR [rbx+0x8],0x0
    0x268b480: jne    268b4e7
    0x268b482: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x268b487: mov    r14d,eax
    0x268b48a: lea    rdx,[rip+0x7707a4]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x268b491: mov    edi,0x50
    0x268b496: mov    ecx,0x94
    0x268b49b: mov    r8d,0x33
    0x268b4a1: xor    r9d,r9d
    0x268b4a4: mov    esi,r14d
    0x268b4a7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x268b4ac: mov    rbp,rax
    0x268b4af: mov    QWORD PTR [rsp+0x20],0x0
    0x268b4b8: mov    rsi,rsp
    0x268b4bb: mov    rdi,rbp
    0x268b4be: call   1fa9b70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)> const&)@plt>
    0x268b4c3: mov    QWORD PTR [rbx+0x8],rbp
    0x268b4c7: mov    rdi,rsp
    0x268b4ca: call   1e80060 <std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::~function()@plt>
    0x268b4cf: mov    rdi,QWORD PTR [rbx+0x8]
    0x268b4d3: call   1ef7fa0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x268b4d8: mov    rax,QWORD PTR [rbx+0x8]
    0x268b4dc: mov    QWORD PTR [rax],rax
    0x268b4df: mov    rax,QWORD PTR [rbx+0x8]
    0x268b4e3: mov    QWORD PTR [rax+0x8],rax
    0x268b4e7: add    rsp,0x30
    0x268b4eb: pop    rbx
    0x268b4ec: pop    r14
    0x268b4ee: pop    rbp
    0x268b4ef: ret
    0x268b4f0: mov    rbx,rax
    0x268b4f3: mov    rdi,rsp
    0x268b4f6: call   1e80060 <std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::~function()@plt>
    0x268b4fb: lea    rdx,[rip+0x770733]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x268b502: mov    ecx,0x94
    0x268b507: mov    r8d,0x33
    0x268b50d: xor    r9d,r9d
    0x268b510: mov    rdi,rbp
    0x268b513: mov    esi,r14d
    0x268b516: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x268b51b: mov    rdi,rbx
    0x268b51e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x268b470";
}
// XP2 pending 0x268b3c0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x268b3c0: push   r14
    0x268b3c2: push   rbx
    0x268b3c3: push   rax
    0x268b3c4: mov    r14,rsi
    0x268b3c7: mov    rbx,rdi
    0x268b3ca: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x268b3cf: mov    rax,QWORD PTR [rip+0x1495b3a]        # 3b20f10 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x70298>
    0x268b3d6: add    rax,0x10
    0x268b3da: mov    QWORD PTR [rbx],rax
    0x268b3dd: mov    QWORD PTR [rbx+0x8],0x0
    0x268b3e5: mov    DWORD PTR [rbx+0x10],0x0
    0x268b3ec: cmp    QWORD PTR [r14+0x20],0x0
    0x268b3f1: je     268b40b
    0x268b3f3: mov    rdi,rbx
    0x268b3f6: call   1ed98c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x268b3fb: mov    rdi,QWORD PTR [rbx+0x8]
    0x268b3ff: add    rdi,0x10
    0x268b403: mov    rsi,r14
    0x268b406: call   1e65bb0 <std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::operator=(std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)> const&)@plt>
    0x268b40b: add    rsp,0x8
    0x268b40f: pop    rbx
    0x268b410: pop    r14
    0x268b412: ret
    */
    throw "TODO: reconstruct 0x268b3c0";
}
// XP2 pending 0x266c6d0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x266c6d0: push   rbx
    0x266c6d1: mov    rbx,rdi
    0x266c6d4: mov    rax,QWORD PTR [rip+0x14b4835]        # 3b20f10 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x70298>
    0x266c6db: add    rax,0x10
    0x266c6df: mov    QWORD PTR [rbx],rax
    0x266c6e2: cmp    QWORD PTR [rbx+0x8],0x0
    0x266c6e7: jne    266c6f8
    0x266c6e9: jmp    266c712
    0x266c6eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x266c6f0: mov    rdi,rax
    0x266c6f3: call   1e55f30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266c6f8: mov    rdi,QWORD PTR [rbx+0x8]
    0x266c6fc: mov    rax,QWORD PTR [rdi]
    0x266c6ff: cmp    rax,rdi
    0x266c702: jne    266c6f0
    0x266c704: call   1f6f190 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266c709: mov    rdi,QWORD PTR [rbx+0x8]
    0x266c70d: call   1f6f190 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266c712: pop    rbx
    0x266c713: ret
    0x266c714: mov    rdi,rax
    0x266c717: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266c6d0";
}
// XP2 pending 0x29c7950
GameCore::Message::Handle GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb) {
    /* XP2 assembly
    0x29c7950: push   r15
    0x29c7952: push   r14
    0x29c7954: push   rbx
    0x29c7955: mov    r14,rdx
    0x29c7958: mov    rbx,rsi
    0x29c795b: mov    r15,rdi
    0x29c795e: add    DWORD PTR [rbx+0x10],0x1
    0x29c7962: mov    rdi,rbx
    0x29c7965: call   1ed98c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x29c796a: mov    rdi,QWORD PTR [rbx+0x8]
    0x29c796e: mov    rsi,r14
    0x29c7971: call   1e8a350 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)> const&)@plt>
    0x29c7976: mov    rdi,r15
    0x29c7979: mov    rsi,rax
    0x29c797c: mov    rdx,rbx
    0x29c797f: call   1f251a0 <GameCore::Message::Handle::Handle(unsigned long, GameCore::Message::ISignal*)@plt>
    0x29c7984: mov    rax,r15
    0x29c7987: pop    rbx
    0x29c7988: pop    r14
    0x29c798a: pop    r15
    0x29c798c: ret
    */
    throw "TODO: reconstruct 0x29c7950";
}
// XP2 pending 0x268b420
bool GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x268b420: push   r14
    0x268b422: push   rbx
    0x268b423: push   rax
    0x268b424: mov    r14,rdi
    0x268b427: mov    rdi,rsi
    0x268b42a: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x268b42f: mov    rbx,rax
    0x268b432: test   rbx,rbx
    0x268b435: je     268b456
    0x268b437: add    DWORD PTR [r14+0x10],0xffffffff
    0x268b43c: mov    rdi,rbx
    0x268b43f: add    rdi,0x10
    0x268b443: xor    esi,esi
    0x268b445: call   1e7a810 <std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::operator=(decltype(nullptr))@plt>
    0x268b44a: mov    rdi,rbx
    0x268b44d: call   1f6f190 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x268b452: mov    al,0x1
    0x268b454: jmp    268b458
    0x268b456: xor    eax,eax
    0x268b458: add    rsp,0x8
    0x268b45c: pop    rbx
    0x268b45d: pop    r14
    0x268b45f: ret
    */
    throw "TODO: reconstruct 0x268b420";
}
// XP2 pending 0x281fc40
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::City::Instance * args, const GameCore::Map::Plot::Instance * args, GameCore::WMDTypes args) {
    /* XP2 assembly
    0x281fc40: push   rbp
    0x281fc41: push   r15
    0x281fc43: push   r14
    0x281fc45: push   r13
    0x281fc47: push   r12
    0x281fc49: push   rbx
    0x281fc4a: push   rax
    0x281fc4b: mov    r14d,ecx
    0x281fc4e: mov    r15,rdx
    0x281fc51: mov    r12,rsi
    0x281fc54: mov    rbx,rdi
    0x281fc57: mov    rbp,QWORD PTR [rbx+0x8]
    0x281fc5b: test   rbp,rbp
    0x281fc5e: je     281fcbd
    0x281fc60: mov    rdi,rbp
    0x281fc63: call   1ef7fa0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x281fc68: nop    DWORD PTR [rax+rax*1+0x0]
    0x281fc70: cmp    QWORD PTR [rbp+0x30],0x0
    0x281fc75: je     281fc93
    0x281fc77: lea    rdx,[rbp+0x10]
    0x281fc7b: mov    rdi,rbx
    0x281fc7e: mov    rsi,rsp
    0x281fc81: mov    rcx,r12
    0x281fc84: mov    r8,r15
    0x281fc87: mov    r9d,r14d
    0x281fc8a: call   1eab320 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)> const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)@plt>
    0x281fc8f: test   al,al
    0x281fc91: je     281fcb2
    0x281fc93: mov    r13,QWORD PTR [rbp+0x0]
    0x281fc97: mov    rdi,r13
    0x281fc9a: call   1ef7fa0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x281fc9f: mov    rdi,rbp
    0x281fca2: call   1f6f190 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x281fca7: mov    rbp,r13
    0x281fcaa: cmp    r13,QWORD PTR [rbx+0x8]
    0x281fcae: jne    281fc70
    0x281fcb0: jmp    281fcb5
    0x281fcb2: mov    r13,rbp
    0x281fcb5: mov    rdi,r13
    0x281fcb8: call   1f6f190 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x281fcbd: mov    rdi,rsp
    0x281fcc0: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x281fcc5: add    rsp,0x8
    0x281fcc9: pop    rbx
    0x281fcca: pop    r12
    0x281fccc: pop    r13
    0x281fcce: pop    r14
    0x281fcd0: pop    r15
    0x281fcd2: pop    rbp
    0x281fcd3: ret
    */
    throw "TODO: reconstruct 0x281fc40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x268b570
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x268b570: push   rbx
    0x268b571: mov    rbx,rdi
    0x268b574: lea    rdi,[rbx+0x10]
    0x268b578: xorps  xmm0,xmm0
    0x268b57b: movaps XMMWORD PTR [rbx],xmm0
    0x268b57e: call   1e9b7d0 <std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::function(std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)> const&)@plt>
    0x268b583: mov    DWORD PTR [rbx+0x40],0x1
    0x268b58a: pop    rbx
    0x268b58b: ret
    */
    throw "TODO: reconstruct 0x268b570";
}
// XP2 pending 0x268b7c0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x268b7c0: add    rdi,0x10
    0x268b7c4: jmp    1e80060 <std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x268b7c0";
}
// XP2 pending 0x268b590
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x268b590: add    DWORD PTR [rdi+0x40],0x1
    0x268b594: ret
    */
    throw "TODO: reconstruct 0x268b590";
}
// XP2 pending 0x268b750
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x268b750: push   rbx
    0x268b751: mov    rbx,rdi
    0x268b754: add    DWORD PTR [rbx+0x40],0xffffffff
    0x268b758: je     268b75c
    0x268b75a: pop    rbx
    0x268b75b: ret
    0x268b75c: mov    rdi,rbx
    0x268b75f: call   1e55f30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x268b764: mov    rdi,rbx
    0x268b767: call   1ed20c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x268b76c: mov    rdi,rbx
    0x268b76f: pop    rbx
    0x268b770: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x268b750";
}
// XP2 pending 0x268b780
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x268b780: push   rbx
    0x268b781: mov    rbx,rdi
    0x268b784: lea    rdi,[rbx+0x10]
    0x268b788: xor    esi,esi
    0x268b78a: call   1e7a810 <std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::operator=(decltype(nullptr))@plt>
    0x268b78f: mov    rax,QWORD PTR [rbx]
    0x268b792: test   rax,rax
    0x268b795: je     268b79f
    0x268b797: mov    rcx,QWORD PTR [rbx+0x8]
    0x268b79b: mov    QWORD PTR [rax+0x8],rcx
    0x268b79f: mov    rax,QWORD PTR [rbx+0x8]
    0x268b7a3: test   rax,rax
    0x268b7a6: je     268b7ae
    0x268b7a8: mov    rcx,QWORD PTR [rbx]
    0x268b7ab: mov    QWORD PTR [rax],rcx
    0x268b7ae: xorps  xmm0,xmm0
    0x268b7b1: movaps XMMWORD PTR [rbx],xmm0
    0x268b7b4: pop    rbx
    0x268b7b5: ret
    */
    throw "TODO: reconstruct 0x268b780";
}
// XP2 pending 0x29cd650
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x29cd650: push   rbp
    0x29cd651: push   r15
    0x29cd653: push   r14
    0x29cd655: push   rbx
    0x29cd656: push   rax
    0x29cd657: mov    r15,rsi
    0x29cd65a: mov    rbx,rdi
    0x29cd65d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x29cd662: mov    r14d,eax
    0x29cd665: lea    rdx,[rip+0x42e5c9]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x29cd66c: mov    edi,0x50
    0x29cd671: mov    ecx,0x75
    0x29cd676: mov    r8d,0x33
    0x29cd67c: xor    r9d,r9d
    0x29cd67f: mov    esi,r14d
    0x29cd682: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x29cd687: mov    rbp,rax
    0x29cd68a: mov    rdi,rbp
    0x29cd68d: mov    rsi,r15
    0x29cd690: call   1fa9b70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)> const&)@plt>
    0x29cd695: mov    rax,QWORD PTR [rbx+0x8]
    0x29cd699: mov    QWORD PTR [rbp+0x8],rax
    0x29cd69d: mov    QWORD PTR [rbp+0x0],rbx
    0x29cd6a1: mov    rax,QWORD PTR [rbx+0x8]
    0x29cd6a5: mov    QWORD PTR [rax],rbp
    0x29cd6a8: mov    QWORD PTR [rbx+0x8],rbp
    0x29cd6ac: mov    rax,rbp
    0x29cd6af: add    rsp,0x8
    0x29cd6b3: pop    rbx
    0x29cd6b4: pop    r14
    0x29cd6b6: pop    r15
    0x29cd6b8: pop    rbp
    0x29cd6b9: ret
    0x29cd6ba: mov    rbx,rax
    0x29cd6bd: lea    rdx,[rip+0x42e571]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x29cd6c4: mov    ecx,0x75
    0x29cd6c9: mov    r8d,0x33
    0x29cd6cf: xor    r9d,r9d
    0x29cd6d2: mov    rdi,rbp
    0x29cd6d5: mov    esi,r14d
    0x29cd6d8: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x29cd6dd: mov    rdi,rbx
    0x29cd6e0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29cd650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x268ee90
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x268ee90: push   rbp
    0x268ee91: push   r14
    0x268ee93: push   rbx
    0x268ee94: sub    rsp,0x30
    0x268ee98: mov    rbx,rdi
    0x268ee9b: cmp    QWORD PTR [rbx+0x8],0x0
    0x268eea0: jne    268ef07
    0x268eea2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x268eea7: mov    r14d,eax
    0x268eeaa: lea    rdx,[rip+0x76cd84]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x268eeb1: mov    edi,0x50
    0x268eeb6: mov    ecx,0x94
    0x268eebb: mov    r8d,0x33
    0x268eec1: xor    r9d,r9d
    0x268eec4: mov    esi,r14d
    0x268eec7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x268eecc: mov    rbp,rax
    0x268eecf: mov    QWORD PTR [rsp+0x20],0x0
    0x268eed8: mov    rsi,rsp
    0x268eedb: mov    rdi,rbp
    0x268eede: call   1ef7740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)> const&)@plt>
    0x268eee3: mov    QWORD PTR [rbx+0x8],rbp
    0x268eee7: mov    rdi,rsp
    0x268eeea: call   1e1d010 <std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)>::~function()@plt>
    0x268eeef: mov    rdi,QWORD PTR [rbx+0x8]
    0x268eef3: call   1f19610 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x268eef8: mov    rax,QWORD PTR [rbx+0x8]
    0x268eefc: mov    QWORD PTR [rax],rax
    0x268eeff: mov    rax,QWORD PTR [rbx+0x8]
    0x268ef03: mov    QWORD PTR [rax+0x8],rax
    0x268ef07: add    rsp,0x30
    0x268ef0b: pop    rbx
    0x268ef0c: pop    r14
    0x268ef0e: pop    rbp
    0x268ef0f: ret
    0x268ef10: mov    rbx,rax
    0x268ef13: mov    rdi,rsp
    0x268ef16: call   1e1d010 <std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)>::~function()@plt>
    0x268ef1b: lea    rdx,[rip+0x76cd13]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x268ef22: mov    ecx,0x94
    0x268ef27: mov    r8d,0x33
    0x268ef2d: xor    r9d,r9d
    0x268ef30: mov    rdi,rbp
    0x268ef33: mov    esi,r14d
    0x268ef36: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x268ef3b: mov    rdi,rbx
    0x268ef3e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x268ee90";
}
// XP2 pending 0x268ede0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x268ede0: push   r14
    0x268ede2: push   rbx
    0x268ede3: push   rax
    0x268ede4: mov    r14,rsi
    0x268ede7: mov    rbx,rdi
    0x268edea: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x268edef: mov    rax,QWORD PTR [rip+0x1484a32]        # 3b13828 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x62110>
    0x268edf6: add    rax,0x10
    0x268edfa: mov    QWORD PTR [rbx],rax
    0x268edfd: mov    QWORD PTR [rbx+0x8],0x0
    0x268ee05: mov    DWORD PTR [rbx+0x10],0x0
    0x268ee0c: cmp    QWORD PTR [r14+0x20],0x0
    0x268ee11: je     268ee2b
    0x268ee13: mov    rdi,rbx
    0x268ee16: call   1f5f9d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x268ee1b: mov    rdi,QWORD PTR [rbx+0x8]
    0x268ee1f: add    rdi,0x10
    0x268ee23: mov    rsi,r14
    0x268ee26: call   1e6cb20 <std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)>::operator=(std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)> const&)@plt>
    0x268ee2b: add    rsp,0x8
    0x268ee2f: pop    rbx
    0x268ee30: pop    r14
    0x268ee32: ret
    */
    throw "TODO: reconstruct 0x268ede0";
}
// XP2 pending 0x266c040
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x266c040: push   rbx
    0x266c041: mov    rbx,rdi
    0x266c044: mov    rax,QWORD PTR [rip+0x14a77dd]        # 3b13828 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x62110>
    0x266c04b: add    rax,0x10
    0x266c04f: mov    QWORD PTR [rbx],rax
    0x266c052: cmp    QWORD PTR [rbx+0x8],0x0
    0x266c057: jne    266c068
    0x266c059: jmp    266c082
    0x266c05b: nop    DWORD PTR [rax+rax*1+0x0]
    0x266c060: mov    rdi,rax
    0x266c063: call   1e215e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266c068: mov    rdi,QWORD PTR [rbx+0x8]
    0x266c06c: mov    rax,QWORD PTR [rdi]
    0x266c06f: cmp    rax,rdi
    0x266c072: jne    266c060
    0x266c074: call   1f4d430 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266c079: mov    rdi,QWORD PTR [rbx+0x8]
    0x266c07d: call   1f4d430 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266c082: pop    rbx
    0x266c083: ret
    0x266c084: mov    rdi,rax
    0x266c087: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266c040";
}
// XP2 pending 0x268ee40
bool GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x268ee40: push   r14
    0x268ee42: push   rbx
    0x268ee43: push   rax
    0x268ee44: mov    r14,rdi
    0x268ee47: mov    rdi,rsi
    0x268ee4a: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x268ee4f: mov    rbx,rax
    0x268ee52: test   rbx,rbx
    0x268ee55: je     268ee76
    0x268ee57: add    DWORD PTR [r14+0x10],0xffffffff
    0x268ee5c: mov    rdi,rbx
    0x268ee5f: add    rdi,0x10
    0x268ee63: xor    esi,esi
    0x268ee65: call   1f82410 <std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)>::operator=(decltype(nullptr))@plt>
    0x268ee6a: mov    rdi,rbx
    0x268ee6d: call   1f4d430 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x268ee72: mov    al,0x1
    0x268ee74: jmp    268ee78
    0x268ee76: xor    eax,eax
    0x268ee78: add    rsp,0x8
    0x268ee7c: pop    rbx
    0x268ee7d: pop    r14
    0x268ee7f: ret
    */
    throw "TODO: reconstruct 0x268ee40";
}
// XP2 pending 0x2667880
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Game::Component::VisualStateSequence args, bool & args) {
    /* XP2 assembly
    0x2667880: push   rbp
    0x2667881: push   r15
    0x2667883: push   r14
    0x2667885: push   r13
    0x2667887: push   r12
    0x2667889: push   rbx
    0x266788a: push   rax
    0x266788b: mov    r14,rdx
    0x266788e: mov    r15d,esi
    0x2667891: mov    r13,rdi
    0x2667894: mov    rbp,QWORD PTR [r13+0x8]
    0x2667898: test   rbp,rbp
    0x266789b: je     26678fa
    0x266789d: mov    rdi,rbp
    0x26678a0: call   1f19610 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x26678a5: mov    r12,rsp
    0x26678a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26678b0: cmp    QWORD PTR [rbp+0x30],0x0
    0x26678b5: je     26678d0
    0x26678b7: lea    rdx,[rbp+0x10]
    0x26678bb: mov    rdi,r13
    0x26678be: mov    rsi,r12
    0x26678c1: mov    ecx,r15d
    0x26678c4: mov    r8,r14
    0x26678c7: call   1eff3f0 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Game::Component::VisualStateSequence, bool&)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)> const&, GameCore::Game::Component::VisualStateSequence, bool&)@plt>
    0x26678cc: test   al,al
    0x26678ce: je     26678ef
    0x26678d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x26678d4: mov    rdi,rbx
    0x26678d7: call   1f19610 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x26678dc: mov    rdi,rbp
    0x26678df: call   1f4d430 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x26678e4: mov    rbp,rbx
    0x26678e7: cmp    rbx,QWORD PTR [r13+0x8]
    0x26678eb: jne    26678b0
    0x26678ed: jmp    26678f2
    0x26678ef: mov    rbx,rbp
    0x26678f2: mov    rdi,rbx
    0x26678f5: call   1f4d430 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x26678fa: mov    rdi,rsp
    0x26678fd: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x2667902: add    rsp,0x8
    0x2667906: pop    rbx
    0x2667907: pop    r12
    0x2667909: pop    r13
    0x266790b: pop    r14
    0x266790d: pop    r15
    0x266790f: pop    rbp
    0x2667910: ret
    */
    throw "TODO: reconstruct 0x2667880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x268ef90
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x268ef90: push   rbx
    0x268ef91: mov    rbx,rdi
    0x268ef94: lea    rdi,[rbx+0x10]
    0x268ef98: xorps  xmm0,xmm0
    0x268ef9b: movaps XMMWORD PTR [rbx],xmm0
    0x268ef9e: call   1f3d7c0 <std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)>::function(std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)> const&)@plt>
    0x268efa3: mov    DWORD PTR [rbx+0x40],0x1
    0x268efaa: pop    rbx
    0x268efab: ret
    */
    throw "TODO: reconstruct 0x268ef90";
}
// XP2 pending 0x268f1e0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x268f1e0: add    rdi,0x10
    0x268f1e4: jmp    1e1d010 <std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x268f1e0";
}
// XP2 pending 0x268efb0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x268efb0: add    DWORD PTR [rdi+0x40],0x1
    0x268efb4: ret
    */
    throw "TODO: reconstruct 0x268efb0";
}
// XP2 pending 0x268f170
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x268f170: push   rbx
    0x268f171: mov    rbx,rdi
    0x268f174: add    DWORD PTR [rbx+0x40],0xffffffff
    0x268f178: je     268f17c
    0x268f17a: pop    rbx
    0x268f17b: ret
    0x268f17c: mov    rdi,rbx
    0x268f17f: call   1e215e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x268f184: mov    rdi,rbx
    0x268f187: call   1e7bc10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x268f18c: mov    rdi,rbx
    0x268f18f: pop    rbx
    0x268f190: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x268f170";
}
// XP2 pending 0x268f1a0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x268f1a0: push   rbx
    0x268f1a1: mov    rbx,rdi
    0x268f1a4: lea    rdi,[rbx+0x10]
    0x268f1a8: xor    esi,esi
    0x268f1aa: call   1f82410 <std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)>::operator=(decltype(nullptr))@plt>
    0x268f1af: mov    rax,QWORD PTR [rbx]
    0x268f1b2: test   rax,rax
    0x268f1b5: je     268f1bf
    0x268f1b7: mov    rcx,QWORD PTR [rbx+0x8]
    0x268f1bb: mov    QWORD PTR [rax+0x8],rcx
    0x268f1bf: mov    rax,QWORD PTR [rbx+0x8]
    0x268f1c3: test   rax,rax
    0x268f1c6: je     268f1ce
    0x268f1c8: mov    rcx,QWORD PTR [rbx]
    0x268f1cb: mov    QWORD PTR [rax],rcx
    0x268f1ce: xorps  xmm0,xmm0
    0x268f1d1: movaps XMMWORD PTR [rbx],xmm0
    0x268f1d4: pop    rbx
    0x268f1d5: ret
    */
    throw "TODO: reconstruct 0x268f1a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x2080860
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x2080860: push   rbp
    0x2080861: push   r14
    0x2080863: push   rbx
    0x2080864: sub    rsp,0x30
    0x2080868: mov    rbx,rdi
    0x208086b: cmp    QWORD PTR [rbx+0x8],0x0
    0x2080870: jne    20808d7
    0x2080872: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2080877: mov    r14d,eax
    0x208087a: lea    rdx,[rip+0xd7b3b4]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2080881: mov    edi,0x50
    0x2080886: mov    ecx,0x94
    0x208088b: mov    r8d,0x33
    0x2080891: xor    r9d,r9d
    0x2080894: mov    esi,r14d
    0x2080897: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x208089c: mov    rbp,rax
    0x208089f: mov    QWORD PTR [rsp+0x20],0x0
    0x20808a8: mov    rsi,rsp
    0x20808ab: mov    rdi,rbp
    0x20808ae: call   1e76aa0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)> const&)@plt>
    0x20808b3: mov    QWORD PTR [rbx+0x8],rbp
    0x20808b7: mov    rdi,rsp
    0x20808ba: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x20808bf: mov    rdi,QWORD PTR [rbx+0x8]
    0x20808c3: call   1e74580 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x20808c8: mov    rax,QWORD PTR [rbx+0x8]
    0x20808cc: mov    QWORD PTR [rax],rax
    0x20808cf: mov    rax,QWORD PTR [rbx+0x8]
    0x20808d3: mov    QWORD PTR [rax+0x8],rax
    0x20808d7: add    rsp,0x30
    0x20808db: pop    rbx
    0x20808dc: pop    r14
    0x20808de: pop    rbp
    0x20808df: ret
    0x20808e0: mov    rbx,rax
    0x20808e3: mov    rdi,rsp
    0x20808e6: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x20808eb: lea    rdx,[rip+0xd7b343]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x20808f2: mov    ecx,0x94
    0x20808f7: mov    r8d,0x33
    0x20808fd: xor    r9d,r9d
    0x2080900: mov    rdi,rbp
    0x2080903: mov    esi,r14d
    0x2080906: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x208090b: mov    rdi,rbx
    0x208090e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2080860";
}
// XP2 pending 0x2680840
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x2680840: push   r14
    0x2680842: push   rbx
    0x2680843: push   rax
    0x2680844: mov    r14,rsi
    0x2680847: mov    rbx,rdi
    0x268084a: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x268084f: mov    rax,QWORD PTR [rip+0x149ea9a]        # 3b1f2f0 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x70518>
    0x2680856: add    rax,0x10
    0x268085a: mov    QWORD PTR [rbx],rax
    0x268085d: mov    QWORD PTR [rbx+0x8],0x0
    0x2680865: mov    DWORD PTR [rbx+0x10],0x0
    0x268086c: cmp    QWORD PTR [r14+0x20],0x0
    0x2680871: je     268088b
    0x2680873: mov    rdi,rbx
    0x2680876: call   1e00b20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x268087b: mov    rdi,QWORD PTR [rbx+0x8]
    0x268087f: add    rdi,0x10
    0x2680883: mov    rsi,r14
    0x2680886: call   1eb8d80 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::operator=(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)> const&)@plt>
    0x268088b: add    rsp,0x8
    0x268088f: pop    rbx
    0x2680890: pop    r14
    0x2680892: ret
    */
    throw "TODO: reconstruct 0x2680840";
}
// XP2 pending 0x266d670
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x266d670: push   rbx
    0x266d671: mov    rbx,rdi
    0x266d674: mov    rax,QWORD PTR [rip+0x14b1c75]        # 3b1f2f0 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x70518>
    0x266d67b: add    rax,0x10
    0x266d67f: mov    QWORD PTR [rbx],rax
    0x266d682: cmp    QWORD PTR [rbx+0x8],0x0
    0x266d687: jne    266d698
    0x266d689: jmp    266d6b2
    0x266d68b: nop    DWORD PTR [rax+rax*1+0x0]
    0x266d690: mov    rdi,rax
    0x266d693: call   1e94530 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266d698: mov    rdi,QWORD PTR [rbx+0x8]
    0x266d69c: mov    rax,QWORD PTR [rdi]
    0x266d69f: cmp    rax,rdi
    0x266d6a2: jne    266d690
    0x266d6a4: call   1f7edc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266d6a9: mov    rdi,QWORD PTR [rbx+0x8]
    0x266d6ad: call   1f7edc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266d6b2: pop    rbx
    0x266d6b3: ret
    0x266d6b4: mov    rdi,rax
    0x266d6b7: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266d670";
}
// XP2 pending 0x206e760
GameCore::Message::Handle GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb) {
    /* XP2 assembly
    0x206e760: push   r15
    0x206e762: push   r14
    0x206e764: push   rbx
    0x206e765: mov    r14,rdx
    0x206e768: mov    rbx,rsi
    0x206e76b: mov    r15,rdi
    0x206e76e: add    DWORD PTR [rbx+0x10],0x1
    0x206e772: mov    rdi,rbx
    0x206e775: call   1e00b20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x206e77a: mov    rdi,QWORD PTR [rbx+0x8]
    0x206e77e: mov    rsi,r14
    0x206e781: call   1eabd90 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)> const&)@plt>
    0x206e786: mov    rdi,r15
    0x206e789: mov    rsi,rax
    0x206e78c: mov    rdx,rbx
    0x206e78f: call   1f251a0 <GameCore::Message::Handle::Handle(unsigned long, GameCore::Message::ISignal*)@plt>
    0x206e794: mov    rax,r15
    0x206e797: pop    rbx
    0x206e798: pop    r14
    0x206e79a: pop    r15
    0x206e79c: ret
    */
    throw "TODO: reconstruct 0x206e760";
}
// XP2 pending 0x206d540
bool GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x206d540: push   r14
    0x206d542: push   rbx
    0x206d543: push   rax
    0x206d544: mov    r14,rdi
    0x206d547: mov    rdi,rsi
    0x206d54a: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x206d54f: mov    rbx,rax
    0x206d552: test   rbx,rbx
    0x206d555: je     206d576
    0x206d557: add    DWORD PTR [r14+0x10],0xffffffff
    0x206d55c: mov    rdi,rbx
    0x206d55f: add    rdi,0x10
    0x206d563: xor    esi,esi
    0x206d565: call   1f682f0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::operator=(decltype(nullptr))@plt>
    0x206d56a: mov    rdi,rbx
    0x206d56d: call   1f7edc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x206d572: mov    al,0x1
    0x206d574: jmp    206d578
    0x206d576: xor    eax,eax
    0x206d578: add    rsp,0x8
    0x206d57c: pop    rbx
    0x206d57d: pop    r14
    0x206d57f: ret
    */
    throw "TODO: reconstruct 0x206d540";
}
// XP2 pending 0x2ab6cb0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args, GameCore::WarTypes args, bool args) {
    /* XP2 assembly
    0x2ab6cb0: push   rbp
    0x2ab6cb1: push   r15
    0x2ab6cb3: push   r14
    0x2ab6cb5: push   r13
    0x2ab6cb7: push   r12
    0x2ab6cb9: push   rbx
    0x2ab6cba: sub    rsp,0x18
    0x2ab6cbe: mov    r13d,r8d
    0x2ab6cc1: mov    DWORD PTR [rsp+0x14],ecx
    0x2ab6cc5: mov    r15,rdx
    0x2ab6cc8: mov    r12,rsi
    0x2ab6ccb: mov    rbx,rdi
    0x2ab6cce: mov    rbp,QWORD PTR [rbx+0x8]
    0x2ab6cd2: test   rbp,rbp
    0x2ab6cd5: je     2ab6d45
    0x2ab6cd7: mov    rdi,rbp
    0x2ab6cda: call   1e74580 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2ab6cdf: movzx  r14d,r13b
    0x2ab6ce3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ab6cf0: cmp    QWORD PTR [rbp+0x30],0x0
    0x2ab6cf5: je     2ab6d1b
    0x2ab6cf7: lea    rdx,[rbp+0x10]
    0x2ab6cfb: mov    DWORD PTR [rsp],r14d
    0x2ab6cff: mov    rdi,rbx
    0x2ab6d02: lea    rsi,[rsp+0x10]
    0x2ab6d07: mov    rcx,r12
    0x2ab6d0a: mov    r8,r15
    0x2ab6d0d: mov    r9d,DWORD PTR [rsp+0x14]
    0x2ab6d12: call   1e1aea0 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)> const&, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)@plt>
    0x2ab6d17: test   al,al
    0x2ab6d19: je     2ab6d3a
    0x2ab6d1b: mov    r13,QWORD PTR [rbp+0x0]
    0x2ab6d1f: mov    rdi,r13
    0x2ab6d22: call   1e74580 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2ab6d27: mov    rdi,rbp
    0x2ab6d2a: call   1f7edc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2ab6d2f: mov    rbp,r13
    0x2ab6d32: cmp    r13,QWORD PTR [rbx+0x8]
    0x2ab6d36: jne    2ab6cf0
    0x2ab6d38: jmp    2ab6d3d
    0x2ab6d3a: mov    r13,rbp
    0x2ab6d3d: mov    rdi,r13
    0x2ab6d40: call   1f7edc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2ab6d45: lea    rdi,[rsp+0x10]
    0x2ab6d4a: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x2ab6d4f: add    rsp,0x18
    0x2ab6d53: pop    rbx
    0x2ab6d54: pop    r12
    0x2ab6d56: pop    r13
    0x2ab6d58: pop    r14
    0x2ab6d5a: pop    r15
    0x2ab6d5c: pop    rbp
    0x2ab6d5d: ret
    */
    throw "TODO: reconstruct 0x2ab6cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x20809c0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x20809c0: push   rbx
    0x20809c1: mov    rbx,rdi
    0x20809c4: lea    rdi,[rbx+0x10]
    0x20809c8: xorps  xmm0,xmm0
    0x20809cb: movaps XMMWORD PTR [rbx],xmm0
    0x20809ce: call   1ee33c0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)> const&)@plt>
    0x20809d3: mov    DWORD PTR [rbx+0x40],0x1
    0x20809da: pop    rbx
    0x20809db: ret
    */
    throw "TODO: reconstruct 0x20809c0";
}
// XP2 pending 0x207f770
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x207f770: add    rdi,0x10
    0x207f774: jmp    1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x207f770";
}
// XP2 pending 0x20809e0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x20809e0: add    DWORD PTR [rdi+0x40],0x1
    0x20809e4: ret
    */
    throw "TODO: reconstruct 0x20809e0";
}
// XP2 pending 0x207f700
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x207f700: push   rbx
    0x207f701: mov    rbx,rdi
    0x207f704: add    DWORD PTR [rbx+0x40],0xffffffff
    0x207f708: je     207f70c
    0x207f70a: pop    rbx
    0x207f70b: ret
    0x207f70c: mov    rdi,rbx
    0x207f70f: call   1e94530 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x207f714: mov    rdi,rbx
    0x207f717: call   1f19170 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x207f71c: mov    rdi,rbx
    0x207f71f: pop    rbx
    0x207f720: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x207f700";
}
// XP2 pending 0x207f730
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x207f730: push   rbx
    0x207f731: mov    rbx,rdi
    0x207f734: lea    rdi,[rbx+0x10]
    0x207f738: xor    esi,esi
    0x207f73a: call   1f682f0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::operator=(decltype(nullptr))@plt>
    0x207f73f: mov    rax,QWORD PTR [rbx]
    0x207f742: test   rax,rax
    0x207f745: je     207f74f
    0x207f747: mov    rcx,QWORD PTR [rbx+0x8]
    0x207f74b: mov    QWORD PTR [rax+0x8],rcx
    0x207f74f: mov    rax,QWORD PTR [rbx+0x8]
    0x207f753: test   rax,rax
    0x207f756: je     207f75e
    0x207f758: mov    rcx,QWORD PTR [rbx]
    0x207f75b: mov    QWORD PTR [rax],rcx
    0x207f75e: xorps  xmm0,xmm0
    0x207f761: movaps XMMWORD PTR [rbx],xmm0
    0x207f764: pop    rbx
    0x207f765: ret
    */
    throw "TODO: reconstruct 0x207f730";
}
// XP2 pending 0x2080920
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x2080920: push   rbp
    0x2080921: push   r15
    0x2080923: push   r14
    0x2080925: push   rbx
    0x2080926: push   rax
    0x2080927: mov    r15,rsi
    0x208092a: mov    rbx,rdi
    0x208092d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2080932: mov    r14d,eax
    0x2080935: lea    rdx,[rip+0xd7b2f9]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x208093c: mov    edi,0x50
    0x2080941: mov    ecx,0x75
    0x2080946: mov    r8d,0x33
    0x208094c: xor    r9d,r9d
    0x208094f: mov    esi,r14d
    0x2080952: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2080957: mov    rbp,rax
    0x208095a: mov    rdi,rbp
    0x208095d: mov    rsi,r15
    0x2080960: call   1e76aa0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)> const&)@plt>
    0x2080965: mov    rax,QWORD PTR [rbx+0x8]
    0x2080969: mov    QWORD PTR [rbp+0x8],rax
    0x208096d: mov    QWORD PTR [rbp+0x0],rbx
    0x2080971: mov    rax,QWORD PTR [rbx+0x8]
    0x2080975: mov    QWORD PTR [rax],rbp
    0x2080978: mov    QWORD PTR [rbx+0x8],rbp
    0x208097c: mov    rax,rbp
    0x208097f: add    rsp,0x8
    0x2080983: pop    rbx
    0x2080984: pop    r14
    0x2080986: pop    r15
    0x2080988: pop    rbp
    0x2080989: ret
    0x208098a: mov    rbx,rax
    0x208098d: lea    rdx,[rip+0xd7b2a1]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2080994: mov    ecx,0x75
    0x2080999: mov    r8d,0x33
    0x208099f: xor    r9d,r9d
    0x20809a2: mov    rdi,rbp
    0x20809a5: mov    esi,r14d
    0x20809a8: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20809ad: mov    rdi,rbx
    0x20809b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2080920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x251c720
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x251c720: push   rbp
    0x251c721: push   r14
    0x251c723: push   rbx
    0x251c724: sub    rsp,0x30
    0x251c728: mov    rbx,rdi
    0x251c72b: cmp    QWORD PTR [rbx+0x8],0x0
    0x251c730: jne    251c797
    0x251c732: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x251c737: mov    r14d,eax
    0x251c73a: lea    rdx,[rip+0x8df4f4]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x251c741: mov    edi,0x50
    0x251c746: mov    ecx,0x94
    0x251c74b: mov    r8d,0x33
    0x251c751: xor    r9d,r9d
    0x251c754: mov    esi,r14d
    0x251c757: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x251c75c: mov    rbp,rax
    0x251c75f: mov    QWORD PTR [rsp+0x20],0x0
    0x251c768: mov    rsi,rsp
    0x251c76b: mov    rdi,rbp
    0x251c76e: call   1f2d110 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)> const&)@plt>
    0x251c773: mov    QWORD PTR [rbx+0x8],rbp
    0x251c777: mov    rdi,rsp
    0x251c77a: call   1edb730 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x251c77f: mov    rdi,QWORD PTR [rbx+0x8]
    0x251c783: call   1ec4910 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x251c788: mov    rax,QWORD PTR [rbx+0x8]
    0x251c78c: mov    QWORD PTR [rax],rax
    0x251c78f: mov    rax,QWORD PTR [rbx+0x8]
    0x251c793: mov    QWORD PTR [rax+0x8],rax
    0x251c797: add    rsp,0x30
    0x251c79b: pop    rbx
    0x251c79c: pop    r14
    0x251c79e: pop    rbp
    0x251c79f: ret
    0x251c7a0: mov    rbx,rax
    0x251c7a3: mov    rdi,rsp
    0x251c7a6: call   1edb730 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x251c7ab: lea    rdx,[rip+0x8df483]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x251c7b2: mov    ecx,0x94
    0x251c7b7: mov    r8d,0x33
    0x251c7bd: xor    r9d,r9d
    0x251c7c0: mov    rdi,rbp
    0x251c7c3: mov    esi,r14d
    0x251c7c6: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x251c7cb: mov    rdi,rbx
    0x251c7ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x251c720";
}
// XP2 pending 0x2687580
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x2687580: push   r14
    0x2687582: push   rbx
    0x2687583: push   rax
    0x2687584: mov    r14,rsi
    0x2687587: mov    rbx,rdi
    0x268758a: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x268758f: mov    rax,QWORD PTR [rip+0x148235a]        # 3b098f0 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x59718>
    0x2687596: add    rax,0x10
    0x268759a: mov    QWORD PTR [rbx],rax
    0x268759d: mov    QWORD PTR [rbx+0x8],0x0
    0x26875a5: mov    DWORD PTR [rbx+0x10],0x0
    0x26875ac: cmp    QWORD PTR [r14+0x20],0x0
    0x26875b1: je     26875cb
    0x26875b3: mov    rdi,rbx
    0x26875b6: call   1e7c020 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x26875bb: mov    rdi,QWORD PTR [rbx+0x8]
    0x26875bf: add    rdi,0x10
    0x26875c3: mov    rsi,r14
    0x26875c6: call   1ec0ee0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::operator=(std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)> const&)@plt>
    0x26875cb: add    rsp,0x8
    0x26875cf: pop    rbx
    0x26875d0: pop    r14
    0x26875d2: ret
    */
    throw "TODO: reconstruct 0x2687580";
}
// XP2 pending 0x266cc70
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x266cc70: push   rbx
    0x266cc71: mov    rbx,rdi
    0x266cc74: mov    rax,QWORD PTR [rip+0x149cc75]        # 3b098f0 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x59718>
    0x266cc7b: add    rax,0x10
    0x266cc7f: mov    QWORD PTR [rbx],rax
    0x266cc82: cmp    QWORD PTR [rbx+0x8],0x0
    0x266cc87: jne    266cc98
    0x266cc89: jmp    266ccb2
    0x266cc8b: nop    DWORD PTR [rax+rax*1+0x0]
    0x266cc90: mov    rdi,rax
    0x266cc93: call   1ee1ab0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266cc98: mov    rdi,QWORD PTR [rbx+0x8]
    0x266cc9c: mov    rax,QWORD PTR [rdi]
    0x266cc9f: cmp    rax,rdi
    0x266cca2: jne    266cc90
    0x266cca4: call   1e72c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266cca9: mov    rdi,QWORD PTR [rbx+0x8]
    0x266ccad: call   1e72c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266ccb2: pop    rbx
    0x266ccb3: ret
    0x266ccb4: mov    rdi,rax
    0x266ccb7: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266cc70";
}
// XP2 pending 0x2425500
GameCore::Message::Handle GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb) {
    /* XP2 assembly
    0x2425500: push   r15
    0x2425502: push   r14
    0x2425504: push   rbx
    0x2425505: mov    r14,rdx
    0x2425508: mov    rbx,rsi
    0x242550b: mov    r15,rdi
    0x242550e: add    DWORD PTR [rbx+0x10],0x1
    0x2425512: mov    rdi,rbx
    0x2425515: call   1e7c020 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x242551a: mov    rdi,QWORD PTR [rbx+0x8]
    0x242551e: mov    rsi,r14
    0x2425521: call   1ec2d30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)> const&)@plt>
    0x2425526: mov    rdi,r15
    0x2425529: mov    rsi,rax
    0x242552c: mov    rdx,rbx
    0x242552f: call   1f251a0 <GameCore::Message::Handle::Handle(unsigned long, GameCore::Message::ISignal*)@plt>
    0x2425534: mov    rax,r15
    0x2425537: pop    rbx
    0x2425538: pop    r14
    0x242553a: pop    r15
    0x242553c: ret
    */
    throw "TODO: reconstruct 0x2425500";
}
// XP2 pending 0x26875e0
bool GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x26875e0: push   r14
    0x26875e2: push   rbx
    0x26875e3: push   rax
    0x26875e4: mov    r14,rdi
    0x26875e7: mov    rdi,rsi
    0x26875ea: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x26875ef: mov    rbx,rax
    0x26875f2: test   rbx,rbx
    0x26875f5: je     2687616
    0x26875f7: add    DWORD PTR [r14+0x10],0xffffffff
    0x26875fc: mov    rdi,rbx
    0x26875ff: add    rdi,0x10
    0x2687603: xor    esi,esi
    0x2687605: call   1e03960 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::operator=(decltype(nullptr))@plt>
    0x268760a: mov    rdi,rbx
    0x268760d: call   1e72c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2687612: mov    al,0x1
    0x2687614: jmp    2687618
    0x2687616: xor    eax,eax
    0x2687618: add    rsp,0x8
    0x268761c: pop    rbx
    0x268761d: pop    r14
    0x268761f: ret
    */
    throw "TODO: reconstruct 0x26875e0";
}
// XP2 pending 0x2b8e740
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance * args, GameCore::TechTypes args) {
    /* XP2 assembly
    0x2b8e740: push   rbp
    0x2b8e741: push   r15
    0x2b8e743: push   r14
    0x2b8e745: push   r13
    0x2b8e747: push   r12
    0x2b8e749: push   rbx
    0x2b8e74a: push   rax
    0x2b8e74b: mov    r14d,edx
    0x2b8e74e: mov    r15,rsi
    0x2b8e751: mov    r13,rdi
    0x2b8e754: mov    rbx,QWORD PTR [r13+0x8]
    0x2b8e758: test   rbx,rbx
    0x2b8e75b: je     2b8e7b9
    0x2b8e75d: mov    rdi,rbx
    0x2b8e760: call   1ec4910 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2b8e765: mov    r12,rsp
    0x2b8e768: nop    DWORD PTR [rax+rax*1+0x0]
    0x2b8e770: cmp    QWORD PTR [rbx+0x30],0x0
    0x2b8e775: je     2b8e790
    0x2b8e777: lea    rdx,[rbx+0x10]
    0x2b8e77b: mov    rdi,r13
    0x2b8e77e: mov    rsi,r12
    0x2b8e781: mov    rcx,r15
    0x2b8e784: mov    r8d,r14d
    0x2b8e787: call   1edaad0 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance*, GameCore::TechTypes)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)> const&, GameCore::Player::Instance*, GameCore::TechTypes)@plt>
    0x2b8e78c: test   al,al
    0x2b8e78e: je     2b8e7ae
    0x2b8e790: mov    rbp,QWORD PTR [rbx]
    0x2b8e793: mov    rdi,rbp
    0x2b8e796: call   1ec4910 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2b8e79b: mov    rdi,rbx
    0x2b8e79e: call   1e72c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2b8e7a3: mov    rbx,rbp
    0x2b8e7a6: cmp    rbp,QWORD PTR [r13+0x8]
    0x2b8e7aa: jne    2b8e770
    0x2b8e7ac: jmp    2b8e7b1
    0x2b8e7ae: mov    rbp,rbx
    0x2b8e7b1: mov    rdi,rbp
    0x2b8e7b4: call   1e72c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2b8e7b9: mov    rdi,rsp
    0x2b8e7bc: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x2b8e7c1: add    rsp,0x8
    0x2b8e7c5: pop    rbx
    0x2b8e7c6: pop    r12
    0x2b8e7c8: pop    r13
    0x2b8e7ca: pop    r14
    0x2b8e7cc: pop    r15
    0x2b8e7ce: pop    rbp
    0x2b8e7cf: ret
    */
    throw "TODO: reconstruct 0x2b8e740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x251c880
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x251c880: push   rbx
    0x251c881: mov    rbx,rdi
    0x251c884: lea    rdi,[rbx+0x10]
    0x251c888: xorps  xmm0,xmm0
    0x251c88b: movaps XMMWORD PTR [rbx],xmm0
    0x251c88e: call   1f23d30 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)> const&)@plt>
    0x251c893: mov    DWORD PTR [rbx+0x40],0x1
    0x251c89a: pop    rbx
    0x251c89b: ret
    */
    throw "TODO: reconstruct 0x251c880";
}
// XP2 pending 0x2687880
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x2687880: add    rdi,0x10
    0x2687884: jmp    1edb730 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x2687880";
}
// XP2 pending 0x251c8a0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x251c8a0: add    DWORD PTR [rdi+0x40],0x1
    0x251c8a4: ret
    */
    throw "TODO: reconstruct 0x251c8a0";
}
// XP2 pending 0x2687810
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x2687810: push   rbx
    0x2687811: mov    rbx,rdi
    0x2687814: add    DWORD PTR [rbx+0x40],0xffffffff
    0x2687818: je     268781c
    0x268781a: pop    rbx
    0x268781b: ret
    0x268781c: mov    rdi,rbx
    0x268781f: call   1ee1ab0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x2687824: mov    rdi,rbx
    0x2687827: call   1ebc130 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x268782c: mov    rdi,rbx
    0x268782f: pop    rbx
    0x2687830: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2687810";
}
// XP2 pending 0x2687840
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x2687840: push   rbx
    0x2687841: mov    rbx,rdi
    0x2687844: lea    rdi,[rbx+0x10]
    0x2687848: xor    esi,esi
    0x268784a: call   1e03960 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::operator=(decltype(nullptr))@plt>
    0x268784f: mov    rax,QWORD PTR [rbx]
    0x2687852: test   rax,rax
    0x2687855: je     268785f
    0x2687857: mov    rcx,QWORD PTR [rbx+0x8]
    0x268785b: mov    QWORD PTR [rax+0x8],rcx
    0x268785f: mov    rax,QWORD PTR [rbx+0x8]
    0x2687863: test   rax,rax
    0x2687866: je     268786e
    0x2687868: mov    rcx,QWORD PTR [rbx]
    0x268786b: mov    QWORD PTR [rax],rcx
    0x268786e: xorps  xmm0,xmm0
    0x2687871: movaps XMMWORD PTR [rbx],xmm0
    0x2687874: pop    rbx
    0x2687875: ret
    */
    throw "TODO: reconstruct 0x2687840";
}
// XP2 pending 0x251c7e0
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x251c7e0: push   rbp
    0x251c7e1: push   r15
    0x251c7e3: push   r14
    0x251c7e5: push   rbx
    0x251c7e6: push   rax
    0x251c7e7: mov    r15,rsi
    0x251c7ea: mov    rbx,rdi
    0x251c7ed: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x251c7f2: mov    r14d,eax
    0x251c7f5: lea    rdx,[rip+0x8df439]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x251c7fc: mov    edi,0x50
    0x251c801: mov    ecx,0x75
    0x251c806: mov    r8d,0x33
    0x251c80c: xor    r9d,r9d
    0x251c80f: mov    esi,r14d
    0x251c812: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x251c817: mov    rbp,rax
    0x251c81a: mov    rdi,rbp
    0x251c81d: mov    rsi,r15
    0x251c820: call   1f2d110 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)> const&)@plt>
    0x251c825: mov    rax,QWORD PTR [rbx+0x8]
    0x251c829: mov    QWORD PTR [rbp+0x8],rax
    0x251c82d: mov    QWORD PTR [rbp+0x0],rbx
    0x251c831: mov    rax,QWORD PTR [rbx+0x8]
    0x251c835: mov    QWORD PTR [rax],rbp
    0x251c838: mov    QWORD PTR [rbx+0x8],rbp
    0x251c83c: mov    rax,rbp
    0x251c83f: add    rsp,0x8
    0x251c843: pop    rbx
    0x251c844: pop    r14
    0x251c846: pop    r15
    0x251c848: pop    rbp
    0x251c849: ret
    0x251c84a: mov    rbx,rax
    0x251c84d: lea    rdx,[rip+0x8df3e1]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x251c854: mov    ecx,0x75
    0x251c859: mov    r8d,0x33
    0x251c85f: xor    r9d,r9d
    0x251c862: mov    rdi,rbp
    0x251c865: mov    esi,r14d
    0x251c868: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x251c86d: mov    rdi,rbx
    0x251c870: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x251c7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x265ea10
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x265ea10: push   rbp
    0x265ea11: push   r14
    0x265ea13: push   rbx
    0x265ea14: sub    rsp,0x30
    0x265ea18: mov    rbx,rdi
    0x265ea1b: cmp    QWORD PTR [rbx+0x8],0x0
    0x265ea20: jne    265ea87
    0x265ea22: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x265ea27: mov    r14d,eax
    0x265ea2a: lea    rdx,[rip+0x79d204]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x265ea31: mov    edi,0x50
    0x265ea36: mov    ecx,0x94
    0x265ea3b: mov    r8d,0x33
    0x265ea41: xor    r9d,r9d
    0x265ea44: mov    esi,r14d
    0x265ea47: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x265ea4c: mov    rbp,rax
    0x265ea4f: mov    QWORD PTR [rsp+0x20],0x0
    0x265ea58: mov    rsi,rsp
    0x265ea5b: mov    rdi,rbp
    0x265ea5e: call   1e4b510 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)> const&)@plt>
    0x265ea63: mov    QWORD PTR [rbx+0x8],rbp
    0x265ea67: mov    rdi,rsp
    0x265ea6a: call   1f4c240 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>::~function()@plt>
    0x265ea6f: mov    rdi,QWORD PTR [rbx+0x8]
    0x265ea73: call   1edcd40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x265ea78: mov    rax,QWORD PTR [rbx+0x8]
    0x265ea7c: mov    QWORD PTR [rax],rax
    0x265ea7f: mov    rax,QWORD PTR [rbx+0x8]
    0x265ea83: mov    QWORD PTR [rax+0x8],rax
    0x265ea87: add    rsp,0x30
    0x265ea8b: pop    rbx
    0x265ea8c: pop    r14
    0x265ea8e: pop    rbp
    0x265ea8f: ret
    0x265ea90: mov    rbx,rax
    0x265ea93: mov    rdi,rsp
    0x265ea96: call   1f4c240 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>::~function()@plt>
    0x265ea9b: lea    rdx,[rip+0x79d193]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x265eaa2: mov    ecx,0x94
    0x265eaa7: mov    r8d,0x33
    0x265eaad: xor    r9d,r9d
    0x265eab0: mov    rdi,rbp
    0x265eab3: mov    esi,r14d
    0x265eab6: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x265eabb: mov    rdi,rbx
    0x265eabe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x265ea10";
}
// XP2 pending 0x2676920
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x2676920: push   r14
    0x2676922: push   rbx
    0x2676923: push   rax
    0x2676924: mov    r14,rsi
    0x2676927: mov    rbx,rdi
    0x267692a: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x267692f: mov    rax,QWORD PTR [rip+0x14a3232]        # 3b19b68 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6cb90>
    0x2676936: add    rax,0x10
    0x267693a: mov    QWORD PTR [rbx],rax
    0x267693d: mov    QWORD PTR [rbx+0x8],0x0
    0x2676945: mov    DWORD PTR [rbx+0x10],0x0
    0x267694c: cmp    QWORD PTR [r14+0x20],0x0
    0x2676951: je     267696b
    0x2676953: mov    rdi,rbx
    0x2676956: call   1ed16f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x267695b: mov    rdi,QWORD PTR [rbx+0x8]
    0x267695f: add    rdi,0x10
    0x2676963: mov    rsi,r14
    0x2676966: call   1f1ea30 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>::operator=(std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)> const&)@plt>
    0x267696b: add    rsp,0x8
    0x267696f: pop    rbx
    0x2676970: pop    r14
    0x2676972: ret
    */
    throw "TODO: reconstruct 0x2676920";
}
// XP2 pending 0x266e4d0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x266e4d0: push   rbx
    0x266e4d1: mov    rbx,rdi
    0x266e4d4: mov    rax,QWORD PTR [rip+0x14ab68d]        # 3b19b68 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6cb90>
    0x266e4db: add    rax,0x10
    0x266e4df: mov    QWORD PTR [rbx],rax
    0x266e4e2: cmp    QWORD PTR [rbx+0x8],0x0
    0x266e4e7: jne    266e4f8
    0x266e4e9: jmp    266e512
    0x266e4eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x266e4f0: mov    rdi,rax
    0x266e4f3: call   1eb7860 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266e4f8: mov    rdi,QWORD PTR [rbx+0x8]
    0x266e4fc: mov    rax,QWORD PTR [rdi]
    0x266e4ff: cmp    rax,rdi
    0x266e502: jne    266e4f0
    0x266e504: call   1f71d10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266e509: mov    rdi,QWORD PTR [rbx+0x8]
    0x266e50d: call   1f71d10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266e512: pop    rbx
    0x266e513: ret
    0x266e514: mov    rdi,rax
    0x266e517: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266e4d0";
}
// XP2 pending 0x265a950
GameCore::Message::Handle GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb) {
    /* XP2 assembly
    0x265a950: push   r15
    0x265a952: push   r14
    0x265a954: push   rbx
    0x265a955: mov    r14,rdx
    0x265a958: mov    rbx,rsi
    0x265a95b: mov    r15,rdi
    0x265a95e: add    DWORD PTR [rbx+0x10],0x1
    0x265a962: mov    rdi,rbx
    0x265a965: call   1ed16f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x265a96a: mov    rdi,QWORD PTR [rbx+0x8]
    0x265a96e: mov    rsi,r14
    0x265a971: call   1e5c2c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)> const&)@plt>
    0x265a976: mov    rdi,r15
    0x265a979: mov    rsi,rax
    0x265a97c: mov    rdx,rbx
    0x265a97f: call   1f251a0 <GameCore::Message::Handle::Handle(unsigned long, GameCore::Message::ISignal*)@plt>
    0x265a984: mov    rax,r15
    0x265a987: pop    rbx
    0x265a988: pop    r14
    0x265a98a: pop    r15
    0x265a98c: ret
    */
    throw "TODO: reconstruct 0x265a950";
}
// XP2 pending 0x2676980
bool GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x2676980: push   r14
    0x2676982: push   rbx
    0x2676983: push   rax
    0x2676984: mov    r14,rdi
    0x2676987: mov    rdi,rsi
    0x267698a: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x267698f: mov    rbx,rax
    0x2676992: test   rbx,rbx
    0x2676995: je     26769b6
    0x2676997: add    DWORD PTR [r14+0x10],0xffffffff
    0x267699c: mov    rdi,rbx
    0x267699f: add    rdi,0x10
    0x26769a3: xor    esi,esi
    0x26769a5: call   1ec4180 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>::operator=(decltype(nullptr))@plt>
    0x26769aa: mov    rdi,rbx
    0x26769ad: call   1f71d10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x26769b2: mov    al,0x1
    0x26769b4: jmp    26769b8
    0x26769b6: xor    eax,eax
    0x26769b8: add    rsp,0x8
    0x26769bc: pop    rbx
    0x26769bd: pop    r14
    0x26769bf: ret
    */
    throw "TODO: reconstruct 0x2676980";
}
// XP2 pending 0x2bf54f0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::PlayerTypes args, GameCore::UnitTypes args) {
    /* XP2 assembly
    0x2bf54f0: push   rbp
    0x2bf54f1: push   r15
    0x2bf54f3: push   r14
    0x2bf54f5: push   r13
    0x2bf54f7: push   r12
    0x2bf54f9: push   rbx
    0x2bf54fa: push   rax
    0x2bf54fb: mov    r14d,edx
    0x2bf54fe: mov    r15d,esi
    0x2bf5501: mov    r13,rdi
    0x2bf5504: mov    rbp,QWORD PTR [r13+0x8]
    0x2bf5508: test   rbp,rbp
    0x2bf550b: je     2bf556a
    0x2bf550d: mov    rdi,rbp
    0x2bf5510: call   1edcd40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2bf5515: mov    r12,rsp
    0x2bf5518: nop    DWORD PTR [rax+rax*1+0x0]
    0x2bf5520: cmp    QWORD PTR [rbp+0x30],0x0
    0x2bf5525: je     2bf5540
    0x2bf5527: lea    rdx,[rbp+0x10]
    0x2bf552b: mov    rdi,r13
    0x2bf552e: mov    rsi,r12
    0x2bf5531: mov    ecx,r15d
    0x2bf5534: mov    r8d,r14d
    0x2bf5537: call   1ebd2e0 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::UnitTypes)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)> const&, GameCore::PlayerTypes, GameCore::UnitTypes)@plt>
    0x2bf553c: test   al,al
    0x2bf553e: je     2bf555f
    0x2bf5540: mov    rbx,QWORD PTR [rbp+0x0]
    0x2bf5544: mov    rdi,rbx
    0x2bf5547: call   1edcd40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2bf554c: mov    rdi,rbp
    0x2bf554f: call   1f71d10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2bf5554: mov    rbp,rbx
    0x2bf5557: cmp    rbx,QWORD PTR [r13+0x8]
    0x2bf555b: jne    2bf5520
    0x2bf555d: jmp    2bf5562
    0x2bf555f: mov    rbx,rbp
    0x2bf5562: mov    rdi,rbx
    0x2bf5565: call   1f71d10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2bf556a: mov    rdi,rsp
    0x2bf556d: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x2bf5572: add    rsp,0x8
    0x2bf5576: pop    rbx
    0x2bf5577: pop    r12
    0x2bf5579: pop    r13
    0x2bf557b: pop    r14
    0x2bf557d: pop    r15
    0x2bf557f: pop    rbp
    0x2bf5580: ret
    */
    throw "TODO: reconstruct 0x2bf54f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x265eb70
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x265eb70: push   rbx
    0x265eb71: mov    rbx,rdi
    0x265eb74: lea    rdi,[rbx+0x10]
    0x265eb78: xorps  xmm0,xmm0
    0x265eb7b: movaps XMMWORD PTR [rbx],xmm0
    0x265eb7e: call   1ea4d90 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)> const&)@plt>
    0x265eb83: mov    DWORD PTR [rbx+0x40],0x1
    0x265eb8a: pop    rbx
    0x265eb8b: ret
    */
    throw "TODO: reconstruct 0x265eb70";
}
// XP2 pending 0x2676c20
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x2676c20: add    rdi,0x10
    0x2676c24: jmp    1f4c240 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x2676c20";
}
// XP2 pending 0x265eb90
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x265eb90: add    DWORD PTR [rdi+0x40],0x1
    0x265eb94: ret
    */
    throw "TODO: reconstruct 0x265eb90";
}
// XP2 pending 0x2676bb0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x2676bb0: push   rbx
    0x2676bb1: mov    rbx,rdi
    0x2676bb4: add    DWORD PTR [rbx+0x40],0xffffffff
    0x2676bb8: je     2676bbc
    0x2676bba: pop    rbx
    0x2676bbb: ret
    0x2676bbc: mov    rdi,rbx
    0x2676bbf: call   1eb7860 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x2676bc4: mov    rdi,rbx
    0x2676bc7: call   1ece540 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x2676bcc: mov    rdi,rbx
    0x2676bcf: pop    rbx
    0x2676bd0: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2676bb0";
}
// XP2 pending 0x2676be0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x2676be0: push   rbx
    0x2676be1: mov    rbx,rdi
    0x2676be4: lea    rdi,[rbx+0x10]
    0x2676be8: xor    esi,esi
    0x2676bea: call   1ec4180 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>::operator=(decltype(nullptr))@plt>
    0x2676bef: mov    rax,QWORD PTR [rbx]
    0x2676bf2: test   rax,rax
    0x2676bf5: je     2676bff
    0x2676bf7: mov    rcx,QWORD PTR [rbx+0x8]
    0x2676bfb: mov    QWORD PTR [rax+0x8],rcx
    0x2676bff: mov    rax,QWORD PTR [rbx+0x8]
    0x2676c03: test   rax,rax
    0x2676c06: je     2676c0e
    0x2676c08: mov    rcx,QWORD PTR [rbx]
    0x2676c0b: mov    QWORD PTR [rax],rcx
    0x2676c0e: xorps  xmm0,xmm0
    0x2676c11: movaps XMMWORD PTR [rbx],xmm0
    0x2676c14: pop    rbx
    0x2676c15: ret
    */
    throw "TODO: reconstruct 0x2676be0";
}
// XP2 pending 0x265ead0
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x265ead0: push   rbp
    0x265ead1: push   r15
    0x265ead3: push   r14
    0x265ead5: push   rbx
    0x265ead6: push   rax
    0x265ead7: mov    r15,rsi
    0x265eada: mov    rbx,rdi
    0x265eadd: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x265eae2: mov    r14d,eax
    0x265eae5: lea    rdx,[rip+0x79d149]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x265eaec: mov    edi,0x50
    0x265eaf1: mov    ecx,0x75
    0x265eaf6: mov    r8d,0x33
    0x265eafc: xor    r9d,r9d
    0x265eaff: mov    esi,r14d
    0x265eb02: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x265eb07: mov    rbp,rax
    0x265eb0a: mov    rdi,rbp
    0x265eb0d: mov    rsi,r15
    0x265eb10: call   1e4b510 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)> const&)@plt>
    0x265eb15: mov    rax,QWORD PTR [rbx+0x8]
    0x265eb19: mov    QWORD PTR [rbp+0x8],rax
    0x265eb1d: mov    QWORD PTR [rbp+0x0],rbx
    0x265eb21: mov    rax,QWORD PTR [rbx+0x8]
    0x265eb25: mov    QWORD PTR [rax],rbp
    0x265eb28: mov    QWORD PTR [rbx+0x8],rbp
    0x265eb2c: mov    rax,rbp
    0x265eb2f: add    rsp,0x8
    0x265eb33: pop    rbx
    0x265eb34: pop    r14
    0x265eb36: pop    r15
    0x265eb38: pop    rbp
    0x265eb39: ret
    0x265eb3a: mov    rbx,rax
    0x265eb3d: lea    rdx,[rip+0x79d0f1]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x265eb44: mov    ecx,0x75
    0x265eb49: mov    r8d,0x33
    0x265eb4f: xor    r9d,r9d
    0x265eb52: mov    rdi,rbp
    0x265eb55: mov    esi,r14d
    0x265eb58: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x265eb5d: mov    rdi,rbx
    0x265eb60: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x265ead0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x267eae0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x267eae0: push   rbp
    0x267eae1: push   r14
    0x267eae3: push   rbx
    0x267eae4: sub    rsp,0x30
    0x267eae8: mov    rbx,rdi
    0x267eaeb: cmp    QWORD PTR [rbx+0x8],0x0
    0x267eaf0: jne    267eb57
    0x267eaf2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x267eaf7: mov    r14d,eax
    0x267eafa: lea    rdx,[rip+0x77d134]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x267eb01: mov    edi,0x50
    0x267eb06: mov    ecx,0x94
    0x267eb0b: mov    r8d,0x33
    0x267eb11: xor    r9d,r9d
    0x267eb14: mov    esi,r14d
    0x267eb17: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x267eb1c: mov    rbp,rax
    0x267eb1f: mov    QWORD PTR [rsp+0x20],0x0
    0x267eb28: mov    rsi,rsp
    0x267eb2b: mov    rdi,rbp
    0x267eb2e: call   1e31c20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)> const&)@plt>
    0x267eb33: mov    QWORD PTR [rbx+0x8],rbp
    0x267eb37: mov    rdi,rsp
    0x267eb3a: call   1f257e0 <std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>::~function()@plt>
    0x267eb3f: mov    rdi,QWORD PTR [rbx+0x8]
    0x267eb43: call   1e69e40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x267eb48: mov    rax,QWORD PTR [rbx+0x8]
    0x267eb4c: mov    QWORD PTR [rax],rax
    0x267eb4f: mov    rax,QWORD PTR [rbx+0x8]
    0x267eb53: mov    QWORD PTR [rax+0x8],rax
    0x267eb57: add    rsp,0x30
    0x267eb5b: pop    rbx
    0x267eb5c: pop    r14
    0x267eb5e: pop    rbp
    0x267eb5f: ret
    0x267eb60: mov    rbx,rax
    0x267eb63: mov    rdi,rsp
    0x267eb66: call   1f257e0 <std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>::~function()@plt>
    0x267eb6b: lea    rdx,[rip+0x77d0c3]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x267eb72: mov    ecx,0x94
    0x267eb77: mov    r8d,0x33
    0x267eb7d: xor    r9d,r9d
    0x267eb80: mov    rdi,rbp
    0x267eb83: mov    esi,r14d
    0x267eb86: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x267eb8b: mov    rdi,rbx
    0x267eb8e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x267eae0";
}
// XP2 pending 0x267ea30
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x267ea30: push   r14
    0x267ea32: push   rbx
    0x267ea33: push   rax
    0x267ea34: mov    r14,rsi
    0x267ea37: mov    rbx,rdi
    0x267ea3a: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x267ea3f: mov    rax,QWORD PTR [rip+0x14a04e2]        # 3b1ef28 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x70650>
    0x267ea46: add    rax,0x10
    0x267ea4a: mov    QWORD PTR [rbx],rax
    0x267ea4d: mov    QWORD PTR [rbx+0x8],0x0
    0x267ea55: mov    DWORD PTR [rbx+0x10],0x0
    0x267ea5c: cmp    QWORD PTR [r14+0x20],0x0
    0x267ea61: je     267ea7b
    0x267ea63: mov    rdi,rbx
    0x267ea66: call   1fb24d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x267ea6b: mov    rdi,QWORD PTR [rbx+0x8]
    0x267ea6f: add    rdi,0x10
    0x267ea73: mov    rsi,r14
    0x267ea76: call   1f5f270 <std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>::operator=(std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)> const&)@plt>
    0x267ea7b: add    rsp,0x8
    0x267ea7f: pop    rbx
    0x267ea80: pop    r14
    0x267ea82: ret
    */
    throw "TODO: reconstruct 0x267ea30";
}
// XP2 pending 0x266d8a0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x266d8a0: push   rbx
    0x266d8a1: mov    rbx,rdi
    0x266d8a4: mov    rax,QWORD PTR [rip+0x14b167d]        # 3b1ef28 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x70650>
    0x266d8ab: add    rax,0x10
    0x266d8af: mov    QWORD PTR [rbx],rax
    0x266d8b2: cmp    QWORD PTR [rbx+0x8],0x0
    0x266d8b7: jne    266d8c8
    0x266d8b9: jmp    266d8e2
    0x266d8bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x266d8c0: mov    rdi,rax
    0x266d8c3: call   1edca80 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266d8c8: mov    rdi,QWORD PTR [rbx+0x8]
    0x266d8cc: mov    rax,QWORD PTR [rdi]
    0x266d8cf: cmp    rax,rdi
    0x266d8d2: jne    266d8c0
    0x266d8d4: call   1f55a00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266d8d9: mov    rdi,QWORD PTR [rbx+0x8]
    0x266d8dd: call   1f55a00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266d8e2: pop    rbx
    0x266d8e3: ret
    0x266d8e4: mov    rdi,rax
    0x266d8e7: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266d8a0";
}
// XP2 pending 0x2906b60
GameCore::Message::Handle GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb) {
    /* XP2 assembly
    0x2906b60: push   r15
    0x2906b62: push   r14
    0x2906b64: push   rbx
    0x2906b65: mov    r14,rdx
    0x2906b68: mov    rbx,rsi
    0x2906b6b: mov    r15,rdi
    0x2906b6e: add    DWORD PTR [rbx+0x10],0x1
    0x2906b72: mov    rdi,rbx
    0x2906b75: call   1fb24d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x2906b7a: mov    rdi,QWORD PTR [rbx+0x8]
    0x2906b7e: mov    rsi,r14
    0x2906b81: call   1dfe640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)> const&)@plt>
    0x2906b86: mov    rdi,r15
    0x2906b89: mov    rsi,rax
    0x2906b8c: mov    rdx,rbx
    0x2906b8f: call   1f251a0 <GameCore::Message::Handle::Handle(unsigned long, GameCore::Message::ISignal*)@plt>
    0x2906b94: mov    rax,r15
    0x2906b97: pop    rbx
    0x2906b98: pop    r14
    0x2906b9a: pop    r15
    0x2906b9c: ret
    */
    throw "TODO: reconstruct 0x2906b60";
}
// XP2 pending 0x267ea90
bool GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x267ea90: push   r14
    0x267ea92: push   rbx
    0x267ea93: push   rax
    0x267ea94: mov    r14,rdi
    0x267ea97: mov    rdi,rsi
    0x267ea9a: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x267ea9f: mov    rbx,rax
    0x267eaa2: test   rbx,rbx
    0x267eaa5: je     267eac6
    0x267eaa7: add    DWORD PTR [r14+0x10],0xffffffff
    0x267eaac: mov    rdi,rbx
    0x267eaaf: add    rdi,0x10
    0x267eab3: xor    esi,esi
    0x267eab5: call   1ec7260 <std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>::operator=(decltype(nullptr))@plt>
    0x267eaba: mov    rdi,rbx
    0x267eabd: call   1f55a00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x267eac2: mov    al,0x1
    0x267eac4: jmp    267eac8
    0x267eac6: xor    eax,eax
    0x267eac8: add    rsp,0x8
    0x267eacc: pop    rbx
    0x267eacd: pop    r14
    0x267eacf: ret
    */
    throw "TODO: reconstruct 0x267ea90";
}
// XP2 pending 0x2a34db0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::TeamTypes args, GameCore::VictoryTypes args) {
    /* XP2 assembly
    0x2a34db0: push   rbp
    0x2a34db1: push   r15
    0x2a34db3: push   r14
    0x2a34db5: push   r13
    0x2a34db7: push   r12
    0x2a34db9: push   rbx
    0x2a34dba: push   rax
    0x2a34dbb: mov    r14d,edx
    0x2a34dbe: mov    r15d,esi
    0x2a34dc1: mov    r13,rdi
    0x2a34dc4: mov    rbp,QWORD PTR [r13+0x8]
    0x2a34dc8: test   rbp,rbp
    0x2a34dcb: je     2a34e2a
    0x2a34dcd: mov    rdi,rbp
    0x2a34dd0: call   1e69e40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2a34dd5: mov    r12,rsp
    0x2a34dd8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2a34de0: cmp    QWORD PTR [rbp+0x30],0x0
    0x2a34de5: je     2a34e00
    0x2a34de7: lea    rdx,[rbp+0x10]
    0x2a34deb: mov    rdi,r13
    0x2a34dee: mov    rsi,r12
    0x2a34df1: mov    ecx,r15d
    0x2a34df4: mov    r8d,r14d
    0x2a34df7: call   1f45b20 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::TeamTypes, GameCore::VictoryTypes)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)> const&, GameCore::TeamTypes, GameCore::VictoryTypes)@plt>
    0x2a34dfc: test   al,al
    0x2a34dfe: je     2a34e1f
    0x2a34e00: mov    rbx,QWORD PTR [rbp+0x0]
    0x2a34e04: mov    rdi,rbx
    0x2a34e07: call   1e69e40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2a34e0c: mov    rdi,rbp
    0x2a34e0f: call   1f55a00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2a34e14: mov    rbp,rbx
    0x2a34e17: cmp    rbx,QWORD PTR [r13+0x8]
    0x2a34e1b: jne    2a34de0
    0x2a34e1d: jmp    2a34e22
    0x2a34e1f: mov    rbx,rbp
    0x2a34e22: mov    rdi,rbx
    0x2a34e25: call   1f55a00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2a34e2a: mov    rdi,rsp
    0x2a34e2d: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x2a34e32: add    rsp,0x8
    0x2a34e36: pop    rbx
    0x2a34e37: pop    r12
    0x2a34e39: pop    r13
    0x2a34e3b: pop    r14
    0x2a34e3d: pop    r15
    0x2a34e3f: pop    rbp
    0x2a34e40: ret
    */
    throw "TODO: reconstruct 0x2a34db0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x267ebe0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x267ebe0: push   rbx
    0x267ebe1: mov    rbx,rdi
    0x267ebe4: lea    rdi,[rbx+0x10]
    0x267ebe8: xorps  xmm0,xmm0
    0x267ebeb: movaps XMMWORD PTR [rbx],xmm0
    0x267ebee: call   1ee8450 <std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>::function(std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)> const&)@plt>
    0x267ebf3: mov    DWORD PTR [rbx+0x40],0x1
    0x267ebfa: pop    rbx
    0x267ebfb: ret
    */
    throw "TODO: reconstruct 0x267ebe0";
}
// XP2 pending 0x267ee30
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x267ee30: add    rdi,0x10
    0x267ee34: jmp    1f257e0 <std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x267ee30";
}
// XP2 pending 0x267ec00
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x267ec00: add    DWORD PTR [rdi+0x40],0x1
    0x267ec04: ret
    */
    throw "TODO: reconstruct 0x267ec00";
}
// XP2 pending 0x267edc0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x267edc0: push   rbx
    0x267edc1: mov    rbx,rdi
    0x267edc4: add    DWORD PTR [rbx+0x40],0xffffffff
    0x267edc8: je     267edcc
    0x267edca: pop    rbx
    0x267edcb: ret
    0x267edcc: mov    rdi,rbx
    0x267edcf: call   1edca80 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x267edd4: mov    rdi,rbx
    0x267edd7: call   1fb6130 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x267eddc: mov    rdi,rbx
    0x267eddf: pop    rbx
    0x267ede0: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x267edc0";
}
// XP2 pending 0x267edf0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x267edf0: push   rbx
    0x267edf1: mov    rbx,rdi
    0x267edf4: lea    rdi,[rbx+0x10]
    0x267edf8: xor    esi,esi
    0x267edfa: call   1ec7260 <std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>::operator=(decltype(nullptr))@plt>
    0x267edff: mov    rax,QWORD PTR [rbx]
    0x267ee02: test   rax,rax
    0x267ee05: je     267ee0f
    0x267ee07: mov    rcx,QWORD PTR [rbx+0x8]
    0x267ee0b: mov    QWORD PTR [rax+0x8],rcx
    0x267ee0f: mov    rax,QWORD PTR [rbx+0x8]
    0x267ee13: test   rax,rax
    0x267ee16: je     267ee1e
    0x267ee18: mov    rcx,QWORD PTR [rbx]
    0x267ee1b: mov    QWORD PTR [rax],rcx
    0x267ee1e: xorps  xmm0,xmm0
    0x267ee21: movaps XMMWORD PTR [rbx],xmm0
    0x267ee24: pop    rbx
    0x267ee25: ret
    */
    throw "TODO: reconstruct 0x267edf0";
}
// XP2 pending 0x2908e90
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x2908e90: push   rbp
    0x2908e91: push   r15
    0x2908e93: push   r14
    0x2908e95: push   rbx
    0x2908e96: push   rax
    0x2908e97: mov    r15,rsi
    0x2908e9a: mov    rbx,rdi
    0x2908e9d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2908ea2: mov    r14d,eax
    0x2908ea5: lea    rdx,[rip+0x4f2d89]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2908eac: mov    edi,0x50
    0x2908eb1: mov    ecx,0x75
    0x2908eb6: mov    r8d,0x33
    0x2908ebc: xor    r9d,r9d
    0x2908ebf: mov    esi,r14d
    0x2908ec2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2908ec7: mov    rbp,rax
    0x2908eca: mov    rdi,rbp
    0x2908ecd: mov    rsi,r15
    0x2908ed0: call   1e31c20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)> const&)@plt>
    0x2908ed5: mov    rax,QWORD PTR [rbx+0x8]
    0x2908ed9: mov    QWORD PTR [rbp+0x8],rax
    0x2908edd: mov    QWORD PTR [rbp+0x0],rbx
    0x2908ee1: mov    rax,QWORD PTR [rbx+0x8]
    0x2908ee5: mov    QWORD PTR [rax],rbp
    0x2908ee8: mov    QWORD PTR [rbx+0x8],rbp
    0x2908eec: mov    rax,rbp
    0x2908eef: add    rsp,0x8
    0x2908ef3: pop    rbx
    0x2908ef4: pop    r14
    0x2908ef6: pop    r15
    0x2908ef8: pop    rbp
    0x2908ef9: ret
    0x2908efa: mov    rbx,rax
    0x2908efd: lea    rdx,[rip+0x4f2d31]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2908f04: mov    ecx,0x75
    0x2908f09: mov    r8d,0x33
    0x2908f0f: xor    r9d,r9d
    0x2908f12: mov    rdi,rbp
    0x2908f15: mov    esi,r14d
    0x2908f18: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2908f1d: mov    rdi,rbx
    0x2908f20: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2908e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x21911d0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x21911d0: push   rbp
    0x21911d1: push   r14
    0x21911d3: push   rbx
    0x21911d4: sub    rsp,0x30
    0x21911d8: mov    rbx,rdi
    0x21911db: cmp    QWORD PTR [rbx+0x8],0x0
    0x21911e0: jne    2191247
    0x21911e2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x21911e7: mov    r14d,eax
    0x21911ea: lea    rdx,[rip+0xc6aa44]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x21911f1: mov    edi,0x50
    0x21911f6: mov    ecx,0x94
    0x21911fb: mov    r8d,0x33
    0x2191201: xor    r9d,r9d
    0x2191204: mov    esi,r14d
    0x2191207: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x219120c: mov    rbp,rax
    0x219120f: mov    QWORD PTR [rsp+0x20],0x0
    0x2191218: mov    rsi,rsp
    0x219121b: mov    rdi,rbp
    0x219121e: call   1e749f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::TechTypes)> const&)@plt>
    0x2191223: mov    QWORD PTR [rbx+0x8],rbp
    0x2191227: mov    rdi,rsp
    0x219122a: call   1f26680 <std::__1::function<void (GameCore::TechTypes)>::~function()@plt>
    0x219122f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2191233: call   1ec3040 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2191238: mov    rax,QWORD PTR [rbx+0x8]
    0x219123c: mov    QWORD PTR [rax],rax
    0x219123f: mov    rax,QWORD PTR [rbx+0x8]
    0x2191243: mov    QWORD PTR [rax+0x8],rax
    0x2191247: add    rsp,0x30
    0x219124b: pop    rbx
    0x219124c: pop    r14
    0x219124e: pop    rbp
    0x219124f: ret
    0x2191250: mov    rbx,rax
    0x2191253: mov    rdi,rsp
    0x2191256: call   1f26680 <std::__1::function<void (GameCore::TechTypes)>::~function()@plt>
    0x219125b: lea    rdx,[rip+0xc6a9d3]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2191262: mov    ecx,0x94
    0x2191267: mov    r8d,0x33
    0x219126d: xor    r9d,r9d
    0x2191270: mov    rdi,rbp
    0x2191273: mov    esi,r14d
    0x2191276: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x219127b: mov    rdi,rbx
    0x219127e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21911d0";
}
// XP2 pending 0x2b3abb0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x2b3abb0: push   r14
    0x2b3abb2: push   rbx
    0x2b3abb3: push   rax
    0x2b3abb4: mov    r14,rsi
    0x2b3abb7: mov    rbx,rdi
    0x2b3abba: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x2b3abbf: mov    rax,QWORD PTR [rip+0xfd228a]        # 3b0ce50 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x2fff8>
    0x2b3abc6: add    rax,0x10
    0x2b3abca: mov    QWORD PTR [rbx],rax
    0x2b3abcd: mov    QWORD PTR [rbx+0x8],0x0
    0x2b3abd5: mov    DWORD PTR [rbx+0x10],0x0
    0x2b3abdc: cmp    QWORD PTR [r14+0x20],0x0
    0x2b3abe1: je     2b3abfb
    0x2b3abe3: mov    rdi,rbx
    0x2b3abe6: call   1f45eb0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x2b3abeb: mov    rdi,QWORD PTR [rbx+0x8]
    0x2b3abef: add    rdi,0x10
    0x2b3abf3: mov    rsi,r14
    0x2b3abf6: call   1f10b70 <std::__1::function<void (GameCore::TechTypes)>::operator=(std::__1::function<void (GameCore::TechTypes)> const&)@plt>
    0x2b3abfb: add    rsp,0x8
    0x2b3abff: pop    rbx
    0x2b3ac00: pop    r14
    0x2b3ac02: ret
    */
    throw "TODO: reconstruct 0x2b3abb0";
}
// XP2 pending 0x2b3a940
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x2b3a940: push   rbx
    0x2b3a941: mov    rbx,rdi
    0x2b3a944: mov    rax,QWORD PTR [rip+0xfd2505]        # 3b0ce50 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x2fff8>
    0x2b3a94b: add    rax,0x10
    0x2b3a94f: mov    QWORD PTR [rbx],rax
    0x2b3a952: cmp    QWORD PTR [rbx+0x8],0x0
    0x2b3a957: jne    2b3a968
    0x2b3a959: jmp    2b3a982
    0x2b3a95b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2b3a960: mov    rdi,rax
    0x2b3a963: call   1e11010 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x2b3a968: mov    rdi,QWORD PTR [rbx+0x8]
    0x2b3a96c: mov    rax,QWORD PTR [rdi]
    0x2b3a96f: cmp    rax,rdi
    0x2b3a972: jne    2b3a960
    0x2b3a974: call   1e1f690 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2b3a979: mov    rdi,QWORD PTR [rbx+0x8]
    0x2b3a97d: call   1e1f690 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2b3a982: pop    rbx
    0x2b3a983: ret
    0x2b3a984: mov    rdi,rax
    0x2b3a987: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2b3a940";
}
// XP2 pending 0x218a120
GameCore::Message::Handle GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb) {
    /* XP2 assembly
    0x218a120: push   r15
    0x218a122: push   r14
    0x218a124: push   rbx
    0x218a125: mov    r14,rdx
    0x218a128: mov    rbx,rsi
    0x218a12b: mov    r15,rdi
    0x218a12e: add    DWORD PTR [rbx+0x10],0x1
    0x218a132: mov    rdi,rbx
    0x218a135: call   1f45eb0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x218a13a: mov    rdi,QWORD PTR [rbx+0x8]
    0x218a13e: mov    rsi,r14
    0x218a141: call   1f05520 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(std::__1::function<void (GameCore::TechTypes)> const&)@plt>
    0x218a146: mov    rdi,r15
    0x218a149: mov    rsi,rax
    0x218a14c: mov    rdx,rbx
    0x218a14f: call   1f251a0 <GameCore::Message::Handle::Handle(unsigned long, GameCore::Message::ISignal*)@plt>
    0x218a154: mov    rax,r15
    0x218a157: pop    rbx
    0x218a158: pop    r14
    0x218a15a: pop    r15
    0x218a15c: ret
    */
    throw "TODO: reconstruct 0x218a120";
}
// XP2 pending 0x2189c30
bool GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x2189c30: push   r14
    0x2189c32: push   rbx
    0x2189c33: push   rax
    0x2189c34: mov    r14,rdi
    0x2189c37: mov    rdi,rsi
    0x2189c3a: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x2189c3f: mov    rbx,rax
    0x2189c42: test   rbx,rbx
    0x2189c45: je     2189c66
    0x2189c47: add    DWORD PTR [r14+0x10],0xffffffff
    0x2189c4c: mov    rdi,rbx
    0x2189c4f: add    rdi,0x10
    0x2189c53: xor    esi,esi
    0x2189c55: call   1e01b50 <std::__1::function<void (GameCore::TechTypes)>::operator=(decltype(nullptr))@plt>
    0x2189c5a: mov    rdi,rbx
    0x2189c5d: call   1e1f690 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2189c62: mov    al,0x1
    0x2189c64: jmp    2189c68
    0x2189c66: xor    eax,eax
    0x2189c68: add    rsp,0x8
    0x2189c6c: pop    rbx
    0x2189c6d: pop    r14
    0x2189c6f: ret
    */
    throw "TODO: reconstruct 0x2189c30";
}
// XP2 pending 0x2b8e6b0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::TechTypes args) {
    /* XP2 assembly
    0x2b8e6b0: push   rbp
    0x2b8e6b1: push   r15
    0x2b8e6b3: push   r14
    0x2b8e6b5: push   r12
    0x2b8e6b7: push   rbx
    0x2b8e6b8: sub    rsp,0x10
    0x2b8e6bc: mov    r14d,esi
    0x2b8e6bf: mov    r12,rdi
    0x2b8e6c2: mov    rbp,QWORD PTR [r12+0x8]
    0x2b8e6c7: test   rbp,rbp
    0x2b8e6ca: je     2b8e728
    0x2b8e6cc: mov    rdi,rbp
    0x2b8e6cf: call   1ec3040 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2b8e6d4: lea    r15,[rsp+0x8]
    0x2b8e6d9: nop    DWORD PTR [rax+0x0]
    0x2b8e6e0: cmp    QWORD PTR [rbp+0x30],0x0
    0x2b8e6e5: je     2b8e6fd
    0x2b8e6e7: lea    rdx,[rbp+0x10]
    0x2b8e6eb: mov    rdi,r12
    0x2b8e6ee: mov    rsi,r15
    0x2b8e6f1: mov    ecx,r14d
    0x2b8e6f4: call   1ec53b0 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::TechTypes)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::TechTypes)> const&, GameCore::TechTypes)@plt>
    0x2b8e6f9: test   al,al
    0x2b8e6fb: je     2b8e71d
    0x2b8e6fd: mov    rbx,QWORD PTR [rbp+0x0]
    0x2b8e701: mov    rdi,rbx
    0x2b8e704: call   1ec3040 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2b8e709: mov    rdi,rbp
    0x2b8e70c: call   1e1f690 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2b8e711: mov    rbp,rbx
    0x2b8e714: cmp    rbx,QWORD PTR [r12+0x8]
    0x2b8e719: jne    2b8e6e0
    0x2b8e71b: jmp    2b8e720
    0x2b8e71d: mov    rbx,rbp
    0x2b8e720: mov    rdi,rbx
    0x2b8e723: call   1e1f690 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2b8e728: lea    rdi,[rsp+0x8]
    0x2b8e72d: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x2b8e732: add    rsp,0x10
    0x2b8e736: pop    rbx
    0x2b8e737: pop    r12
    0x2b8e739: pop    r14
    0x2b8e73b: pop    r15
    0x2b8e73d: pop    rbp
    0x2b8e73e: ret
    */
    throw "TODO: reconstruct 0x2b8e6b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x2191330
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x2191330: push   rbx
    0x2191331: mov    rbx,rdi
    0x2191334: lea    rdi,[rbx+0x10]
    0x2191338: xorps  xmm0,xmm0
    0x219133b: movaps XMMWORD PTR [rbx],xmm0
    0x219133e: call   1f93090 <std::__1::function<void (GameCore::TechTypes)>::function(std::__1::function<void (GameCore::TechTypes)> const&)@plt>
    0x2191343: mov    DWORD PTR [rbx+0x40],0x1
    0x219134a: pop    rbx
    0x219134b: ret
    */
    throw "TODO: reconstruct 0x2191330";
}
// XP2 pending 0x2190a90
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x2190a90: add    rdi,0x10
    0x2190a94: jmp    1f26680 <std::__1::function<void (GameCore::TechTypes)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x2190a90";
}
// XP2 pending 0x2191350
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x2191350: add    DWORD PTR [rdi+0x40],0x1
    0x2191354: ret
    */
    throw "TODO: reconstruct 0x2191350";
}
// XP2 pending 0x2190a20
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x2190a20: push   rbx
    0x2190a21: mov    rbx,rdi
    0x2190a24: add    DWORD PTR [rbx+0x40],0xffffffff
    0x2190a28: je     2190a2c
    0x2190a2a: pop    rbx
    0x2190a2b: ret
    0x2190a2c: mov    rdi,rbx
    0x2190a2f: call   1e11010 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x2190a34: mov    rdi,rbx
    0x2190a37: call   1ea54b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x2190a3c: mov    rdi,rbx
    0x2190a3f: pop    rbx
    0x2190a40: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2190a20";
}
// XP2 pending 0x2190a50
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x2190a50: push   rbx
    0x2190a51: mov    rbx,rdi
    0x2190a54: lea    rdi,[rbx+0x10]
    0x2190a58: xor    esi,esi
    0x2190a5a: call   1e01b50 <std::__1::function<void (GameCore::TechTypes)>::operator=(decltype(nullptr))@plt>
    0x2190a5f: mov    rax,QWORD PTR [rbx]
    0x2190a62: test   rax,rax
    0x2190a65: je     2190a6f
    0x2190a67: mov    rcx,QWORD PTR [rbx+0x8]
    0x2190a6b: mov    QWORD PTR [rax+0x8],rcx
    0x2190a6f: mov    rax,QWORD PTR [rbx+0x8]
    0x2190a73: test   rax,rax
    0x2190a76: je     2190a7e
    0x2190a78: mov    rcx,QWORD PTR [rbx]
    0x2190a7b: mov    QWORD PTR [rax],rcx
    0x2190a7e: xorps  xmm0,xmm0
    0x2190a81: movaps XMMWORD PTR [rbx],xmm0
    0x2190a84: pop    rbx
    0x2190a85: ret
    */
    throw "TODO: reconstruct 0x2190a50";
}
// XP2 pending 0x2191290
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x2191290: push   rbp
    0x2191291: push   r15
    0x2191293: push   r14
    0x2191295: push   rbx
    0x2191296: push   rax
    0x2191297: mov    r15,rsi
    0x219129a: mov    rbx,rdi
    0x219129d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x21912a2: mov    r14d,eax
    0x21912a5: lea    rdx,[rip+0xc6a989]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x21912ac: mov    edi,0x50
    0x21912b1: mov    ecx,0x75
    0x21912b6: mov    r8d,0x33
    0x21912bc: xor    r9d,r9d
    0x21912bf: mov    esi,r14d
    0x21912c2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x21912c7: mov    rbp,rax
    0x21912ca: mov    rdi,rbp
    0x21912cd: mov    rsi,r15
    0x21912d0: call   1e749f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::TechTypes)> const&)@plt>
    0x21912d5: mov    rax,QWORD PTR [rbx+0x8]
    0x21912d9: mov    QWORD PTR [rbp+0x8],rax
    0x21912dd: mov    QWORD PTR [rbp+0x0],rbx
    0x21912e1: mov    rax,QWORD PTR [rbx+0x8]
    0x21912e5: mov    QWORD PTR [rax],rbp
    0x21912e8: mov    QWORD PTR [rbx+0x8],rbp
    0x21912ec: mov    rax,rbp
    0x21912ef: add    rsp,0x8
    0x21912f3: pop    rbx
    0x21912f4: pop    r14
    0x21912f6: pop    r15
    0x21912f8: pop    rbp
    0x21912f9: ret
    0x21912fa: mov    rbx,rax
    0x21912fd: lea    rdx,[rip+0xc6a931]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2191304: mov    ecx,0x75
    0x2191309: mov    r8d,0x33
    0x219130f: xor    r9d,r9d
    0x2191312: mov    rdi,rbp
    0x2191315: mov    esi,r14d
    0x2191318: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x219131d: mov    rdi,rbx
    0x2191320: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2191290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x25b4630
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x25b4630: push   rbp
    0x25b4631: push   r14
    0x25b4633: push   rbx
    0x25b4634: sub    rsp,0x30
    0x25b4638: mov    rbx,rdi
    0x25b463b: cmp    QWORD PTR [rbx+0x8],0x0
    0x25b4640: jne    25b46a7
    0x25b4642: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x25b4647: mov    r14d,eax
    0x25b464a: lea    rdx,[rip+0x8475e4]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x25b4651: mov    edi,0x50
    0x25b4656: mov    ecx,0x94
    0x25b465b: mov    r8d,0x33
    0x25b4661: xor    r9d,r9d
    0x25b4664: mov    esi,r14d
    0x25b4667: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x25b466c: mov    rbp,rax
    0x25b466f: mov    QWORD PTR [rsp+0x20],0x0
    0x25b4678: mov    rsi,rsp
    0x25b467b: mov    rdi,rbp
    0x25b467e: call   1fa4310 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)> const&)@plt>
    0x25b4683: mov    QWORD PTR [rbx+0x8],rbp
    0x25b4687: mov    rdi,rsp
    0x25b468a: call   1e00140 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::~function()@plt>
    0x25b468f: mov    rdi,QWORD PTR [rbx+0x8]
    0x25b4693: call   1e98980 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x25b4698: mov    rax,QWORD PTR [rbx+0x8]
    0x25b469c: mov    QWORD PTR [rax],rax
    0x25b469f: mov    rax,QWORD PTR [rbx+0x8]
    0x25b46a3: mov    QWORD PTR [rax+0x8],rax
    0x25b46a7: add    rsp,0x30
    0x25b46ab: pop    rbx
    0x25b46ac: pop    r14
    0x25b46ae: pop    rbp
    0x25b46af: ret
    0x25b46b0: mov    rbx,rax
    0x25b46b3: mov    rdi,rsp
    0x25b46b6: call   1e00140 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::~function()@plt>
    0x25b46bb: lea    rdx,[rip+0x847573]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x25b46c2: mov    ecx,0x94
    0x25b46c7: mov    r8d,0x33
    0x25b46cd: xor    r9d,r9d
    0x25b46d0: mov    rdi,rbp
    0x25b46d3: mov    esi,r14d
    0x25b46d6: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x25b46db: mov    rdi,rbx
    0x25b46de: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25b4630";
}
// XP2 pending 0x2679420
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x2679420: push   r14
    0x2679422: push   rbx
    0x2679423: push   rax
    0x2679424: mov    r14,rsi
    0x2679427: mov    rbx,rdi
    0x267942a: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x267942f: mov    rax,QWORD PTR [rip+0x14953a2]        # 3b0e7d8 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x60fe0>
    0x2679436: add    rax,0x10
    0x267943a: mov    QWORD PTR [rbx],rax
    0x267943d: mov    QWORD PTR [rbx+0x8],0x0
    0x2679445: mov    DWORD PTR [rbx+0x10],0x0
    0x267944c: cmp    QWORD PTR [r14+0x20],0x0
    0x2679451: je     267946b
    0x2679453: mov    rdi,rbx
    0x2679456: call   1f15240 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x267945b: mov    rdi,QWORD PTR [rbx+0x8]
    0x267945f: add    rdi,0x10
    0x2679463: mov    rsi,r14
    0x2679466: call   1e90270 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::operator=(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)> const&)@plt>
    0x267946b: add    rsp,0x8
    0x267946f: pop    rbx
    0x2679470: pop    r14
    0x2679472: ret
    */
    throw "TODO: reconstruct 0x2679420";
}
// XP2 pending 0x266e0c0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x266e0c0: push   rbx
    0x266e0c1: mov    rbx,rdi
    0x266e0c4: mov    rax,QWORD PTR [rip+0x14a070d]        # 3b0e7d8 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x60fe0>
    0x266e0cb: add    rax,0x10
    0x266e0cf: mov    QWORD PTR [rbx],rax
    0x266e0d2: cmp    QWORD PTR [rbx+0x8],0x0
    0x266e0d7: jne    266e0e8
    0x266e0d9: jmp    266e102
    0x266e0db: nop    DWORD PTR [rax+rax*1+0x0]
    0x266e0e0: mov    rdi,rax
    0x266e0e3: call   1faa5c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266e0e8: mov    rdi,QWORD PTR [rbx+0x8]
    0x266e0ec: mov    rax,QWORD PTR [rdi]
    0x266e0ef: cmp    rax,rdi
    0x266e0f2: jne    266e0e0
    0x266e0f4: call   1ec3a20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266e0f9: mov    rdi,QWORD PTR [rbx+0x8]
    0x266e0fd: call   1ec3a20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266e102: pop    rbx
    0x266e103: ret
    0x266e104: mov    rdi,rax
    0x266e107: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266e0c0";
}
// XP2 pending 0x2429cf0
GameCore::Message::Handle GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb) {
    /* XP2 assembly
    0x2429cf0: push   r15
    0x2429cf2: push   r14
    0x2429cf4: push   rbx
    0x2429cf5: mov    r14,rdx
    0x2429cf8: mov    rbx,rsi
    0x2429cfb: mov    r15,rdi
    0x2429cfe: add    DWORD PTR [rbx+0x10],0x1
    0x2429d02: mov    rdi,rbx
    0x2429d05: call   1f15240 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x2429d0a: mov    rdi,QWORD PTR [rbx+0x8]
    0x2429d0e: mov    rsi,r14
    0x2429d11: call   1e8c120 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)> const&)@plt>
    0x2429d16: mov    rdi,r15
    0x2429d19: mov    rsi,rax
    0x2429d1c: mov    rdx,rbx
    0x2429d1f: call   1f251a0 <GameCore::Message::Handle::Handle(unsigned long, GameCore::Message::ISignal*)@plt>
    0x2429d24: mov    rax,r15
    0x2429d27: pop    rbx
    0x2429d28: pop    r14
    0x2429d2a: pop    r15
    0x2429d2c: ret
    */
    throw "TODO: reconstruct 0x2429cf0";
}
// XP2 pending 0x2679480
bool GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x2679480: push   r14
    0x2679482: push   rbx
    0x2679483: push   rax
    0x2679484: mov    r14,rdi
    0x2679487: mov    rdi,rsi
    0x267948a: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x267948f: mov    rbx,rax
    0x2679492: test   rbx,rbx
    0x2679495: je     26794b6
    0x2679497: add    DWORD PTR [r14+0x10],0xffffffff
    0x267949c: mov    rdi,rbx
    0x267949f: add    rdi,0x10
    0x26794a3: xor    esi,esi
    0x26794a5: call   1f5ae00 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::operator=(decltype(nullptr))@plt>
    0x26794aa: mov    rdi,rbx
    0x26794ad: call   1ec3a20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x26794b2: mov    al,0x1
    0x26794b4: jmp    26794b8
    0x26794b6: xor    eax,eax
    0x26794b8: add    rsp,0x8
    0x26794bc: pop    rbx
    0x26794bd: pop    r14
    0x26794bf: ret
    */
    throw "TODO: reconstruct 0x2679480";
}
// XP2 pending 0x29d4350
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Unit::Instance * args, GameCore::GreatPersonIndividualTypes args, GameCore::YieldTypes args, int args) {
    /* XP2 assembly
    0x29d4350: push   rbp
    0x29d4351: push   r15
    0x29d4353: push   r14
    0x29d4355: push   r13
    0x29d4357: push   r12
    0x29d4359: push   rbx
    0x29d435a: sub    rsp,0x18
    0x29d435e: mov    DWORD PTR [rsp+0x14],r8d
    0x29d4363: mov    r15d,ecx
    0x29d4366: mov    r12d,edx
    0x29d4369: mov    r13,rsi
    0x29d436c: mov    rbx,rdi
    0x29d436f: mov    rbp,QWORD PTR [rbx+0x8]
    0x29d4373: test   rbp,rbp
    0x29d4376: je     29d43d6
    0x29d4378: mov    rdi,rbp
    0x29d437b: call   1e98980 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x29d4380: cmp    QWORD PTR [rbp+0x30],0x0
    0x29d4385: je     29d43ac
    0x29d4387: lea    rdx,[rbp+0x10]
    0x29d438b: mov    eax,DWORD PTR [rsp+0x14]
    0x29d438f: mov    DWORD PTR [rsp],eax
    0x29d4392: mov    rdi,rbx
    0x29d4395: lea    rsi,[rsp+0x10]
    0x29d439a: mov    rcx,r13
    0x29d439d: mov    r8d,r12d
    0x29d43a0: mov    r9d,r15d
    0x29d43a3: call   1e49160 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)> const&, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)@plt>
    0x29d43a8: test   al,al
    0x29d43aa: je     29d43cb
    0x29d43ac: mov    r14,QWORD PTR [rbp+0x0]
    0x29d43b0: mov    rdi,r14
    0x29d43b3: call   1e98980 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x29d43b8: mov    rdi,rbp
    0x29d43bb: call   1ec3a20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x29d43c0: mov    rbp,r14
    0x29d43c3: cmp    r14,QWORD PTR [rbx+0x8]
    0x29d43c7: jne    29d4380
    0x29d43c9: jmp    29d43ce
    0x29d43cb: mov    r14,rbp
    0x29d43ce: mov    rdi,r14
    0x29d43d1: call   1ec3a20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x29d43d6: lea    rdi,[rsp+0x10]
    0x29d43db: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x29d43e0: add    rsp,0x18
    0x29d43e4: pop    rbx
    0x29d43e5: pop    r12
    0x29d43e7: pop    r13
    0x29d43e9: pop    r14
    0x29d43eb: pop    r15
    0x29d43ed: pop    rbp
    0x29d43ee: ret
    */
    throw "TODO: reconstruct 0x29d4350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x25b4790
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x25b4790: push   rbx
    0x25b4791: mov    rbx,rdi
    0x25b4794: lea    rdi,[rbx+0x10]
    0x25b4798: xorps  xmm0,xmm0
    0x25b479b: movaps XMMWORD PTR [rbx],xmm0
    0x25b479e: call   1e49910 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)> const&)@plt>
    0x25b47a3: mov    DWORD PTR [rbx+0x40],0x1
    0x25b47aa: pop    rbx
    0x25b47ab: ret
    */
    throw "TODO: reconstruct 0x25b4790";
}
// XP2 pending 0x2679720
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x2679720: add    rdi,0x10
    0x2679724: jmp    1e00140 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x2679720";
}
// XP2 pending 0x25b47b0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x25b47b0: add    DWORD PTR [rdi+0x40],0x1
    0x25b47b4: ret
    */
    throw "TODO: reconstruct 0x25b47b0";
}
// XP2 pending 0x26796b0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x26796b0: push   rbx
    0x26796b1: mov    rbx,rdi
    0x26796b4: add    DWORD PTR [rbx+0x40],0xffffffff
    0x26796b8: je     26796bc
    0x26796ba: pop    rbx
    0x26796bb: ret
    0x26796bc: mov    rdi,rbx
    0x26796bf: call   1faa5c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x26796c4: mov    rdi,rbx
    0x26796c7: call   1e234e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x26796cc: mov    rdi,rbx
    0x26796cf: pop    rbx
    0x26796d0: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26796b0";
}
// XP2 pending 0x26796e0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x26796e0: push   rbx
    0x26796e1: mov    rbx,rdi
    0x26796e4: lea    rdi,[rbx+0x10]
    0x26796e8: xor    esi,esi
    0x26796ea: call   1f5ae00 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::operator=(decltype(nullptr))@plt>
    0x26796ef: mov    rax,QWORD PTR [rbx]
    0x26796f2: test   rax,rax
    0x26796f5: je     26796ff
    0x26796f7: mov    rcx,QWORD PTR [rbx+0x8]
    0x26796fb: mov    QWORD PTR [rax+0x8],rcx
    0x26796ff: mov    rax,QWORD PTR [rbx+0x8]
    0x2679703: test   rax,rax
    0x2679706: je     267970e
    0x2679708: mov    rcx,QWORD PTR [rbx]
    0x267970b: mov    QWORD PTR [rax],rcx
    0x267970e: xorps  xmm0,xmm0
    0x2679711: movaps XMMWORD PTR [rbx],xmm0
    0x2679714: pop    rbx
    0x2679715: ret
    */
    throw "TODO: reconstruct 0x26796e0";
}
// XP2 pending 0x25b46f0
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x25b46f0: push   rbp
    0x25b46f1: push   r15
    0x25b46f3: push   r14
    0x25b46f5: push   rbx
    0x25b46f6: push   rax
    0x25b46f7: mov    r15,rsi
    0x25b46fa: mov    rbx,rdi
    0x25b46fd: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x25b4702: mov    r14d,eax
    0x25b4705: lea    rdx,[rip+0x847529]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x25b470c: mov    edi,0x50
    0x25b4711: mov    ecx,0x75
    0x25b4716: mov    r8d,0x33
    0x25b471c: xor    r9d,r9d
    0x25b471f: mov    esi,r14d
    0x25b4722: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x25b4727: mov    rbp,rax
    0x25b472a: mov    rdi,rbp
    0x25b472d: mov    rsi,r15
    0x25b4730: call   1fa4310 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)> const&)@plt>
    0x25b4735: mov    rax,QWORD PTR [rbx+0x8]
    0x25b4739: mov    QWORD PTR [rbp+0x8],rax
    0x25b473d: mov    QWORD PTR [rbp+0x0],rbx
    0x25b4741: mov    rax,QWORD PTR [rbx+0x8]
    0x25b4745: mov    QWORD PTR [rax],rbp
    0x25b4748: mov    QWORD PTR [rbx+0x8],rbp
    0x25b474c: mov    rax,rbp
    0x25b474f: add    rsp,0x8
    0x25b4753: pop    rbx
    0x25b4754: pop    r14
    0x25b4756: pop    r15
    0x25b4758: pop    rbp
    0x25b4759: ret
    0x25b475a: mov    rbx,rax
    0x25b475d: lea    rdx,[rip+0x8474d1]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x25b4764: mov    ecx,0x75
    0x25b4769: mov    r8d,0x33
    0x25b476f: xor    r9d,r9d
    0x25b4772: mov    rdi,rbp
    0x25b4775: mov    esi,r14d
    0x25b4778: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x25b477d: mov    rdi,rbx
    0x25b4780: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25b46f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x2559d10
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x2559d10: push   rbp
    0x2559d11: push   r14
    0x2559d13: push   rbx
    0x2559d14: sub    rsp,0x30
    0x2559d18: mov    rbx,rdi
    0x2559d1b: cmp    QWORD PTR [rbx+0x8],0x0
    0x2559d20: jne    2559d87
    0x2559d22: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2559d27: mov    r14d,eax
    0x2559d2a: lea    rdx,[rip+0x8a1f04]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2559d31: mov    edi,0x50
    0x2559d36: mov    ecx,0x94
    0x2559d3b: mov    r8d,0x33
    0x2559d41: xor    r9d,r9d
    0x2559d44: mov    esi,r14d
    0x2559d47: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2559d4c: mov    rbp,rax
    0x2559d4f: mov    QWORD PTR [rsp+0x20],0x0
    0x2559d58: mov    rsi,rsp
    0x2559d5b: mov    rdi,rbp
    0x2559d5e: call   1e60fb0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)> const&)@plt>
    0x2559d63: mov    QWORD PTR [rbx+0x8],rbp
    0x2559d67: mov    rdi,rsp
    0x2559d6a: call   1e3dee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::~function()@plt>
    0x2559d6f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2559d73: call   1e54cf0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2559d78: mov    rax,QWORD PTR [rbx+0x8]
    0x2559d7c: mov    QWORD PTR [rax],rax
    0x2559d7f: mov    rax,QWORD PTR [rbx+0x8]
    0x2559d83: mov    QWORD PTR [rax+0x8],rax
    0x2559d87: add    rsp,0x30
    0x2559d8b: pop    rbx
    0x2559d8c: pop    r14
    0x2559d8e: pop    rbp
    0x2559d8f: ret
    0x2559d90: mov    rbx,rax
    0x2559d93: mov    rdi,rsp
    0x2559d96: call   1e3dee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::~function()@plt>
    0x2559d9b: lea    rdx,[rip+0x8a1e93]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2559da2: mov    ecx,0x94
    0x2559da7: mov    r8d,0x33
    0x2559dad: xor    r9d,r9d
    0x2559db0: mov    rdi,rbp
    0x2559db3: mov    esi,r14d
    0x2559db6: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2559dbb: mov    rdi,rbx
    0x2559dbe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2559d10";
}
// XP2 pending 0x268b050
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x268b050: push   r14
    0x268b052: push   rbx
    0x268b053: push   rax
    0x268b054: mov    r14,rsi
    0x268b057: mov    rbx,rdi
    0x268b05a: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x268b05f: mov    rax,QWORD PTR [rip+0x1491b2a]        # 3b1cb90 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6bfb8>
    0x268b066: add    rax,0x10
    0x268b06a: mov    QWORD PTR [rbx],rax
    0x268b06d: mov    QWORD PTR [rbx+0x8],0x0
    0x268b075: mov    DWORD PTR [rbx+0x10],0x0
    0x268b07c: cmp    QWORD PTR [r14+0x20],0x0
    0x268b081: je     268b09b
    0x268b083: mov    rdi,rbx
    0x268b086: call   1fb6560 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x268b08b: mov    rdi,QWORD PTR [rbx+0x8]
    0x268b08f: add    rdi,0x10
    0x268b093: mov    rsi,r14
    0x268b096: call   1f9ec10 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::operator=(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)> const&)@plt>
    0x268b09b: add    rsp,0x8
    0x268b09f: pop    rbx
    0x268b0a0: pop    r14
    0x268b0a2: ret
    */
    throw "TODO: reconstruct 0x268b050";
}
// XP2 pending 0x266c770
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x266c770: push   rbx
    0x266c771: mov    rbx,rdi
    0x266c774: mov    rax,QWORD PTR [rip+0x14b0415]        # 3b1cb90 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6bfb8>
    0x266c77b: add    rax,0x10
    0x266c77f: mov    QWORD PTR [rbx],rax
    0x266c782: cmp    QWORD PTR [rbx+0x8],0x0
    0x266c787: jne    266c798
    0x266c789: jmp    266c7b2
    0x266c78b: nop    DWORD PTR [rax+rax*1+0x0]
    0x266c790: mov    rdi,rax
    0x266c793: call   1e13ac0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266c798: mov    rdi,QWORD PTR [rbx+0x8]
    0x266c79c: mov    rax,QWORD PTR [rdi]
    0x266c79f: cmp    rax,rdi
    0x266c7a2: jne    266c790
    0x266c7a4: call   1f72640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266c7a9: mov    rdi,QWORD PTR [rbx+0x8]
    0x266c7ad: call   1f72640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266c7b2: pop    rbx
    0x266c7b3: ret
    0x266c7b4: mov    rdi,rax
    0x266c7b7: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266c770";
}
// XP2 pending 0x2427900
GameCore::Message::Handle GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb) {
    /* XP2 assembly
    0x2427900: push   r15
    0x2427902: push   r14
    0x2427904: push   rbx
    0x2427905: mov    r14,rdx
    0x2427908: mov    rbx,rsi
    0x242790b: mov    r15,rdi
    0x242790e: add    DWORD PTR [rbx+0x10],0x1
    0x2427912: mov    rdi,rbx
    0x2427915: call   1fb6560 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x242791a: mov    rdi,QWORD PTR [rbx+0x8]
    0x242791e: mov    rsi,r14
    0x2427921: call   1e8f9e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)> const&)@plt>
    0x2427926: mov    rdi,r15
    0x2427929: mov    rsi,rax
    0x242792c: mov    rdx,rbx
    0x242792f: call   1f251a0 <GameCore::Message::Handle::Handle(unsigned long, GameCore::Message::ISignal*)@plt>
    0x2427934: mov    rax,r15
    0x2427937: pop    rbx
    0x2427938: pop    r14
    0x242793a: pop    r15
    0x242793c: ret
    */
    throw "TODO: reconstruct 0x2427900";
}
// XP2 pending 0x268b0b0
bool GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x268b0b0: push   r14
    0x268b0b2: push   rbx
    0x268b0b3: push   rax
    0x268b0b4: mov    r14,rdi
    0x268b0b7: mov    rdi,rsi
    0x268b0ba: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x268b0bf: mov    rbx,rax
    0x268b0c2: test   rbx,rbx
    0x268b0c5: je     268b0e6
    0x268b0c7: add    DWORD PTR [r14+0x10],0xffffffff
    0x268b0cc: mov    rdi,rbx
    0x268b0cf: add    rdi,0x10
    0x268b0d3: xor    esi,esi
    0x268b0d5: call   1e32c10 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::operator=(decltype(nullptr))@plt>
    0x268b0da: mov    rdi,rbx
    0x268b0dd: call   1f72640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x268b0e2: mov    al,0x1
    0x268b0e4: jmp    268b0e8
    0x268b0e6: xor    eax,eax
    0x268b0e8: add    rsp,0x8
    0x268b0ec: pop    rbx
    0x268b0ed: pop    r14
    0x268b0ef: ret
    */
    throw "TODO: reconstruct 0x268b0b0";
}
// XP2 pending 0x2c2c5f0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Unit::Instance * args, GameCore::UnitAbilityTypes args) {
    /* XP2 assembly
    0x2c2c5f0: push   rbp
    0x2c2c5f1: push   r15
    0x2c2c5f3: push   r14
    0x2c2c5f5: push   r13
    0x2c2c5f7: push   r12
    0x2c2c5f9: push   rbx
    0x2c2c5fa: push   rax
    0x2c2c5fb: mov    r14d,edx
    0x2c2c5fe: mov    r15,rsi
    0x2c2c601: mov    r13,rdi
    0x2c2c604: mov    rbx,QWORD PTR [r13+0x8]
    0x2c2c608: test   rbx,rbx
    0x2c2c60b: je     2c2c669
    0x2c2c60d: mov    rdi,rbx
    0x2c2c610: call   1e54cf0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2c2c615: mov    r12,rsp
    0x2c2c618: nop    DWORD PTR [rax+rax*1+0x0]
    0x2c2c620: cmp    QWORD PTR [rbx+0x30],0x0
    0x2c2c625: je     2c2c640
    0x2c2c627: lea    rdx,[rbx+0x10]
    0x2c2c62b: mov    rdi,r13
    0x2c2c62e: mov    rsi,r12
    0x2c2c631: mov    rcx,r15
    0x2c2c634: mov    r8d,r14d
    0x2c2c637: call   1f73fc0 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)> const&, GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)@plt>
    0x2c2c63c: test   al,al
    0x2c2c63e: je     2c2c65e
    0x2c2c640: mov    rbp,QWORD PTR [rbx]
    0x2c2c643: mov    rdi,rbp
    0x2c2c646: call   1e54cf0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2c2c64b: mov    rdi,rbx
    0x2c2c64e: call   1f72640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2c2c653: mov    rbx,rbp
    0x2c2c656: cmp    rbp,QWORD PTR [r13+0x8]
    0x2c2c65a: jne    2c2c620
    0x2c2c65c: jmp    2c2c661
    0x2c2c65e: mov    rbp,rbx
    0x2c2c661: mov    rdi,rbp
    0x2c2c664: call   1f72640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2c2c669: mov    rdi,rsp
    0x2c2c66c: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x2c2c671: add    rsp,0x8
    0x2c2c675: pop    rbx
    0x2c2c676: pop    r12
    0x2c2c678: pop    r13
    0x2c2c67a: pop    r14
    0x2c2c67c: pop    r15
    0x2c2c67e: pop    rbp
    0x2c2c67f: ret
    */
    throw "TODO: reconstruct 0x2c2c5f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x2559e70
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x2559e70: push   rbx
    0x2559e71: mov    rbx,rdi
    0x2559e74: lea    rdi,[rbx+0x10]
    0x2559e78: xorps  xmm0,xmm0
    0x2559e7b: movaps XMMWORD PTR [rbx],xmm0
    0x2559e7e: call   1e45300 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)> const&)@plt>
    0x2559e83: mov    DWORD PTR [rbx+0x40],0x1
    0x2559e8a: pop    rbx
    0x2559e8b: ret
    */
    throw "TODO: reconstruct 0x2559e70";
}
// XP2 pending 0x268b350
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x268b350: add    rdi,0x10
    0x268b354: jmp    1e3dee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x268b350";
}
// XP2 pending 0x2559e90
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x2559e90: add    DWORD PTR [rdi+0x40],0x1
    0x2559e94: ret
    */
    throw "TODO: reconstruct 0x2559e90";
}
// XP2 pending 0x268b2e0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x268b2e0: push   rbx
    0x268b2e1: mov    rbx,rdi
    0x268b2e4: add    DWORD PTR [rbx+0x40],0xffffffff
    0x268b2e8: je     268b2ec
    0x268b2ea: pop    rbx
    0x268b2eb: ret
    0x268b2ec: mov    rdi,rbx
    0x268b2ef: call   1e13ac0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x268b2f4: mov    rdi,rbx
    0x268b2f7: call   1ed8540 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x268b2fc: mov    rdi,rbx
    0x268b2ff: pop    rbx
    0x268b300: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x268b2e0";
}
// XP2 pending 0x268b310
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x268b310: push   rbx
    0x268b311: mov    rbx,rdi
    0x268b314: lea    rdi,[rbx+0x10]
    0x268b318: xor    esi,esi
    0x268b31a: call   1e32c10 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::operator=(decltype(nullptr))@plt>
    0x268b31f: mov    rax,QWORD PTR [rbx]
    0x268b322: test   rax,rax
    0x268b325: je     268b32f
    0x268b327: mov    rcx,QWORD PTR [rbx+0x8]
    0x268b32b: mov    QWORD PTR [rax+0x8],rcx
    0x268b32f: mov    rax,QWORD PTR [rbx+0x8]
    0x268b333: test   rax,rax
    0x268b336: je     268b33e
    0x268b338: mov    rcx,QWORD PTR [rbx]
    0x268b33b: mov    QWORD PTR [rax],rcx
    0x268b33e: xorps  xmm0,xmm0
    0x268b341: movaps XMMWORD PTR [rbx],xmm0
    0x268b344: pop    rbx
    0x268b345: ret
    */
    throw "TODO: reconstruct 0x268b310";
}
// XP2 pending 0x2559dd0
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x2559dd0: push   rbp
    0x2559dd1: push   r15
    0x2559dd3: push   r14
    0x2559dd5: push   rbx
    0x2559dd6: push   rax
    0x2559dd7: mov    r15,rsi
    0x2559dda: mov    rbx,rdi
    0x2559ddd: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2559de2: mov    r14d,eax
    0x2559de5: lea    rdx,[rip+0x8a1e49]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2559dec: mov    edi,0x50
    0x2559df1: mov    ecx,0x75
    0x2559df6: mov    r8d,0x33
    0x2559dfc: xor    r9d,r9d
    0x2559dff: mov    esi,r14d
    0x2559e02: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2559e07: mov    rbp,rax
    0x2559e0a: mov    rdi,rbp
    0x2559e0d: mov    rsi,r15
    0x2559e10: call   1e60fb0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)> const&)@plt>
    0x2559e15: mov    rax,QWORD PTR [rbx+0x8]
    0x2559e19: mov    QWORD PTR [rbp+0x8],rax
    0x2559e1d: mov    QWORD PTR [rbp+0x0],rbx
    0x2559e21: mov    rax,QWORD PTR [rbx+0x8]
    0x2559e25: mov    QWORD PTR [rax],rbp
    0x2559e28: mov    QWORD PTR [rbx+0x8],rbp
    0x2559e2c: mov    rax,rbp
    0x2559e2f: add    rsp,0x8
    0x2559e33: pop    rbx
    0x2559e34: pop    r14
    0x2559e36: pop    r15
    0x2559e38: pop    rbp
    0x2559e39: ret
    0x2559e3a: mov    rbx,rax
    0x2559e3d: lea    rdx,[rip+0x8a1df1]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2559e44: mov    ecx,0x75
    0x2559e49: mov    r8d,0x33
    0x2559e4f: xor    r9d,r9d
    0x2559e52: mov    rdi,rbp
    0x2559e55: mov    esi,r14d
    0x2559e58: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2559e5d: mov    rdi,rbx
    0x2559e60: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2559dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x25370f0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x25370f0: push   rbp
    0x25370f1: push   r14
    0x25370f3: push   rbx
    0x25370f4: sub    rsp,0x30
    0x25370f8: mov    rbx,rdi
    0x25370fb: cmp    QWORD PTR [rbx+0x8],0x0
    0x2537100: jne    2537167
    0x2537102: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2537107: mov    r14d,eax
    0x253710a: lea    rdx,[rip+0x8c4b24]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2537111: mov    edi,0x50
    0x2537116: mov    ecx,0x94
    0x253711b: mov    r8d,0x33
    0x2537121: xor    r9d,r9d
    0x2537124: mov    esi,r14d
    0x2537127: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x253712c: mov    rbp,rax
    0x253712f: mov    QWORD PTR [rsp+0x20],0x0
    0x2537138: mov    rsi,rsp
    0x253713b: mov    rdi,rbp
    0x253713e: call   1f59770 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)> const&)@plt>
    0x2537143: mov    QWORD PTR [rbx+0x8],rbp
    0x2537147: mov    rdi,rsp
    0x253714a: call   1faa860 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::~function()@plt>
    0x253714f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2537153: call   1f7ac40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2537158: mov    rax,QWORD PTR [rbx+0x8]
    0x253715c: mov    QWORD PTR [rax],rax
    0x253715f: mov    rax,QWORD PTR [rbx+0x8]
    0x2537163: mov    QWORD PTR [rax+0x8],rax
    0x2537167: add    rsp,0x30
    0x253716b: pop    rbx
    0x253716c: pop    r14
    0x253716e: pop    rbp
    0x253716f: ret
    0x2537170: mov    rbx,rax
    0x2537173: mov    rdi,rsp
    0x2537176: call   1faa860 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::~function()@plt>
    0x253717b: lea    rdx,[rip+0x8c4ab3]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2537182: mov    ecx,0x94
    0x2537187: mov    r8d,0x33
    0x253718d: xor    r9d,r9d
    0x2537190: mov    rdi,rbp
    0x2537193: mov    esi,r14d
    0x2537196: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x253719b: mov    rdi,rbx
    0x253719e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25370f0";
}
// XP2 pending 0x268c2d0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x268c2d0: push   r14
    0x268c2d2: push   rbx
    0x268c2d3: push   rax
    0x268c2d4: mov    r14,rsi
    0x268c2d7: mov    rbx,rdi
    0x268c2da: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x268c2df: mov    rax,QWORD PTR [rip+0x148eac2]        # 3b1ada8 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x69e10>
    0x268c2e6: add    rax,0x10
    0x268c2ea: mov    QWORD PTR [rbx],rax
    0x268c2ed: mov    QWORD PTR [rbx+0x8],0x0
    0x268c2f5: mov    DWORD PTR [rbx+0x10],0x0
    0x268c2fc: cmp    QWORD PTR [r14+0x20],0x0
    0x268c301: je     268c31b
    0x268c303: mov    rdi,rbx
    0x268c306: call   1eb9250 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x268c30b: mov    rdi,QWORD PTR [rbx+0x8]
    0x268c30f: add    rdi,0x10
    0x268c313: mov    rsi,r14
    0x268c316: call   1fa7520 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::operator=(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)> const&)@plt>
    0x268c31b: add    rsp,0x8
    0x268c31f: pop    rbx
    0x268c320: pop    r14
    0x268c322: ret
    */
    throw "TODO: reconstruct 0x268c2d0";
}
// XP2 pending 0x266c540
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x266c540: push   rbx
    0x266c541: mov    rbx,rdi
    0x266c544: mov    rax,QWORD PTR [rip+0x14ae85d]        # 3b1ada8 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x69e10>
    0x266c54b: add    rax,0x10
    0x266c54f: mov    QWORD PTR [rbx],rax
    0x266c552: cmp    QWORD PTR [rbx+0x8],0x0
    0x266c557: jne    266c568
    0x266c559: jmp    266c582
    0x266c55b: nop    DWORD PTR [rax+rax*1+0x0]
    0x266c560: mov    rdi,rax
    0x266c563: call   1dfea10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266c568: mov    rdi,QWORD PTR [rbx+0x8]
    0x266c56c: mov    rax,QWORD PTR [rdi]
    0x266c56f: cmp    rax,rdi
    0x266c572: jne    266c560
    0x266c574: call   1e0d680 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266c579: mov    rdi,QWORD PTR [rbx+0x8]
    0x266c57d: call   1e0d680 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266c582: pop    rbx
    0x266c583: ret
    0x266c584: mov    rdi,rax
    0x266c587: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266c540";
}
// XP2 pending 0x24265b0
GameCore::Message::Handle GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb) {
    /* XP2 assembly
    0x24265b0: push   r15
    0x24265b2: push   r14
    0x24265b4: push   rbx
    0x24265b5: mov    r14,rdx
    0x24265b8: mov    rbx,rsi
    0x24265bb: mov    r15,rdi
    0x24265be: add    DWORD PTR [rbx+0x10],0x1
    0x24265c2: mov    rdi,rbx
    0x24265c5: call   1eb9250 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x24265ca: mov    rdi,QWORD PTR [rbx+0x8]
    0x24265ce: mov    rsi,r14
    0x24265d1: call   1fab520 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)> const&)@plt>
    0x24265d6: mov    rdi,r15
    0x24265d9: mov    rsi,rax
    0x24265dc: mov    rdx,rbx
    0x24265df: call   1f251a0 <GameCore::Message::Handle::Handle(unsigned long, GameCore::Message::ISignal*)@plt>
    0x24265e4: mov    rax,r15
    0x24265e7: pop    rbx
    0x24265e8: pop    r14
    0x24265ea: pop    r15
    0x24265ec: ret
    */
    throw "TODO: reconstruct 0x24265b0";
}
// XP2 pending 0x268c330
bool GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x268c330: push   r14
    0x268c332: push   rbx
    0x268c333: push   rax
    0x268c334: mov    r14,rdi
    0x268c337: mov    rdi,rsi
    0x268c33a: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x268c33f: mov    rbx,rax
    0x268c342: test   rbx,rbx
    0x268c345: je     268c366
    0x268c347: add    DWORD PTR [r14+0x10],0xffffffff
    0x268c34c: mov    rdi,rbx
    0x268c34f: add    rdi,0x10
    0x268c353: xor    esi,esi
    0x268c355: call   1e31720 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::operator=(decltype(nullptr))@plt>
    0x268c35a: mov    rdi,rbx
    0x268c35d: call   1e0d680 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x268c362: mov    al,0x1
    0x268c364: jmp    268c368
    0x268c366: xor    eax,eax
    0x268c368: add    rsp,0x8
    0x268c36c: pop    rbx
    0x268c36d: pop    r14
    0x268c36f: ret
    */
    throw "TODO: reconstruct 0x268c330";
}
// XP2 pending 0x2c19140
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Unit::Instance * args, GameCore::UnitPromotionTypes args) {
    /* XP2 assembly
    0x2c19140: push   rbp
    0x2c19141: push   r15
    0x2c19143: push   r14
    0x2c19145: push   r13
    0x2c19147: push   r12
    0x2c19149: push   rbx
    0x2c1914a: push   rax
    0x2c1914b: mov    r14d,edx
    0x2c1914e: mov    r15,rsi
    0x2c19151: mov    r13,rdi
    0x2c19154: mov    rbx,QWORD PTR [r13+0x8]
    0x2c19158: test   rbx,rbx
    0x2c1915b: je     2c191b9
    0x2c1915d: mov    rdi,rbx
    0x2c19160: call   1f7ac40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2c19165: mov    r12,rsp
    0x2c19168: nop    DWORD PTR [rax+rax*1+0x0]
    0x2c19170: cmp    QWORD PTR [rbx+0x30],0x0
    0x2c19175: je     2c19190
    0x2c19177: lea    rdx,[rbx+0x10]
    0x2c1917b: mov    rdi,r13
    0x2c1917e: mov    rsi,r12
    0x2c19181: mov    rcx,r15
    0x2c19184: mov    r8d,r14d
    0x2c19187: call   1eafd20 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)> const&, GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)@plt>
    0x2c1918c: test   al,al
    0x2c1918e: je     2c191ae
    0x2c19190: mov    rbp,QWORD PTR [rbx]
    0x2c19193: mov    rdi,rbp
    0x2c19196: call   1f7ac40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2c1919b: mov    rdi,rbx
    0x2c1919e: call   1e0d680 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2c191a3: mov    rbx,rbp
    0x2c191a6: cmp    rbp,QWORD PTR [r13+0x8]
    0x2c191aa: jne    2c19170
    0x2c191ac: jmp    2c191b1
    0x2c191ae: mov    rbp,rbx
    0x2c191b1: mov    rdi,rbp
    0x2c191b4: call   1e0d680 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2c191b9: mov    rdi,rsp
    0x2c191bc: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x2c191c1: add    rsp,0x8
    0x2c191c5: pop    rbx
    0x2c191c6: pop    r12
    0x2c191c8: pop    r13
    0x2c191ca: pop    r14
    0x2c191cc: pop    r15
    0x2c191ce: pop    rbp
    0x2c191cf: ret
    */
    throw "TODO: reconstruct 0x2c19140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x2537250
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x2537250: push   rbx
    0x2537251: mov    rbx,rdi
    0x2537254: lea    rdi,[rbx+0x10]
    0x2537258: xorps  xmm0,xmm0
    0x253725b: movaps XMMWORD PTR [rbx],xmm0
    0x253725e: call   1e5b340 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)> const&)@plt>
    0x2537263: mov    DWORD PTR [rbx+0x40],0x1
    0x253726a: pop    rbx
    0x253726b: ret
    */
    throw "TODO: reconstruct 0x2537250";
}
// XP2 pending 0x268c5d0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x268c5d0: add    rdi,0x10
    0x268c5d4: jmp    1faa860 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x268c5d0";
}
// XP2 pending 0x2537270
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x2537270: add    DWORD PTR [rdi+0x40],0x1
    0x2537274: ret
    */
    throw "TODO: reconstruct 0x2537270";
}
// XP2 pending 0x268c560
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x268c560: push   rbx
    0x268c561: mov    rbx,rdi
    0x268c564: add    DWORD PTR [rbx+0x40],0xffffffff
    0x268c568: je     268c56c
    0x268c56a: pop    rbx
    0x268c56b: ret
    0x268c56c: mov    rdi,rbx
    0x268c56f: call   1dfea10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x268c574: mov    rdi,rbx
    0x268c577: call   1f98c10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x268c57c: mov    rdi,rbx
    0x268c57f: pop    rbx
    0x268c580: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x268c560";
}
// XP2 pending 0x268c590
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x268c590: push   rbx
    0x268c591: mov    rbx,rdi
    0x268c594: lea    rdi,[rbx+0x10]
    0x268c598: xor    esi,esi
    0x268c59a: call   1e31720 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::operator=(decltype(nullptr))@plt>
    0x268c59f: mov    rax,QWORD PTR [rbx]
    0x268c5a2: test   rax,rax
    0x268c5a5: je     268c5af
    0x268c5a7: mov    rcx,QWORD PTR [rbx+0x8]
    0x268c5ab: mov    QWORD PTR [rax+0x8],rcx
    0x268c5af: mov    rax,QWORD PTR [rbx+0x8]
    0x268c5b3: test   rax,rax
    0x268c5b6: je     268c5be
    0x268c5b8: mov    rcx,QWORD PTR [rbx]
    0x268c5bb: mov    QWORD PTR [rax],rcx
    0x268c5be: xorps  xmm0,xmm0
    0x268c5c1: movaps XMMWORD PTR [rbx],xmm0
    0x268c5c4: pop    rbx
    0x268c5c5: ret
    */
    throw "TODO: reconstruct 0x268c590";
}
// XP2 pending 0x25371b0
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x25371b0: push   rbp
    0x25371b1: push   r15
    0x25371b3: push   r14
    0x25371b5: push   rbx
    0x25371b6: push   rax
    0x25371b7: mov    r15,rsi
    0x25371ba: mov    rbx,rdi
    0x25371bd: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x25371c2: mov    r14d,eax
    0x25371c5: lea    rdx,[rip+0x8c4a69]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x25371cc: mov    edi,0x50
    0x25371d1: mov    ecx,0x75
    0x25371d6: mov    r8d,0x33
    0x25371dc: xor    r9d,r9d
    0x25371df: mov    esi,r14d
    0x25371e2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x25371e7: mov    rbp,rax
    0x25371ea: mov    rdi,rbp
    0x25371ed: mov    rsi,r15
    0x25371f0: call   1f59770 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)> const&)@plt>
    0x25371f5: mov    rax,QWORD PTR [rbx+0x8]
    0x25371f9: mov    QWORD PTR [rbp+0x8],rax
    0x25371fd: mov    QWORD PTR [rbp+0x0],rbx
    0x2537201: mov    rax,QWORD PTR [rbx+0x8]
    0x2537205: mov    QWORD PTR [rax],rbp
    0x2537208: mov    QWORD PTR [rbx+0x8],rbp
    0x253720c: mov    rax,rbp
    0x253720f: add    rsp,0x8
    0x2537213: pop    rbx
    0x2537214: pop    r14
    0x2537216: pop    r15
    0x2537218: pop    rbp
    0x2537219: ret
    0x253721a: mov    rbx,rax
    0x253721d: lea    rdx,[rip+0x8c4a11]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2537224: mov    ecx,0x75
    0x2537229: mov    r8d,0x33
    0x253722f: xor    r9d,r9d
    0x2537232: mov    rdi,rbp
    0x2537235: mov    esi,r14d
    0x2537238: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x253723d: mov    rdi,rbx
    0x2537240: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25371b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x2111d30
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x2111d30: push   rbp
    0x2111d31: push   r14
    0x2111d33: push   rbx
    0x2111d34: sub    rsp,0x30
    0x2111d38: mov    rbx,rdi
    0x2111d3b: cmp    QWORD PTR [rbx+0x8],0x0
    0x2111d40: jne    2111da7
    0x2111d42: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2111d47: mov    r14d,eax
    0x2111d4a: lea    rdx,[rip+0xce9ee4]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2111d51: mov    edi,0x50
    0x2111d56: mov    ecx,0x94
    0x2111d5b: mov    r8d,0x33
    0x2111d61: xor    r9d,r9d
    0x2111d64: mov    esi,r14d
    0x2111d67: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2111d6c: mov    rbp,rax
    0x2111d6f: mov    QWORD PTR [rsp+0x20],0x0
    0x2111d78: mov    rsi,rsp
    0x2111d7b: mov    rdi,rbp
    0x2111d7e: call   1f6dac0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)> const&)@plt>
    0x2111d83: mov    QWORD PTR [rbx+0x8],rbp
    0x2111d87: mov    rdi,rsp
    0x2111d8a: call   1e85ac0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::~function()@plt>
    0x2111d8f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2111d93: call   1f74ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2111d98: mov    rax,QWORD PTR [rbx+0x8]
    0x2111d9c: mov    QWORD PTR [rax],rax
    0x2111d9f: mov    rax,QWORD PTR [rbx+0x8]
    0x2111da3: mov    QWORD PTR [rax+0x8],rax
    0x2111da7: add    rsp,0x30
    0x2111dab: pop    rbx
    0x2111dac: pop    r14
    0x2111dae: pop    rbp
    0x2111daf: ret
    0x2111db0: mov    rbx,rax
    0x2111db3: mov    rdi,rsp
    0x2111db6: call   1e85ac0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::~function()@plt>
    0x2111dbb: lea    rdx,[rip+0xce9e73]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2111dc2: mov    ecx,0x94
    0x2111dc7: mov    r8d,0x33
    0x2111dcd: xor    r9d,r9d
    0x2111dd0: mov    rdi,rbp
    0x2111dd3: mov    esi,r14d
    0x2111dd6: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2111ddb: mov    rdi,rbx
    0x2111dde: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2111d30";
}
// XP2 pending 0x268b7d0
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x268b7d0: push   r14
    0x268b7d2: push   rbx
    0x268b7d3: push   rax
    0x268b7d4: mov    r14,rsi
    0x268b7d7: mov    rbx,rdi
    0x268b7da: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x268b7df: mov    rax,QWORD PTR [rip+0x147da52]        # 3b09238 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x58520>
    0x268b7e6: add    rax,0x10
    0x268b7ea: mov    QWORD PTR [rbx],rax
    0x268b7ed: mov    QWORD PTR [rbx+0x8],0x0
    0x268b7f5: mov    DWORD PTR [rbx+0x10],0x0
    0x268b7fc: cmp    QWORD PTR [r14+0x20],0x0
    0x268b801: je     268b81b
    0x268b803: mov    rdi,rbx
    0x268b806: call   1f8a3a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x268b80b: mov    rdi,QWORD PTR [rbx+0x8]
    0x268b80f: add    rdi,0x10
    0x268b813: mov    rsi,r14
    0x268b816: call   1e75500 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::operator=(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)> const&)@plt>
    0x268b81b: add    rsp,0x8
    0x268b81f: pop    rbx
    0x268b820: pop    r14
    0x268b822: ret
    */
    throw "TODO: reconstruct 0x268b7d0";
}
// XP2 pending 0x266c680
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x266c680: push   rbx
    0x266c681: mov    rbx,rdi
    0x266c684: mov    rax,QWORD PTR [rip+0x149cbad]        # 3b09238 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x58520>
    0x266c68b: add    rax,0x10
    0x266c68f: mov    QWORD PTR [rbx],rax
    0x266c692: cmp    QWORD PTR [rbx+0x8],0x0
    0x266c697: jne    266c6a8
    0x266c699: jmp    266c6c2
    0x266c69b: nop    DWORD PTR [rax+rax*1+0x0]
    0x266c6a0: mov    rdi,rax
    0x266c6a3: call   1e91c40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266c6a8: mov    rdi,QWORD PTR [rbx+0x8]
    0x266c6ac: mov    rax,QWORD PTR [rdi]
    0x266c6af: cmp    rax,rdi
    0x266c6b2: jne    266c6a0
    0x266c6b4: call   1f26dd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266c6b9: mov    rdi,QWORD PTR [rbx+0x8]
    0x266c6bd: call   1f26dd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266c6c2: pop    rbx
    0x266c6c3: ret
    0x266c6c4: mov    rdi,rax
    0x266c6c7: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266c680";
}
// XP2 pending 0x2103610
GameCore::Message::Handle GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb) {
    /* XP2 assembly
    0x2103610: push   r15
    0x2103612: push   r14
    0x2103614: push   rbx
    0x2103615: mov    r14,rdx
    0x2103618: mov    rbx,rsi
    0x210361b: mov    r15,rdi
    0x210361e: add    DWORD PTR [rbx+0x10],0x1
    0x2103622: mov    rdi,rbx
    0x2103625: call   1f8a3a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x210362a: mov    rdi,QWORD PTR [rbx+0x8]
    0x210362e: mov    rsi,r14
    0x2103631: call   1f9ad10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)> const&)@plt>
    0x2103636: mov    rdi,r15
    0x2103639: mov    rsi,rax
    0x210363c: mov    rdx,rbx
    0x210363f: call   1f251a0 <GameCore::Message::Handle::Handle(unsigned long, GameCore::Message::ISignal*)@plt>
    0x2103644: mov    rax,r15
    0x2103647: pop    rbx
    0x2103648: pop    r14
    0x210364a: pop    r15
    0x210364c: ret
    */
    throw "TODO: reconstruct 0x2103610";
}
// XP2 pending 0x21035d0
bool GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x21035d0: push   r14
    0x21035d2: push   rbx
    0x21035d3: push   rax
    0x21035d4: mov    r14,rdi
    0x21035d7: mov    rdi,rsi
    0x21035da: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x21035df: mov    rbx,rax
    0x21035e2: test   rbx,rbx
    0x21035e5: je     2103606
    0x21035e7: add    DWORD PTR [r14+0x10],0xffffffff
    0x21035ec: mov    rdi,rbx
    0x21035ef: add    rdi,0x10
    0x21035f3: xor    esi,esi
    0x21035f5: call   1e2c910 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::operator=(decltype(nullptr))@plt>
    0x21035fa: mov    rdi,rbx
    0x21035fd: call   1f26dd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2103602: mov    al,0x1
    0x2103604: jmp    2103608
    0x2103606: xor    eax,eax
    0x2103608: add    rsp,0x8
    0x210360c: pop    rbx
    0x210360d: pop    r14
    0x210360f: ret
    */
    throw "TODO: reconstruct 0x21035d0";
}
// XP2 pending 0x2db9e10
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args, GameCore::WMDTypes args) {
    /* XP2 assembly
    0x2db9e10: push   rbp
    0x2db9e11: push   r15
    0x2db9e13: push   r14
    0x2db9e15: push   r13
    0x2db9e17: push   r12
    0x2db9e19: push   rbx
    0x2db9e1a: push   rax
    0x2db9e1b: mov    r14d,ecx
    0x2db9e1e: mov    r15,rdx
    0x2db9e21: mov    r12,rsi
    0x2db9e24: mov    rbx,rdi
    0x2db9e27: mov    rbp,QWORD PTR [rbx+0x8]
    0x2db9e2b: test   rbp,rbp
    0x2db9e2e: je     2db9e8d
    0x2db9e30: mov    rdi,rbp
    0x2db9e33: call   1f74ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2db9e38: nop    DWORD PTR [rax+rax*1+0x0]
    0x2db9e40: cmp    QWORD PTR [rbp+0x30],0x0
    0x2db9e45: je     2db9e63
    0x2db9e47: lea    rdx,[rbp+0x10]
    0x2db9e4b: mov    rdi,rbx
    0x2db9e4e: mov    rsi,rsp
    0x2db9e51: mov    rcx,r12
    0x2db9e54: mov    r8,r15
    0x2db9e57: mov    r9d,r14d
    0x2db9e5a: call   1f4b960 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)> const&, GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)@plt>
    0x2db9e5f: test   al,al
    0x2db9e61: je     2db9e82
    0x2db9e63: mov    r13,QWORD PTR [rbp+0x0]
    0x2db9e67: mov    rdi,r13
    0x2db9e6a: call   1f74ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2db9e6f: mov    rdi,rbp
    0x2db9e72: call   1f26dd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2db9e77: mov    rbp,r13
    0x2db9e7a: cmp    r13,QWORD PTR [rbx+0x8]
    0x2db9e7e: jne    2db9e40
    0x2db9e80: jmp    2db9e85
    0x2db9e82: mov    r13,rbp
    0x2db9e85: mov    rdi,r13
    0x2db9e88: call   1f26dd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2db9e8d: mov    rdi,rsp
    0x2db9e90: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x2db9e95: add    rsp,0x8
    0x2db9e99: pop    rbx
    0x2db9e9a: pop    r12
    0x2db9e9c: pop    r13
    0x2db9e9e: pop    r14
    0x2db9ea0: pop    r15
    0x2db9ea2: pop    rbp
    0x2db9ea3: ret
    */
    throw "TODO: reconstruct 0x2db9e10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x2111e90
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x2111e90: push   rbx
    0x2111e91: mov    rbx,rdi
    0x2111e94: lea    rdi,[rbx+0x10]
    0x2111e98: xorps  xmm0,xmm0
    0x2111e9b: movaps XMMWORD PTR [rbx],xmm0
    0x2111e9e: call   1e373f0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)> const&)@plt>
    0x2111ea3: mov    DWORD PTR [rbx+0x40],0x1
    0x2111eaa: pop    rbx
    0x2111eab: ret
    */
    throw "TODO: reconstruct 0x2111e90";
}
// XP2 pending 0x2111d20
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x2111d20: add    rdi,0x10
    0x2111d24: jmp    1e85ac0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x2111d20";
}
// XP2 pending 0x2111eb0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x2111eb0: add    DWORD PTR [rdi+0x40],0x1
    0x2111eb4: ret
    */
    throw "TODO: reconstruct 0x2111eb0";
}
// XP2 pending 0x2111cb0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x2111cb0: push   rbx
    0x2111cb1: mov    rbx,rdi
    0x2111cb4: add    DWORD PTR [rbx+0x40],0xffffffff
    0x2111cb8: je     2111cbc
    0x2111cba: pop    rbx
    0x2111cbb: ret
    0x2111cbc: mov    rdi,rbx
    0x2111cbf: call   1e91c40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x2111cc4: mov    rdi,rbx
    0x2111cc7: call   1f67b20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x2111ccc: mov    rdi,rbx
    0x2111ccf: pop    rbx
    0x2111cd0: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2111cb0";
}
// XP2 pending 0x2111ce0
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x2111ce0: push   rbx
    0x2111ce1: mov    rbx,rdi
    0x2111ce4: lea    rdi,[rbx+0x10]
    0x2111ce8: xor    esi,esi
    0x2111cea: call   1e2c910 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::operator=(decltype(nullptr))@plt>
    0x2111cef: mov    rax,QWORD PTR [rbx]
    0x2111cf2: test   rax,rax
    0x2111cf5: je     2111cff
    0x2111cf7: mov    rcx,QWORD PTR [rbx+0x8]
    0x2111cfb: mov    QWORD PTR [rax+0x8],rcx
    0x2111cff: mov    rax,QWORD PTR [rbx+0x8]
    0x2111d03: test   rax,rax
    0x2111d06: je     2111d0e
    0x2111d08: mov    rcx,QWORD PTR [rbx]
    0x2111d0b: mov    QWORD PTR [rax],rcx
    0x2111d0e: xorps  xmm0,xmm0
    0x2111d11: movaps XMMWORD PTR [rbx],xmm0
    0x2111d14: pop    rbx
    0x2111d15: ret
    */
    throw "TODO: reconstruct 0x2111ce0";
}
// XP2 pending 0x2111df0
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x2111df0: push   rbp
    0x2111df1: push   r15
    0x2111df3: push   r14
    0x2111df5: push   rbx
    0x2111df6: push   rax
    0x2111df7: mov    r15,rsi
    0x2111dfa: mov    rbx,rdi
    0x2111dfd: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2111e02: mov    r14d,eax
    0x2111e05: lea    rdx,[rip+0xce9e29]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2111e0c: mov    edi,0x50
    0x2111e11: mov    ecx,0x75
    0x2111e16: mov    r8d,0x33
    0x2111e1c: xor    r9d,r9d
    0x2111e1f: mov    esi,r14d
    0x2111e22: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2111e27: mov    rbp,rax
    0x2111e2a: mov    rdi,rbp
    0x2111e2d: mov    rsi,r15
    0x2111e30: call   1f6dac0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)> const&)@plt>
    0x2111e35: mov    rax,QWORD PTR [rbx+0x8]
    0x2111e39: mov    QWORD PTR [rbp+0x8],rax
    0x2111e3d: mov    QWORD PTR [rbp+0x0],rbx
    0x2111e41: mov    rax,QWORD PTR [rbx+0x8]
    0x2111e45: mov    QWORD PTR [rax],rbp
    0x2111e48: mov    QWORD PTR [rbx+0x8],rbp
    0x2111e4c: mov    rax,rbp
    0x2111e4f: add    rsp,0x8
    0x2111e53: pop    rbx
    0x2111e54: pop    r14
    0x2111e56: pop    r15
    0x2111e58: pop    rbp
    0x2111e59: ret
    0x2111e5a: mov    rbx,rax
    0x2111e5d: lea    rdx,[rip+0xce9dd1]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2111e64: mov    ecx,0x75
    0x2111e69: mov    r8d,0x33
    0x2111e6f: xor    r9d,r9d
    0x2111e72: mov    rdi,rbp
    0x2111e75: mov    esi,r14d
    0x2111e78: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2111e7d: mov    rdi,rbx
    0x2111e80: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2111df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
// XP2 pending 0x2645f30
void GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing() {
    /* XP2 assembly
    0x2645f30: push   rbp
    0x2645f31: push   r14
    0x2645f33: push   rbx
    0x2645f34: sub    rsp,0x30
    0x2645f38: mov    rbx,rdi
    0x2645f3b: cmp    QWORD PTR [rbx+0x8],0x0
    0x2645f40: jne    2645fa7
    0x2645f42: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2645f47: mov    r14d,eax
    0x2645f4a: lea    rdx,[rip+0x7b5ce4]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2645f51: mov    edi,0x50
    0x2645f56: mov    ecx,0x94
    0x2645f5b: mov    r8d,0x33
    0x2645f61: xor    r9d,r9d
    0x2645f64: mov    esi,r14d
    0x2645f67: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2645f6c: mov    rbp,rax
    0x2645f6f: mov    QWORD PTR [rsp+0x20],0x0
    0x2645f78: mov    rsi,rsp
    0x2645f7b: mov    rdi,rbp
    0x2645f7e: call   1ef4a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)> const&)@plt>
    0x2645f83: mov    QWORD PTR [rbx+0x8],rbp
    0x2645f87: mov    rdi,rsp
    0x2645f8a: call   1f56e40 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::~function()@plt>
    0x2645f8f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2645f93: call   1eff9b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x2645f98: mov    rax,QWORD PTR [rbx+0x8]
    0x2645f9c: mov    QWORD PTR [rax],rax
    0x2645f9f: mov    rax,QWORD PTR [rbx+0x8]
    0x2645fa3: mov    QWORD PTR [rax+0x8],rax
    0x2645fa7: add    rsp,0x30
    0x2645fab: pop    rbx
    0x2645fac: pop    r14
    0x2645fae: pop    rbp
    0x2645faf: ret
    0x2645fb0: mov    rbx,rax
    0x2645fb3: mov    rdi,rsp
    0x2645fb6: call   1f56e40 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::~function()@plt>
    0x2645fbb: lea    rdx,[rip+0x7b5c73]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2645fc2: mov    ecx,0x94
    0x2645fc7: mov    r8d,0x33
    0x2645fcd: xor    r9d,r9d
    0x2645fd0: mov    rdi,rbp
    0x2645fd3: mov    esi,r14d
    0x2645fd6: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2645fdb: mov    rdi,rbx
    0x2645fde: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2645f30";
}
// XP2 pending 0x26818c0
GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method) {
    /* XP2 assembly
    0x26818c0: push   r14
    0x26818c2: push   rbx
    0x26818c3: push   rax
    0x26818c4: mov    r14,rsi
    0x26818c7: mov    rbx,rdi
    0x26818ca: call   1e3b2c0 <GameCore::Message::ISignal::ISignal()@plt>
    0x26818cf: mov    rax,QWORD PTR [rip+0x14922c2]        # 3b13b98 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x64a00>
    0x26818d6: add    rax,0x10
    0x26818da: mov    QWORD PTR [rbx],rax
    0x26818dd: mov    QWORD PTR [rbx+0x8],0x0
    0x26818e5: mov    DWORD PTR [rbx+0x10],0x0
    0x26818ec: cmp    QWORD PTR [r14+0x20],0x0
    0x26818f1: je     268190b
    0x26818f3: mov    rdi,rbx
    0x26818f6: call   1ec45d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x26818fb: mov    rdi,QWORD PTR [rbx+0x8]
    0x26818ff: add    rdi,0x10
    0x2681903: mov    rsi,r14
    0x2681906: call   1ee9cb0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::operator=(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)> const&)@plt>
    0x268190b: add    rsp,0x8
    0x268190f: pop    rbx
    0x2681910: pop    r14
    0x2681912: ret
    */
    throw "TODO: reconstruct 0x26818c0";
}
// XP2 pending 0x266d490
GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal() {
    /* XP2 assembly
    0x266d490: push   rbx
    0x266d491: mov    rbx,rdi
    0x266d494: mov    rax,QWORD PTR [rip+0x14a66fd]        # 3b13b98 <vtable for GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x64a00>
    0x266d49b: add    rax,0x10
    0x266d49f: mov    QWORD PTR [rbx],rax
    0x266d4a2: cmp    QWORD PTR [rbx+0x8],0x0
    0x266d4a7: jne    266d4b8
    0x266d4a9: jmp    266d4d2
    0x266d4ab: nop    DWORD PTR [rax+rax*1+0x0]
    0x266d4b0: mov    rdi,rax
    0x266d4b3: call   1f36b20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x266d4b8: mov    rdi,QWORD PTR [rbx+0x8]
    0x266d4bc: mov    rax,QWORD PTR [rdi]
    0x266d4bf: cmp    rax,rdi
    0x266d4c2: jne    266d4b0
    0x266d4c4: call   1e8a480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266d4c9: mov    rdi,QWORD PTR [rbx+0x8]
    0x266d4cd: call   1e8a480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x266d4d2: pop    rbx
    0x266d4d3: ret
    0x266d4d4: mov    rdi,rax
    0x266d4d7: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x266d490";
}
// XP2 pending 0x26457d0
GameCore::Message::Handle GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb) {
    /* XP2 assembly
    0x26457d0: push   r15
    0x26457d2: push   r14
    0x26457d4: push   rbx
    0x26457d5: mov    r14,rdx
    0x26457d8: mov    rbx,rsi
    0x26457db: mov    r15,rdi
    0x26457de: add    DWORD PTR [rbx+0x10],0x1
    0x26457e2: mov    rdi,rbx
    0x26457e5: call   1ec45d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::EnsureRing()@plt>
    0x26457ea: mov    rdi,QWORD PTR [rbx+0x8]
    0x26457ee: mov    rsi,r14
    0x26457f1: call   1eb0830 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)> const&)@plt>
    0x26457f6: mov    rdi,r15
    0x26457f9: mov    rsi,rax
    0x26457fc: mov    rdx,rbx
    0x26457ff: call   1f251a0 <GameCore::Message::Handle::Handle(unsigned long, GameCore::Message::ISignal*)@plt>
    0x2645804: mov    rax,r15
    0x2645807: pop    rbx
    0x2645808: pop    r14
    0x264580a: pop    r15
    0x264580c: ret
    */
    throw "TODO: reconstruct 0x26457d0";
}
// XP2 pending 0x2681920
bool GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle & connection) {
    /* XP2 assembly
    0x2681920: push   r14
    0x2681922: push   rbx
    0x2681923: push   rax
    0x2681924: mov    r14,rdi
    0x2681927: mov    rdi,rsi
    0x268192a: call   1e06bf0 <GameCore::Message::Handle::clear()@plt>
    0x268192f: mov    rbx,rax
    0x2681932: test   rbx,rbx
    0x2681935: je     2681956
    0x2681937: add    DWORD PTR [r14+0x10],0xffffffff
    0x268193c: mov    rdi,rbx
    0x268193f: add    rdi,0x10
    0x2681943: xor    esi,esi
    0x2681945: call   1e0fe10 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::operator=(decltype(nullptr))@plt>
    0x268194a: mov    rdi,rbx
    0x268194d: call   1e8a480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x2681952: mov    al,0x1
    0x2681954: jmp    2681958
    0x2681956: xor    eax,eax
    0x2681958: add    rsp,0x8
    0x268195c: pop    rbx
    0x268195d: pop    r14
    0x268195f: ret
    */
    throw "TODO: reconstruct 0x2681920";
}
// XP2 pending 0x28e0ee0
GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(const GameCore::Player::Instance * args, const GameCore::PlotCoord & args, GameCore::WMDTypes args) {
    /* XP2 assembly
    0x28e0ee0: push   rbp
    0x28e0ee1: push   r15
    0x28e0ee3: push   r14
    0x28e0ee5: push   r13
    0x28e0ee7: push   r12
    0x28e0ee9: push   rbx
    0x28e0eea: push   rax
    0x28e0eeb: mov    r14d,ecx
    0x28e0eee: mov    r15,rdx
    0x28e0ef1: mov    r12,rsi
    0x28e0ef4: mov    rbx,rdi
    0x28e0ef7: mov    rbp,QWORD PTR [rbx+0x8]
    0x28e0efb: test   rbp,rbp
    0x28e0efe: je     28e0f5d
    0x28e0f00: mov    rdi,rbp
    0x28e0f03: call   1eff9b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x28e0f08: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e0f10: cmp    QWORD PTR [rbp+0x30],0x0
    0x28e0f15: je     28e0f33
    0x28e0f17: lea    rdx,[rbp+0x10]
    0x28e0f1b: mov    rdi,rbx
    0x28e0f1e: mov    rsi,rsp
    0x28e0f21: mov    rcx,r12
    0x28e0f24: mov    r8,r15
    0x28e0f27: mov    r9d,r14d
    0x28e0f2a: call   1eea510 <GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::Invoke(GameCore::Message::SignalBase::CollectorDefault<void>&, std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)> const&, GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)@plt>
    0x28e0f2f: test   al,al
    0x28e0f31: je     28e0f52
    0x28e0f33: mov    r13,QWORD PTR [rbp+0x0]
    0x28e0f37: mov    rdi,r13
    0x28e0f3a: call   1eff9b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref()@plt>
    0x28e0f3f: mov    rdi,rbp
    0x28e0f42: call   1e8a480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x28e0f47: mov    rbp,r13
    0x28e0f4a: cmp    r13,QWORD PTR [rbx+0x8]
    0x28e0f4e: jne    28e0f10
    0x28e0f50: jmp    28e0f55
    0x28e0f52: mov    r13,rbp
    0x28e0f55: mov    rdi,r13
    0x28e0f58: call   1e8a480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref()@plt>
    0x28e0f5d: mov    rdi,rsp
    0x28e0f60: call   1f3ad70 <GameCore::Message::SignalBase::CollectorDefault<void>::Result()@plt>
    0x28e0f65: add    rsp,0x8
    0x28e0f69: pop    rbx
    0x28e0f6a: pop    r12
    0x28e0f6c: pop    r13
    0x28e0f6e: pop    r14
    0x28e0f70: pop    r15
    0x28e0f72: pop    rbp
    0x28e0f73: ret
    */
    throw "TODO: reconstruct 0x28e0ee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x2646090
GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x2646090: push   rbx
    0x2646091: mov    rbx,rdi
    0x2646094: lea    rdi,[rbx+0x10]
    0x2646098: xorps  xmm0,xmm0
    0x264609b: movaps XMMWORD PTR [rbx],xmm0
    0x264609e: call   1f15a90 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::function(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)> const&)@plt>
    0x26460a3: mov    DWORD PTR [rbx+0x40],0x1
    0x26460aa: pop    rbx
    0x26460ab: ret
    */
    throw "TODO: reconstruct 0x2646090";
}
// XP2 pending 0x2681bc0
GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x2681bc0: add    rdi,0x10
    0x2681bc4: jmp    1f56e40 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x2681bc0";
}
// XP2 pending 0x26460b0
void GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x26460b0: add    DWORD PTR [rdi+0x40],0x1
    0x26460b4: ret
    */
    throw "TODO: reconstruct 0x26460b0";
}
// XP2 pending 0x2681b50
void GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x2681b50: push   rbx
    0x2681b51: mov    rbx,rdi
    0x2681b54: add    DWORD PTR [rbx+0x40],0xffffffff
    0x2681b58: je     2681b5c
    0x2681b5a: pop    rbx
    0x2681b5b: ret
    0x2681b5c: mov    rdi,rbx
    0x2681b5f: call   1f36b20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x2681b64: mov    rdi,rbx
    0x2681b67: call   1e42e10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x2681b6c: mov    rdi,rbx
    0x2681b6f: pop    rbx
    0x2681b70: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2681b50";
}
// XP2 pending 0x2681b80
void GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x2681b80: push   rbx
    0x2681b81: mov    rbx,rdi
    0x2681b84: lea    rdi,[rbx+0x10]
    0x2681b88: xor    esi,esi
    0x2681b8a: call   1e0fe10 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::operator=(decltype(nullptr))@plt>
    0x2681b8f: mov    rax,QWORD PTR [rbx]
    0x2681b92: test   rax,rax
    0x2681b95: je     2681b9f
    0x2681b97: mov    rcx,QWORD PTR [rbx+0x8]
    0x2681b9b: mov    QWORD PTR [rax+0x8],rcx
    0x2681b9f: mov    rax,QWORD PTR [rbx+0x8]
    0x2681ba3: test   rax,rax
    0x2681ba6: je     2681bae
    0x2681ba8: mov    rcx,QWORD PTR [rbx]
    0x2681bab: mov    QWORD PTR [rax],rcx
    0x2681bae: xorps  xmm0,xmm0
    0x2681bb1: movaps XMMWORD PTR [rbx],xmm0
    0x2681bb4: pop    rbx
    0x2681bb5: ret
    */
    throw "TODO: reconstruct 0x2681b80";
}
// XP2 pending 0x2645ff0
size_t GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x2645ff0: push   rbp
    0x2645ff1: push   r15
    0x2645ff3: push   r14
    0x2645ff5: push   rbx
    0x2645ff6: push   rax
    0x2645ff7: mov    r15,rsi
    0x2645ffa: mov    rbx,rdi
    0x2645ffd: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2646002: mov    r14d,eax
    0x2646005: lea    rdx,[rip+0x7b5c29]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x264600c: mov    edi,0x50
    0x2646011: mov    ecx,0x75
    0x2646016: mov    r8d,0x33
    0x264601c: xor    r9d,r9d
    0x264601f: mov    esi,r14d
    0x2646022: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2646027: mov    rbp,rax
    0x264602a: mov    rdi,rbp
    0x264602d: mov    rsi,r15
    0x2646030: call   1ef4a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)> const&)@plt>
    0x2646035: mov    rax,QWORD PTR [rbx+0x8]
    0x2646039: mov    QWORD PTR [rbp+0x8],rax
    0x264603d: mov    QWORD PTR [rbp+0x0],rbx
    0x2646041: mov    rax,QWORD PTR [rbx+0x8]
    0x2646045: mov    QWORD PTR [rax],rbp
    0x2646048: mov    QWORD PTR [rbx+0x8],rbp
    0x264604c: mov    rax,rbp
    0x264604f: add    rsp,0x8
    0x2646053: pop    rbx
    0x2646054: pop    r14
    0x2646056: pop    r15
    0x2646058: pop    rbp
    0x2646059: ret
    0x264605a: mov    rbx,rax
    0x264605d: lea    rdx,[rip+0x7b5bd1]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2646064: mov    ecx,0x75
    0x2646069: mov    r8d,0x33
    0x264606f: xor    r9d,r9d
    0x2646072: mov    rdi,rbp
    0x2646075: mov    esi,r14d
    0x2646078: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x264607d: mov    rdi,rbx
    0x2646080: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2645ff0";
}
#endif // XP2 scaffold
