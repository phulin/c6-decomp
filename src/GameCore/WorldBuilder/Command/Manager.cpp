#include "GameCore/WorldBuilder/Command/Manager.hpp"
#include "GameCore/WorldBuilder/Command/BlockCommand.hpp"

namespace GameCore::WorldBuilder::Command {

// XP2 pending 0x2d5a660
void Manager::Add(GameCore::WorldBuilder::Command::Instance * pkInstance) {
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
    xp2::unimplemented(0x2d5a660);
}

// Linux XP2 RVA 0x2d5cfb0
Manager::Manager() : m_uiBlockReferenceCount(0) {}

// Linux XP2 RVA 0x2d5cff0
Manager::~Manager() {
    Uninitialize();
}

// Linux XP2 RVA 0x2d5d030
void Manager::Uninitialize() {
    m_uiBlockReferenceCount = 0;
    ClearRedo();
    ClearUndo();
}

// XP2 pending 0x2d5d050
void Manager::Initialize() {
    /* XP2 assembly
    0x2d5d050: ret
    */
    xp2::unimplemented(0x2d5d050);
}

// Linux XP2 RVA 0x2d5d060
void Manager::ClearRedo() {
    m_kRedoList.clear();
}

// Linux XP2 RVA 0x2d5d070
void Manager::ClearUndo() {
    m_kUndoList.clear();
    m_uiBlockReferenceCount = 0;
}

// Linux XP2 RVA 0x2d5d090
void Manager::Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance) {
    ClearRedo();
    if (!m_kUndoList.empty() && m_kUndoList.front()->GetType() == 0x16244647u) {
        auto* block = static_cast<BlockCommand*>(m_kUndoList.front().get());
        if (!block->IsClosed()) {
            block->Add(pkInstance);
            return;
        }
    }
    m_kUndoList.push_front(pkInstance);
}

// Linux XP2 RVA 0x2d5d150
bool Manager::CanUndo() {
    return m_kUndoList.size() != 0;
}

// XP2 pending 0x2d5d160
bool Manager::Undo() {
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
    xp2::unimplemented(0x2d5d160);
}

// Linux XP2 RVA 0x2d5d210
bool Manager::CanRedo() {
    return m_kRedoList.size() != 0;
}

// XP2 pending 0x2d5d230
bool Manager::Redo() {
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
    xp2::unimplemented(0x2d5d230);
}

// XP2 pending 0x2d5d2f0
void Manager::StartBlock() {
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
    xp2::unimplemented(0x2d5d2f0);
}

// XP2 pending 0x2d5d3c0
void Manager::EndBlock() {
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
    xp2::unimplemented(0x2d5d3c0);
}

// XP2 pending 0x2d5d430
GameCore::WorldBuilder::Command::Manager & Manager::GetInstance() {
    /* XP2 assembly
    0x2d5d430: push   rax
    0x2d5d431: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d5d436: mov    rdi,rax
    0x2d5d439: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d5d43e: pop    rcx
    0x2d5d43f: ret
    */
    xp2::unimplemented(0x2d5d430);
}

} // namespace GameCore::WorldBuilder::Command
