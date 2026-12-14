#include "xp2/GameCore/WorldBuilder/Player/CommandInitializeBase.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

// XP2 pending 0x2d6c970
CommandInitializeBase::CommandInitializeBase(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6c970: push   r15
    0x2d6c972: push   r14
    0x2d6c974: push   r12
    0x2d6c976: push   rbx
    0x2d6c977: push   rax
    0x2d6c978: mov    r15,rdi
    0x2d6c97b: call   1eda910 <GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes)@plt>
    0x2d6c980: mov    rax,QWORD PTR [rip+0xdad251]        # 3b19bd8 <vtable for GameCore::WorldBuilder::Player::CommandInitializeBase+0x216b8>
    0x2d6c987: add    rax,0x10
    0x2d6c98b: mov    QWORD PTR [r15],rax
    0x2d6c98e: lea    rbx,[r15-0x8]
    0x2d6c992: xor    r12d,r12d
    0x2d6c995: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d6c9a0: lea    r14,[rbx+0x18]
    0x2d6c9a4: mov    rdi,r14
    0x2d6c9a7: call   1e831f0 <GameCore::WorldBuilder::Player::CommandInitializeBase::State::State()@plt>
    0x2d6c9ac: add    r12,0xffffffffffffffe8
    0x2d6c9b0: mov    rbx,r14
    0x2d6c9b3: cmp    r12,0xffffffffffffffd0
    0x2d6c9b7: jne    2d6c9a0
    0x2d6c9b9: xor    esi,esi
    0x2d6c9bb: mov    rdi,r15
    0x2d6c9be: call   1f60280 <GameCore::WorldBuilder::Player::CommandInitializeBase::CopyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States)@plt>
    0x2d6c9c3: add    rsp,0x8
    0x2d6c9c7: pop    rbx
    0x2d6c9c8: pop    r12
    0x2d6c9ca: pop    r14
    0x2d6c9cc: pop    r15
    0x2d6c9ce: ret
    0x2d6c9cf: mov    r14,rax
    0x2d6c9d2: lea    rbx,[r15+0x28]
    0x2d6c9d6: mov    r12,0xffffffffffffffd0
    0x2d6c9dd: nop    DWORD PTR [rax]
    0x2d6c9e0: mov    rdi,rbx
    0x2d6c9e3: call   1f125f0 <GameCore::WorldBuilder::Player::CommandInitializeBase::State::~State()@plt>
    0x2d6c9e8: add    rbx,0xffffffffffffffe8
    0x2d6c9ec: add    r12,0x18
    0x2d6c9f0: jne    2d6c9e0
    0x2d6c9f2: jmp    2d6ca12
    0x2d6c9f4: mov    r14,rax
    0x2d6c9f7: test   r12,r12
    0x2d6c9fa: je     2d6ca12
    0x2d6c9fc: nop    DWORD PTR [rax+0x0]
    0x2d6ca00: mov    rdi,rbx
    0x2d6ca03: call   1f125f0 <GameCore::WorldBuilder::Player::CommandInitializeBase::State::~State()@plt>
    0x2d6ca08: add    rbx,0xffffffffffffffe8
    0x2d6ca0c: add    r12,0x18
    0x2d6ca10: jne    2d6ca00
    0x2d6ca12: mov    rdi,r15
    0x2d6ca15: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6ca1a: mov    rdi,r14
    0x2d6ca1d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6c970);
}

