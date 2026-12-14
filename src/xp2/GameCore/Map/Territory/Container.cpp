#include "xp2/GameCore/Map/Territory/Container.hpp"

namespace xp2::GameCore::Map::Territory {

// XP2 pending 0x2d1e1d0
const GameCore::Map::Territory::Container & Container::Get() {
    /* XP2 assembly
    0x2d1e1d0: push   rax
    0x2d1e1d1: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d1e1d6: lea    rdi,[rax+0x8]
    0x2d1e1da: mov    rax,QWORD PTR [rip+0xde7f67]        # 3b06148 <GameCore::Map::Territory::Container::ms_uiComponentIndex-0xfa450>
    0x2d1e1e1: mov    esi,DWORD PTR [rax]
    0x2d1e1e3: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2d1e1e8: pop    rcx
    0x2d1e1e9: ret
    */
    xp2::unimplemented(0x2d1e1d0);
}

// XP2 pending 0x2d1e290
void Container::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2d1e290: push   r15
    0x2d1e292: push   r14
    0x2d1e294: push   r12
    0x2d1e296: push   rbx
    0x2d1e297: sub    rsp,0x38
    0x2d1e29b: mov    rbx,rsi
    0x2d1e29e: mov    r14,rdi
    0x2d1e2a1: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d1e2a6: mov    r15,rax
    0x2d1e2a9: mov    r12,rsp
    0x2d1e2ac: mov    rdi,r12
    0x2d1e2af: mov    rsi,rbx
    0x2d1e2b2: call   1ef9d80 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function(std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)> const&)@plt>
    0x2d1e2b7: mov    rdi,r15
    0x2d1e2ba: mov    rsi,r14
    0x2d1e2bd: mov    rdx,r12
    0x2d1e2c0: call   1f8a6f0 <GameCore::Map::IInstance::RegisterComponent(char const*, std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>)@plt>
    0x2d1e2c5: mov    rcx,QWORD PTR [rip+0xde7e7c]        # 3b06148 <GameCore::Map::Territory::Container::ms_uiComponentIndex-0xfa450>
    0x2d1e2cc: mov    DWORD PTR [rcx],eax
    0x2d1e2ce: mov    rdi,rsp
    0x2d1e2d1: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2d1e2d6: add    rsp,0x38
    0x2d1e2da: pop    rbx
    0x2d1e2db: pop    r12
    0x2d1e2dd: pop    r14
    0x2d1e2df: pop    r15
    0x2d1e2e1: ret
    0x2d1e2e2: mov    rbx,rax
    0x2d1e2e5: mov    rdi,rsp
    0x2d1e2e8: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2d1e2ed: mov    rdi,rbx
    0x2d1e2f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d1e290);
}

// XP2 pending 0x2d1e300
GameCore::Map::Territory::Container * Container::CreateComponent(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2d1e300: push   rbp
    0x2d1e301: push   r14
    0x2d1e303: push   rbx
    0x2d1e304: mov    rbp,rdi
    0x2d1e307: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d1e30c: mov    r14d,eax
    0x2d1e30f: lea    rdx,[rip+0x26624a]        # 2f84560 <typeinfo name for GameCore::Message::Slot<GameCore::Map::Territory::Builder, void, GameCore::Configuration::MapSourceTypes>(GameCore::Map::Territory::Builder*, void (GameCore::Map::Territory::Builder::*)(GameCore::Configuration::MapSourceTypes))::{lambda(GameCore::Configuration::MapSourceTypes)#1}+0x90>
    0x2d1e316: mov    edi,0x80
    0x2d1e31b: mov    ecx,0x15
    0x2d1e320: mov    r8d,0x33
    0x2d1e326: xor    r9d,r9d
    0x2d1e329: mov    esi,r14d
    0x2d1e32c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d1e331: mov    rbx,rax
    0x2d1e334: mov    rdi,rbx
    0x2d1e337: mov    rsi,rbp
    0x2d1e33a: call   1f4eb00 <GameCore::Map::Territory::Container::Container(GameCore::Map::IInstance*)@plt>
    0x2d1e33f: mov    rax,rbx
    0x2d1e342: pop    rbx
    0x2d1e343: pop    r14
    0x2d1e345: pop    rbp
    0x2d1e346: ret
    0x2d1e347: mov    rbp,rax
    0x2d1e34a: lea    rdx,[rip+0x26620f]        # 2f84560 <typeinfo name for GameCore::Message::Slot<GameCore::Map::Territory::Builder, void, GameCore::Configuration::MapSourceTypes>(GameCore::Map::Territory::Builder*, void (GameCore::Map::Territory::Builder::*)(GameCore::Configuration::MapSourceTypes))::{lambda(GameCore::Configuration::MapSourceTypes)#1}+0x90>
    0x2d1e351: mov    ecx,0x15
    0x2d1e356: mov    r8d,0x33
    0x2d1e35c: xor    r9d,r9d
    0x2d1e35f: mov    rdi,rbx
    0x2d1e362: mov    esi,r14d
    0x2d1e365: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d1e36a: mov    rdi,rbp
    0x2d1e36d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d1e300);
}

