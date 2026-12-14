#include "xp2/GameCore/WorldBuilder/City/CommandCreate.hpp"

namespace xp2::GameCore::WorldBuilder::City {

// XP2 pending 0x2d58760
CommandCreate::CommandCreate(GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x2d58760: push   r15
    0x2d58762: push   r14
    0x2d58764: push   r12
    0x2d58766: push   rbx
    0x2d58767: push   rax
    0x2d58768: mov    rbx,rsi
    0x2d5876b: mov    r15,rdi
    0x2d5876e: call   1e6d820 <GameCore::WorldBuilder::City::BaseCommand::BaseCommand(GameCore::City::Instance*)@plt>
    0x2d58773: mov    rax,QWORD PTR [rip+0xdb367e]        # 3b0bdf8 <vtable for GameCore::WorldBuilder::City::CommandCreate+0x14a88>
    0x2d5877a: add    rax,0x10
    0x2d5877e: mov    QWORD PTR [r15],rax
    0x2d58781: lea    r12,[r15+0x10]
    0x2d58785: mov    rdi,r12
    0x2d58788: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d5878d: lea    r14,[r15+0x18]
    0x2d58791: mov    rdi,r14
    0x2d58794: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d58799: test   rbx,rbx
    0x2d5879c: je     2d587c1
    0x2d5879e: mov    rdi,rbx
    0x2d587a1: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2d587a6: mov    rax,QWORD PTR [rax]
    0x2d587a9: mov    QWORD PTR [r12],rax
    0x2d587ad: mov    rax,QWORD PTR [rbx]
    0x2d587b0: mov    rdi,rbx
    0x2d587b3: call   QWORD PTR [rax+0x30]
    0x2d587b6: mov    rdi,r14
    0x2d587b9: mov    rsi,rax
    0x2d587bc: call   1ede330 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(char const*)@plt>
    0x2d587c1: add    rsp,0x8
    0x2d587c5: pop    rbx
    0x2d587c6: pop    r12
    0x2d587c8: pop    r14
    0x2d587ca: pop    r15
    0x2d587cc: ret
    0x2d587cd: mov    rbx,rax
    0x2d587d0: mov    rdi,r14
    0x2d587d3: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d587d8: jmp    2d587dd
    0x2d587da: mov    rbx,rax
    0x2d587dd: mov    rdi,r15
    0x2d587e0: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d587e5: mov    rdi,rbx
    0x2d587e8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d58760);
}

// XP2 pending 0x2d587f0
const char * CommandCreate::GetName() const {
    /* XP2 assembly
    0x2d587f0: lea    rax,[rip+0x2309e2]        # 2f891d9 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1b9>
    0x2d587f7: ret
    */
    xp2::unimplemented(0x2d587f0);
}