// XP2 pending 0x2d6ca30
void CommandInitializeBase::CopyState(xp2::Type<"GameCore::WorldBuilder::Player::CommandInitializeBase::States"> eState) {
    /* XP2 assembly
    0x2d6ca30: push   rbp
    0x2d6ca31: push   r15
    0x2d6ca33: push   r14
    0x2d6ca35: push   rbx
    0x2d6ca36: push   rax
    0x2d6ca37: mov    r14d,esi
    0x2d6ca3a: mov    rbx,rdi
    0x2d6ca3d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6ca42: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6ca45: mov    rdi,rax
    0x2d6ca48: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6ca4d: test   al,al
    0x2d6ca4f: je     2d6caab
    0x2d6ca51: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6ca56: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6ca59: mov    rdi,rax
    0x2d6ca5c: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6ca61: mov    r15,rax
    0x2d6ca64: mov    rdi,r15
    0x2d6ca67: call   1fb9118 <GameCore::Configuration::Player::Instance::GetSlotStatus() const@plt>
    0x2d6ca6c: mov    ecx,r14d
    0x2d6ca6f: lea    rbp,[rcx+rcx*2]
    0x2d6ca73: mov    DWORD PTR [rbx+rbp*8+0x10],eax
    0x2d6ca77: xor    esi,esi
    0x2d6ca79: mov    rdi,r15
    0x2d6ca7c: call   1fb94b8 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const@plt>
    0x2d6ca81: lea    rdi,[rbx+rbp*8]
    0x2d6ca85: add    rdi,0x18
    0x2d6ca89: mov    rsi,rax
    0x2d6ca8c: call   1ede330 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(char const*)@plt>
    0x2d6ca91: xor    esi,esi
    0x2d6ca93: mov    rdi,r15
    0x2d6ca96: call   1fb8f28 <GameCore::Configuration::Player::Instance::GetCivilizationTypeName(bool) const@plt>
    0x2d6ca9b: lea    rdi,[rbx+rbp*8]
    0x2d6ca9f: add    rdi,0x20
    0x2d6caa3: mov    rsi,rax
    0x2d6caa6: call   1ede330 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(char const*)@plt>
    0x2d6caab: add    rsp,0x8
    0x2d6caaf: pop    rbx
    0x2d6cab0: pop    r14
    0x2d6cab2: pop    r15
    0x2d6cab4: pop    rbp
    0x2d6cab5: ret
    */
    xp2::unimplemented(0x2d6ca30);
}

// XP2 pending 0x2d6cac0
void CommandInitializeBase::ApplyState(xp2::Type<"GameCore::WorldBuilder::Player::CommandInitializeBase::States"> eState) {
    /* XP2 assembly
    0x2d6cac0: push   rbp
    0x2d6cac1: push   r15
    0x2d6cac3: push   r14
    0x2d6cac5: push   rbx
    0x2d6cac6: push   rax
    0x2d6cac7: mov    r14d,esi
    0x2d6caca: mov    rbx,rdi
    0x2d6cacd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cad2: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cad5: mov    rdi,rax
    0x2d6cad8: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6cadd: test   al,al
    0x2d6cadf: je     2d6cb41
    0x2d6cae1: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6cae6: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cae9: mov    rdi,rax
    0x2d6caec: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6caf1: mov    r15,rax
    0x2d6caf4: mov    eax,r14d
    0x2d6caf7: lea    rbp,[rax+rax*2]
    0x2d6cafb: mov    esi,DWORD PTR [rbx+rbp*8+0x10]
    0x2d6caff: mov    rdi,r15
    0x2d6cb02: call   1fb29c0 <GameCore::Configuration::Player::Instance::SetSlotStatus(GameCore::SlotStatus)@plt>
    0x2d6cb07: lea    rdi,[rbx+rbp*8]
    0x2d6cb0b: add    rdi,0x18
    0x2d6cb0f: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d6cb14: mov    rdi,r15
    0x2d6cb17: mov    rsi,rax
    0x2d6cb1a: call   1ef6750 <GameCore::Configuration::Player::Instance::SetLeaderTypeName(char const*)@plt>
    0x2d6cb1f: lea    rdi,[rbx+rbp*8]
    0x2d6cb23: add    rdi,0x20
    0x2d6cb27: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d6cb2c: mov    rdi,r15
    0x2d6cb2f: mov    rsi,rax
    0x2d6cb32: add    rsp,0x8
    0x2d6cb36: pop    rbx
    0x2d6cb37: pop    r14
    0x2d6cb39: pop    r15
    0x2d6cb3b: pop    rbp
    0x2d6cb3c: jmp    1f831d0 <GameCore::Configuration::Player::Instance::SetCivilizationTypeName(char const*)@plt>
    0x2d6cb41: add    rsp,0x8
    0x2d6cb45: pop    rbx
    0x2d6cb46: pop    r14
    0x2d6cb48: pop    r15
    0x2d6cb4a: pop    rbp
    0x2d6cb4b: ret
    */
    xp2::unimplemented(0x2d6cac0);
}

