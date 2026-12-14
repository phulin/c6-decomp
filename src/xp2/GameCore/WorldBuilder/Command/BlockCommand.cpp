#include "xp2/GameCore/WorldBuilder/Command/BlockCommand.hpp"

namespace xp2::GameCore::WorldBuilder::Command {

// XP2 pending 0x2d5cd40
BlockCommand::BlockCommand() {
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
    xp2::unimplemented(0x2d5cd40);
}

// XP2 pending 0x2d5cd70
const char * BlockCommand::GetName() const {
    /* XP2 assembly
    0x2d5cd70: lea    rax,[rip+0x22cb1b]        # 2f89892 <typeinfo name for GameCore::WorldBuilder::City::PopulationHandler+0x32>
    0x2d5cd77: ret
    */
    xp2::unimplemented(0x2d5cd70);
}

// XP2 pending 0x2d5cd80
bool BlockCommand::CanUndo() const {
    /* XP2 assembly
    0x2d5cd80: mov    al,BYTE PTR [rdi+0x21]
    0x2d5cd83: ret
    */
    xp2::unimplemented(0x2d5cd80);
}

// XP2 pending 0x2d5cd90
bool BlockCommand::Undo() {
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
    xp2::unimplemented(0x2d5cd90);
}

// XP2 pending 0x2d5ce30
bool BlockCommand::CanRedo() const {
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
    xp2::unimplemented(0x2d5ce30);
}

// XP2 pending 0x2d5ced0
bool BlockCommand::Redo() {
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
    xp2::unimplemented(0x2d5ced0);
}

// XP2 pending 0x2d5cf70
void BlockCommand::SetClosed(bool bState) {
    /* XP2 assembly
    0x2d5cf70: mov    BYTE PTR [rdi+0x20],sil
    0x2d5cf74: ret
    */
    xp2::unimplemented(0x2d5cf70);
}

// XP2 pending 0x2d5cf80
void BlockCommand::Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance) {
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
    xp2::unimplemented(0x2d5cf80);
}

// XP2 pending 0x2d5d600
bool BlockCommand::IsClosed() const {
    /* XP2 assembly
    0x2d5d600: mov    al,BYTE PTR [rdi+0x20]
    0x2d5d603: ret
    */
    xp2::unimplemented(0x2d5d600);
}

// XP2 pending 0x2d5d6b0
// XP2 pending 0x2d5d6d0
BlockCommand::~BlockCommand() {
    /* XP2 assembly
    0x2d5d6b0: mov    rax,QWORD PTR [rip+0xdab9d9]        # 3b09090 <vtable for GameCore::WorldBuilder::Command::BlockCommand+0x11818>
    0x2d5d6b7: add    rax,0x10
    0x2d5d6bb: mov    QWORD PTR [rdi],rax
    0x2d5d6be: add    rdi,0x8
    0x2d5d6c2: jmp    1f5d3d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::~ListBase()@plt>
    */
    /* XP2 assembly
    0x2d5d6d0: push   rbx
    0x2d5d6d1: mov    rbx,rdi
    0x2d5d6d4: call   1e6ee60 <GameCore::WorldBuilder::Command::BlockCommand::~BlockCommand()@plt>
    0x2d5d6d9: mov    rdi,rbx
    0x2d5d6dc: pop    rbx
    0x2d5d6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d5d6b0);
}

// XP2 pending 0x2d5d6f0
unsigned int BlockCommand::GetType() const {
    /* XP2 assembly
    0x2d5d6f0: mov    eax,0x16244647
    0x2d5d6f5: ret
    */
    xp2::unimplemented(0x2d5d6f0);
}

} // namespace xp2::GameCore::WorldBuilder::Command