// XP2 pending 0x2d1e3e0
// XP2 pending 0x2d1e410
Container::~Container() {
    /* XP2 assembly
    0x2d1e3e0: push   rbx
    0x2d1e3e1: mov    rbx,rdi
    0x2d1e3e4: mov    rax,QWORD PTR [rip+0xdf6975]        # 3b14d60 <vtable for GameCore::Map::Territory::Container+0x20fd0>
    0x2d1e3eb: add    rax,0x10
    0x2d1e3ef: mov    QWORD PTR [rbx],rax
    0x2d1e3f2: lea    rdi,[rbx+0x60]
    0x2d1e3f6: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x2d1e3fb: lea    rdi,[rbx+0x18]
    0x2d1e3ff: call   1faf9c0 <RecycledIDContainer<GameCore::Map::Territory::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2d1e404: mov    rdi,rbx
    0x2d1e407: pop    rbx
    0x2d1e408: jmp    1ed5570 <GameCore::Map::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2d1e410: push   rbx
    0x2d1e411: mov    rbx,rdi
    0x2d1e414: call   1eb3a80 <GameCore::Map::Territory::Container::~Container()@plt>
    0x2d1e419: mov    rdi,rbx
    0x2d1e41c: pop    rbx
    0x2d1e41d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d1e3e0);
}

// XP2 pending 0x2d1e9d0
bool Container::Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize) {
    /* XP2 assembly
    0x2d1e9d0: push   r14
    0x2d1e9d2: push   rbx
    0x2d1e9d3: push   rax
    0x2d1e9d4: mov    rbx,rsi
    0x2d1e9d7: mov    r14,rdi
    0x2d1e9da: lea    rsi,[rsp+0x4]
    0x2d1e9df: mov    rdi,rbx
    0x2d1e9e2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d1e9e7: lea    rsi,[r14+0x18]
    0x2d1e9eb: mov    rdi,rbx
    0x2d1e9ee: call   1ec8590 <Serialization::IStream& Serialization::operator>><GameCore::Map::Territory::Instance, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::Territory::Instance, 8u, 16u>&)@plt>
    0x2d1e9f3: lea    rsi,[r14+0x60]
    0x2d1e9f7: mov    rdi,rbx
    0x2d1e9fa: call   1e804e0 <Serialization::IStream& Serialization::operator>><unsigned int>(Serialization::IStream&, eastl::vector<unsigned int, eastl::allocator>&)@plt>
    0x2d1e9ff: mov    al,0x1
    0x2d1ea01: add    rsp,0x8
    0x2d1ea05: pop    rbx
    0x2d1ea06: pop    r14
    0x2d1ea08: ret
    */
    xp2::unimplemented(0x2d1e9d0);
}

// XP2 pending 0x2d1ea10
bool Container::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2d1ea10: push   r14
    0x2d1ea12: push   rbx
    0x2d1ea13: push   rax
    0x2d1ea14: mov    rbx,rsi
    0x2d1ea17: mov    r14,rdi
    0x2d1ea1a: lea    rsi,[rip+0x265b9f]        # 2f845c0 <GameCore::Map::Territory::CurrentVersion>
    0x2d1ea21: mov    rdi,rbx
    0x2d1ea24: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d1ea29: lea    rsi,[r14+0x18]
    0x2d1ea2d: mov    rdi,rbx
    0x2d1ea30: call   1f323d0 <Serialization::OStream& Serialization::operator<< <GameCore::Map::Territory::Instance, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::Territory::Instance, 8u, 16u> const&)@plt>
    0x2d1ea35: lea    rsi,[r14+0x60]
    0x2d1ea39: mov    rdi,rbx
    0x2d1ea3c: call   1f24170 <Serialization::OStream& Serialization::operator<< <unsigned int>(Serialization::OStream&, eastl::vector<unsigned int, eastl::allocator> const&)@plt>
    0x2d1ea41: mov    al,0x1
    0x2d1ea43: add    rsp,0x8
    0x2d1ea47: pop    rbx
    0x2d1ea48: pop    r14
    0x2d1ea4a: ret
    */
    xp2::unimplemented(0x2d1ea10);
}

} // namespace xp2::GameCore::Map::Territory