// XP2 pending 0x2d58800
bool CommandCreate::CanRedo() const {
    /* XP2 assembly
    0x2d58800: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    xp2::unimplemented(0x2d58800);
}

// XP2 pending 0x2d58810
bool CommandCreate::Redo() {
    /* XP2 assembly
    0x2d58810: push   r14
    0x2d58812: push   rbx
    0x2d58813: sub    rsp,0x28
    0x2d58817: mov    rbx,rdi
    0x2d5881a: call   1ea5040 <GameCore::WorldBuilder::City::BaseCommand::GetPlayerCities()@plt>
    0x2d5881f: mov    r14,rax
    0x2d58822: test   r14,r14
    0x2d58825: je     2d588bf
    0x2d5882b: lea    rdi,[rsp+0x8]
    0x2d58830: call   1e4db30 <GameCore::City::InitializationParameters::InitializationParameters()@plt>
    0x2d58835: lea    rdi,[rbx+0x18]
    0x2d58839: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d5883e: lea    rdi,[rsp+0x18]
    0x2d58843: mov    rsi,rax
    0x2d58846: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2d5884b: mov    rdi,r14
    0x2d5884e: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x2d58853: test   eax,eax
    0x2d58855: sete   BYTE PTR [rsp+0x20]
    0x2d5885a: je     2d58860
    0x2d5885c: xor    eax,eax
    0x2d5885e: jmp    2d5886e
    0x2d58860: mov    rdi,r14
    0x2d58863: call   1f5f950 <GameCore::Player::Cities::GetOriginalCapitalCity() const@plt>
    0x2d58868: test   rax,rax
    0x2d5886b: sete   al
    0x2d5886e: mov    BYTE PTR [rsp+0x21],al
    0x2d58872: mov    edx,DWORD PTR [rbx+0x10]
    0x2d58875: mov    ecx,DWORD PTR [rbx+0x14]
    0x2d58878: lea    rsi,[rsp+0x8]
    0x2d5887d: xor    r8d,r8d
    0x2d58880: mov    rdi,r14
    0x2d58883: call   1eb85f0 <GameCore::Player::Cities::Create(GameCore::City::InitializationParameters const&, int, int, GameCore::City::Placement::Parameters const*)@plt>
    0x2d58888: test   rax,rax
    0x2d5888b: je     2d588b5
    0x2d5888d: mov    rdi,rsp
    0x2d58890: mov    rsi,rax
    0x2d58893: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2d58898: add    rbx,0x8
    0x2d5889c: mov    rsi,rsp
    0x2d5889f: mov    rdi,rbx
    0x2d588a2: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2d588a7: lea    rdi,[rsp+0x8]
    0x2d588ac: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2d588b1: mov    al,0x1
    0x2d588b3: jmp    2d588c1
    0x2d588b5: lea    rdi,[rsp+0x8]
    0x2d588ba: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2d588bf: xor    eax,eax
    0x2d588c1: add    rsp,0x28
    0x2d588c5: pop    rbx
    0x2d588c6: pop    r14
    0x2d588c8: ret
    0x2d588c9: jmp    2d588cd
    0x2d588cb: jmp    2d588cd
    0x2d588cd: mov    rbx,rax
    0x2d588d0: lea    rdi,[rsp+0x8]
    0x2d588d5: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2d588da: mov    rdi,rbx
    0x2d588dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d58810);
}

// XP2 pending 0x2d588f0
bool CommandCreate::CanUndo() const {
    /* XP2 assembly
    0x2d588f0: jmp    1eb8790 <GameCore::WorldBuilder::City::BaseCommand::IsValidID() const@plt>
    */
    xp2::unimplemented(0x2d588f0);
}

// XP2 pending 0x2d58900
bool CommandCreate::Undo() {
    /* XP2 assembly
    0x2d58900: push   rax
    0x2d58901: call   1ee91c0 <GameCore::WorldBuilder::City::BaseCommand::GetCity()@plt>
    0x2d58906: test   rax,rax
    0x2d58909: je     2d5891c
    0x2d5890b: mov    esi,0x1
    0x2d58910: mov    rdi,rax
    0x2d58913: call   1e26060 <GameCore::City::Manager::Destroy(GameCore::City::Instance*, bool)@plt>
    0x2d58918: mov    al,0x1
    0x2d5891a: jmp    2d5891e
    0x2d5891c: xor    eax,eax
    0x2d5891e: pop    rcx
    0x2d5891f: ret
    */
    xp2::unimplemented(0x2d58900);
}

// XP2 pending 0x2d5a7b0
// XP2 pending 0x2d5a7e0
CommandCreate::~CommandCreate() {
    /* XP2 assembly
    0x2d5a7b0: push   rbx
    0x2d5a7b1: mov    rbx,rdi
    0x2d5a7b4: mov    rax,QWORD PTR [rip+0xdb163d]        # 3b0bdf8 <vtable for GameCore::WorldBuilder::City::CommandCreate+0x14a88>
    0x2d5a7bb: add    rax,0x10
    0x2d5a7bf: mov    QWORD PTR [rbx],rax
    0x2d5a7c2: lea    rdi,[rbx+0x18]
    0x2d5a7c6: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d5a7cb: mov    rdi,rbx
    0x2d5a7ce: pop    rbx
    0x2d5a7cf: jmp    1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x2d5a7e0: push   rbx
    0x2d5a7e1: mov    rbx,rdi
    0x2d5a7e4: call   1e09e70 <GameCore::WorldBuilder::City::CommandCreate::~CommandCreate()@plt>
    0x2d5a7e9: mov    rdi,rbx
    0x2d5a7ec: pop    rbx
    0x2d5a7ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d5a7b0);
}

// XP2 pending 0x2d5a800
unsigned int CommandCreate::GetType() const {
    /* XP2 assembly
    0x2d5a800: mov    eax,0x390f11b4
    0x2d5a805: ret
    */
    xp2::unimplemented(0x2d5a800);
}

} // namespace xp2::GameCore::WorldBuilder::City
