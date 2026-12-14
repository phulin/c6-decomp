
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Command::BlockCommand
// XP2 pending 0x2d5d6b0
GameCore::WorldBuilder::Command::BlockCommand::~BlockCommand() {
    /* XP2 assembly
    0x2d5d6b0: mov    rax,QWORD PTR [rip+0xdab9d9]        # 3b09090 <vtable for GameCore::WorldBuilder::Command::BlockCommand+0x11818>
    0x2d5d6b7: add    rax,0x10
    0x2d5d6bb: mov    QWORD PTR [rdi],rax
    0x2d5d6be: add    rdi,0x8
    0x2d5d6c2: jmp    1f5d3d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::~ListBase()@plt>
    */
    throw "TODO: reconstruct 0x2d5d6b0";
}
// XP2 pending 0x2d5d6d0
GameCore::WorldBuilder::Command::BlockCommand::~BlockCommand() {
    /* XP2 assembly
    0x2d5d6d0: push   rbx
    0x2d5d6d1: mov    rbx,rdi
    0x2d5d6d4: call   1e6ee60 <GameCore::WorldBuilder::Command::BlockCommand::~BlockCommand()@plt>
    0x2d5d6d9: mov    rdi,rbx
    0x2d5d6dc: pop    rbx
    0x2d5d6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d5d6d0";
}
// XP2 pending 0x2d5d6f0
uint GameCore::WorldBuilder::Command::BlockCommand::GetType() const {
    /* XP2 assembly
    0x2d5d6f0: mov    eax,0x16244647
    0x2d5d6f5: ret
    */
    throw "TODO: reconstruct 0x2d5d6f0";
}
// XP2 pending 0x2d5cd40
GameCore::WorldBuilder::Command::BlockCommand::BlockCommand() {
    /* XP2 assembly
    0x2d5cd40: push   rbx
    0x2d5cd41: mov    rbx,rdi
    0x2d5cd44: call   1f2b5e0 <GameCore::WorldBuilder::Command::Instance::Instance()@plt>
    0x2d5cd49: mov    rax,QWORD PTR [rip+0xdac340]        # 3b09090 <vtable for GameCore::WorldBuilder::Command::BlockCommand+0x11818>
    0x2d5cd50: add    rax,0x10
    0x2d5cd54: mov    QWORD PTR [rbx],rax
    0x2d5cd57: lea    rdi,[rbx+0x8]
    0x2d5cd5b: call   1f49590 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::list()@plt>
    0x2d5cd60: mov    WORD PTR [rbx+0x20],0x100
    0x2d5cd66: pop    rbx
    0x2d5cd67: ret
    */
    throw "TODO: reconstruct 0x2d5cd40";
}
// XP2 pending 0x2d5cd70
const char * GameCore::WorldBuilder::Command::BlockCommand::GetName() const {
    /* XP2 assembly
    0x2d5cd70: lea    rax,[rip+0x22cb1b]        # 2f89892 <typeinfo name for GameCore::WorldBuilder::City::PopulationHandler+0x32>
    0x2d5cd77: ret
    */
    throw "TODO: reconstruct 0x2d5cd70";
}
// XP2 pending 0x2d5cd80
bool GameCore::WorldBuilder::Command::BlockCommand::CanUndo() const {
    /* XP2 assembly
    0x2d5cd80: mov    al,BYTE PTR [rdi+0x21]
    0x2d5cd83: ret
    */
    throw "TODO: reconstruct 0x2d5cd80";
}
// XP2 pending 0x2d5cd90
bool GameCore::WorldBuilder::Command::BlockCommand::Undo() {
    /* XP2 assembly
    0x2d5cd90: push   r15
    0x2d5cd92: push   r14
    0x2d5cd94: push   r12
    0x2d5cd96: push   rbx
    0x2d5cd97: sub    rsp,0x18
    0x2d5cd9b: mov    r14,rdi
    0x2d5cd9e: add    r14,0x8
    0x2d5cda2: lea    r15,[rsp+0x10]
    0x2d5cda7: mov    rdi,r15
    0x2d5cdaa: mov    rsi,r14
    0x2d5cdad: call   1edbb20 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::begin()@plt>
    0x2d5cdb2: lea    rbx,[rsp+0x8]
    0x2d5cdb7: mov    rdi,rbx
    0x2d5cdba: mov    rsi,r14
    0x2d5cdbd: call   1e5da20 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::end()@plt>
    0x2d5cdc2: mov    rdi,r15
    0x2d5cdc5: mov    rsi,rbx
    0x2d5cdc8: call   1ecdba0 <bool eastl::operator!=<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>(eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&, eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&)@plt>
    0x2d5cdcd: mov    bl,0x1
    0x2d5cdcf: test   al,al
    0x2d5cdd1: je     2d5ce15
    0x2d5cdd3: mov    bl,0x1
    0x2d5cdd5: lea    r15,[rsp+0x10]
    0x2d5cdda: lea    r12,[rsp+0x8]
    0x2d5cddf: nop
    0x2d5cde0: mov    rdi,r15
    0x2d5cde3: call   1edcbd0 <eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>::operator*() const@plt>
    0x2d5cde8: mov    rdi,QWORD PTR [rax]
    0x2d5cdeb: mov    rax,QWORD PTR [rdi]
    0x2d5cdee: call   QWORD PTR [rax+0x28]
    0x2d5cdf1: and    bl,al
    0x2d5cdf3: mov    rdi,r15
    0x2d5cdf6: call   1e3d110 <eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>::operator++()@plt>
    0x2d5cdfb: mov    rdi,r12
    0x2d5cdfe: mov    rsi,r14
    0x2d5ce01: call   1e5da20 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::end()@plt>
    0x2d5ce06: mov    rdi,r15
    0x2d5ce09: mov    rsi,r12
    0x2d5ce0c: call   1ecdba0 <bool eastl::operator!=<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>(eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&, eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&)@plt>
    0x2d5ce11: test   al,al
    0x2d5ce13: jne    2d5cde0
    0x2d5ce15: mov    eax,ebx
    0x2d5ce17: add    rsp,0x18
    0x2d5ce1b: pop    rbx
    0x2d5ce1c: pop    r12
    0x2d5ce1e: pop    r14
    0x2d5ce20: pop    r15
    0x2d5ce22: ret
    */
    throw "TODO: reconstruct 0x2d5cd90";
}
// XP2 pending 0x2d5ce30
bool GameCore::WorldBuilder::Command::BlockCommand::CanRedo() const {
    /* XP2 assembly
    0x2d5ce30: push   r15
    0x2d5ce32: push   r14
    0x2d5ce34: push   rbx
    0x2d5ce35: sub    rsp,0x10
    0x2d5ce39: mov    r14,rdi
    0x2d5ce3c: add    r14,0x8
    0x2d5ce40: mov    rdi,r14
    0x2d5ce43: call   1e9bb30 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::begin() const@plt>
    0x2d5ce48: mov    QWORD PTR [rsp+0x8],rax
    0x2d5ce4d: mov    rdi,r14
    0x2d5ce50: call   1e53870 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::end() const@plt>
    0x2d5ce55: mov    QWORD PTR [rsp],rax
    0x2d5ce59: lea    rdi,[rsp+0x8]
    0x2d5ce5e: mov    rsi,rsp
    0x2d5ce61: call   1ea0ad0 <bool eastl::operator!=<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&>(eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&> const&, eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&> const&)@plt>
    0x2d5ce66: test   al,al
    0x2d5ce68: je     2d5ceb8
    0x2d5ce6a: lea    rbx,[rsp+0x8]
    0x2d5ce6f: mov    r15,rsp
    0x2d5ce72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d5ce80: mov    rdi,rbx
    0x2d5ce83: call   1f57c60 <eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&>::operator*() const@plt>
    0x2d5ce88: mov    rdi,QWORD PTR [rax]
    0x2d5ce8b: mov    rax,QWORD PTR [rdi]
    0x2d5ce8e: call   QWORD PTR [rax+0x30]
    0x2d5ce91: test   al,al
    0x2d5ce93: je     2d5cebc
    0x2d5ce95: mov    rdi,rbx
    0x2d5ce98: call   1fa8f00 <eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&>::operator++()@plt>
    0x2d5ce9d: mov    rdi,r14
    0x2d5cea0: call   1e53870 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::end() const@plt>
    0x2d5cea5: mov    QWORD PTR [rsp],rax
    0x2d5cea9: mov    rdi,rbx
    0x2d5ceac: mov    rsi,r15
    0x2d5ceaf: call   1ea0ad0 <bool eastl::operator!=<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&>(eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&> const&, eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&> const&)@plt>
    0x2d5ceb4: test   al,al
    0x2d5ceb6: jne    2d5ce80
    0x2d5ceb8: mov    al,0x1
    0x2d5ceba: jmp    2d5cebe
    0x2d5cebc: xor    eax,eax
    0x2d5cebe: add    rsp,0x10
    0x2d5cec2: pop    rbx
    0x2d5cec3: pop    r14
    0x2d5cec5: pop    r15
    0x2d5cec7: ret
    */
    throw "TODO: reconstruct 0x2d5ce30";
}
// XP2 pending 0x2d5ced0
bool GameCore::WorldBuilder::Command::BlockCommand::Redo() {
    /* XP2 assembly
    0x2d5ced0: push   r15
    0x2d5ced2: push   r14
    0x2d5ced4: push   r12
    0x2d5ced6: push   rbx
    0x2d5ced7: sub    rsp,0x18
    0x2d5cedb: mov    r14,rdi
    0x2d5cede: add    r14,0x8
    0x2d5cee2: lea    r15,[rsp+0x10]
    0x2d5cee7: mov    rdi,r15
    0x2d5ceea: mov    rsi,r14
    0x2d5ceed: call   1ed5500 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::rbegin()@plt>
    0x2d5cef2: lea    rbx,[rsp+0x8]
    0x2d5cef7: mov    rdi,rbx
    0x2d5cefa: mov    rsi,r14
    0x2d5cefd: call   1e33210 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::rend()@plt>
    0x2d5cf02: mov    rdi,r15
    0x2d5cf05: mov    rsi,rbx
    0x2d5cf08: call   1e5cc30 <bool eastl::operator!=<eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>, eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> >(eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> > const&, eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> > const&)@plt>
    0x2d5cf0d: mov    bl,0x1
    0x2d5cf0f: test   al,al
    0x2d5cf11: je     2d5cf55
    0x2d5cf13: mov    bl,0x1
    0x2d5cf15: lea    r15,[rsp+0x10]
    0x2d5cf1a: lea    r12,[rsp+0x8]
    0x2d5cf1f: nop
    0x2d5cf20: mov    rdi,r15
    0x2d5cf23: call   1e2ea10 <eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> >::operator*() const@plt>
    0x2d5cf28: mov    rdi,QWORD PTR [rax]
    0x2d5cf2b: mov    rax,QWORD PTR [rdi]
    0x2d5cf2e: call   QWORD PTR [rax+0x38]
    0x2d5cf31: and    bl,al
    0x2d5cf33: mov    rdi,r15
    0x2d5cf36: call   1e57940 <eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> >::operator++()@plt>
    0x2d5cf3b: mov    rdi,r12
    0x2d5cf3e: mov    rsi,r14
    0x2d5cf41: call   1e33210 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::rend()@plt>
    0x2d5cf46: mov    rdi,r15
    0x2d5cf49: mov    rsi,r12
    0x2d5cf4c: call   1e5cc30 <bool eastl::operator!=<eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>, eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> >(eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> > const&, eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> > const&)@plt>
    0x2d5cf51: test   al,al
    0x2d5cf53: jne    2d5cf20
    0x2d5cf55: mov    eax,ebx
    0x2d5cf57: add    rsp,0x18
    0x2d5cf5b: pop    rbx
    0x2d5cf5c: pop    r12
    0x2d5cf5e: pop    r14
    0x2d5cf60: pop    r15
    0x2d5cf62: ret
    */
    throw "TODO: reconstruct 0x2d5ced0";
}
// XP2 pending 0x2d5d600
bool GameCore::WorldBuilder::Command::BlockCommand::IsClosed() const {
    /* XP2 assembly
    0x2d5d600: mov    al,BYTE PTR [rdi+0x20]
    0x2d5d603: ret
    */
    throw "TODO: reconstruct 0x2d5d600";
}
// XP2 pending 0x2d5cf70
void GameCore::WorldBuilder::Command::BlockCommand::SetClosed(bool bState) {
    /* XP2 assembly
    0x2d5cf70: mov    BYTE PTR [rdi+0x20],sil
    0x2d5cf74: ret
    */
    throw "TODO: reconstruct 0x2d5cf70";
}
// XP2 pending 0x2d5cf80
void GameCore::WorldBuilder::Command::BlockCommand::Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance) {
    /* XP2 assembly
    0x2d5cf80: push   r14
    0x2d5cf82: push   rbx
    0x2d5cf83: push   rax
    0x2d5cf84: mov    r14,rsi
    0x2d5cf87: mov    rbx,rdi
    0x2d5cf8a: mov    rdi,QWORD PTR [r14]
    0x2d5cf8d: mov    rax,QWORD PTR [rdi]
    0x2d5cf90: call   QWORD PTR [rax+0x20]
    0x2d5cf93: and    BYTE PTR [rbx+0x21],al
    0x2d5cf96: add    rbx,0x8
    0x2d5cf9a: mov    rdi,rbx
    0x2d5cf9d: mov    rsi,r14
    0x2d5cfa0: add    rsp,0x8
    0x2d5cfa4: pop    rbx
    0x2d5cfa5: pop    r14
    0x2d5cfa7: jmp    1f253e0 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::push_front(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&)@plt>
    */
    throw "TODO: reconstruct 0x2d5cf80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Command::Manager
// XP2 pending 0x2d5cfb0
GameCore::WorldBuilder::Command::Manager::Manager() {
    /* XP2 assembly
    0x2d5cfb0: push   r14
    0x2d5cfb2: push   rbx
    0x2d5cfb3: push   rax
    0x2d5cfb4: mov    rbx,rdi
    0x2d5cfb7: call   1f49590 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::list()@plt>
    0x2d5cfbc: lea    rdi,[rbx+0x18]
    0x2d5cfc0: call   1f49590 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::list()@plt>
    0x2d5cfc5: mov    DWORD PTR [rbx+0x30],0x0
    0x2d5cfcc: add    rsp,0x8
    0x2d5cfd0: pop    rbx
    0x2d5cfd1: pop    r14
    0x2d5cfd3: ret
    0x2d5cfd4: mov    r14,rax
    0x2d5cfd7: mov    rdi,rbx
    0x2d5cfda: call   1f5d3d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::~ListBase()@plt>
    0x2d5cfdf: mov    rdi,r14
    0x2d5cfe2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5cfb0";
}
// XP2 pending 0x2d5cff0
GameCore::WorldBuilder::Command::Manager::~Manager() {
    /* XP2 assembly
    0x2d5cff0: push   r14
    0x2d5cff2: push   rbx
    0x2d5cff3: push   rax
    0x2d5cff4: mov    rbx,rdi
    0x2d5cff7: call   1ea19b0 <GameCore::WorldBuilder::Command::Manager::Uninitialize()@plt>
    0x2d5cffc: lea    rdi,[rbx+0x18]
    0x2d5d000: call   1f5d3d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::~ListBase()@plt>
    0x2d5d005: mov    rdi,rbx
    0x2d5d008: add    rsp,0x8
    0x2d5d00c: pop    rbx
    0x2d5d00d: pop    r14
    0x2d5d00f: jmp    1f5d3d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::~ListBase()@plt>
    0x2d5d014: mov    r14,rax
    0x2d5d017: lea    rdi,[rbx+0x18]
    0x2d5d01b: call   1f5d3d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::~ListBase()@plt>
    0x2d5d020: mov    rdi,rbx
    0x2d5d023: call   1f5d3d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::~ListBase()@plt>
    0x2d5d028: mov    rdi,r14
    0x2d5d02b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2d5cff0";
}
// XP2 pending 0x2d5d050
void GameCore::WorldBuilder::Command::Manager::Initialize() {
    /* XP2 assembly
    0x2d5d050: ret
    */
    throw "TODO: reconstruct 0x2d5d050";
}
// XP2 pending 0x2d5d030
void GameCore::WorldBuilder::Command::Manager::Uninitialize() {
    /* XP2 assembly
    0x2d5d030: push   rbx
    0x2d5d031: mov    rbx,rdi
    0x2d5d034: mov    DWORD PTR [rbx+0x30],0x0
    0x2d5d03b: call   1fa3ce0 <GameCore::WorldBuilder::Command::Manager::ClearRedo()@plt>
    0x2d5d040: mov    rdi,rbx
    0x2d5d043: pop    rbx
    0x2d5d044: jmp    1ef4800 <GameCore::WorldBuilder::Command::Manager::ClearUndo()@plt>
    */
    throw "TODO: reconstruct 0x2d5d030";
}
// XP2 pending 0x2d61550
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes &, GameCore::ContinentTypes &, GameCore::Map::Plot::Instance *&>(GameCore::TerrainTypes & args, GameCore::ContinentTypes & args, GameCore::Map::Plot::Instance *& args) {
    /* XP2 assembly
    0x2d61550: push   rbp
    0x2d61551: push   r15
    0x2d61553: push   r14
    0x2d61555: push   r13
    0x2d61557: push   r12
    0x2d61559: push   rbx
    0x2d6155a: sub    rsp,0x28
    0x2d6155e: mov    r12,rcx
    0x2d61561: mov    r13,rdx
    0x2d61564: mov    rbp,rsi
    0x2d61567: mov    r14,rdi
    0x2d6156a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6156f: mov    r15d,eax
    0x2d61572: lea    rdx,[rip+0x228e71]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d61579: mov    edi,0x18
    0x2d6157e: mov    ecx,0x4c
    0x2d61583: mov    r8d,0x33
    0x2d61589: xor    r9d,r9d
    0x2d6158c: mov    esi,r15d
    0x2d6158f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d61594: mov    rbx,rax
    0x2d61597: mov    esi,DWORD PTR [rbp+0x0]
    0x2d6159a: mov    edx,DWORD PTR [r13+0x0]
    0x2d6159e: mov    rcx,QWORD PTR [r12]
    0x2d615a2: mov    rdi,rbx
    0x2d615a5: call   1e70490 <GameCore::WorldBuilder::Map::CommandSetTerrain::CommandSetTerrain(GameCore::TerrainTypes, GameCore::ContinentTypes, GameCore::Map::Plot::Instance*)@plt>
    0x2d615aa: lea    rdi,[rsp+0x8]
    0x2d615af: xor    edx,edx
    0x2d615b1: mov    rsi,rbx
    0x2d615b4: call   1fb5080 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::Map::CommandSetTerrain>(GameCore::WorldBuilder::Map::CommandSetTerrain*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::Map::CommandSetTerrain*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d615b9: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d615be: mov    rax,QWORD PTR [rdi]
    0x2d615c1: call   QWORD PTR [rax+0x38]
    0x2d615c4: test   al,al
    0x2d615c6: je     2d61605
    0x2d615c8: mov    rax,QWORD PTR [rsp+0x8]
    0x2d615cd: mov    QWORD PTR [rsp+0x18],rax
    0x2d615d2: mov    rax,QWORD PTR [rsp+0x10]
    0x2d615d7: mov    QWORD PTR [rsp+0x20],rax
    0x2d615dc: test   rax,rax
    0x2d615df: je     2d615ea
    0x2d615e1: lock add QWORD PTR [rax+0x8],0x1
    0x2d615ea: lea    rsi,[rsp+0x18]
    0x2d615ef: mov    rdi,r14
    0x2d615f2: call   1f4d2f0 <GameCore::WorldBuilder::Command::Manager::Add(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>)@plt>
    0x2d615f7: lea    rdi,[rsp+0x18]
    0x2d615fc: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61601: mov    bl,0x1
    0x2d61603: jmp    2d61607
    0x2d61605: xor    ebx,ebx
    0x2d61607: lea    rdi,[rsp+0x8]
    0x2d6160c: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61611: mov    eax,ebx
    0x2d61613: add    rsp,0x28
    0x2d61617: pop    rbx
    0x2d61618: pop    r12
    0x2d6161a: pop    r13
    0x2d6161c: pop    r14
    0x2d6161e: pop    r15
    0x2d61620: pop    rbp
    0x2d61621: ret
    0x2d61622: mov    r14,rax
    0x2d61625: lea    rdi,[rsp+0x18]
    0x2d6162a: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d6162f: jmp    2d61634
    0x2d61631: mov    r14,rax
    0x2d61634: lea    rdi,[rsp+0x8]
    0x2d61639: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d6163e: mov    rdi,r14
    0x2d61641: call   1f76d40 <_Unwind_Resume@plt>
    0x2d61646: mov    r14,rax
    0x2d61649: lea    rdx,[rip+0x228d9a]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d61650: mov    ecx,0x4c
    0x2d61655: mov    r8d,0x33
    0x2d6165b: xor    r9d,r9d
    0x2d6165e: mov    rdi,rbx
    0x2d61661: mov    esi,r15d
    0x2d61664: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d61669: mov    rdi,r14
    0x2d6166c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d61550";
}
// XP2 pending 0x2d61680
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes, GameCore::ContinentTypes &, GameCore::Map::Plot::Instance *&>(GameCore::TerrainTypes && args, GameCore::ContinentTypes & args, GameCore::Map::Plot::Instance *& args) {
    /* XP2 assembly
    0x2d61680: push   rbp
    0x2d61681: push   r15
    0x2d61683: push   r14
    0x2d61685: push   r13
    0x2d61687: push   r12
    0x2d61689: push   rbx
    0x2d6168a: sub    rsp,0x28
    0x2d6168e: mov    r12,rcx
    0x2d61691: mov    r13,rdx
    0x2d61694: mov    rbp,rsi
    0x2d61697: mov    r14,rdi
    0x2d6169a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6169f: mov    r15d,eax
    0x2d616a2: lea    rdx,[rip+0x228d41]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d616a9: mov    edi,0x18
    0x2d616ae: mov    ecx,0x4c
    0x2d616b3: mov    r8d,0x33
    0x2d616b9: xor    r9d,r9d
    0x2d616bc: mov    esi,r15d
    0x2d616bf: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d616c4: mov    rbx,rax
    0x2d616c7: mov    esi,DWORD PTR [rbp+0x0]
    0x2d616ca: mov    edx,DWORD PTR [r13+0x0]
    0x2d616ce: mov    rcx,QWORD PTR [r12]
    0x2d616d2: mov    rdi,rbx
    0x2d616d5: call   1e70490 <GameCore::WorldBuilder::Map::CommandSetTerrain::CommandSetTerrain(GameCore::TerrainTypes, GameCore::ContinentTypes, GameCore::Map::Plot::Instance*)@plt>
    0x2d616da: lea    rdi,[rsp+0x8]
    0x2d616df: xor    edx,edx
    0x2d616e1: mov    rsi,rbx
    0x2d616e4: call   1fb5080 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::Map::CommandSetTerrain>(GameCore::WorldBuilder::Map::CommandSetTerrain*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::Map::CommandSetTerrain*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d616e9: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d616ee: mov    rax,QWORD PTR [rdi]
    0x2d616f1: call   QWORD PTR [rax+0x38]
    0x2d616f4: test   al,al
    0x2d616f6: je     2d61735
    0x2d616f8: mov    rax,QWORD PTR [rsp+0x8]
    0x2d616fd: mov    QWORD PTR [rsp+0x18],rax
    0x2d61702: mov    rax,QWORD PTR [rsp+0x10]
    0x2d61707: mov    QWORD PTR [rsp+0x20],rax
    0x2d6170c: test   rax,rax
    0x2d6170f: je     2d6171a
    0x2d61711: lock add QWORD PTR [rax+0x8],0x1
    0x2d6171a: lea    rsi,[rsp+0x18]
    0x2d6171f: mov    rdi,r14
    0x2d61722: call   1f4d2f0 <GameCore::WorldBuilder::Command::Manager::Add(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>)@plt>
    0x2d61727: lea    rdi,[rsp+0x18]
    0x2d6172c: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61731: mov    bl,0x1
    0x2d61733: jmp    2d61737
    0x2d61735: xor    ebx,ebx
    0x2d61737: lea    rdi,[rsp+0x8]
    0x2d6173c: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61741: mov    eax,ebx
    0x2d61743: add    rsp,0x28
    0x2d61747: pop    rbx
    0x2d61748: pop    r12
    0x2d6174a: pop    r13
    0x2d6174c: pop    r14
    0x2d6174e: pop    r15
    0x2d61750: pop    rbp
    0x2d61751: ret
    0x2d61752: mov    r14,rax
    0x2d61755: lea    rdi,[rsp+0x18]
    0x2d6175a: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d6175f: jmp    2d61764
    0x2d61761: mov    r14,rax
    0x2d61764: lea    rdi,[rsp+0x8]
    0x2d61769: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d6176e: mov    rdi,r14
    0x2d61771: call   1f76d40 <_Unwind_Resume@plt>
    0x2d61776: mov    r14,rax
    0x2d61779: lea    rdx,[rip+0x228c6a]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d61780: mov    ecx,0x4c
    0x2d61785: mov    r8d,0x33
    0x2d6178b: xor    r9d,r9d
    0x2d6178e: mov    rdi,rbx
    0x2d61791: mov    esi,r15d
    0x2d61794: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d61799: mov    rdi,r14
    0x2d6179c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d61680";
}
// XP2 pending 0x2d617b0
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetFeature, GameCore::FeatureTypes &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(GameCore::FeatureTypes & args, GameCore::DirectionTypes & args, GameCore::Map::Plot::Instance *& args) {
    /* XP2 assembly
    0x2d617b0: push   rbp
    0x2d617b1: push   r15
    0x2d617b3: push   r14
    0x2d617b5: push   r13
    0x2d617b7: push   r12
    0x2d617b9: push   rbx
    0x2d617ba: sub    rsp,0x28
    0x2d617be: mov    r12,rcx
    0x2d617c1: mov    r13,rdx
    0x2d617c4: mov    rbp,rsi
    0x2d617c7: mov    r14,rdi
    0x2d617ca: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d617cf: mov    r15d,eax
    0x2d617d2: lea    rdx,[rip+0x228c11]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d617d9: mov    edi,0x60
    0x2d617de: mov    ecx,0x4c
    0x2d617e3: mov    r8d,0x33
    0x2d617e9: xor    r9d,r9d
    0x2d617ec: mov    esi,r15d
    0x2d617ef: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d617f4: mov    rbx,rax
    0x2d617f7: mov    esi,DWORD PTR [rbp+0x0]
    0x2d617fa: mov    edx,DWORD PTR [r13+0x0]
    0x2d617fe: mov    rcx,QWORD PTR [r12]
    0x2d61802: mov    rdi,rbx
    0x2d61805: call   1e55d80 <GameCore::WorldBuilder::Map::CommandSetFeature::CommandSetFeature(GameCore::FeatureTypes, GameCore::DirectionTypes, GameCore::Map::Plot::Instance*)@plt>
    0x2d6180a: lea    rdi,[rsp+0x8]
    0x2d6180f: xor    edx,edx
    0x2d61811: mov    rsi,rbx
    0x2d61814: call   1f85800 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::Map::CommandSetFeature>(GameCore::WorldBuilder::Map::CommandSetFeature*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::Map::CommandSetFeature*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d61819: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d6181e: mov    rax,QWORD PTR [rdi]
    0x2d61821: call   QWORD PTR [rax+0x38]
    0x2d61824: test   al,al
    0x2d61826: je     2d61865
    0x2d61828: mov    rax,QWORD PTR [rsp+0x8]
    0x2d6182d: mov    QWORD PTR [rsp+0x18],rax
    0x2d61832: mov    rax,QWORD PTR [rsp+0x10]
    0x2d61837: mov    QWORD PTR [rsp+0x20],rax
    0x2d6183c: test   rax,rax
    0x2d6183f: je     2d6184a
    0x2d61841: lock add QWORD PTR [rax+0x8],0x1
    0x2d6184a: lea    rsi,[rsp+0x18]
    0x2d6184f: mov    rdi,r14
    0x2d61852: call   1f4d2f0 <GameCore::WorldBuilder::Command::Manager::Add(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>)@plt>
    0x2d61857: lea    rdi,[rsp+0x18]
    0x2d6185c: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61861: mov    bl,0x1
    0x2d61863: jmp    2d61867
    0x2d61865: xor    ebx,ebx
    0x2d61867: lea    rdi,[rsp+0x8]
    0x2d6186c: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61871: mov    eax,ebx
    0x2d61873: add    rsp,0x28
    0x2d61877: pop    rbx
    0x2d61878: pop    r12
    0x2d6187a: pop    r13
    0x2d6187c: pop    r14
    0x2d6187e: pop    r15
    0x2d61880: pop    rbp
    0x2d61881: ret
    0x2d61882: mov    r14,rax
    0x2d61885: lea    rdi,[rsp+0x18]
    0x2d6188a: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d6188f: jmp    2d61894
    0x2d61891: mov    r14,rax
    0x2d61894: lea    rdi,[rsp+0x8]
    0x2d61899: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d6189e: mov    rdi,r14
    0x2d618a1: call   1f76d40 <_Unwind_Resume@plt>
    0x2d618a6: mov    r14,rax
    0x2d618a9: lea    rdx,[rip+0x228b3a]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d618b0: mov    ecx,0x4c
    0x2d618b5: mov    r8d,0x33
    0x2d618bb: xor    r9d,r9d
    0x2d618be: mov    rdi,rbx
    0x2d618c1: mov    esi,r15d
    0x2d618c4: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d618c9: mov    rdi,r14
    0x2d618cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d617b0";
}
// XP2 pending 0x2d618f0
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetImprovement, GameCore::ImprovementTypes &, GameCore::PlayerTypes &, GameCore::Map::Plot::Instance *&>(GameCore::ImprovementTypes & args, GameCore::PlayerTypes & args, GameCore::Map::Plot::Instance *& args) {
    /* XP2 assembly
    0x2d618f0: push   rbp
    0x2d618f1: push   r15
    0x2d618f3: push   r14
    0x2d618f5: push   r13
    0x2d618f7: push   r12
    0x2d618f9: push   rbx
    0x2d618fa: sub    rsp,0x28
    0x2d618fe: mov    r12,rcx
    0x2d61901: mov    r13,rdx
    0x2d61904: mov    rbp,rsi
    0x2d61907: mov    r14,rdi
    0x2d6190a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6190f: mov    r15d,eax
    0x2d61912: lea    rdx,[rip+0x228ad1]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d61919: mov    edi,0x18
    0x2d6191e: mov    ecx,0x4c
    0x2d61923: mov    r8d,0x33
    0x2d61929: xor    r9d,r9d
    0x2d6192c: mov    esi,r15d
    0x2d6192f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d61934: mov    rbx,rax
    0x2d61937: mov    esi,DWORD PTR [rbp+0x0]
    0x2d6193a: mov    edx,DWORD PTR [r13+0x0]
    0x2d6193e: mov    rcx,QWORD PTR [r12]
    0x2d61942: mov    rdi,rbx
    0x2d61945: call   1e670e0 <GameCore::WorldBuilder::Map::CommandSetImprovement::CommandSetImprovement(GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::Map::Plot::Instance*)@plt>
    0x2d6194a: lea    rdi,[rsp+0x8]
    0x2d6194f: xor    edx,edx
    0x2d61951: mov    rsi,rbx
    0x2d61954: call   1e89d70 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::Map::CommandSetImprovement>(GameCore::WorldBuilder::Map::CommandSetImprovement*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::Map::CommandSetImprovement*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d61959: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d6195e: mov    rax,QWORD PTR [rdi]
    0x2d61961: call   QWORD PTR [rax+0x38]
    0x2d61964: test   al,al
    0x2d61966: je     2d619a5
    0x2d61968: mov    rax,QWORD PTR [rsp+0x8]
    0x2d6196d: mov    QWORD PTR [rsp+0x18],rax
    0x2d61972: mov    rax,QWORD PTR [rsp+0x10]
    0x2d61977: mov    QWORD PTR [rsp+0x20],rax
    0x2d6197c: test   rax,rax
    0x2d6197f: je     2d6198a
    0x2d61981: lock add QWORD PTR [rax+0x8],0x1
    0x2d6198a: lea    rsi,[rsp+0x18]
    0x2d6198f: mov    rdi,r14
    0x2d61992: call   1f4d2f0 <GameCore::WorldBuilder::Command::Manager::Add(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>)@plt>
    0x2d61997: lea    rdi,[rsp+0x18]
    0x2d6199c: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d619a1: mov    bl,0x1
    0x2d619a3: jmp    2d619a7
    0x2d619a5: xor    ebx,ebx
    0x2d619a7: lea    rdi,[rsp+0x8]
    0x2d619ac: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d619b1: mov    eax,ebx
    0x2d619b3: add    rsp,0x28
    0x2d619b7: pop    rbx
    0x2d619b8: pop    r12
    0x2d619ba: pop    r13
    0x2d619bc: pop    r14
    0x2d619be: pop    r15
    0x2d619c0: pop    rbp
    0x2d619c1: ret
    0x2d619c2: mov    r14,rax
    0x2d619c5: lea    rdi,[rsp+0x18]
    0x2d619ca: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d619cf: jmp    2d619d4
    0x2d619d1: mov    r14,rax
    0x2d619d4: lea    rdi,[rsp+0x8]
    0x2d619d9: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d619de: mov    rdi,r14
    0x2d619e1: call   1f76d40 <_Unwind_Resume@plt>
    0x2d619e6: mov    r14,rax
    0x2d619e9: lea    rdx,[rip+0x2289fa]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d619f0: mov    ecx,0x4c
    0x2d619f5: mov    r8d,0x33
    0x2d619fb: xor    r9d,r9d
    0x2d619fe: mov    rdi,rbx
    0x2d61a01: mov    esi,r15d
    0x2d61a04: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d61a09: mov    rdi,r14
    0x2d61a0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d618f0";
}
// XP2 pending 0x2d61a20
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetResource, GameCore::ResourceTypes &, int &, GameCore::Map::Plot::Instance *&>(GameCore::ResourceTypes & args, int & args, GameCore::Map::Plot::Instance *& args) {
    /* XP2 assembly
    0x2d61a20: push   rbp
    0x2d61a21: push   r15
    0x2d61a23: push   r14
    0x2d61a25: push   r13
    0x2d61a27: push   r12
    0x2d61a29: push   rbx
    0x2d61a2a: sub    rsp,0x28
    0x2d61a2e: mov    r12,rcx
    0x2d61a31: mov    r13,rdx
    0x2d61a34: mov    rbp,rsi
    0x2d61a37: mov    r14,rdi
    0x2d61a3a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d61a3f: mov    r15d,eax
    0x2d61a42: lea    rdx,[rip+0x2289a1]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d61a49: mov    edi,0x18
    0x2d61a4e: mov    ecx,0x4c
    0x2d61a53: mov    r8d,0x33
    0x2d61a59: xor    r9d,r9d
    0x2d61a5c: mov    esi,r15d
    0x2d61a5f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d61a64: mov    rbx,rax
    0x2d61a67: mov    esi,DWORD PTR [rbp+0x0]
    0x2d61a6a: mov    edx,DWORD PTR [r13+0x0]
    0x2d61a6e: mov    rcx,QWORD PTR [r12]
    0x2d61a72: mov    rdi,rbx
    0x2d61a75: call   1e063f0 <GameCore::WorldBuilder::Map::CommandSetResource::CommandSetResource(GameCore::ResourceTypes, int, GameCore::Map::Plot::Instance*)@plt>
    0x2d61a7a: lea    rdi,[rsp+0x8]
    0x2d61a7f: xor    edx,edx
    0x2d61a81: mov    rsi,rbx
    0x2d61a84: call   1e74790 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::Map::CommandSetResource>(GameCore::WorldBuilder::Map::CommandSetResource*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::Map::CommandSetResource*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d61a89: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d61a8e: mov    rax,QWORD PTR [rdi]
    0x2d61a91: call   QWORD PTR [rax+0x38]
    0x2d61a94: test   al,al
    0x2d61a96: je     2d61ad5
    0x2d61a98: mov    rax,QWORD PTR [rsp+0x8]
    0x2d61a9d: mov    QWORD PTR [rsp+0x18],rax
    0x2d61aa2: mov    rax,QWORD PTR [rsp+0x10]
    0x2d61aa7: mov    QWORD PTR [rsp+0x20],rax
    0x2d61aac: test   rax,rax
    0x2d61aaf: je     2d61aba
    0x2d61ab1: lock add QWORD PTR [rax+0x8],0x1
    0x2d61aba: lea    rsi,[rsp+0x18]
    0x2d61abf: mov    rdi,r14
    0x2d61ac2: call   1f4d2f0 <GameCore::WorldBuilder::Command::Manager::Add(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>)@plt>
    0x2d61ac7: lea    rdi,[rsp+0x18]
    0x2d61acc: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61ad1: mov    bl,0x1
    0x2d61ad3: jmp    2d61ad7
    0x2d61ad5: xor    ebx,ebx
    0x2d61ad7: lea    rdi,[rsp+0x8]
    0x2d61adc: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61ae1: mov    eax,ebx
    0x2d61ae3: add    rsp,0x28
    0x2d61ae7: pop    rbx
    0x2d61ae8: pop    r12
    0x2d61aea: pop    r13
    0x2d61aec: pop    r14
    0x2d61aee: pop    r15
    0x2d61af0: pop    rbp
    0x2d61af1: ret
    0x2d61af2: mov    r14,rax
    0x2d61af5: lea    rdi,[rsp+0x18]
    0x2d61afa: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61aff: jmp    2d61b04
    0x2d61b01: mov    r14,rax
    0x2d61b04: lea    rdi,[rsp+0x8]
    0x2d61b09: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61b0e: mov    rdi,r14
    0x2d61b11: call   1f76d40 <_Unwind_Resume@plt>
    0x2d61b16: mov    r14,rax
    0x2d61b19: lea    rdx,[rip+0x2288ca]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d61b20: mov    ecx,0x4c
    0x2d61b25: mov    r8d,0x33
    0x2d61b2b: xor    r9d,r9d
    0x2d61b2e: mov    rdi,rbx
    0x2d61b31: mov    esi,r15d
    0x2d61b34: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d61b39: mov    rdi,r14
    0x2d61b3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d61a20";
}
// XP2 pending 0x2d61b50
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetRoute, GameCore::RouteTypes &, bool &, GameCore::Map::Plot::Instance *&>(GameCore::RouteTypes & args, bool & args, GameCore::Map::Plot::Instance *& args) {
    /* XP2 assembly
    0x2d61b50: push   rbp
    0x2d61b51: push   r15
    0x2d61b53: push   r14
    0x2d61b55: push   r13
    0x2d61b57: push   r12
    0x2d61b59: push   rbx
    0x2d61b5a: sub    rsp,0x28
    0x2d61b5e: mov    r13,rcx
    0x2d61b61: mov    r12,rdx
    0x2d61b64: mov    rbp,rsi
    0x2d61b67: mov    r14,rdi
    0x2d61b6a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d61b6f: mov    r15d,eax
    0x2d61b72: lea    rdx,[rip+0x228871]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d61b79: mov    edi,0x18
    0x2d61b7e: mov    ecx,0x4c
    0x2d61b83: mov    r8d,0x33
    0x2d61b89: xor    r9d,r9d
    0x2d61b8c: mov    esi,r15d
    0x2d61b8f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d61b94: mov    rbx,rax
    0x2d61b97: mov    esi,DWORD PTR [rbp+0x0]
    0x2d61b9a: mov    rcx,QWORD PTR [r13+0x0]
    0x2d61b9e: movzx  edx,BYTE PTR [r12]
    0x2d61ba3: mov    rdi,rbx
    0x2d61ba6: call   1f86fa0 <GameCore::WorldBuilder::Map::CommandSetRoute::CommandSetRoute(GameCore::RouteTypes, bool, GameCore::Map::Plot::Instance*)@plt>
    0x2d61bab: lea    rdi,[rsp+0x8]
    0x2d61bb0: xor    edx,edx
    0x2d61bb2: mov    rsi,rbx
    0x2d61bb5: call   1f0e720 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::Map::CommandSetRoute>(GameCore::WorldBuilder::Map::CommandSetRoute*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::Map::CommandSetRoute*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d61bba: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d61bbf: mov    rax,QWORD PTR [rdi]
    0x2d61bc2: call   QWORD PTR [rax+0x38]
    0x2d61bc5: test   al,al
    0x2d61bc7: je     2d61c06
    0x2d61bc9: mov    rax,QWORD PTR [rsp+0x8]
    0x2d61bce: mov    QWORD PTR [rsp+0x18],rax
    0x2d61bd3: mov    rax,QWORD PTR [rsp+0x10]
    0x2d61bd8: mov    QWORD PTR [rsp+0x20],rax
    0x2d61bdd: test   rax,rax
    0x2d61be0: je     2d61beb
    0x2d61be2: lock add QWORD PTR [rax+0x8],0x1
    0x2d61beb: lea    rsi,[rsp+0x18]
    0x2d61bf0: mov    rdi,r14
    0x2d61bf3: call   1f4d2f0 <GameCore::WorldBuilder::Command::Manager::Add(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>)@plt>
    0x2d61bf8: lea    rdi,[rsp+0x18]
    0x2d61bfd: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61c02: mov    bl,0x1
    0x2d61c04: jmp    2d61c08
    0x2d61c06: xor    ebx,ebx
    0x2d61c08: lea    rdi,[rsp+0x8]
    0x2d61c0d: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61c12: mov    eax,ebx
    0x2d61c14: add    rsp,0x28
    0x2d61c18: pop    rbx
    0x2d61c19: pop    r12
    0x2d61c1b: pop    r13
    0x2d61c1d: pop    r14
    0x2d61c1f: pop    r15
    0x2d61c21: pop    rbp
    0x2d61c22: ret
    0x2d61c23: mov    r14,rax
    0x2d61c26: lea    rdi,[rsp+0x18]
    0x2d61c2b: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61c30: jmp    2d61c35
    0x2d61c32: mov    r14,rax
    0x2d61c35: lea    rdi,[rsp+0x8]
    0x2d61c3a: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61c3f: mov    rdi,r14
    0x2d61c42: call   1f76d40 <_Unwind_Resume@plt>
    0x2d61c47: mov    r14,rax
    0x2d61c4a: lea    rdx,[rip+0x228799]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d61c51: mov    ecx,0x4c
    0x2d61c56: mov    r8d,0x33
    0x2d61c5c: xor    r9d,r9d
    0x2d61c5f: mov    rdi,rbx
    0x2d61c62: mov    esi,r15d
    0x2d61c65: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d61c6a: mov    rdi,r14
    0x2d61c6d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d61b50";
}
// XP2 pending 0x2d61c80
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandEditRiver, bool &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(bool & args, GameCore::DirectionTypes & args, GameCore::Map::Plot::Instance *& args) {
    /* XP2 assembly
    0x2d61c80: push   rbp
    0x2d61c81: push   r15
    0x2d61c83: push   r14
    0x2d61c85: push   r13
    0x2d61c87: push   r12
    0x2d61c89: push   rbx
    0x2d61c8a: sub    rsp,0x28
    0x2d61c8e: mov    r12,rcx
    0x2d61c91: mov    rbp,rdx
    0x2d61c94: mov    r13,rsi
    0x2d61c97: mov    r14,rdi
    0x2d61c9a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d61c9f: mov    r15d,eax
    0x2d61ca2: lea    rdx,[rip+0x228741]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d61ca9: mov    edi,0x18
    0x2d61cae: mov    ecx,0x4c
    0x2d61cb3: mov    r8d,0x33
    0x2d61cb9: xor    r9d,r9d
    0x2d61cbc: mov    esi,r15d
    0x2d61cbf: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d61cc4: mov    rbx,rax
    0x2d61cc7: mov    edx,DWORD PTR [rbp+0x0]
    0x2d61cca: mov    rcx,QWORD PTR [r12]
    0x2d61cce: movzx  esi,BYTE PTR [r13+0x0]
    0x2d61cd3: mov    rdi,rbx
    0x2d61cd6: call   1e4ac70 <GameCore::WorldBuilder::Map::CommandEditRiver::CommandEditRiver(bool, GameCore::DirectionTypes, GameCore::Map::Plot::Instance*)@plt>
    0x2d61cdb: lea    rdi,[rsp+0x8]
    0x2d61ce0: xor    edx,edx
    0x2d61ce2: mov    rsi,rbx
    0x2d61ce5: call   1fadfa0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::Map::CommandEditRiver>(GameCore::WorldBuilder::Map::CommandEditRiver*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::Map::CommandEditRiver*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d61cea: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d61cef: mov    rax,QWORD PTR [rdi]
    0x2d61cf2: call   QWORD PTR [rax+0x38]
    0x2d61cf5: test   al,al
    0x2d61cf7: je     2d61d36
    0x2d61cf9: mov    rax,QWORD PTR [rsp+0x8]
    0x2d61cfe: mov    QWORD PTR [rsp+0x18],rax
    0x2d61d03: mov    rax,QWORD PTR [rsp+0x10]
    0x2d61d08: mov    QWORD PTR [rsp+0x20],rax
    0x2d61d0d: test   rax,rax
    0x2d61d10: je     2d61d1b
    0x2d61d12: lock add QWORD PTR [rax+0x8],0x1
    0x2d61d1b: lea    rsi,[rsp+0x18]
    0x2d61d20: mov    rdi,r14
    0x2d61d23: call   1f4d2f0 <GameCore::WorldBuilder::Command::Manager::Add(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>)@plt>
    0x2d61d28: lea    rdi,[rsp+0x18]
    0x2d61d2d: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61d32: mov    bl,0x1
    0x2d61d34: jmp    2d61d38
    0x2d61d36: xor    ebx,ebx
    0x2d61d38: lea    rdi,[rsp+0x8]
    0x2d61d3d: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61d42: mov    eax,ebx
    0x2d61d44: add    rsp,0x28
    0x2d61d48: pop    rbx
    0x2d61d49: pop    r12
    0x2d61d4b: pop    r13
    0x2d61d4d: pop    r14
    0x2d61d4f: pop    r15
    0x2d61d51: pop    rbp
    0x2d61d52: ret
    0x2d61d53: mov    r14,rax
    0x2d61d56: lea    rdi,[rsp+0x18]
    0x2d61d5b: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61d60: jmp    2d61d65
    0x2d61d62: mov    r14,rax
    0x2d61d65: lea    rdi,[rsp+0x8]
    0x2d61d6a: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61d6f: mov    rdi,r14
    0x2d61d72: call   1f76d40 <_Unwind_Resume@plt>
    0x2d61d77: mov    r14,rax
    0x2d61d7a: lea    rdx,[rip+0x228669]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d61d81: mov    ecx,0x4c
    0x2d61d86: mov    r8d,0x33
    0x2d61d8c: xor    r9d,r9d
    0x2d61d8f: mov    rdi,rbx
    0x2d61d92: mov    esi,r15d
    0x2d61d95: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d61d9a: mov    rdi,r14
    0x2d61d9d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d61c80";
}
// XP2 pending 0x2d61db0
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandEditCliff, bool &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(bool & args, GameCore::DirectionTypes & args, GameCore::Map::Plot::Instance *& args) {
    /* XP2 assembly
    0x2d61db0: push   rbp
    0x2d61db1: push   r15
    0x2d61db3: push   r14
    0x2d61db5: push   r13
    0x2d61db7: push   r12
    0x2d61db9: push   rbx
    0x2d61dba: sub    rsp,0x28
    0x2d61dbe: mov    r12,rcx
    0x2d61dc1: mov    rbp,rdx
    0x2d61dc4: mov    r13,rsi
    0x2d61dc7: mov    r14,rdi
    0x2d61dca: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d61dcf: mov    r15d,eax
    0x2d61dd2: lea    rdx,[rip+0x228611]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d61dd9: mov    edi,0x18
    0x2d61dde: mov    ecx,0x4c
    0x2d61de3: mov    r8d,0x33
    0x2d61de9: xor    r9d,r9d
    0x2d61dec: mov    esi,r15d
    0x2d61def: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d61df4: mov    rbx,rax
    0x2d61df7: mov    edx,DWORD PTR [rbp+0x0]
    0x2d61dfa: mov    rcx,QWORD PTR [r12]
    0x2d61dfe: movzx  esi,BYTE PTR [r13+0x0]
    0x2d61e03: mov    rdi,rbx
    0x2d61e06: call   1e86d30 <GameCore::WorldBuilder::Map::CommandEditCliff::CommandEditCliff(bool, GameCore::DirectionTypes, GameCore::Map::Plot::Instance*)@plt>
    0x2d61e0b: lea    rdi,[rsp+0x8]
    0x2d61e10: xor    edx,edx
    0x2d61e12: mov    rsi,rbx
    0x2d61e15: call   1fa5ea0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::Map::CommandEditCliff>(GameCore::WorldBuilder::Map::CommandEditCliff*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::Map::CommandEditCliff*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d61e1a: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d61e1f: mov    rax,QWORD PTR [rdi]
    0x2d61e22: call   QWORD PTR [rax+0x38]
    0x2d61e25: test   al,al
    0x2d61e27: je     2d61e66
    0x2d61e29: mov    rax,QWORD PTR [rsp+0x8]
    0x2d61e2e: mov    QWORD PTR [rsp+0x18],rax
    0x2d61e33: mov    rax,QWORD PTR [rsp+0x10]
    0x2d61e38: mov    QWORD PTR [rsp+0x20],rax
    0x2d61e3d: test   rax,rax
    0x2d61e40: je     2d61e4b
    0x2d61e42: lock add QWORD PTR [rax+0x8],0x1
    0x2d61e4b: lea    rsi,[rsp+0x18]
    0x2d61e50: mov    rdi,r14
    0x2d61e53: call   1f4d2f0 <GameCore::WorldBuilder::Command::Manager::Add(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>)@plt>
    0x2d61e58: lea    rdi,[rsp+0x18]
    0x2d61e5d: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61e62: mov    bl,0x1
    0x2d61e64: jmp    2d61e68
    0x2d61e66: xor    ebx,ebx
    0x2d61e68: lea    rdi,[rsp+0x8]
    0x2d61e6d: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61e72: mov    eax,ebx
    0x2d61e74: add    rsp,0x28
    0x2d61e78: pop    rbx
    0x2d61e79: pop    r12
    0x2d61e7b: pop    r13
    0x2d61e7d: pop    r14
    0x2d61e7f: pop    r15
    0x2d61e81: pop    rbp
    0x2d61e82: ret
    0x2d61e83: mov    r14,rax
    0x2d61e86: lea    rdi,[rsp+0x18]
    0x2d61e8b: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61e90: jmp    2d61e95
    0x2d61e92: mov    r14,rax
    0x2d61e95: lea    rdi,[rsp+0x8]
    0x2d61e9a: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61e9f: mov    rdi,r14
    0x2d61ea2: call   1f76d40 <_Unwind_Resume@plt>
    0x2d61ea7: mov    r14,rax
    0x2d61eaa: lea    rdx,[rip+0x228539]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d61eb1: mov    ecx,0x4c
    0x2d61eb6: mov    r8d,0x33
    0x2d61ebc: xor    r9d,r9d
    0x2d61ebf: mov    rdi,rbx
    0x2d61ec2: mov    esi,r15d
    0x2d61ec5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d61eca: mov    rdi,r14
    0x2d61ecd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d61db0";
}
// XP2 pending 0x2d61f00
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool &, GameCore::PlayerTypes &, const GameCore::PlotCoord &>(bool & args, GameCore::PlayerTypes & args, const GameCore::PlotCoord & args) {
    /* XP2 assembly
    0x2d61f00: push   rbp
    0x2d61f01: push   r15
    0x2d61f03: push   r14
    0x2d61f05: push   r13
    0x2d61f07: push   r12
    0x2d61f09: push   rbx
    0x2d61f0a: sub    rsp,0x28
    0x2d61f0e: mov    r12,rcx
    0x2d61f11: mov    rbp,rdx
    0x2d61f14: mov    r13,rsi
    0x2d61f17: mov    r14,rdi
    0x2d61f1a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d61f1f: mov    r15d,eax
    0x2d61f22: lea    rdx,[rip+0x2284c1]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d61f29: mov    edi,0x18
    0x2d61f2e: mov    ecx,0x4c
    0x2d61f33: mov    r8d,0x33
    0x2d61f39: xor    r9d,r9d
    0x2d61f3c: mov    esi,r15d
    0x2d61f3f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d61f44: mov    rbx,rax
    0x2d61f47: mov    edx,DWORD PTR [rbp+0x0]
    0x2d61f4a: movzx  esi,BYTE PTR [r13+0x0]
    0x2d61f4f: mov    rdi,rbx
    0x2d61f52: mov    rcx,r12
    0x2d61f55: call   1fb07b0 <GameCore::WorldBuilder::Map::CommandSetRevealed::CommandSetRevealed(bool, GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x2d61f5a: lea    rdi,[rsp+0x8]
    0x2d61f5f: xor    edx,edx
    0x2d61f61: mov    rsi,rbx
    0x2d61f64: call   1ee2d00 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::Map::CommandSetRevealed>(GameCore::WorldBuilder::Map::CommandSetRevealed*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::Map::CommandSetRevealed*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d61f69: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d61f6e: mov    rax,QWORD PTR [rdi]
    0x2d61f71: call   QWORD PTR [rax+0x38]
    0x2d61f74: test   al,al
    0x2d61f76: je     2d61fb5
    0x2d61f78: mov    rax,QWORD PTR [rsp+0x8]
    0x2d61f7d: mov    QWORD PTR [rsp+0x18],rax
    0x2d61f82: mov    rax,QWORD PTR [rsp+0x10]
    0x2d61f87: mov    QWORD PTR [rsp+0x20],rax
    0x2d61f8c: test   rax,rax
    0x2d61f8f: je     2d61f9a
    0x2d61f91: lock add QWORD PTR [rax+0x8],0x1
    0x2d61f9a: lea    rsi,[rsp+0x18]
    0x2d61f9f: mov    rdi,r14
    0x2d61fa2: call   1f4d2f0 <GameCore::WorldBuilder::Command::Manager::Add(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>)@plt>
    0x2d61fa7: lea    rdi,[rsp+0x18]
    0x2d61fac: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61fb1: mov    bl,0x1
    0x2d61fb3: jmp    2d61fb7
    0x2d61fb5: xor    ebx,ebx
    0x2d61fb7: lea    rdi,[rsp+0x8]
    0x2d61fbc: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61fc1: mov    eax,ebx
    0x2d61fc3: add    rsp,0x28
    0x2d61fc7: pop    rbx
    0x2d61fc8: pop    r12
    0x2d61fca: pop    r13
    0x2d61fcc: pop    r14
    0x2d61fce: pop    r15
    0x2d61fd0: pop    rbp
    0x2d61fd1: ret
    0x2d61fd2: mov    r14,rax
    0x2d61fd5: lea    rdi,[rsp+0x18]
    0x2d61fda: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61fdf: jmp    2d61fe4
    0x2d61fe1: mov    r14,rax
    0x2d61fe4: lea    rdi,[rsp+0x8]
    0x2d61fe9: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d61fee: mov    rdi,r14
    0x2d61ff1: call   1f76d40 <_Unwind_Resume@plt>
    0x2d61ff6: mov    r14,rax
    0x2d61ff9: lea    rdx,[rip+0x2283ea]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d62000: mov    ecx,0x4c
    0x2d62005: mov    r8d,0x33
    0x2d6200b: xor    r9d,r9d
    0x2d6200e: mov    rdi,rbx
    0x2d62011: mov    esi,r15d
    0x2d62014: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d62019: mov    rdi,r14
    0x2d6201c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d61f00";
}
// XP2 pending 0x2d62030
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool &, GameCore::PlayerTypes &, GameCore::PlotCoord>(bool & args, GameCore::PlayerTypes & args, GameCore::PlotCoord && args) {
    /* XP2 assembly
    0x2d62030: push   rbp
    0x2d62031: push   r15
    0x2d62033: push   r14
    0x2d62035: push   r13
    0x2d62037: push   r12
    0x2d62039: push   rbx
    0x2d6203a: sub    rsp,0x28
    0x2d6203e: mov    r12,rcx
    0x2d62041: mov    rbp,rdx
    0x2d62044: mov    r13,rsi
    0x2d62047: mov    r14,rdi
    0x2d6204a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6204f: mov    r15d,eax
    0x2d62052: lea    rdx,[rip+0x228391]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d62059: mov    edi,0x18
    0x2d6205e: mov    ecx,0x4c
    0x2d62063: mov    r8d,0x33
    0x2d62069: xor    r9d,r9d
    0x2d6206c: mov    esi,r15d
    0x2d6206f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d62074: mov    rbx,rax
    0x2d62077: mov    edx,DWORD PTR [rbp+0x0]
    0x2d6207a: movzx  esi,BYTE PTR [r13+0x0]
    0x2d6207f: mov    rdi,rbx
    0x2d62082: mov    rcx,r12
    0x2d62085: call   1fb07b0 <GameCore::WorldBuilder::Map::CommandSetRevealed::CommandSetRevealed(bool, GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x2d6208a: lea    rdi,[rsp+0x8]
    0x2d6208f: xor    edx,edx
    0x2d62091: mov    rsi,rbx
    0x2d62094: call   1ee2d00 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::Map::CommandSetRevealed>(GameCore::WorldBuilder::Map::CommandSetRevealed*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::Map::CommandSetRevealed*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d62099: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d6209e: mov    rax,QWORD PTR [rdi]
    0x2d620a1: call   QWORD PTR [rax+0x38]
    0x2d620a4: test   al,al
    0x2d620a6: je     2d620e5
    0x2d620a8: mov    rax,QWORD PTR [rsp+0x8]
    0x2d620ad: mov    QWORD PTR [rsp+0x18],rax
    0x2d620b2: mov    rax,QWORD PTR [rsp+0x10]
    0x2d620b7: mov    QWORD PTR [rsp+0x20],rax
    0x2d620bc: test   rax,rax
    0x2d620bf: je     2d620ca
    0x2d620c1: lock add QWORD PTR [rax+0x8],0x1
    0x2d620ca: lea    rsi,[rsp+0x18]
    0x2d620cf: mov    rdi,r14
    0x2d620d2: call   1f4d2f0 <GameCore::WorldBuilder::Command::Manager::Add(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>)@plt>
    0x2d620d7: lea    rdi,[rsp+0x18]
    0x2d620dc: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d620e1: mov    bl,0x1
    0x2d620e3: jmp    2d620e7
    0x2d620e5: xor    ebx,ebx
    0x2d620e7: lea    rdi,[rsp+0x8]
    0x2d620ec: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d620f1: mov    eax,ebx
    0x2d620f3: add    rsp,0x28
    0x2d620f7: pop    rbx
    0x2d620f8: pop    r12
    0x2d620fa: pop    r13
    0x2d620fc: pop    r14
    0x2d620fe: pop    r15
    0x2d62100: pop    rbp
    0x2d62101: ret
    0x2d62102: mov    r14,rax
    0x2d62105: lea    rdi,[rsp+0x18]
    0x2d6210a: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d6210f: jmp    2d62114
    0x2d62111: mov    r14,rax
    0x2d62114: lea    rdi,[rsp+0x8]
    0x2d62119: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d6211e: mov    rdi,r14
    0x2d62121: call   1f76d40 <_Unwind_Resume@plt>
    0x2d62126: mov    r14,rax
    0x2d62129: lea    rdx,[rip+0x2282ba]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d62130: mov    ecx,0x4c
    0x2d62135: mov    r8d,0x33
    0x2d6213b: xor    r9d,r9d
    0x2d6213e: mov    rdi,rbx
    0x2d62141: mov    esi,r15d
    0x2d62144: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d62149: mov    rdi,r14
    0x2d6214c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d62030";
}
// XP2 pending 0x2d6e6f0
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, const GameCore::PlotCoord &, GameCore::Map::StartPosInfo>(const GameCore::PlotCoord & args, GameCore::Map::StartPosInfo && args) {
    /* XP2 assembly
    0x2d6e6f0: push   rbp
    0x2d6e6f1: push   r15
    0x2d6e6f3: push   r14
    0x2d6e6f5: push   r12
    0x2d6e6f7: push   rbx
    0x2d6e6f8: sub    rsp,0x20
    0x2d6e6fc: mov    r12,rdx
    0x2d6e6ff: mov    rbp,rsi
    0x2d6e702: mov    r14,rdi
    0x2d6e705: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6e70a: mov    r15d,eax
    0x2d6e70d: lea    rdx,[rip+0x21bcd6]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d6e714: mov    edi,0x18
    0x2d6e719: mov    ecx,0x4c
    0x2d6e71e: mov    r8d,0x33
    0x2d6e724: xor    r9d,r9d
    0x2d6e727: mov    esi,r15d
    0x2d6e72a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6e72f: mov    rbx,rax
    0x2d6e732: mov    rdi,rbx
    0x2d6e735: mov    rsi,rbp
    0x2d6e738: mov    rdx,r12
    0x2d6e73b: call   1e3b370 <GameCore::WorldBuilder::Player::CommandSetStartPos::CommandSetStartPos(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo const&)@plt>
    0x2d6e740: mov    rdi,rsp
    0x2d6e743: xor    edx,edx
    0x2d6e745: mov    rsi,rbx
    0x2d6e748: call   1ebdcb0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::Player::CommandSetStartPos>(GameCore::WorldBuilder::Player::CommandSetStartPos*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::Player::CommandSetStartPos*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d6e74d: mov    rdi,QWORD PTR [rsp]
    0x2d6e751: mov    rax,QWORD PTR [rdi]
    0x2d6e754: call   QWORD PTR [rax+0x38]
    0x2d6e757: test   al,al
    0x2d6e759: je     2d6e797
    0x2d6e75b: mov    rax,QWORD PTR [rsp]
    0x2d6e75f: mov    QWORD PTR [rsp+0x10],rax
    0x2d6e764: mov    rax,QWORD PTR [rsp+0x8]
    0x2d6e769: mov    QWORD PTR [rsp+0x18],rax
    0x2d6e76e: test   rax,rax
    0x2d6e771: je     2d6e77c
    0x2d6e773: lock add QWORD PTR [rax+0x8],0x1
    0x2d6e77c: lea    rsi,[rsp+0x10]
    0x2d6e781: mov    rdi,r14
    0x2d6e784: call   1f4d2f0 <GameCore::WorldBuilder::Command::Manager::Add(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>)@plt>
    0x2d6e789: lea    rdi,[rsp+0x10]
    0x2d6e78e: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d6e793: mov    bl,0x1
    0x2d6e795: jmp    2d6e799
    0x2d6e797: xor    ebx,ebx
    0x2d6e799: mov    rdi,rsp
    0x2d6e79c: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d6e7a1: mov    eax,ebx
    0x2d6e7a3: add    rsp,0x20
    0x2d6e7a7: pop    rbx
    0x2d6e7a8: pop    r12
    0x2d6e7aa: pop    r14
    0x2d6e7ac: pop    r15
    0x2d6e7ae: pop    rbp
    0x2d6e7af: ret
    0x2d6e7b0: mov    r14,rax
    0x2d6e7b3: lea    rdi,[rsp+0x10]
    0x2d6e7b8: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d6e7bd: jmp    2d6e7c2
    0x2d6e7bf: mov    r14,rax
    0x2d6e7c2: mov    rdi,rsp
    0x2d6e7c5: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d6e7ca: mov    rdi,r14
    0x2d6e7cd: call   1f76d40 <_Unwind_Resume@plt>
    0x2d6e7d2: mov    r14,rax
    0x2d6e7d5: lea    rdx,[rip+0x21bc0e]        # 2f8a3ea <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x13a>
    0x2d6e7dc: mov    ecx,0x4c
    0x2d6e7e1: mov    r8d,0x33
    0x2d6e7e7: xor    r9d,r9d
    0x2d6e7ea: mov    rdi,rbx
    0x2d6e7ed: mov    esi,r15d
    0x2d6e7f0: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6e7f5: mov    rdi,r14
    0x2d6e7f8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6e6f0";
}
// XP2 pending 0x2d5d090
void GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance) {
    /* XP2 assembly
    0x2d5d090: push   r14
    0x2d5d092: push   rbx
    0x2d5d093: sub    rsp,0x18
    0x2d5d097: mov    r14,rsi
    0x2d5d09a: mov    rbx,rdi
    0x2d5d09d: call   1fa3ce0 <GameCore::WorldBuilder::Command::Manager::ClearRedo()@plt>
    0x2d5d0a2: mov    rdi,rbx
    0x2d5d0a5: call   1ec1560 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::size() const@plt>
    0x2d5d0aa: test   eax,eax
    0x2d5d0ac: je     2d5d0da
    0x2d5d0ae: mov    rdi,rbx
    0x2d5d0b1: call   1e32290 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::front()@plt>
    0x2d5d0b6: mov    rdi,QWORD PTR [rax]
    0x2d5d0b9: mov    rax,QWORD PTR [rdi]
    0x2d5d0bc: call   QWORD PTR [rax+0x10]
    0x2d5d0bf: cmp    eax,0x16244647
    0x2d5d0c4: jne    2d5d0da
    0x2d5d0c6: mov    rdi,rbx
    0x2d5d0c9: call   1e32290 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::front()@plt>
    0x2d5d0ce: mov    rdi,QWORD PTR [rax]
    0x2d5d0d1: call   1ec5a50 <GameCore::WorldBuilder::Command::BlockCommand::IsClosed() const@plt>
    0x2d5d0d6: test   al,al
    0x2d5d0d8: je     2d5d0ec
    0x2d5d0da: mov    rdi,rbx
    0x2d5d0dd: mov    rsi,r14
    0x2d5d0e0: add    rsp,0x18
    0x2d5d0e4: pop    rbx
    0x2d5d0e5: pop    r14
    0x2d5d0e7: jmp    1f253e0 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::push_front(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&)@plt>
    0x2d5d0ec: mov    rdi,rbx
    0x2d5d0ef: call   1e32290 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::front()@plt>
    0x2d5d0f4: mov    rdi,QWORD PTR [rax]
    0x2d5d0f7: mov    rax,QWORD PTR [r14]
    0x2d5d0fa: mov    QWORD PTR [rsp+0x8],rax
    0x2d5d0ff: mov    rax,QWORD PTR [r14+0x8]
    0x2d5d103: mov    QWORD PTR [rsp+0x10],rax
    0x2d5d108: test   rax,rax
    0x2d5d10b: je     2d5d116
    0x2d5d10d: lock add QWORD PTR [rax+0x8],0x1
    0x2d5d116: lea    rsi,[rsp+0x8]
    0x2d5d11b: call   1f40920 <GameCore::WorldBuilder::Command::BlockCommand::Add(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>)@plt>
    0x2d5d120: lea    rdi,[rsp+0x8]
    0x2d5d125: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d5d12a: add    rsp,0x18
    0x2d5d12e: pop    rbx
    0x2d5d12f: pop    r14
    0x2d5d131: ret
    0x2d5d132: mov    rbx,rax
    0x2d5d135: lea    rdi,[rsp+0x8]
    0x2d5d13a: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d5d13f: mov    rdi,rbx
    0x2d5d142: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5d090";
}
// XP2 pending 0x2d5a660
void GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance * pkInstance) {
    /* XP2 assembly
    0x2d5a660: push   r14
    0x2d5a662: push   rbx
    0x2d5a663: sub    rsp,0x18
    0x2d5a667: mov    rbx,rdi
    0x2d5a66a: lea    r14,[rsp+0x8]
    0x2d5a66f: xor    edx,edx
    0x2d5a671: mov    rdi,r14
    0x2d5a674: call   1f5fa80 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::Command::Instance>(GameCore::WorldBuilder::Command::Instance*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::Command::Instance*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d5a679: mov    rdi,rbx
    0x2d5a67c: mov    rsi,r14
    0x2d5a67f: call   1f4d2f0 <GameCore::WorldBuilder::Command::Manager::Add(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>)@plt>
    0x2d5a684: lea    rdi,[rsp+0x8]
    0x2d5a689: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d5a68e: add    rsp,0x18
    0x2d5a692: pop    rbx
    0x2d5a693: pop    r14
    0x2d5a695: ret
    0x2d5a696: mov    rbx,rax
    0x2d5a699: lea    rdi,[rsp+0x8]
    0x2d5a69e: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d5a6a3: mov    rdi,rbx
    0x2d5a6a6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5a660";
}
// XP2 pending 0x2d5d150
bool GameCore::WorldBuilder::Command::Manager::CanUndo() {
    /* XP2 assembly
    0x2d5d150: push   rax
    0x2d5d151: call   1ec1560 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::size() const@plt>
    0x2d5d156: test   eax,eax
    0x2d5d158: setne  al
    0x2d5d15b: pop    rcx
    0x2d5d15c: ret
    */
    throw "TODO: reconstruct 0x2d5d150";
}
// XP2 pending 0x2d5d160
bool GameCore::WorldBuilder::Command::Manager::Undo() {
    /* XP2 assembly
    0x2d5d160: push   rbx
    0x2d5d161: sub    rsp,0x10
    0x2d5d165: mov    rbx,rdi
    0x2d5d168: call   1ec1560 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::size() const@plt>
    0x2d5d16d: test   eax,eax
    0x2d5d16f: je     2d5d1ec
    0x2d5d171: mov    rdi,rbx
    0x2d5d174: call   1e32290 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::front()@plt>
    0x2d5d179: mov    rdi,QWORD PTR [rax]
    0x2d5d17c: mov    rax,QWORD PTR [rdi]
    0x2d5d17f: call   QWORD PTR [rax+0x20]
    0x2d5d182: test   al,al
    0x2d5d184: je     2d5d1ec
    0x2d5d186: mov    rdi,rbx
    0x2d5d189: call   1e32290 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::front()@plt>
    0x2d5d18e: mov    rcx,QWORD PTR [rax]
    0x2d5d191: mov    QWORD PTR [rsp],rcx
    0x2d5d195: mov    rax,QWORD PTR [rax+0x8]
    0x2d5d199: mov    QWORD PTR [rsp+0x8],rax
    0x2d5d19e: test   rax,rax
    0x2d5d1a1: je     2d5d1ac
    0x2d5d1a3: lock add QWORD PTR [rax+0x8],0x1
    0x2d5d1ac: mov    rdi,rbx
    0x2d5d1af: call   1f1eb70 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::pop_front()@plt>
    0x2d5d1b4: mov    rdi,QWORD PTR [rsp]
    0x2d5d1b8: test   rdi,rdi
    0x2d5d1bb: je     2d5d1e0
    0x2d5d1bd: mov    rax,QWORD PTR [rdi]
    0x2d5d1c0: call   QWORD PTR [rax+0x28]
    0x2d5d1c3: mov    rdi,QWORD PTR [rsp]
    0x2d5d1c7: mov    rax,QWORD PTR [rdi]
    0x2d5d1ca: call   QWORD PTR [rax+0x30]
    0x2d5d1cd: test   al,al
    0x2d5d1cf: je     2d5d1e0
    0x2d5d1d1: add    rbx,0x18
    0x2d5d1d5: mov    rsi,rsp
    0x2d5d1d8: mov    rdi,rbx
    0x2d5d1db: call   1f253e0 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::push_front(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&)@plt>
    0x2d5d1e0: mov    rdi,rsp
    0x2d5d1e3: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d5d1e8: mov    al,0x1
    0x2d5d1ea: jmp    2d5d1ee
    0x2d5d1ec: xor    eax,eax
    0x2d5d1ee: add    rsp,0x10
    0x2d5d1f2: pop    rbx
    0x2d5d1f3: ret
    0x2d5d1f4: mov    rbx,rax
    0x2d5d1f7: mov    rdi,rsp
    0x2d5d1fa: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d5d1ff: mov    rdi,rbx
    0x2d5d202: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5d160";
}
// XP2 pending 0x2d5d210
bool GameCore::WorldBuilder::Command::Manager::CanRedo() {
    /* XP2 assembly
    0x2d5d210: push   rax
    0x2d5d211: add    rdi,0x18
    0x2d5d215: call   1ec1560 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::size() const@plt>
    0x2d5d21a: test   eax,eax
    0x2d5d21c: setne  al
    0x2d5d21f: pop    rcx
    0x2d5d220: ret
    */
    throw "TODO: reconstruct 0x2d5d210";
}
// XP2 pending 0x2d5d230
bool GameCore::WorldBuilder::Command::Manager::Redo() {
    /* XP2 assembly
    0x2d5d230: push   r14
    0x2d5d232: push   rbx
    0x2d5d233: sub    rsp,0x18
    0x2d5d237: mov    r14,rdi
    0x2d5d23a: lea    rbx,[r14+0x18]
    0x2d5d23e: mov    rdi,rbx
    0x2d5d241: call   1ec1560 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::size() const@plt>
    0x2d5d246: test   eax,eax
    0x2d5d248: je     2d5d2c8
    0x2d5d24a: mov    rdi,rbx
    0x2d5d24d: call   1e32290 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::front()@plt>
    0x2d5d252: mov    rdi,QWORD PTR [rax]
    0x2d5d255: mov    rax,QWORD PTR [rdi]
    0x2d5d258: call   QWORD PTR [rax+0x30]
    0x2d5d25b: test   al,al
    0x2d5d25d: je     2d5d2c8
    0x2d5d25f: mov    rdi,rbx
    0x2d5d262: call   1e32290 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::front()@plt>
    0x2d5d267: mov    rcx,QWORD PTR [rax]
    0x2d5d26a: mov    QWORD PTR [rsp+0x8],rcx
    0x2d5d26f: mov    rax,QWORD PTR [rax+0x8]
    0x2d5d273: mov    QWORD PTR [rsp+0x10],rax
    0x2d5d278: test   rax,rax
    0x2d5d27b: je     2d5d286
    0x2d5d27d: lock add QWORD PTR [rax+0x8],0x1
    0x2d5d286: mov    rdi,rbx
    0x2d5d289: call   1f1eb70 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::pop_front()@plt>
    0x2d5d28e: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d5d293: test   rdi,rdi
    0x2d5d296: je     2d5d2ba
    0x2d5d298: mov    rax,QWORD PTR [rdi]
    0x2d5d29b: call   QWORD PTR [rax+0x38]
    0x2d5d29e: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d5d2a3: mov    rax,QWORD PTR [rdi]
    0x2d5d2a6: call   QWORD PTR [rax+0x20]
    0x2d5d2a9: test   al,al
    0x2d5d2ab: je     2d5d2ba
    0x2d5d2ad: lea    rsi,[rsp+0x8]
    0x2d5d2b2: mov    rdi,r14
    0x2d5d2b5: call   1f253e0 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::push_front(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&)@plt>
    0x2d5d2ba: lea    rdi,[rsp+0x8]
    0x2d5d2bf: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d5d2c4: mov    al,0x1
    0x2d5d2c6: jmp    2d5d2ca
    0x2d5d2c8: xor    eax,eax
    0x2d5d2ca: add    rsp,0x18
    0x2d5d2ce: pop    rbx
    0x2d5d2cf: pop    r14
    0x2d5d2d1: ret
    0x2d5d2d2: mov    rbx,rax
    0x2d5d2d5: lea    rdi,[rsp+0x8]
    0x2d5d2da: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d5d2df: mov    rdi,rbx
    0x2d5d2e2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5d230";
}
// XP2 pending 0x2d5d070
void GameCore::WorldBuilder::Command::Manager::ClearUndo() {
    /* XP2 assembly
    0x2d5d070: push   rbx
    0x2d5d071: mov    rbx,rdi
    0x2d5d074: call   1e34280 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::clear()@plt>
    0x2d5d079: mov    DWORD PTR [rbx+0x30],0x0
    0x2d5d080: pop    rbx
    0x2d5d081: ret
    */
    throw "TODO: reconstruct 0x2d5d070";
}
// XP2 pending 0x2d5d060
void GameCore::WorldBuilder::Command::Manager::ClearRedo() {
    /* XP2 assembly
    0x2d5d060: add    rdi,0x18
    0x2d5d064: jmp    1e34280 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2d5d060";
}
// XP2 pending 0x2d5d2f0
void GameCore::WorldBuilder::Command::Manager::StartBlock() {
    /* XP2 assembly
    0x2d5d2f0: push   rbp
    0x2d5d2f1: push   r14
    0x2d5d2f3: push   rbx
    0x2d5d2f4: sub    rsp,0x10
    0x2d5d2f8: mov    rbx,rdi
    0x2d5d2fb: mov    eax,DWORD PTR [rbx+0x30]
    0x2d5d2fe: test   eax,eax
    0x2d5d300: jne    2d5d365
    0x2d5d302: mov    rdi,rbx
    0x2d5d305: call   1fa3ce0 <GameCore::WorldBuilder::Command::Manager::ClearRedo()@plt>
    0x2d5d30a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5d30f: mov    r14d,eax
    0x2d5d312: lea    rdx,[rip+0x22c587]        # 2f898a0 <typeinfo name for GameCore::WorldBuilder::City::PopulationHandler+0x40>
    0x2d5d319: mov    edi,0x28
    0x2d5d31e: mov    ecx,0xe0
    0x2d5d323: mov    r8d,0x33
    0x2d5d329: xor    r9d,r9d
    0x2d5d32c: mov    esi,r14d
    0x2d5d32f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5d334: mov    rbp,rax
    0x2d5d337: mov    rdi,rbp
    0x2d5d33a: call   1eb8900 <GameCore::WorldBuilder::Command::BlockCommand::BlockCommand()@plt>
    0x2d5d33f: mov    r14,rsp
    0x2d5d342: xor    edx,edx
    0x2d5d344: mov    rdi,r14
    0x2d5d347: mov    rsi,rbp
    0x2d5d34a: call   1e37390 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::Command::BlockCommand>(GameCore::WorldBuilder::Command::BlockCommand*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::Command::BlockCommand*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d5d34f: mov    rdi,rbx
    0x2d5d352: mov    rsi,r14
    0x2d5d355: call   1f253e0 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::push_front(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&)@plt>
    0x2d5d35a: mov    rdi,rsp
    0x2d5d35d: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d5d362: mov    eax,DWORD PTR [rbx+0x30]
    0x2d5d365: add    eax,0x1
    0x2d5d368: mov    DWORD PTR [rbx+0x30],eax
    0x2d5d36b: add    rsp,0x10
    0x2d5d36f: pop    rbx
    0x2d5d370: pop    r14
    0x2d5d372: pop    rbp
    0x2d5d373: ret
    0x2d5d374: mov    rbx,rax
    0x2d5d377: mov    rdi,rsp
    0x2d5d37a: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d5d37f: mov    rdi,rbx
    0x2d5d382: call   1f76d40 <_Unwind_Resume@plt>
    0x2d5d387: mov    rbx,rax
    0x2d5d38a: lea    rdx,[rip+0x22c50f]        # 2f898a0 <typeinfo name for GameCore::WorldBuilder::City::PopulationHandler+0x40>
    0x2d5d391: mov    ecx,0xe0
    0x2d5d396: mov    r8d,0x33
    0x2d5d39c: xor    r9d,r9d
    0x2d5d39f: mov    rdi,rbp
    0x2d5d3a2: mov    esi,r14d
    0x2d5d3a5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d5d3aa: mov    rdi,rbx
    0x2d5d3ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5d2f0";
}
// XP2 pending 0x2d5d3c0
void GameCore::WorldBuilder::Command::Manager::EndBlock() {
    /* XP2 assembly
    0x2d5d3c0: push   rbx
    0x2d5d3c1: mov    rbx,rdi
    0x2d5d3c4: mov    eax,DWORD PTR [rbx+0x30]
    0x2d5d3c7: test   eax,eax
    0x2d5d3c9: je     2d5d3d3
    0x2d5d3cb: add    eax,0xffffffff
    0x2d5d3ce: mov    DWORD PTR [rbx+0x30],eax
    0x2d5d3d1: je     2d5d3d5
    0x2d5d3d3: pop    rbx
    0x2d5d3d4: ret
    0x2d5d3d5: mov    rdi,rbx
    0x2d5d3d8: call   1ec1560 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::size() const@plt>
    0x2d5d3dd: test   eax,eax
    0x2d5d3df: je     2d5d3d3
    0x2d5d3e1: mov    rdi,rbx
    0x2d5d3e4: call   1e32290 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::front()@plt>
    0x2d5d3e9: mov    rdi,QWORD PTR [rax]
    0x2d5d3ec: mov    rax,QWORD PTR [rdi]
    0x2d5d3ef: call   QWORD PTR [rax+0x10]
    0x2d5d3f2: cmp    eax,0x16244647
    0x2d5d3f7: jne    2d5d3d3
    0x2d5d3f9: mov    rdi,rbx
    0x2d5d3fc: call   1e32290 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::front()@plt>
    0x2d5d401: mov    rdi,QWORD PTR [rax]
    0x2d5d404: call   1ec5a50 <GameCore::WorldBuilder::Command::BlockCommand::IsClosed() const@plt>
    0x2d5d409: test   al,al
    0x2d5d40b: jne    2d5d3d3
    0x2d5d40d: mov    rdi,rbx
    0x2d5d410: call   1e32290 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::front()@plt>
    0x2d5d415: mov    rdi,QWORD PTR [rax]
    0x2d5d418: mov    esi,0x1
    0x2d5d41d: pop    rbx
    0x2d5d41e: jmp    1f2b910 <GameCore::WorldBuilder::Command::BlockCommand::SetClosed(bool)@plt>
    */
    throw "TODO: reconstruct 0x2d5d3c0";
}
// XP2 pending 0x2d5d430
GameCore::WorldBuilder::Command::Manager & GameCore::WorldBuilder::Command::Manager::GetInstance() {
    /* XP2 assembly
    0x2d5d430: push   rax
    0x2d5d431: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d5d436: mov    rdi,rax
    0x2d5d439: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d5d43e: pop    rcx
    0x2d5d43f: ret
    */
    throw "TODO: reconstruct 0x2d5d430";
}
#endif // XP2 scaffold