// XP2 pending 0x2d6cb50
void CommandInitializeBase::Close() {
    /* XP2 assembly
    0x2d6cb50: mov    esi,0x1
    0x2d6cb55: jmp    1f60280 <GameCore::WorldBuilder::Player::CommandInitializeBase::CopyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States)@plt>
    */
    xp2::unimplemented(0x2d6cb50);
}

// XP2 pending 0x2d6e800
// XP2 pending 0x2d6e840
CommandInitializeBase::~CommandInitializeBase() {
    /* XP2 assembly
    0x2d6e800: ud2
    */
    /* XP2 assembly
    0x2d6e840: push   r15
    0x2d6e842: push   r14
    0x2d6e844: push   rbx
    0x2d6e845: mov    r14,rdi
    0x2d6e848: mov    rax,QWORD PTR [rip+0xdab389]        # 3b19bd8 <vtable for GameCore::WorldBuilder::Player::CommandInitializeBase+0x216b8>
    0x2d6e84f: add    rax,0x10
    0x2d6e853: mov    QWORD PTR [r14],rax
    0x2d6e856: lea    rbx,[r14+0x28]
    0x2d6e85a: mov    r15,0xffffffffffffffd0
    0x2d6e861: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d6e870: mov    rdi,rbx
    0x2d6e873: call   1f125f0 <GameCore::WorldBuilder::Player::CommandInitializeBase::State::~State()@plt>
    0x2d6e878: add    rbx,0xffffffffffffffe8
    0x2d6e87c: add    r15,0x18
    0x2d6e880: jne    2d6e870
    0x2d6e882: mov    rdi,r14
    0x2d6e885: pop    rbx
    0x2d6e886: pop    r14
    0x2d6e888: pop    r15
    0x2d6e88a: jmp    1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    */
    xp2::unimplemented(0x2d6e800);
}

// XP2 pending 0x2d6e690
CommandInitializeBase::State::State() {
    /* XP2 assembly
    0x2d6e690: push   r14
    0x2d6e692: push   rbx
    0x2d6e693: push   rax
    0x2d6e694: mov    rbx,rdi
    0x2d6e697: lea    r14,[rbx+0x8]
    0x2d6e69b: mov    rdi,r14
    0x2d6e69e: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d6e6a3: add    rbx,0x10
    0x2d6e6a7: mov    rdi,rbx
    0x2d6e6aa: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d6e6af: add    rsp,0x8
    0x2d6e6b3: pop    rbx
    0x2d6e6b4: pop    r14
    0x2d6e6b6: ret
    0x2d6e6b7: mov    rbx,rax
    0x2d6e6ba: mov    rdi,r14
    0x2d6e6bd: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6e6c2: mov    rdi,rbx
    0x2d6e6c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6e690);
}

// XP2 pending 0x2d6e6d0
CommandInitializeBase::State::~State() {
    /* XP2 assembly
    0x2d6e6d0: push   rbx
    0x2d6e6d1: mov    rbx,rdi
    0x2d6e6d4: lea    rdi,[rbx+0x10]
    0x2d6e6d8: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6e6dd: add    rbx,0x8
    0x2d6e6e1: mov    rdi,rbx
    0x2d6e6e4: pop    rbx
    0x2d6e6e5: jmp    1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2d6e6d0);
}

} // namespace xp2::GameCore::WorldBuilder::Player
