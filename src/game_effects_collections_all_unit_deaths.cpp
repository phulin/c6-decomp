
#if 0 // XP2 scaffold
// GameEffects::Collections::AllUnitDeaths
// XP2 pending 0x245afe0
GameEffects::Collections::AllUnitDeaths::AllUnitDeaths() {
    /* XP2 assembly
    0x245afe0: push   r14
    0x245afe2: push   rbx
    0x245afe3: push   rax
    0x245afe4: mov    rbx,rdi
    0x245afe7: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x245afec: mov    rax,QWORD PTR [rip+0x16aeb55]        # 3b09b48 <vtable for GameEffects::Collections::AllUnitDeaths+0xe0bc0>
    0x245aff3: add    rax,0x10
    0x245aff7: mov    QWORD PTR [rbx],rax
    0x245affa: lea    rdi,[rbx+0x58]
    0x245affe: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245b003: add    rsp,0x8
    0x245b007: pop    rbx
    0x245b008: pop    r14
    0x245b00a: ret
    0x245b00b: mov    r14,rax
    0x245b00e: mov    rdi,rbx
    0x245b011: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x245b016: mov    rdi,r14
    0x245b019: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245afe0";
}
// XP2 pending 0x233f110
GameEffects::Collections::AllUnitDeaths::~AllUnitDeaths() {
    /* XP2 assembly
    0x233f110: push   r15
    0x233f112: push   r14
    0x233f114: push   rbx
    0x233f115: mov    rbx,rdi
    0x233f118: mov    rax,QWORD PTR [rip+0x17caa29]        # 3b09b48 <vtable for GameEffects::Collections::AllUnitDeaths+0xe0bc0>
    0x233f11f: add    rax,0x10
    0x233f123: mov    QWORD PTR [rbx],rax
    0x233f126: lea    r14,[rbx+0x58]
    0x233f12a: mov    rdi,r14
    0x233f12d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233f132: mov    rdi,r14
    0x233f135: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f13a: mov    rdi,rbx
    0x233f13d: pop    rbx
    0x233f13e: pop    r14
    0x233f140: pop    r15
    0x233f142: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233f147: mov    r15,rax
    0x233f14a: mov    rdi,r14
    0x233f14d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f152: mov    rdi,rbx
    0x233f155: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233f15a: mov    rdi,r15
    0x233f15d: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x233f110";
}
// XP2 pending 0x233f170
GameEffects::Collections::AllUnitDeaths::~AllUnitDeaths() {
    /* XP2 assembly
    0x233f170: push   rbx
    0x233f171: mov    rbx,rdi
    0x233f174: call   1ed2180 <GameEffects::Collections::AllUnitDeaths::~AllUnitDeaths()@plt>
    0x233f179: mov    rdi,rbx
    0x233f17c: pop    rbx
    0x233f17d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x233f170";
}
// XP2 pending 0x233f190
const char * GameEffects::Collections::AllUnitDeaths::GetTypeName() {
    /* XP2 assembly
    0x233f190: lea    rax,[rip+0xb57ac0]        # 2e96c57 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1527>
    0x233f197: ret
    */
    throw "TODO: reconstruct 0x233f190";
}
// XP2 pending 0x233f1a0
void GameEffects::Collections::AllUnitDeaths::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x233f1a0: ret
    */
    throw "TODO: reconstruct 0x233f1a0";
}
// XP2 pending 0x233f1b0
bool GameEffects::Collections::AllUnitDeaths::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x233f1b0: push   rbp
    0x233f1b1: push   r15
    0x233f1b3: push   r14
    0x233f1b5: push   rbx
    0x233f1b6: sub    rsp,0x18
    0x233f1ba: mov    rbx,rsi
    0x233f1bd: call   1e15c20 <GameCore::Game::Stats::Get()@plt>
    0x233f1c2: mov    rdi,rax
    0x233f1c5: call   1e738a0 <GameCore::Game::Stats::GetNumUnitsKilled() const@plt>
    0x233f1ca: test   eax,eax
    0x233f1cc: js     233f234
    0x233f1ce: lea    r14,[rbx+0x10]
    0x233f1d2: mov    ebp,0xffffffff
    0x233f1d7: lea    r15,[rsp+0x8]
    0x233f1dc: nop    DWORD PTR [rax+0x0]
    0x233f1e0: add    ebp,0x1
    0x233f1e3: xor    esi,esi
    0x233f1e5: mov    rdi,r15
    0x233f1e8: mov    edx,ebp
    0x233f1ea: call   1f86e70 <GameEffects::MakeObject(GameCore::Combat::Results const*, int)@plt>
    0x233f1ef: mov    rsi,QWORD PTR [rbx+0x8]
    0x233f1f3: cmp    rsi,QWORD PTR [rbx+0x10]
    0x233f1f7: jae    233f210
    0x233f1f9: mov    rdi,r14
    0x233f1fc: mov    rdx,r15
    0x233f1ff: call   1e618d0 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::construct<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>*, std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x233f204: add    QWORD PTR [rbx+0x8],0x10
    0x233f209: jmp    233f21b
    0x233f20b: nop    DWORD PTR [rax+rax*1+0x0]
    0x233f210: mov    rdi,rbx
    0x233f213: mov    rsi,r15
    0x233f216: call   1ebc810 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::__push_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x233f21b: mov    rdi,r15
    0x233f21e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233f223: call   1e15c20 <GameCore::Game::Stats::Get()@plt>
    0x233f228: mov    rdi,rax
    0x233f22b: call   1e738a0 <GameCore::Game::Stats::GetNumUnitsKilled() const@plt>
    0x233f230: cmp    ebp,eax
    0x233f232: jl     233f1e0
    0x233f234: mov    al,0x1
    0x233f236: add    rsp,0x18
    0x233f23a: pop    rbx
    0x233f23b: pop    r14
    0x233f23d: pop    r15
    0x233f23f: pop    rbp
    0x233f240: ret
    0x233f241: mov    rbx,rax
    0x233f244: lea    rdi,[rsp+0x8]
    0x233f249: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233f24e: mov    rdi,rbx
    0x233f251: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233f1b0";
}
// XP2 pending 0x233f290
bool GameEffects::Collections::AllUnitDeaths::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x233f290: push   r15
    0x233f292: push   r14
    0x233f294: push   rbx
    0x233f295: sub    rsp,0x40
    0x233f299: mov    rbx,rdi
    0x233f29c: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x233f2a1: lea    r14,[rax+0x4c8]
    0x233f2a8: lea    r15,[rsp+0x10]
    0x233f2ad: mov    rdi,r15
    0x233f2b0: mov    rsi,rbx
    0x233f2b3: call   233f320 <std::__1::function<void (GameCore::Combat::Results const&)>::function<GameEffects::Collections::AllUnitDeaths::OnInitialize(GameEffects::CollectionParameters const&)::$_35, void>(GameEffects::Collections::AllUnitDeaths::OnInitialize(GameEffects::CollectionParameters const&)::$_35)>
    0x233f2b8: mov    rdi,rsp
    0x233f2bb: mov    rsi,r14
    0x233f2be: mov    rdx,r15
    0x233f2c1: call   1ef0b00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Combat::Results const&)>)@plt>
    0x233f2c6: add    rbx,0x58
    0x233f2ca: mov    rsi,rsp
    0x233f2cd: mov    rdi,rbx
    0x233f2d0: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x233f2d5: mov    rdi,rsp
    0x233f2d8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f2dd: lea    rdi,[rsp+0x10]
    0x233f2e2: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x233f2e7: mov    al,0x1
    0x233f2e9: add    rsp,0x40
    0x233f2ed: pop    rbx
    0x233f2ee: pop    r14
    0x233f2f0: pop    r15
    0x233f2f2: ret
    0x233f2f3: mov    rbx,rax
    0x233f2f6: mov    rdi,rsp
    0x233f2f9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f2fe: jmp    233f303
    0x233f300: mov    rbx,rax
    0x233f303: lea    rdi,[rsp+0x10]
    0x233f308: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x233f30d: mov    rdi,rbx
    0x233f310: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233f290";
}
#endif // XP2 scaffold
