
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::BaseCommand
// XP2 pending 0x2d5a970
GameCore::WorldBuilder::City::BaseCommand::~BaseCommand() {
    /* XP2 assembly
    0x2d5a970: ud2
    */
    throw "TODO: reconstruct 0x2d5a970";
}
// XP2 pending 0x2d58520
GameCore::WorldBuilder::City::BaseCommand::BaseCommand() {
    /* XP2 assembly
    0x2d58520: push   r14
    0x2d58522: push   rbx
    0x2d58523: push   rax
    0x2d58524: mov    rbx,rdi
    0x2d58527: call   1f2b5e0 <GameCore::WorldBuilder::Command::Instance::Instance()@plt>
    0x2d5852c: mov    rax,QWORD PTR [rip+0xdbca9d]        # 3b14fd0 <vtable for GameCore::WorldBuilder::City::BaseCommand+0x1dcb8>
    0x2d58533: add    rax,0x10
    0x2d58537: mov    QWORD PTR [rbx],rax
    0x2d5853a: lea    rdi,[rbx+0x8]
    0x2d5853e: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2d58543: add    rsp,0x8
    0x2d58547: pop    rbx
    0x2d58548: pop    r14
    0x2d5854a: ret
    0x2d5854b: mov    r14,rax
    0x2d5854e: mov    rdi,rbx
    0x2d58551: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d58556: mov    rdi,r14
    0x2d58559: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d58520";
}
// XP2 pending 0x2d58560
GameCore::WorldBuilder::City::BaseCommand::BaseCommand(GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x2d58560: push   r15
    0x2d58562: push   r14
    0x2d58564: push   rbx
    0x2d58565: sub    rsp,0x10
    0x2d58569: mov    r15,rsi
    0x2d5856c: mov    r14,rdi
    0x2d5856f: call   1f2b5e0 <GameCore::WorldBuilder::Command::Instance::Instance()@plt>
    0x2d58574: mov    rax,QWORD PTR [rip+0xdbca55]        # 3b14fd0 <vtable for GameCore::WorldBuilder::City::BaseCommand+0x1dcb8>
    0x2d5857b: add    rax,0x10
    0x2d5857f: mov    QWORD PTR [r14],rax
    0x2d58582: lea    rbx,[r14+0x8]
    0x2d58586: mov    rdi,rbx
    0x2d58589: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2d5858e: test   r15,r15
    0x2d58591: je     2d585ad
    0x2d58593: lea    rdi,[rsp+0x8]
    0x2d58598: mov    rsi,r15
    0x2d5859b: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2d585a0: lea    rsi,[rsp+0x8]
    0x2d585a5: mov    rdi,rbx
    0x2d585a8: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2d585ad: add    rsp,0x10
    0x2d585b1: pop    rbx
    0x2d585b2: pop    r14
    0x2d585b4: pop    r15
    0x2d585b6: ret
    0x2d585b7: jmp    2d585b9
    0x2d585b9: mov    rbx,rax
    0x2d585bc: mov    rdi,r14
    0x2d585bf: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d585c4: mov    rdi,rbx
    0x2d585c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d58560";
}
// XP2 pending 0x2d585d0
GameCore::WorldBuilder::City::BaseCommand::BaseCommand(GameCore::Player::CityID kCityID) {
    /* XP2 assembly
    0x2d585d0: push   r15
    0x2d585d2: push   r14
    0x2d585d4: push   rbx
    0x2d585d5: mov    r14,rsi
    0x2d585d8: mov    r15,rdi
    0x2d585db: call   1f2b5e0 <GameCore::WorldBuilder::Command::Instance::Instance()@plt>
    0x2d585e0: mov    rax,QWORD PTR [rip+0xdbc9e9]        # 3b14fd0 <vtable for GameCore::WorldBuilder::City::BaseCommand+0x1dcb8>
    0x2d585e7: add    rax,0x10
    0x2d585eb: mov    QWORD PTR [r15],rax
    0x2d585ee: lea    rbx,[r15+0x8]
    0x2d585f2: mov    rdi,rbx
    0x2d585f5: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2d585fa: mov    rdi,rbx
    0x2d585fd: mov    rsi,r14
    0x2d58600: pop    rbx
    0x2d58601: pop    r14
    0x2d58603: pop    r15
    0x2d58605: jmp    1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2d5860a: mov    rbx,rax
    0x2d5860d: mov    rdi,r15
    0x2d58610: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d58615: mov    rdi,rbx
    0x2d58618: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d585d0";
}
// XP2 pending 0x2d58620
bool GameCore::WorldBuilder::City::BaseCommand::IsValidID() const {
    /* XP2 assembly
    0x2d58620: push   r14
    0x2d58622: push   rbx
    0x2d58623: push   rax
    0x2d58624: mov    rbx,rdi
    0x2d58627: add    rbx,0x8
    0x2d5862b: mov    rdi,rbx
    0x2d5862e: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d58633: test   al,al
    0x2d58635: je     2d58667
    0x2d58637: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d5863c: mov    r14,rax
    0x2d5863f: mov    rdi,rbx
    0x2d58642: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d58647: mov    rdi,r14
    0x2d5864a: mov    esi,eax
    0x2d5864c: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d58651: test   al,al
    0x2d58653: je     2d58667
    0x2d58655: mov    rdi,rbx
    0x2d58658: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d5865d: mov    rcx,rax
    0x2d58660: mov    al,0x1
    0x2d58662: test   rcx,rcx
    0x2d58665: jne    2d58669
    0x2d58667: xor    eax,eax
    0x2d58669: add    rsp,0x8
    0x2d5866d: pop    rbx
    0x2d5866e: pop    r14
    0x2d58670: ret
    */
    throw "TODO: reconstruct 0x2d58620";
}
// XP2 pending 0x2d58680
bool GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const {
    /* XP2 assembly
    0x2d58680: push   r14
    0x2d58682: push   rbx
    0x2d58683: push   rax
    0x2d58684: mov    rbx,rdi
    0x2d58687: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d5868c: mov    r14,rax
    0x2d5868f: add    rbx,0x8
    0x2d58693: mov    rdi,rbx
    0x2d58696: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d5869b: mov    rdi,r14
    0x2d5869e: mov    esi,eax
    0x2d586a0: add    rsp,0x8
    0x2d586a4: pop    rbx
    0x2d586a5: pop    r14
    0x2d586a7: jmp    1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2d58680";
}
// XP2 pending 0x2d586b0
GameCore::Player::Instance * GameCore::WorldBuilder::City::BaseCommand::GetPlayer() {
    /* XP2 assembly
    0x2d586b0: push   r14
    0x2d586b2: push   rbx
    0x2d586b3: push   rax
    0x2d586b4: mov    rbx,rdi
    0x2d586b7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d586bc: mov    r14,rax
    0x2d586bf: add    rbx,0x8
    0x2d586c3: mov    rdi,rbx
    0x2d586c6: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d586cb: mov    rdi,r14
    0x2d586ce: mov    esi,eax
    0x2d586d0: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d586d5: test   al,al
    0x2d586d7: je     2d586ed
    0x2d586d9: mov    rdi,rbx
    0x2d586dc: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d586e1: mov    rdi,r14
    0x2d586e4: mov    esi,eax
    0x2d586e6: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d586eb: jmp    2d586ef
    0x2d586ed: xor    eax,eax
    0x2d586ef: add    rsp,0x8
    0x2d586f3: pop    rbx
    0x2d586f4: pop    r14
    0x2d586f6: ret
    */
    throw "TODO: reconstruct 0x2d586b0";
}
// XP2 pending 0x2d58700
GameCore::Player::Cities * GameCore::WorldBuilder::City::BaseCommand::GetPlayerCities() {
    /* XP2 assembly
    0x2d58700: push   rax
    0x2d58701: call   1f24be0 <GameCore::WorldBuilder::City::BaseCommand::GetPlayer()@plt>
    0x2d58706: test   rax,rax
    0x2d58709: je     2d58715
    0x2d5870b: mov    rdi,rax
    0x2d5870e: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2d58713: pop    rcx
    0x2d58714: ret
    0x2d58715: xor    eax,eax
    0x2d58717: pop    rcx
    0x2d58718: ret
    */
    throw "TODO: reconstruct 0x2d58700";
}
// XP2 pending 0x2d58720
GameCore::City::Instance * GameCore::WorldBuilder::City::BaseCommand::GetCity() {
    /* XP2 assembly
    0x2d58720: push   r14
    0x2d58722: push   rbx
    0x2d58723: push   rax
    0x2d58724: mov    rbx,rdi
    0x2d58727: call   1ea5040 <GameCore::WorldBuilder::City::BaseCommand::GetPlayerCities()@plt>
    0x2d5872c: mov    r14,rax
    0x2d5872f: test   r14,r14
    0x2d58732: je     2d58751
    0x2d58734: add    rbx,0x8
    0x2d58738: mov    rdi,rbx
    0x2d5873b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d58740: mov    rdi,r14
    0x2d58743: mov    esi,eax
    0x2d58745: add    rsp,0x8
    0x2d58749: pop    rbx
    0x2d5874a: pop    r14
    0x2d5874c: jmp    1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2d58751: xor    eax,eax
    0x2d58753: add    rsp,0x8
    0x2d58757: pop    rbx
    0x2d58758: pop    r14
    0x2d5875a: ret
    */
    throw "TODO: reconstruct 0x2d58720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandCreate
// XP2 pending 0x2d5a7b0
GameCore::WorldBuilder::City::CommandCreate::~CommandCreate() {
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
    throw "TODO: reconstruct 0x2d5a7b0";
}
// XP2 pending 0x2d5a7e0
GameCore::WorldBuilder::City::CommandCreate::~CommandCreate() {
    /* XP2 assembly
    0x2d5a7e0: push   rbx
    0x2d5a7e1: mov    rbx,rdi
    0x2d5a7e4: call   1e09e70 <GameCore::WorldBuilder::City::CommandCreate::~CommandCreate()@plt>
    0x2d5a7e9: mov    rdi,rbx
    0x2d5a7ec: pop    rbx
    0x2d5a7ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d5a7e0";
}
// XP2 pending 0x2d5a800
uint GameCore::WorldBuilder::City::CommandCreate::GetType() const {
    /* XP2 assembly
    0x2d5a800: mov    eax,0x390f11b4
    0x2d5a805: ret
    */
    throw "TODO: reconstruct 0x2d5a800";
}
// XP2 pending 0x2d58760
GameCore::WorldBuilder::City::CommandCreate::CommandCreate(GameCore::City::Instance * pkCity) {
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
    throw "TODO: reconstruct 0x2d58760";
}
// XP2 pending 0x2d587f0
const char * GameCore::WorldBuilder::City::CommandCreate::GetName() const {
    /* XP2 assembly
    0x2d587f0: lea    rax,[rip+0x2309e2]        # 2f891d9 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1b9>
    0x2d587f7: ret
    */
    throw "TODO: reconstruct 0x2d587f0";
}
// XP2 pending 0x2d588f0
bool GameCore::WorldBuilder::City::CommandCreate::CanUndo() const {
    /* XP2 assembly
    0x2d588f0: jmp    1eb8790 <GameCore::WorldBuilder::City::BaseCommand::IsValidID() const@plt>
    */
    throw "TODO: reconstruct 0x2d588f0";
}
// XP2 pending 0x2d58900
bool GameCore::WorldBuilder::City::CommandCreate::Undo() {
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
    throw "TODO: reconstruct 0x2d58900";
}
// XP2 pending 0x2d58800
bool GameCore::WorldBuilder::City::CommandCreate::CanRedo() const {
    /* XP2 assembly
    0x2d58800: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x2d58800";
}
// XP2 pending 0x2d58810
bool GameCore::WorldBuilder::City::CommandCreate::Redo() {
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
    throw "TODO: reconstruct 0x2d58810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandCreateBuilding
// XP2 pending 0x2d5a8b0
GameCore::WorldBuilder::City::CommandCreateBuilding::~CommandCreateBuilding() {
    /* XP2 assembly
    0x2d5a8b0: push   rbx
    0x2d5a8b1: mov    rbx,rdi
    0x2d5a8b4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d5a8b9: mov    rdi,rbx
    0x2d5a8bc: pop    rbx
    0x2d5a8bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d5a8b0";
}
// XP2 pending 0x2d5a8d0
uint GameCore::WorldBuilder::City::CommandCreateBuilding::GetType() const {
    /* XP2 assembly
    0x2d5a8d0: mov    eax,0x5d2ccbe4
    0x2d5a8d5: ret
    */
    throw "TODO: reconstruct 0x2d5a8d0";
}
// XP2 pending 0x2d58cf0
GameCore::WorldBuilder::City::CommandCreateBuilding::CommandCreateBuilding() {
    /* XP2 assembly
    0x2d58cf0: push   r14
    0x2d58cf2: push   rbx
    0x2d58cf3: push   rax
    0x2d58cf4: mov    rbx,rdi
    0x2d58cf7: call   1e80e30 <GameCore::WorldBuilder::City::BaseCommand::BaseCommand()@plt>
    0x2d58cfc: mov    rax,QWORD PTR [rip+0xdc8d1d]        # 3b21a20 <vtable for GameCore::WorldBuilder::City::CommandCreateBuilding+0x2a5a8>
    0x2d58d03: add    rax,0x10
    0x2d58d07: mov    QWORD PTR [rbx],rax
    0x2d58d0a: lea    rdi,[rbx+0x18]
    0x2d58d0e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d58d13: add    rsp,0x8
    0x2d58d17: pop    rbx
    0x2d58d18: pop    r14
    0x2d58d1a: ret
    0x2d58d1b: mov    r14,rax
    0x2d58d1e: mov    rdi,rbx
    0x2d58d21: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d58d26: mov    rdi,r14
    0x2d58d29: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d58cf0";
}
// XP2 pending 0x2d58d30
bool GameCore::WorldBuilder::City::CommandCreateBuilding::Initialize(GameCore::Player::CityID kCity, GameCore::BuildingTypes eBuilding, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d58d30: push   rbp
    0x2d58d31: push   r15
    0x2d58d33: push   r14
    0x2d58d35: push   r12
    0x2d58d37: push   rbx
    0x2d58d38: mov    r14,r8
    0x2d58d3b: mov    r15d,ecx
    0x2d58d3e: mov    r12d,edx
    0x2d58d41: mov    rbp,rsi
    0x2d58d44: mov    rbx,rdi
    0x2d58d47: mov    rdi,rbp
    0x2d58d4a: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d58d4f: test   rax,rax
    0x2d58d52: je     2d58d7f
    0x2d58d54: lea    rdi,[rbx+0x8]
    0x2d58d58: mov    rsi,rbp
    0x2d58d5b: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2d58d60: mov    edi,r12d
    0x2d58d63: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x2d58d68: mov    DWORD PTR [rbx+0x10],eax
    0x2d58d6b: cmp    eax,0xffffffff
    0x2d58d6e: je     2d58d7f
    0x2d58d70: mov    DWORD PTR [rbx+0x14],r15d
    0x2d58d74: mov    rax,QWORD PTR [r14]
    0x2d58d77: mov    QWORD PTR [rbx+0x18],rax
    0x2d58d7b: mov    al,0x1
    0x2d58d7d: jmp    2d58d81
    0x2d58d7f: xor    eax,eax
    0x2d58d81: pop    rbx
    0x2d58d82: pop    r12
    0x2d58d84: pop    r14
    0x2d58d86: pop    r15
    0x2d58d88: pop    rbp
    0x2d58d89: ret
    */
    throw "TODO: reconstruct 0x2d58d30";
}
// XP2 pending 0x2d58d90
const char * GameCore::WorldBuilder::City::CommandCreateBuilding::GetName() const {
    /* XP2 assembly
    0x2d58d90: lea    rax,[rip+0x2304bb]        # 2f89252 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x232>
    0x2d58d97: ret
    */
    throw "TODO: reconstruct 0x2d58d90";
}
// XP2 pending 0x2d58eb0
bool GameCore::WorldBuilder::City::CommandCreateBuilding::CanUndo() const {
    /* XP2 assembly
    0x2d58eb0: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x2d58eb0";
}
// XP2 pending 0x2d58ec0
bool GameCore::WorldBuilder::City::CommandCreateBuilding::Undo() {
    /* XP2 assembly
    0x2d58ec0: push   r14
    0x2d58ec2: push   rbx
    0x2d58ec3: sub    rsp,0x68
    0x2d58ec7: mov    rbx,rdi
    0x2d58eca: mov    r14,rsp
    0x2d58ecd: mov    rdi,r14
    0x2d58ed0: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x2d58ed5: xor    esi,esi
    0x2d58ed7: mov    rdi,rbx
    0x2d58eda: mov    rdx,r14
    0x2d58edd: call   1e970a0 <GameCore::WorldBuilder::City::CommandCreateBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes, GameCore::Requirements::Results&)@plt>
    0x2d58ee2: add    rsp,0x68
    0x2d58ee6: pop    rbx
    0x2d58ee7: pop    r14
    0x2d58ee9: ret
    */
    throw "TODO: reconstruct 0x2d58ec0";
}
// XP2 pending 0x2d58da0
bool GameCore::WorldBuilder::City::CommandCreateBuilding::CanRedo() const {
    /* XP2 assembly
    0x2d58da0: mov    al,0x1
    0x2d58da2: ret
    */
    throw "TODO: reconstruct 0x2d58da0";
}
// XP2 pending 0x2d58db0
bool GameCore::WorldBuilder::City::CommandCreateBuilding::Redo() {
    /* XP2 assembly
    0x2d58db0: push   r14
    0x2d58db2: push   rbx
    0x2d58db3: sub    rsp,0x68
    0x2d58db7: mov    rbx,rdi
    0x2d58dba: mov    r14,rsp
    0x2d58dbd: mov    rdi,r14
    0x2d58dc0: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x2d58dc5: mov    esi,0x1
    0x2d58dca: mov    rdi,rbx
    0x2d58dcd: mov    rdx,r14
    0x2d58dd0: call   1e970a0 <GameCore::WorldBuilder::City::CommandCreateBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes, GameCore::Requirements::Results&)@plt>
    0x2d58dd5: add    rsp,0x68
    0x2d58dd9: pop    rbx
    0x2d58dda: pop    r14
    0x2d58ddc: ret
    */
    throw "TODO: reconstruct 0x2d58db0";
}
// XP2 pending 0x2d58de0
bool GameCore::WorldBuilder::City::CommandCreateBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults) {
    /* XP2 assembly
    0x2d58de0: push   rbp
    0x2d58de1: push   r15
    0x2d58de3: push   r14
    0x2d58de5: push   rbx
    0x2d58de6: push   rax
    0x2d58de7: mov    r15,rdx
    0x2d58dea: mov    ebp,esi
    0x2d58dec: mov    rbx,rdi
    0x2d58def: call   1ee91c0 <GameCore::WorldBuilder::City::BaseCommand::GetCity()@plt>
    0x2d58df4: mov    r14,rax
    0x2d58df7: test   r14,r14
    0x2d58dfa: je     2d58e75
    0x2d58dfc: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2d58e01: mov    esi,DWORD PTR [rbx+0x10]
    0x2d58e04: mov    rdi,rax
    0x2d58e07: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x2d58e0c: test   rax,rax
    0x2d58e0f: je     2d58e75
    0x2d58e11: mov    rdi,r14
    0x2d58e14: cmp    ebp,0x1
    0x2d58e17: jne    2d58e79
    0x2d58e19: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d58e1e: mov    esi,DWORD PTR [rbx+0x10]
    0x2d58e21: xor    ebp,ebp
    0x2d58e23: mov    ecx,0x0
    0x2d58e28: mov    r8d,0x0
    0x2d58e2e: mov    r9d,0x0
    0x2d58e34: mov    rdi,rax
    0x2d58e37: mov    rdx,r15
    0x2d58e3a: push   0x0
    0x2d58e3c: push   0x0
    0x2d58e3e: call   1efe120 <GameCore::City::BuildQueue::CanConstruct(GameCore::BuildingTypes, GameCore::Requirements::Results&, bool, bool, bool, bool, bool) const@plt>
    0x2d58e43: add    rsp,0x10
    0x2d58e47: test   al,al
    0x2d58e49: je     2d58e9f
    0x2d58e4b: mov    rdi,r14
    0x2d58e4e: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d58e53: lea    rdx,[rbx+0x18]
    0x2d58e57: mov    esi,DWORD PTR [rbx+0x10]
    0x2d58e5a: mov    ecx,DWORD PTR [rbx+0x14]
    0x2d58e5d: xor    r8d,r8d
    0x2d58e60: xor    r9d,r9d
    0x2d58e63: mov    rdi,rax
    0x2d58e66: add    rsp,0x8
    0x2d58e6a: pop    rbx
    0x2d58e6b: pop    r14
    0x2d58e6d: pop    r15
    0x2d58e6f: pop    rbp
    0x2d58e70: jmp    1e6e710 <GameCore::City::BuildQueue::CreateBuilding(GameCore::BuildingTypes, GameCore::PlotCoord const&, int, bool, bool)@plt>
    0x2d58e75: xor    ebp,ebp
    0x2d58e77: jmp    2d58e9f
    0x2d58e79: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x2d58e7e: mov    esi,DWORD PTR [rbx+0x10]
    0x2d58e81: mov    rdi,rax
    0x2d58e84: call   1fb9538 <GameCore::City::Buildings::RemoveBuilding(GameCore::BuildingTypes)@plt>
    0x2d58e89: mov    rdi,r14
    0x2d58e8c: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d58e91: mov    esi,DWORD PTR [rbx+0x10]
    0x2d58e94: mov    rdi,rax
    0x2d58e97: call   1f108c0 <GameCore::City::BuildQueue::RemoveBuilding(GameCore::BuildingTypes)@plt>
    0x2d58e9c: mov    bpl,0x1
    0x2d58e9f: mov    eax,ebp
    0x2d58ea1: add    rsp,0x8
    0x2d58ea5: pop    rbx
    0x2d58ea6: pop    r14
    0x2d58ea8: pop    r15
    0x2d58eaa: pop    rbp
    0x2d58eab: ret
    */
    throw "TODO: reconstruct 0x2d58de0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandCreateDistrict
// XP2 pending 0x2d5a910
GameCore::WorldBuilder::City::CommandCreateDistrict::~CommandCreateDistrict() {
    /* XP2 assembly
    0x2d5a910: push   rbx
    0x2d5a911: mov    rbx,rdi
    0x2d5a914: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d5a919: mov    rdi,rbx
    0x2d5a91c: pop    rbx
    0x2d5a91d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d5a910";
}
// XP2 pending 0x2d5a930
uint GameCore::WorldBuilder::City::CommandCreateDistrict::GetType() const {
    /* XP2 assembly
    0x2d5a930: mov    eax,0x8d82feb7
    0x2d5a935: ret
    */
    throw "TODO: reconstruct 0x2d5a930";
}
// XP2 pending 0x2d59150
GameCore::WorldBuilder::City::CommandCreateDistrict::CommandCreateDistrict() {
    /* XP2 assembly
    0x2d59150: push   r14
    0x2d59152: push   rbx
    0x2d59153: push   rax
    0x2d59154: mov    rbx,rdi
    0x2d59157: call   1e80e30 <GameCore::WorldBuilder::City::BaseCommand::BaseCommand()@plt>
    0x2d5915c: mov    rax,QWORD PTR [rip+0xdc7285]        # 3b203e8 <vtable for GameCore::WorldBuilder::City::CommandCreateDistrict+0x28ec0>
    0x2d59163: add    rax,0x10
    0x2d59167: mov    QWORD PTR [rbx],rax
    0x2d5916a: lea    rdi,[rbx+0x18]
    0x2d5916e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d59173: add    rsp,0x8
    0x2d59177: pop    rbx
    0x2d59178: pop    r14
    0x2d5917a: ret
    0x2d5917b: mov    r14,rax
    0x2d5917e: mov    rdi,rbx
    0x2d59181: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d59186: mov    rdi,r14
    0x2d59189: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d59150";
}
// XP2 pending 0x2d59190
bool GameCore::WorldBuilder::City::CommandCreateDistrict::Initialize(GameCore::Player::CityID kCity, GameCore::DistrictTypes eDistrict, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d59190: push   rbp
    0x2d59191: push   r15
    0x2d59193: push   r14
    0x2d59195: push   r12
    0x2d59197: push   rbx
    0x2d59198: mov    r14,r8
    0x2d5919b: mov    r15d,ecx
    0x2d5919e: mov    r12d,edx
    0x2d591a1: mov    rbp,rsi
    0x2d591a4: mov    rbx,rdi
    0x2d591a7: mov    rdi,rbp
    0x2d591aa: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d591af: test   rax,rax
    0x2d591b2: je     2d591df
    0x2d591b4: lea    rdi,[rbx+0x8]
    0x2d591b8: mov    rsi,rbp
    0x2d591bb: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2d591c0: mov    edi,r12d
    0x2d591c3: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2d591c8: mov    DWORD PTR [rbx+0x10],eax
    0x2d591cb: cmp    eax,0xffffffff
    0x2d591ce: je     2d591df
    0x2d591d0: mov    DWORD PTR [rbx+0x14],r15d
    0x2d591d4: mov    rax,QWORD PTR [r14]
    0x2d591d7: mov    QWORD PTR [rbx+0x18],rax
    0x2d591db: mov    al,0x1
    0x2d591dd: jmp    2d591e1
    0x2d591df: xor    eax,eax
    0x2d591e1: pop    rbx
    0x2d591e2: pop    r12
    0x2d591e4: pop    r14
    0x2d591e6: pop    r15
    0x2d591e8: pop    rbp
    0x2d591e9: ret
    */
    throw "TODO: reconstruct 0x2d59190";
}
// XP2 pending 0x2d591f0
const char * GameCore::WorldBuilder::City::CommandCreateDistrict::GetName() const {
    /* XP2 assembly
    0x2d591f0: lea    rax,[rip+0x230085]        # 2f8927c <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x25c>
    0x2d591f7: ret
    */
    throw "TODO: reconstruct 0x2d591f0";
}
// XP2 pending 0x2d59310
bool GameCore::WorldBuilder::City::CommandCreateDistrict::CanUndo() const {
    /* XP2 assembly
    0x2d59310: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x2d59310";
}
// XP2 pending 0x2d59320
bool GameCore::WorldBuilder::City::CommandCreateDistrict::Undo() {
    /* XP2 assembly
    0x2d59320: push   r14
    0x2d59322: push   rbx
    0x2d59323: sub    rsp,0x68
    0x2d59327: mov    rbx,rdi
    0x2d5932a: mov    r14,rsp
    0x2d5932d: mov    rdi,r14
    0x2d59330: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x2d59335: xor    esi,esi
    0x2d59337: mov    rdi,rbx
    0x2d5933a: mov    rdx,r14
    0x2d5933d: call   1e0bf00 <GameCore::WorldBuilder::City::CommandCreateDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes, GameCore::Requirements::Results&)@plt>
    0x2d59342: add    rsp,0x68
    0x2d59346: pop    rbx
    0x2d59347: pop    r14
    0x2d59349: ret
    */
    throw "TODO: reconstruct 0x2d59320";
}
// XP2 pending 0x2d59200
bool GameCore::WorldBuilder::City::CommandCreateDistrict::CanRedo() const {
    /* XP2 assembly
    0x2d59200: mov    al,0x1
    0x2d59202: ret
    */
    throw "TODO: reconstruct 0x2d59200";
}
// XP2 pending 0x2d59210
bool GameCore::WorldBuilder::City::CommandCreateDistrict::Redo() {
    /* XP2 assembly
    0x2d59210: push   r14
    0x2d59212: push   rbx
    0x2d59213: sub    rsp,0x68
    0x2d59217: mov    rbx,rdi
    0x2d5921a: mov    r14,rsp
    0x2d5921d: mov    rdi,r14
    0x2d59220: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x2d59225: mov    esi,0x1
    0x2d5922a: mov    rdi,rbx
    0x2d5922d: mov    rdx,r14
    0x2d59230: call   1e0bf00 <GameCore::WorldBuilder::City::CommandCreateDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes, GameCore::Requirements::Results&)@plt>
    0x2d59235: add    rsp,0x68
    0x2d59239: pop    rbx
    0x2d5923a: pop    r14
    0x2d5923c: ret
    */
    throw "TODO: reconstruct 0x2d59210";
}
// XP2 pending 0x2d59240
bool GameCore::WorldBuilder::City::CommandCreateDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults) {
    /* XP2 assembly
    0x2d59240: push   rbp
    0x2d59241: push   r15
    0x2d59243: push   r14
    0x2d59245: push   r12
    0x2d59247: push   rbx
    0x2d59248: sub    rsp,0x10
    0x2d5924c: mov    r15,rdx
    0x2d5924f: mov    ebp,esi
    0x2d59251: mov    rbx,rdi
    0x2d59254: call   1ee91c0 <GameCore::WorldBuilder::City::BaseCommand::GetCity()@plt>
    0x2d59259: mov    r14,rax
    0x2d5925c: test   r14,r14
    0x2d5925f: je     2d592d0
    0x2d59261: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2d59266: mov    esi,DWORD PTR [rbx+0x10]
    0x2d59269: mov    rdi,rax
    0x2d5926c: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x2d59271: test   rax,rax
    0x2d59274: je     2d592d0
    0x2d59276: mov    rdi,r14
    0x2d59279: cmp    ebp,0x1
    0x2d5927c: jne    2d592d4
    0x2d5927e: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d59283: mov    esi,DWORD PTR [rbx+0x10]
    0x2d59286: lea    r12,[rbx+0x18]
    0x2d5928a: mov    DWORD PTR [rsp],0x0
    0x2d59291: xor    ebp,ebp
    0x2d59293: xor    r8d,r8d
    0x2d59296: xor    r9d,r9d
    0x2d59299: mov    rdi,rax
    0x2d5929c: mov    rdx,r12
    0x2d5929f: mov    rcx,r15
    0x2d592a2: call   1fa5290 <GameCore::City::BuildQueue::CanZone(GameCore::DistrictTypes, GameCore::PlotCoord const&, GameCore::Requirements::Results&, bool, bool, bool) const@plt>
    0x2d592a7: test   al,al
    0x2d592a9: je     2d592fa
    0x2d592ab: mov    rdi,r14
    0x2d592ae: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d592b3: mov    esi,DWORD PTR [rbx+0x10]
    0x2d592b6: mov    ecx,DWORD PTR [rbx+0x14]
    0x2d592b9: mov    rdi,rax
    0x2d592bc: mov    rdx,r12
    0x2d592bf: add    rsp,0x10
    0x2d592c3: pop    rbx
    0x2d592c4: pop    r12
    0x2d592c6: pop    r14
    0x2d592c8: pop    r15
    0x2d592ca: pop    rbp
    0x2d592cb: jmp    1eb94f0 <GameCore::City::BuildQueue::CreateDistrict(GameCore::DistrictTypes, GameCore::PlotCoord const&, int)@plt>
    0x2d592d0: xor    ebp,ebp
    0x2d592d2: jmp    2d592fa
    0x2d592d4: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x2d592d9: mov    esi,DWORD PTR [rbx+0x10]
    0x2d592dc: mov    rdi,rax
    0x2d592df: call   1e83050 <GameCore::City::Districts::RemoveDistrict(GameCore::DistrictTypes)@plt>
    0x2d592e4: mov    rdi,r14
    0x2d592e7: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d592ec: mov    esi,DWORD PTR [rbx+0x10]
    0x2d592ef: mov    rdi,rax
    0x2d592f2: call   1f188b0 <GameCore::City::BuildQueue::RemoveDistrict(GameCore::DistrictTypes)@plt>
    0x2d592f7: mov    bpl,0x1
    0x2d592fa: mov    eax,ebp
    0x2d592fc: add    rsp,0x10
    0x2d59300: pop    rbx
    0x2d59301: pop    r12
    0x2d59303: pop    r14
    0x2d59305: pop    r15
    0x2d59307: pop    rbp
    0x2d59308: ret
    */
    throw "TODO: reconstruct 0x2d59240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandRemove
// XP2 pending 0x2d5a820
GameCore::WorldBuilder::City::CommandRemove::~CommandRemove() {
    /* XP2 assembly
    0x2d5a820: push   rbx
    0x2d5a821: mov    rbx,rdi
    0x2d5a824: mov    rax,QWORD PTR [rip+0xdc37b5]        # 3b1dfe0 <vtable for GameCore::WorldBuilder::City::CommandRemove+0x26c18>
    0x2d5a82b: add    rax,0x10
    0x2d5a82f: mov    QWORD PTR [rbx],rax
    0x2d5a832: lea    rdi,[rbx+0x10]
    0x2d5a836: call   1f5d3d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::~ListBase()@plt>
    0x2d5a83b: mov    rdi,rbx
    0x2d5a83e: pop    rbx
    0x2d5a83f: jmp    1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    */
    throw "TODO: reconstruct 0x2d5a820";
}
// XP2 pending 0x2d5a850
GameCore::WorldBuilder::City::CommandRemove::~CommandRemove() {
    /* XP2 assembly
    0x2d5a850: push   rbx
    0x2d5a851: mov    rbx,rdi
    0x2d5a854: call   1f03dd0 <GameCore::WorldBuilder::City::CommandRemove::~CommandRemove()@plt>
    0x2d5a859: mov    rdi,rbx
    0x2d5a85c: pop    rbx
    0x2d5a85d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d5a850";
}
// XP2 pending 0x2d5a870
uint GameCore::WorldBuilder::City::CommandRemove::GetType() const {
    /* XP2 assembly
    0x2d5a870: mov    eax,0xde59ec7f
    0x2d5a875: ret
    */
    throw "TODO: reconstruct 0x2d5a870";
}
// XP2 pending 0x2d58920
GameCore::WorldBuilder::City::CommandRemove::CommandRemove(GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x2d58920: push   rbp
    0x2d58921: push   r15
    0x2d58923: push   r14
    0x2d58925: push   r12
    0x2d58927: push   rbx
    0x2d58928: sub    rsp,0x10
    0x2d5892c: mov    rbx,rsi
    0x2d5892f: mov    r15,rdi
    0x2d58932: call   1e6d820 <GameCore::WorldBuilder::City::BaseCommand::BaseCommand(GameCore::City::Instance*)@plt>
    0x2d58937: mov    rax,QWORD PTR [rip+0xdc56a2]        # 3b1dfe0 <vtable for GameCore::WorldBuilder::City::CommandRemove+0x26c18>
    0x2d5893e: add    rax,0x10
    0x2d58942: mov    QWORD PTR [r15],rax
    0x2d58945: lea    r14,[r15+0x10]
    0x2d58949: mov    rdi,r14
    0x2d5894c: call   1f49590 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::list()@plt>
    0x2d58951: test   rbx,rbx
    0x2d58954: je     2d589ae
    0x2d58956: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5895b: mov    r12d,eax
    0x2d5895e: lea    rdx,[rip+0x230880]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d58965: mov    edi,0x20
    0x2d5896a: mov    ecx,0xac
    0x2d5896f: mov    r8d,0x33
    0x2d58975: xor    r9d,r9d
    0x2d58978: mov    esi,r12d
    0x2d5897b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d58980: mov    rbp,rax
    0x2d58983: mov    rdi,rbp
    0x2d58986: mov    rsi,rbx
    0x2d58989: call   1e2f0f0 <GameCore::WorldBuilder::City::CommandCreate::CommandCreate(GameCore::City::Instance*)@plt>
    0x2d5898e: mov    rdi,rsp
    0x2d58991: xor    edx,edx
    0x2d58993: mov    rsi,rbp
    0x2d58996: call   1ee38f0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::shared_ptr<GameCore::WorldBuilder::City::CommandCreate>(GameCore::WorldBuilder::City::CommandCreate*, std::__1::enable_if<is_convertible<GameCore::WorldBuilder::City::CommandCreate*, GameCore::WorldBuilder::Command::Instance*>::value, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::__nat>::type)@plt>
    0x2d5899b: mov    rsi,rsp
    0x2d5899e: mov    rdi,r14
    0x2d589a1: call   1ead260 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::push_back(std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance> const&)@plt>
    0x2d589a6: mov    rdi,rsp
    0x2d589a9: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d589ae: add    rsp,0x10
    0x2d589b2: pop    rbx
    0x2d589b3: pop    r12
    0x2d589b5: pop    r14
    0x2d589b7: pop    r15
    0x2d589b9: pop    rbp
    0x2d589ba: ret
    0x2d589bb: mov    rbx,rax
    0x2d589be: mov    rdi,rsp
    0x2d589c1: call   1ef9ba0 <std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>::~shared_ptr()@plt>
    0x2d589c6: jmp    2d589f7
    0x2d589c8: jmp    2d589f4
    0x2d589ca: mov    rbx,rax
    0x2d589cd: lea    rdx,[rip+0x230811]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d589d4: mov    ecx,0xac
    0x2d589d9: mov    r8d,0x33
    0x2d589df: xor    r9d,r9d
    0x2d589e2: mov    rdi,rbp
    0x2d589e5: mov    esi,r12d
    0x2d589e8: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d589ed: jmp    2d589f7
    0x2d589ef: mov    rbx,rax
    0x2d589f2: jmp    2d589ff
    0x2d589f4: mov    rbx,rax
    0x2d589f7: mov    rdi,r14
    0x2d589fa: call   1f5d3d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::~ListBase()@plt>
    0x2d589ff: mov    rdi,r15
    0x2d58a02: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d58a07: mov    rdi,rbx
    0x2d58a0a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d58920";
}
// XP2 pending 0x2d58a10
const char * GameCore::WorldBuilder::City::CommandRemove::GetName() const {
    /* XP2 assembly
    0x2d58a10: lea    rax,[rip+0x23081f]        # 2f89236 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x216>
    0x2d58a17: ret
    */
    throw "TODO: reconstruct 0x2d58a10";
}
// XP2 pending 0x2d58a50
bool GameCore::WorldBuilder::City::CommandRemove::CanUndo() const {
    /* XP2 assembly
    0x2d58a50: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x2d58a50";
}
// XP2 pending 0x2d58a60
bool GameCore::WorldBuilder::City::CommandRemove::Undo() {
    /* XP2 assembly
    0x2d58a60: push   r15
    0x2d58a62: push   r14
    0x2d58a64: push   rbx
    0x2d58a65: sub    rsp,0x10
    0x2d58a69: mov    r14,rdi
    0x2d58a6c: add    r14,0x10
    0x2d58a70: lea    r15,[rsp+0x8]
    0x2d58a75: mov    rdi,r15
    0x2d58a78: mov    rsi,r14
    0x2d58a7b: call   1edbb20 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::begin()@plt>
    0x2d58a80: mov    rbx,rsp
    0x2d58a83: mov    rdi,rbx
    0x2d58a86: mov    rsi,r14
    0x2d58a89: call   1e5da20 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::end()@plt>
    0x2d58a8e: mov    rdi,r15
    0x2d58a91: mov    rsi,rbx
    0x2d58a94: call   1ecdba0 <bool eastl::operator!=<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>(eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&, eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&)@plt>
    0x2d58a99: test   al,al
    0x2d58a9b: je     2d58ae3
    0x2d58a9d: lea    rbx,[rsp+0x8]
    0x2d58aa2: mov    r15,rsp
    0x2d58aa5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d58ab0: mov    rdi,rbx
    0x2d58ab3: call   1edcbd0 <eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>::operator*() const@plt>
    0x2d58ab8: mov    rdi,QWORD PTR [rax]
    0x2d58abb: mov    rax,QWORD PTR [rdi]
    0x2d58abe: call   QWORD PTR [rax+0x38]
    0x2d58ac1: mov    rdi,rbx
    0x2d58ac4: call   1e3d110 <eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>::operator++()@plt>
    0x2d58ac9: mov    rdi,r15
    0x2d58acc: mov    rsi,r14
    0x2d58acf: call   1e5da20 <eastl::list<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>::end()@plt>
    0x2d58ad4: mov    rdi,rbx
    0x2d58ad7: mov    rsi,r15
    0x2d58ada: call   1ecdba0 <bool eastl::operator!=<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&>(eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&, eastl::ListIterator<std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>*, std::__1::shared_ptr<GameCore::WorldBuilder::Command::Instance>&> const&)@plt>
    0x2d58adf: test   al,al
    0x2d58ae1: jne    2d58ab0
    0x2d58ae3: mov    al,0x1
    0x2d58ae5: add    rsp,0x10
    0x2d58ae9: pop    rbx
    0x2d58aea: pop    r14
    0x2d58aec: pop    r15
    0x2d58aee: ret
    */
    throw "TODO: reconstruct 0x2d58a60";
}
// XP2 pending 0x2d58a20
bool GameCore::WorldBuilder::City::CommandRemove::CanRedo() const {
    /* XP2 assembly
    0x2d58a20: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x2d58a20";
}
// XP2 pending 0x2d58a30
bool GameCore::WorldBuilder::City::CommandRemove::Redo() {
    /* XP2 assembly
    0x2d58a30: push   rax
    0x2d58a31: call   1ee91c0 <GameCore::WorldBuilder::City::BaseCommand::GetCity()@plt>
    0x2d58a36: test   rax,rax
    0x2d58a39: je     2d58a4c
    0x2d58a3b: mov    esi,0x1
    0x2d58a40: mov    rdi,rax
    0x2d58a43: call   1e26060 <GameCore::City::Manager::Destroy(GameCore::City::Instance*, bool)@plt>
    0x2d58a48: mov    al,0x1
    0x2d58a4a: jmp    2d58a4e
    0x2d58a4c: xor    eax,eax
    0x2d58a4e: pop    rcx
    0x2d58a4f: ret
    */
    throw "TODO: reconstruct 0x2d58a30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandRemoveBuilding
// XP2 pending 0x2d5a8e0
GameCore::WorldBuilder::City::CommandRemoveBuilding::~CommandRemoveBuilding() {
    /* XP2 assembly
    0x2d5a8e0: push   rbx
    0x2d5a8e1: mov    rbx,rdi
    0x2d5a8e4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d5a8e9: mov    rdi,rbx
    0x2d5a8ec: pop    rbx
    0x2d5a8ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d5a8e0";
}
// XP2 pending 0x2d5a900
uint GameCore::WorldBuilder::City::CommandRemoveBuilding::GetType() const {
    /* XP2 assembly
    0x2d5a900: mov    eax,0x3f6a3bb9
    0x2d5a905: ret
    */
    throw "TODO: reconstruct 0x2d5a900";
}
// XP2 pending 0x2d58ef0
GameCore::WorldBuilder::City::CommandRemoveBuilding::CommandRemoveBuilding() {
    /* XP2 assembly
    0x2d58ef0: push   r14
    0x2d58ef2: push   rbx
    0x2d58ef3: push   rax
    0x2d58ef4: mov    rbx,rdi
    0x2d58ef7: call   1e80e30 <GameCore::WorldBuilder::City::BaseCommand::BaseCommand()@plt>
    0x2d58efc: mov    rax,QWORD PTR [rip+0xdbd745]        # 3b16648 <vtable for GameCore::WorldBuilder::City::CommandRemoveBuilding+0x1f178>
    0x2d58f03: add    rax,0x10
    0x2d58f07: mov    QWORD PTR [rbx],rax
    0x2d58f0a: lea    rdi,[rbx+0x18]
    0x2d58f0e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d58f13: add    rsp,0x8
    0x2d58f17: pop    rbx
    0x2d58f18: pop    r14
    0x2d58f1a: ret
    0x2d58f1b: mov    r14,rax
    0x2d58f1e: mov    rdi,rbx
    0x2d58f21: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d58f26: mov    rdi,r14
    0x2d58f29: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d58ef0";
}
// XP2 pending 0x2d58f30
bool GameCore::WorldBuilder::City::CommandRemoveBuilding::Initialize(GameCore::Player::CityID kCity, GameCore::BuildingTypes eBuilding) {
    /* XP2 assembly
    0x2d58f30: push   rbp
    0x2d58f31: push   r15
    0x2d58f33: push   r14
    0x2d58f35: push   rbx
    0x2d58f36: push   rax
    0x2d58f37: mov    r15d,edx
    0x2d58f3a: mov    rbp,rsi
    0x2d58f3d: mov    r14,rdi
    0x2d58f40: mov    rdi,rbp
    0x2d58f43: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d58f48: mov    rbx,rax
    0x2d58f4b: test   rbx,rbx
    0x2d58f4e: je     2d59006
    0x2d58f54: lea    rdi,[r14+0x8]
    0x2d58f58: mov    rsi,rbp
    0x2d58f5b: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2d58f60: mov    edi,r15d
    0x2d58f63: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x2d58f68: mov    DWORD PTR [r14+0x10],eax
    0x2d58f6c: cmp    eax,0xffffffff
    0x2d58f6f: je     2d59006
    0x2d58f75: mov    rdi,rbx
    0x2d58f78: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2d58f7d: mov    esi,DWORD PTR [r14+0x10]
    0x2d58f81: mov    rdi,rax
    0x2d58f84: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x2d58f89: test   al,al
    0x2d58f8b: je     2d58f97
    0x2d58f8d: mov    DWORD PTR [r14+0x14],0x64
    0x2d58f95: jmp    2d58fc5
    0x2d58f97: mov    rdi,rbx
    0x2d58f9a: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d58f9f: mov    rdi,rax
    0x2d58fa2: mov    esi,r15d
    0x2d58fa5: call   1e68120 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::BuildingTypes) const@plt>
    0x2d58faa: test   al,al
    0x2d58fac: je     2d59006
    0x2d58fae: mov    rdi,rbx
    0x2d58fb1: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d58fb6: mov    rdi,rax
    0x2d58fb9: mov    esi,r15d
    0x2d58fbc: call   1f05a70 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::BuildingTypes) const@plt>
    0x2d58fc1: mov    DWORD PTR [r14+0x14],eax
    0x2d58fc5: mov    rdi,rbx
    0x2d58fc8: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2d58fcd: mov    rdi,rax
    0x2d58fd0: mov    esi,r15d
    0x2d58fd3: call   1fb93c8 <GameCore::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes) const@plt>
    0x2d58fd8: mov    ebx,eax
    0x2d58fda: mov    bpl,0x1
    0x2d58fdd: test   ebx,ebx
    0x2d58fdf: js     2d59008
    0x2d58fe1: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d58fe6: mov    rcx,QWORD PTR [rax]
    0x2d58fe9: mov    rdi,rax
    0x2d58fec: mov    esi,ebx
    0x2d58fee: call   QWORD PTR [rcx+0x48]
    0x2d58ff1: mov    rdi,rsp
    0x2d58ff4: mov    rsi,rax
    0x2d58ff7: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d58ffc: mov    rax,QWORD PTR [rsp]
    0x2d59000: mov    QWORD PTR [r14+0x18],rax
    0x2d59004: jmp    2d59008
    0x2d59006: xor    ebp,ebp
    0x2d59008: mov    eax,ebp
    0x2d5900a: add    rsp,0x8
    0x2d5900e: pop    rbx
    0x2d5900f: pop    r14
    0x2d59011: pop    r15
    0x2d59013: pop    rbp
    0x2d59014: ret
    */
    throw "TODO: reconstruct 0x2d58f30";
}
// XP2 pending 0x2d59020
const char * GameCore::WorldBuilder::City::CommandRemoveBuilding::GetName() const {
    /* XP2 assembly
    0x2d59020: lea    rax,[rip+0x230240]        # 2f89267 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x247>
    0x2d59027: ret
    */
    throw "TODO: reconstruct 0x2d59020";
}
// XP2 pending 0x2d59130
bool GameCore::WorldBuilder::City::CommandRemoveBuilding::CanUndo() const {
    /* XP2 assembly
    0x2d59130: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x2d59130";
}
// XP2 pending 0x2d59140
bool GameCore::WorldBuilder::City::CommandRemoveBuilding::Undo() {
    /* XP2 assembly
    0x2d59140: xor    esi,esi
    0x2d59142: jmp    1e8e210 <GameCore::WorldBuilder::City::CommandRemoveBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    */
    throw "TODO: reconstruct 0x2d59140";
}
// XP2 pending 0x2d59030
bool GameCore::WorldBuilder::City::CommandRemoveBuilding::CanRedo() const {
    /* XP2 assembly
    0x2d59030: mov    al,0x1
    0x2d59032: ret
    */
    throw "TODO: reconstruct 0x2d59030";
}
// XP2 pending 0x2d59040
bool GameCore::WorldBuilder::City::CommandRemoveBuilding::Redo() {
    /* XP2 assembly
    0x2d59040: mov    esi,0x1
    0x2d59045: jmp    1e8e210 <GameCore::WorldBuilder::City::CommandRemoveBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    */
    throw "TODO: reconstruct 0x2d59040";
}
// XP2 pending 0x2d59050
bool GameCore::WorldBuilder::City::CommandRemoveBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType) {
    /* XP2 assembly
    0x2d59050: push   rbp
    0x2d59051: push   r14
    0x2d59053: push   rbx
    0x2d59054: sub    rsp,0x70
    0x2d59058: mov    ebp,esi
    0x2d5905a: mov    rbx,rdi
    0x2d5905d: call   1ee91c0 <GameCore::WorldBuilder::City::BaseCommand::GetCity()@plt>
    0x2d59062: mov    r14,rax
    0x2d59065: test   r14,r14
    0x2d59068: je     2d59118
    0x2d5906e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2d59073: mov    esi,DWORD PTR [rbx+0x10]
    0x2d59076: mov    rdi,rax
    0x2d59079: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x2d5907e: test   rax,rax
    0x2d59081: je     2d59118
    0x2d59087: cmp    ebp,0x1
    0x2d5908a: jne    2d590b6
    0x2d5908c: mov    rdi,r14
    0x2d5908f: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x2d59094: mov    esi,DWORD PTR [rbx+0x10]
    0x2d59097: mov    rdi,rax
    0x2d5909a: call   1fb9538 <GameCore::City::Buildings::RemoveBuilding(GameCore::BuildingTypes)@plt>
    0x2d5909f: mov    rdi,r14
    0x2d590a2: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d590a7: mov    esi,DWORD PTR [rbx+0x10]
    0x2d590aa: mov    rdi,rax
    0x2d590ad: call   1f108c0 <GameCore::City::BuildQueue::RemoveBuilding(GameCore::BuildingTypes)@plt>
    0x2d590b2: mov    al,0x1
    0x2d590b4: jmp    2d5911a
    0x2d590b6: lea    rbp,[rsp+0x8]
    0x2d590bb: mov    rdi,rbp
    0x2d590be: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x2d590c3: mov    rdi,r14
    0x2d590c6: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d590cb: mov    esi,DWORD PTR [rbx+0x10]
    0x2d590ce: mov    ecx,0x0
    0x2d590d3: mov    r8d,0x0
    0x2d590d9: mov    r9d,0x0
    0x2d590df: mov    rdi,rax
    0x2d590e2: mov    rdx,rbp
    0x2d590e5: push   0x0
    0x2d590e7: push   0x0
    0x2d590e9: call   1efe120 <GameCore::City::BuildQueue::CanConstruct(GameCore::BuildingTypes, GameCore::Requirements::Results&, bool, bool, bool, bool, bool) const@plt>
    0x2d590ee: add    rsp,0x10
    0x2d590f2: test   al,al
    0x2d590f4: je     2d59118
    0x2d590f6: mov    rdi,r14
    0x2d590f9: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d590fe: mov    esi,DWORD PTR [rbx+0x10]
    0x2d59101: mov    ecx,DWORD PTR [rbx+0x14]
    0x2d59104: lea    rdx,[rbx+0x18]
    0x2d59108: xor    r8d,r8d
    0x2d5910b: xor    r9d,r9d
    0x2d5910e: mov    rdi,rax
    0x2d59111: call   1e6e710 <GameCore::City::BuildQueue::CreateBuilding(GameCore::BuildingTypes, GameCore::PlotCoord const&, int, bool, bool)@plt>
    0x2d59116: jmp    2d5911a
    0x2d59118: xor    eax,eax
    0x2d5911a: add    rsp,0x70
    0x2d5911e: pop    rbx
    0x2d5911f: pop    r14
    0x2d59121: pop    rbp
    0x2d59122: ret
    */
    throw "TODO: reconstruct 0x2d59050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandRemoveDistrict
// XP2 pending 0x2d5a940
GameCore::WorldBuilder::City::CommandRemoveDistrict::~CommandRemoveDistrict() {
    /* XP2 assembly
    0x2d5a940: push   rbx
    0x2d5a941: mov    rbx,rdi
    0x2d5a944: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d5a949: mov    rdi,rbx
    0x2d5a94c: pop    rbx
    0x2d5a94d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d5a940";
}
// XP2 pending 0x2d5a960
uint GameCore::WorldBuilder::City::CommandRemoveDistrict::GetType() const {
    /* XP2 assembly
    0x2d5a960: mov    eax,0xefc40eea
    0x2d5a965: ret
    */
    throw "TODO: reconstruct 0x2d5a960";
}
// XP2 pending 0x2d59350
GameCore::WorldBuilder::City::CommandRemoveDistrict::CommandRemoveDistrict() {
    /* XP2 assembly
    0x2d59350: push   r14
    0x2d59352: push   rbx
    0x2d59353: push   rax
    0x2d59354: mov    rbx,rdi
    0x2d59357: call   1e80e30 <GameCore::WorldBuilder::City::BaseCommand::BaseCommand()@plt>
    0x2d5935c: mov    rax,QWORD PTR [rip+0xdb217d]        # 3b0b4e0 <vtable for GameCore::WorldBuilder::City::CommandRemoveDistrict+0x13f60>
    0x2d59363: add    rax,0x10
    0x2d59367: mov    QWORD PTR [rbx],rax
    0x2d5936a: lea    rdi,[rbx+0x18]
    0x2d5936e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d59373: add    rsp,0x8
    0x2d59377: pop    rbx
    0x2d59378: pop    r14
    0x2d5937a: ret
    0x2d5937b: mov    r14,rax
    0x2d5937e: mov    rdi,rbx
    0x2d59381: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d59386: mov    rdi,r14
    0x2d59389: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d59350";
}
// XP2 pending 0x2d59390
bool GameCore::WorldBuilder::City::CommandRemoveDistrict::Initialize(GameCore::Player::CityID kCity, GameCore::DistrictTypes eDistrict) {
    /* XP2 assembly
    0x2d59390: push   rbp
    0x2d59391: push   r15
    0x2d59393: push   r14
    0x2d59395: push   rbx
    0x2d59396: push   rax
    0x2d59397: mov    r14d,edx
    0x2d5939a: mov    rbx,rsi
    0x2d5939d: mov    r15,rdi
    0x2d593a0: mov    rdi,rbx
    0x2d593a3: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d593a8: mov    rbp,rax
    0x2d593ab: test   rbp,rbp
    0x2d593ae: je     2d5945a
    0x2d593b4: lea    rdi,[r15+0x8]
    0x2d593b8: mov    rsi,rbx
    0x2d593bb: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2d593c0: mov    edi,r14d
    0x2d593c3: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2d593c8: mov    DWORD PTR [r15+0x10],eax
    0x2d593cc: cmp    eax,0xffffffff
    0x2d593cf: je     2d5945a
    0x2d593d5: mov    rdi,rbp
    0x2d593d8: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2d593dd: mov    esi,DWORD PTR [r15+0x10]
    0x2d593e1: mov    edx,0x1
    0x2d593e6: xor    ecx,ecx
    0x2d593e8: mov    rdi,rax
    0x2d593eb: call   1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x2d593f0: test   al,al
    0x2d593f2: je     2d593fe
    0x2d593f4: mov    DWORD PTR [r15+0x14],0x64
    0x2d593fc: jmp    2d5942c
    0x2d593fe: mov    rdi,rbp
    0x2d59401: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d59406: mov    rdi,rax
    0x2d59409: mov    esi,r14d
    0x2d5940c: call   1f27f30 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::DistrictTypes) const@plt>
    0x2d59411: test   al,al
    0x2d59413: je     2d5945a
    0x2d59415: mov    rdi,rbp
    0x2d59418: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d5941d: mov    rdi,rax
    0x2d59420: mov    esi,r14d
    0x2d59423: call   1f8a160 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::DistrictTypes) const@plt>
    0x2d59428: mov    DWORD PTR [r15+0x14],eax
    0x2d5942c: mov    rdi,rbp
    0x2d5942f: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2d59434: xor    edx,edx
    0x2d59436: mov    rdi,rax
    0x2d59439: mov    esi,r14d
    0x2d5943c: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x2d59441: mov    bpl,0x1
    0x2d59444: test   rax,rax
    0x2d59447: je     2d5945c
    0x2d59449: mov    rdi,rax
    0x2d5944c: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2d59451: mov    rax,QWORD PTR [rax]
    0x2d59454: mov    QWORD PTR [r15+0x18],rax
    0x2d59458: jmp    2d5945c
    0x2d5945a: xor    ebp,ebp
    0x2d5945c: mov    eax,ebp
    0x2d5945e: add    rsp,0x8
    0x2d59462: pop    rbx
    0x2d59463: pop    r14
    0x2d59465: pop    r15
    0x2d59467: pop    rbp
    0x2d59468: ret
    */
    throw "TODO: reconstruct 0x2d59390";
}
// XP2 pending 0x2d59470
const char * GameCore::WorldBuilder::City::CommandRemoveDistrict::GetName() const {
    /* XP2 assembly
    0x2d59470: lea    rax,[rip+0x22fe1a]        # 2f89291 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x271>
    0x2d59477: ret
    */
    throw "TODO: reconstruct 0x2d59470";
}
// XP2 pending 0x2d59570
bool GameCore::WorldBuilder::City::CommandRemoveDistrict::CanUndo() const {
    /* XP2 assembly
    0x2d59570: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x2d59570";
}
// XP2 pending 0x2d59580
bool GameCore::WorldBuilder::City::CommandRemoveDistrict::Undo() {
    /* XP2 assembly
    0x2d59580: xor    esi,esi
    0x2d59582: jmp    1e354e0 <GameCore::WorldBuilder::City::CommandRemoveDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    */
    throw "TODO: reconstruct 0x2d59580";
}
// XP2 pending 0x2d59480
bool GameCore::WorldBuilder::City::CommandRemoveDistrict::CanRedo() const {
    /* XP2 assembly
    0x2d59480: mov    al,0x1
    0x2d59482: ret
    */
    throw "TODO: reconstruct 0x2d59480";
}
// XP2 pending 0x2d59490
bool GameCore::WorldBuilder::City::CommandRemoveDistrict::Redo() {
    /* XP2 assembly
    0x2d59490: mov    esi,0x1
    0x2d59495: jmp    1e354e0 <GameCore::WorldBuilder::City::CommandRemoveDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    */
    throw "TODO: reconstruct 0x2d59490";
}
// XP2 pending 0x2d594a0
bool GameCore::WorldBuilder::City::CommandRemoveDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType) {
    /* XP2 assembly
    0x2d594a0: push   rbp
    0x2d594a1: push   r15
    0x2d594a3: push   r14
    0x2d594a5: push   rbx
    0x2d594a6: sub    rsp,0x78
    0x2d594aa: mov    ebp,esi
    0x2d594ac: mov    rbx,rdi
    0x2d594af: call   1ee91c0 <GameCore::WorldBuilder::City::BaseCommand::GetCity()@plt>
    0x2d594b4: mov    r14,rax
    0x2d594b7: test   r14,r14
    0x2d594ba: je     2d5955e
    0x2d594c0: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2d594c5: mov    esi,DWORD PTR [rbx+0x10]
    0x2d594c8: mov    rdi,rax
    0x2d594cb: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x2d594d0: test   rax,rax
    0x2d594d3: je     2d5955e
    0x2d594d9: cmp    ebp,0x1
    0x2d594dc: jne    2d59508
    0x2d594de: mov    rdi,r14
    0x2d594e1: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x2d594e6: mov    esi,DWORD PTR [rbx+0x10]
    0x2d594e9: mov    rdi,rax
    0x2d594ec: call   1e83050 <GameCore::City::Districts::RemoveDistrict(GameCore::DistrictTypes)@plt>
    0x2d594f1: mov    rdi,r14
    0x2d594f4: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d594f9: mov    esi,DWORD PTR [rbx+0x10]
    0x2d594fc: mov    rdi,rax
    0x2d594ff: call   1f188b0 <GameCore::City::BuildQueue::RemoveDistrict(GameCore::DistrictTypes)@plt>
    0x2d59504: mov    al,0x1
    0x2d59506: jmp    2d59560
    0x2d59508: lea    rbp,[rsp+0x10]
    0x2d5950d: mov    rdi,rbp
    0x2d59510: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x2d59515: mov    rdi,r14
    0x2d59518: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d5951d: mov    esi,DWORD PTR [rbx+0x10]
    0x2d59520: lea    r15,[rbx+0x18]
    0x2d59524: mov    DWORD PTR [rsp],0x0
    0x2d5952b: xor    r8d,r8d
    0x2d5952e: xor    r9d,r9d
    0x2d59531: mov    rdi,rax
    0x2d59534: mov    rdx,r15
    0x2d59537: mov    rcx,rbp
    0x2d5953a: call   1fa5290 <GameCore::City::BuildQueue::CanZone(GameCore::DistrictTypes, GameCore::PlotCoord const&, GameCore::Requirements::Results&, bool, bool, bool) const@plt>
    0x2d5953f: test   al,al
    0x2d59541: je     2d5955e
    0x2d59543: mov    rdi,r14
    0x2d59546: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d5954b: mov    esi,DWORD PTR [rbx+0x10]
    0x2d5954e: mov    ecx,DWORD PTR [rbx+0x14]
    0x2d59551: mov    rdi,rax
    0x2d59554: mov    rdx,r15
    0x2d59557: call   1eb94f0 <GameCore::City::BuildQueue::CreateDistrict(GameCore::DistrictTypes, GameCore::PlotCoord const&, int)@plt>
    0x2d5955c: jmp    2d59560
    0x2d5955e: xor    eax,eax
    0x2d59560: add    rsp,0x78
    0x2d59564: pop    rbx
    0x2d59565: pop    r14
    0x2d59567: pop    r15
    0x2d59569: pop    rbp
    0x2d5956a: ret
    */
    throw "TODO: reconstruct 0x2d594a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandSetPlotOwner
// XP2 pending 0x2d5a880
GameCore::WorldBuilder::City::CommandSetPlotOwner::~CommandSetPlotOwner() {
    /* XP2 assembly
    0x2d5a880: push   rbx
    0x2d5a881: mov    rbx,rdi
    0x2d5a884: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d5a889: mov    rdi,rbx
    0x2d5a88c: pop    rbx
    0x2d5a88d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d5a880";
}
// XP2 pending 0x2d5a8a0
uint GameCore::WorldBuilder::City::CommandSetPlotOwner::GetType() const {
    /* XP2 assembly
    0x2d5a8a0: mov    eax,0xd148249e
    0x2d5a8a5: ret
    */
    throw "TODO: reconstruct 0x2d5a8a0";
}
// XP2 pending 0x2d58af0
GameCore::WorldBuilder::City::CommandSetPlotOwner::CommandSetPlotOwner(GameCore::Player::CityID ePrevOwner, GameCore::Player::CityID eNewOwner, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d58af0: push   r15
    0x2d58af2: push   r14
    0x2d58af4: push   r13
    0x2d58af6: push   r12
    0x2d58af8: push   rbx
    0x2d58af9: sub    rsp,0x10
    0x2d58afd: mov    r15,rcx
    0x2d58b00: mov    r14,rsi
    0x2d58b03: mov    rbx,rdi
    0x2d58b06: lea    r12,[rsp+0x8]
    0x2d58b0b: mov    rdi,r12
    0x2d58b0e: mov    rsi,rdx
    0x2d58b11: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2d58b16: mov    rdi,rbx
    0x2d58b19: mov    rsi,r12
    0x2d58b1c: call   1f3c1a0 <GameCore::WorldBuilder::City::BaseCommand::BaseCommand(GameCore::Player::CityID)@plt>
    0x2d58b21: mov    rax,QWORD PTR [rip+0xdc2698]        # 3b1b1c0 <vtable for GameCore::WorldBuilder::City::CommandSetPlotOwner+0x23da0>
    0x2d58b28: add    rax,0x10
    0x2d58b2c: mov    QWORD PTR [rbx],rax
    0x2d58b2f: lea    r12,[rbx+0x10]
    0x2d58b33: mov    rdi,r12
    0x2d58b36: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2d58b3b: lea    r13,[rbx+0x18]
    0x2d58b3f: mov    rdi,r13
    0x2d58b42: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d58b47: test   r15,r15
    0x2d58b4a: je     2d58b5f
    0x2d58b4c: mov    rdi,rsp
    0x2d58b4f: mov    rsi,r15
    0x2d58b52: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d58b57: mov    rax,QWORD PTR [rsp]
    0x2d58b5b: mov    QWORD PTR [r13+0x0],rax
    0x2d58b5f: mov    rdi,r12
    0x2d58b62: mov    rsi,r14
    0x2d58b65: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2d58b6a: add    rsp,0x10
    0x2d58b6e: pop    rbx
    0x2d58b6f: pop    r12
    0x2d58b71: pop    r13
    0x2d58b73: pop    r14
    0x2d58b75: pop    r15
    0x2d58b77: ret
    0x2d58b78: jmp    2d58b7a
    0x2d58b7a: mov    r14,rax
    0x2d58b7d: mov    rdi,rbx
    0x2d58b80: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d58b85: mov    rdi,r14
    0x2d58b88: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d58af0";
}
// XP2 pending 0x2d58b90
const char * GameCore::WorldBuilder::City::CommandSetPlotOwner::GetName() const {
    /* XP2 assembly
    0x2d58b90: lea    rax,[rip+0x2306ab]        # 2f89242 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x222>
    0x2d58b97: ret
    */
    throw "TODO: reconstruct 0x2d58b90";
}
// XP2 pending 0x2d58cd0
bool GameCore::WorldBuilder::City::CommandSetPlotOwner::CanUndo() const {
    /* XP2 assembly
    0x2d58cd0: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x2d58cd0";
}
// XP2 pending 0x2d58ce0
bool GameCore::WorldBuilder::City::CommandSetPlotOwner::Undo() {
    /* XP2 assembly
    0x2d58ce0: xor    esi,esi
    0x2d58ce2: jmp    1e6ea60 <GameCore::WorldBuilder::City::CommandSetPlotOwner::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    */
    throw "TODO: reconstruct 0x2d58ce0";
}
// XP2 pending 0x2d58ba0
bool GameCore::WorldBuilder::City::CommandSetPlotOwner::CanRedo() const {
    /* XP2 assembly
    0x2d58ba0: mov    al,0x1
    0x2d58ba2: ret
    */
    throw "TODO: reconstruct 0x2d58ba0";
}
// XP2 pending 0x2d58bb0
bool GameCore::WorldBuilder::City::CommandSetPlotOwner::Redo() {
    /* XP2 assembly
    0x2d58bb0: mov    esi,0x1
    0x2d58bb5: jmp    1e6ea60 <GameCore::WorldBuilder::City::CommandSetPlotOwner::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    */
    throw "TODO: reconstruct 0x2d58bb0";
}
// XP2 pending 0x2d58bc0
bool GameCore::WorldBuilder::City::CommandSetPlotOwner::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType) {
    /* XP2 assembly
    0x2d58bc0: push   rbp
    0x2d58bc1: push   r14
    0x2d58bc3: push   rbx
    0x2d58bc4: sub    rsp,0x10
    0x2d58bc8: mov    ebp,esi
    0x2d58bca: mov    rbx,rdi
    0x2d58bcd: mov    rdi,rsp
    0x2d58bd0: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2d58bd5: test   ebp,ebp
    0x2d58bd7: je     2d58bdf
    0x2d58bd9: lea    rsi,[rbx+0x8]
    0x2d58bdd: jmp    2d58be3
    0x2d58bdf: lea    rsi,[rbx+0x10]
    0x2d58be3: mov    rdi,rsp
    0x2d58be6: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2d58beb: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d58bf0: mov    rcx,QWORD PTR [rax]
    0x2d58bf3: add    rbx,0x18
    0x2d58bf7: mov    rdi,rax
    0x2d58bfa: mov    rsi,rbx
    0x2d58bfd: call   QWORD PTR [rcx+0x70]
    0x2d58c00: mov    rbx,rax
    0x2d58c03: test   rbx,rbx
    0x2d58c06: je     2d58ca5
    0x2d58c0c: mov    rdi,rsp
    0x2d58c0f: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d58c14: mov    ebp,eax
    0x2d58c16: mov    rax,QWORD PTR [rbx]
    0x2d58c19: mov    rdi,rbx
    0x2d58c1c: call   QWORD PTR [rax+0x38]
    0x2d58c1f: mov    rdi,rax
    0x2d58c22: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x2d58c27: cmp    ebp,0xffffffff
    0x2d58c2a: je     2d58ca0
    0x2d58c2c: cmp    eax,0xffffffff
    0x2d58c2f: jne    2d58ca5
    0x2d58c31: mov    rdi,rsp
    0x2d58c34: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d58c39: test   rax,rax
    0x2d58c3c: je     2d58ca5
    0x2d58c3e: mov    r14,rsp
    0x2d58c41: mov    rdi,r14
    0x2d58c44: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d58c49: mov    ebp,eax
    0x2d58c4b: mov    rdi,r14
    0x2d58c4e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d58c53: mov    rdi,rbx
    0x2d58c56: mov    esi,ebp
    0x2d58c58: mov    edx,eax
    0x2d58c5a: call   1fb8f68 <GameCore::Map::Plot::Instance::SetOwner(GameCore::PlayerTypes, unsigned int)@plt>
    0x2d58c5f: mov    rax,QWORD PTR [rbx]
    0x2d58c62: mov    rdi,rbx
    0x2d58c65: call   QWORD PTR [rax+0x38]
    0x2d58c68: lea    rbp,[rsp+0x8]
    0x2d58c6d: mov    rdi,rbp
    0x2d58c70: mov    rsi,rax
    0x2d58c73: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2d58c78: mov    rdi,rbp
    0x2d58c7b: mov    rsi,r14
    0x2d58c7e: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x2d58c83: mov    bpl,0x1
    0x2d58c86: test   al,al
    0x2d58c88: je     2d58ca7
    0x2d58c8a: mov    rax,QWORD PTR [rbx]
    0x2d58c8d: mov    rdi,rbx
    0x2d58c90: call   QWORD PTR [rax+0x40]
    0x2d58c93: mov    rsi,rsp
    0x2d58c96: mov    rdi,rax
    0x2d58c99: call   1f5a6f0 <GameCore::Map::Plot::CityAttributes::SetWorkingCity(GameCore::Player::ComponentID const&)@plt>
    0x2d58c9e: jmp    2d58ca7
    0x2d58ca0: cmp    eax,0xffffffff
    0x2d58ca3: je     2d58cb2
    0x2d58ca5: xor    ebp,ebp
    0x2d58ca7: mov    eax,ebp
    0x2d58ca9: add    rsp,0x10
    0x2d58cad: pop    rbx
    0x2d58cae: pop    r14
    0x2d58cb0: pop    rbp
    0x2d58cb1: ret
    0x2d58cb2: mov    esi,0xffffffff
    0x2d58cb7: xor    edx,edx
    0x2d58cb9: mov    rdi,rbx
    0x2d58cbc: call   1fb8f68 <GameCore::Map::Plot::Instance::SetOwner(GameCore::PlayerTypes, unsigned int)@plt>
    0x2d58cc1: mov    bpl,0x1
    0x2d58cc4: jmp    2d58ca7
    */
    throw "TODO: reconstruct 0x2d58bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::Manager
// XP2 pending 0x2d59590
GameCore::WorldBuilder::City::Manager::Manager() {
    /* XP2 assembly
    0x2d59590: push   r15
    0x2d59592: push   r14
    0x2d59594: push   rbx
    0x2d59595: mov    rbx,rdi
    0x2d59598: call   1f2d1a0 <std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> > >::unordered_map()@plt>
    0x2d5959d: lea    r14,[rbx+0x48]
    0x2d595a1: mov    rdi,r14
    0x2d595a4: call   1f2d1a0 <std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> > >::unordered_map()@plt>
    0x2d595a9: lea    rdi,[rbx+0x90]
    0x2d595b0: call   1ecdc30 <GameCore::WorldBuilder::ChangedObjects::ChangedObjects()@plt>
    0x2d595b5: pop    rbx
    0x2d595b6: pop    r14
    0x2d595b8: pop    r15
    0x2d595ba: ret
    0x2d595bb: mov    r15,rax
    0x2d595be: mov    rdi,r14
    0x2d595c1: call   1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d595c6: jmp    2d595cb
    0x2d595c8: mov    r15,rax
    0x2d595cb: mov    rdi,rbx
    0x2d595ce: call   1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d595d3: mov    rdi,r15
    0x2d595d6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d59590";
}
// XP2 pending 0x2d595e0
GameCore::WorldBuilder::City::Manager::~Manager() {
    /* XP2 assembly
    0x2d595e0: push   r14
    0x2d595e2: push   rbx
    0x2d595e3: push   rax
    0x2d595e4: mov    rbx,rdi
    0x2d595e7: call   1f06aa0 <GameCore::WorldBuilder::City::Manager::Uninitialize()@plt>
    0x2d595ec: lea    rdi,[rbx+0x90]
    0x2d595f3: call   1e92200 <GameCore::WorldBuilder::ChangedObjects::~ChangedObjects()@plt>
    0x2d595f8: lea    rdi,[rbx+0x48]
    0x2d595fc: call   1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d59601: mov    rdi,rbx
    0x2d59604: add    rsp,0x8
    0x2d59608: pop    rbx
    0x2d59609: pop    r14
    0x2d5960b: jmp    1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d59610: mov    r14,rax
    0x2d59613: lea    rdi,[rbx+0x90]
    0x2d5961a: call   1e92200 <GameCore::WorldBuilder::ChangedObjects::~ChangedObjects()@plt>
    0x2d5961f: lea    rdi,[rbx+0x48]
    0x2d59623: call   1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d59628: mov    rdi,rbx
    0x2d5962b: call   1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d59630: mov    rdi,r14
    0x2d59633: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2d595e0";
}
// XP2 pending 0x2d59660
void GameCore::WorldBuilder::City::Manager::Initialize() {
    /* XP2 assembly
    0x2d59660: push   rbp
    0x2d59661: push   r15
    0x2d59663: push   r14
    0x2d59665: push   rbx
    0x2d59666: push   rax
    0x2d59667: mov    rbx,rdi
    0x2d5966a: call   1f5fd50 <GameCore::WorldBuilder::City::Manager::ClearValueHandlers()@plt>
    0x2d5966f: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d59674: mov    r14d,eax
    0x2d59677: lea    rdx,[rip+0x22fb67]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5967e: mov    edi,0x10
    0x2d59683: mov    ecx,0x2ba
    0x2d59688: mov    r8d,0x33
    0x2d5968e: xor    r9d,r9d
    0x2d59691: mov    esi,r14d
    0x2d59694: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d59699: mov    rbp,rax
    0x2d5969c: lea    r15,[rbx+0x90]
    0x2d596a3: mov    rdi,rbp
    0x2d596a6: mov    rsi,r15
    0x2d596a9: call   1e99ed0 <GameCore::WorldBuilder::City::PopulationHandler::PopulationHandler(GameCore::WorldBuilder::ChangedObjects*)@plt>
    0x2d596ae: mov    esi,0x2
    0x2d596b3: mov    edx,0x4eb5c27
    0x2d596b8: mov    rdi,rbx
    0x2d596bb: mov    rcx,rbp
    0x2d596be: call   1e0d510 <GameCore::WorldBuilder::City::Manager::RegisterValueHandler(GameCore::Player::ComponentID::Type, unsigned int, GameCore::WorldBuilder::ValueChangeHandler*)@plt>
    0x2d596c3: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d596c8: lea    rdx,[rip+0x22fb16]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d596cf: mov    edi,0x10
    0x2d596d4: mov    ecx,0x2bb
    0x2d596d9: mov    r8d,0x33
    0x2d596df: xor    r9d,r9d
    0x2d596e2: mov    esi,eax
    0x2d596e4: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d596e9: mov    rbp,rax
    0x2d596ec: mov    rdi,rbp
    0x2d596ef: mov    rsi,r15
    0x2d596f2: call   1f96ea0 <GameCore::WorldBuilder::District::PillagedHandler::PillagedHandler(GameCore::WorldBuilder::ChangedObjects*)@plt>
    0x2d596f7: mov    esi,0x3
    0x2d596fc: mov    edx,0x6e76f86b
    0x2d59701: mov    rdi,rbx
    0x2d59704: mov    rcx,rbp
    0x2d59707: add    rsp,0x8
    0x2d5970b: pop    rbx
    0x2d5970c: pop    r14
    0x2d5970e: pop    r15
    0x2d59710: pop    rbp
    0x2d59711: jmp    1e0d510 <GameCore::WorldBuilder::City::Manager::RegisterValueHandler(GameCore::Player::ComponentID::Type, unsigned int, GameCore::WorldBuilder::ValueChangeHandler*)@plt>
    0x2d59716: mov    rbx,rax
    0x2d59719: lea    rdx,[rip+0x22fac5]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d59720: mov    ecx,0x2ba
    0x2d59725: mov    r8d,0x33
    0x2d5972b: xor    r9d,r9d
    0x2d5972e: mov    rdi,rbp
    0x2d59731: mov    esi,r14d
    0x2d59734: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d59739: mov    rdi,rbx
    0x2d5973c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d59660";
}
// XP2 pending 0x2d59640
void GameCore::WorldBuilder::City::Manager::Uninitialize() {
    /* XP2 assembly
    0x2d59640: push   rbx
    0x2d59641: mov    rbx,rdi
    0x2d59644: call   1f5fd50 <GameCore::WorldBuilder::City::Manager::ClearValueHandlers()@plt>
    0x2d59649: add    rbx,0x90
    0x2d59650: mov    rdi,rbx
    0x2d59653: pop    rbx
    0x2d59654: jmp    1f48e70 <GameCore::WorldBuilder::ChangedObjects::Clear()@plt>
    */
    throw "TODO: reconstruct 0x2d59640";
}
// XP2 pending 0x2d59870
GameCore::Player::CityID GameCore::WorldBuilder::City::Manager::Create(GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d59870: push   rbp
    0x2d59871: push   r15
    0x2d59873: push   r14
    0x2d59875: push   rbx
    0x2d59876: sub    rsp,0x28
    0x2d5987a: mov    r15,rcx
    0x2d5987d: mov    ebx,edx
    0x2d5987f: mov    r14,rdi
    0x2d59882: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d59887: mov    rbp,rax
    0x2d5988a: mov    rdi,rbp
    0x2d5988d: mov    esi,ebx
    0x2d5988f: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d59894: test   al,al
    0x2d59896: je     2d5996a
    0x2d5989c: mov    rdi,rbp
    0x2d5989f: mov    esi,ebx
    0x2d598a1: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d598a6: mov    rdi,rax
    0x2d598a9: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2d598ae: mov    rbx,rax
    0x2d598b1: lea    rdi,[rsp+0x8]
    0x2d598b6: call   1e4db30 <GameCore::City::InitializationParameters::InitializationParameters()@plt>
    0x2d598bb: mov    rdi,rbx
    0x2d598be: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x2d598c3: test   eax,eax
    0x2d598c5: sete   BYTE PTR [rsp+0x20]
    0x2d598ca: je     2d598d0
    0x2d598cc: xor    eax,eax
    0x2d598ce: jmp    2d598de
    0x2d598d0: mov    rdi,rbx
    0x2d598d3: call   1f5f950 <GameCore::Player::Cities::GetOriginalCapitalCity() const@plt>
    0x2d598d8: test   rax,rax
    0x2d598db: sete   al
    0x2d598de: mov    BYTE PTR [rsp+0x21],al
    0x2d598e2: mov    edx,DWORD PTR [r15]
    0x2d598e5: mov    ecx,DWORD PTR [r15+0x4]
    0x2d598e9: lea    rsi,[rsp+0x8]
    0x2d598ee: xor    r8d,r8d
    0x2d598f1: mov    rdi,rbx
    0x2d598f4: call   1eb85f0 <GameCore::Player::Cities::Create(GameCore::City::InitializationParameters const&, int, int, GameCore::City::Placement::Parameters const*)@plt>
    0x2d598f9: mov    rbx,rax
    0x2d598fc: test   rbx,rbx
    0x2d598ff: je     2d59960
    0x2d59901: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d59906: mov    r15d,eax
    0x2d59909: lea    rdx,[rip+0x22f8d5]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d59910: mov    edi,0x20
    0x2d59915: mov    ecx,0x2d4
    0x2d5991a: mov    r8d,0x33
    0x2d59920: xor    r9d,r9d
    0x2d59923: mov    esi,r15d
    0x2d59926: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5992b: mov    rbp,rax
    0x2d5992e: mov    rdi,rbp
    0x2d59931: mov    rsi,rbx
    0x2d59934: call   1e2f0f0 <GameCore::WorldBuilder::City::CommandCreate::CommandCreate(GameCore::City::Instance*)@plt>
    0x2d59939: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d5993e: mov    rdi,rax
    0x2d59941: mov    rsi,rbp
    0x2d59944: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d59949: mov    rdi,r14
    0x2d5994c: mov    rsi,rbx
    0x2d5994f: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2d59954: lea    rdi,[rsp+0x8]
    0x2d59959: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2d5995e: jmp    2d59972
    0x2d59960: lea    rdi,[rsp+0x8]
    0x2d59965: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2d5996a: mov    rdi,r14
    0x2d5996d: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2d59972: mov    rax,r14
    0x2d59975: add    rsp,0x28
    0x2d59979: pop    rbx
    0x2d5997a: pop    r14
    0x2d5997c: pop    r15
    0x2d5997e: pop    rbp
    0x2d5997f: ret
    0x2d59980: mov    rbx,rax
    0x2d59983: lea    rdx,[rip+0x22f85b]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5998a: mov    ecx,0x2d4
    0x2d5998f: mov    r8d,0x33
    0x2d59995: xor    r9d,r9d
    0x2d59998: mov    rdi,rbp
    0x2d5999b: mov    esi,r15d
    0x2d5999e: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d599a3: jmp    2d599ac
    0x2d599a5: jmp    2d599a9
    0x2d599a7: jmp    2d599a9
    0x2d599a9: mov    rbx,rax
    0x2d599ac: lea    rdi,[rsp+0x8]
    0x2d599b1: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2d599b6: mov    rdi,rbx
    0x2d599b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d59870";
}
// XP2 pending 0x2d599c0
void GameCore::WorldBuilder::City::Manager::Remove(const GameCore::Player::CityID & kCity) {
    /* XP2 assembly
    0x2d599c0: push   rbp
    0x2d599c1: push   r14
    0x2d599c3: push   rbx
    0x2d599c4: mov    rbx,rsi
    0x2d599c7: mov    rdi,rbx
    0x2d599ca: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d599cf: test   al,al
    0x2d599d1: je     2d59a3c
    0x2d599d3: mov    rdi,rbx
    0x2d599d6: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2d599db: mov    rbx,rax
    0x2d599de: test   rbx,rbx
    0x2d599e1: je     2d59a3c
    0x2d599e3: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d599e8: mov    r14d,eax
    0x2d599eb: lea    rdx,[rip+0x22f7f3]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d599f2: mov    edi,0x28
    0x2d599f7: mov    ecx,0x2e6
    0x2d599fc: mov    r8d,0x33
    0x2d59a02: xor    r9d,r9d
    0x2d59a05: mov    esi,r14d
    0x2d59a08: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d59a0d: mov    rbp,rax
    0x2d59a10: mov    rdi,rbp
    0x2d59a13: mov    rsi,rbx
    0x2d59a16: call   1e62b30 <GameCore::WorldBuilder::City::CommandRemove::CommandRemove(GameCore::City::Instance*)@plt>
    0x2d59a1b: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d59a20: mov    rdi,rax
    0x2d59a23: mov    rsi,rbp
    0x2d59a26: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d59a2b: mov    esi,0x1
    0x2d59a30: mov    rdi,rbx
    0x2d59a33: pop    rbx
    0x2d59a34: pop    r14
    0x2d59a36: pop    rbp
    0x2d59a37: jmp    1e26060 <GameCore::City::Manager::Destroy(GameCore::City::Instance*, bool)@plt>
    0x2d59a3c: pop    rbx
    0x2d59a3d: pop    r14
    0x2d59a3f: pop    rbp
    0x2d59a40: ret
    0x2d59a41: mov    rbx,rax
    0x2d59a44: lea    rdx,[rip+0x22f79a]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d59a4b: mov    ecx,0x2e6
    0x2d59a50: mov    r8d,0x33
    0x2d59a56: xor    r9d,r9d
    0x2d59a59: mov    rdi,rbp
    0x2d59a5c: mov    esi,r14d
    0x2d59a5f: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d59a64: mov    rdi,rbx
    0x2d59a67: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d599c0";
}
// XP2 pending 0x2d59a70
void GameCore::WorldBuilder::City::Manager::RemoveAll(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d59a70: push   r15
    0x2d59a72: push   r14
    0x2d59a74: push   r12
    0x2d59a76: push   rbx
    0x2d59a77: sub    rsp,0x18
    0x2d59a7b: mov    ebx,esi
    0x2d59a7d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d59a82: mov    rdi,rax
    0x2d59a85: mov    esi,ebx
    0x2d59a87: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d59a8c: test   al,al
    0x2d59a8e: je     2d59b85
    0x2d59a94: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d59a99: mov    rdi,rax
    0x2d59a9c: mov    esi,ebx
    0x2d59a9e: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d59aa3: mov    rbx,rax
    0x2d59aa6: mov    rdi,rbx
    0x2d59aa9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2d59aae: mov    rdi,rax
    0x2d59ab1: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x2d59ab6: test   eax,eax
    0x2d59ab8: je     2d59b85
    0x2d59abe: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d59ac3: mov    rdi,rax
    0x2d59ac6: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d59acb: mov    rdi,rax
    0x2d59ace: call   1ecf5b0 <GameCore::WorldBuilder::Command::Manager::StartBlock()@plt>
    0x2d59ad3: mov    rdi,rbx
    0x2d59ad6: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2d59adb: mov    rbx,rax
    0x2d59ade: mov    rdi,rbx
    0x2d59ae1: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x2d59ae6: mov    QWORD PTR [rsp+0x8],rax
    0x2d59aeb: mov    rdi,rbx
    0x2d59aee: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2d59af3: mov    QWORD PTR [rsp],rax
    0x2d59af7: lea    rdi,[rsp+0x8]
    0x2d59afc: mov    rsi,rsp
    0x2d59aff: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2d59b04: test   al,al
    0x2d59b06: je     2d59b70
    0x2d59b08: lea    r14,[rsp+0x10]
    0x2d59b0d: mov    r15,rsp
    0x2d59b10: lea    r12,[rsp+0x8]
    0x2d59b15: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d59b20: mov    rdi,rbx
    0x2d59b23: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x2d59b28: mov    QWORD PTR [rsp+0x10],rax
    0x2d59b2d: mov    rdi,r14
    0x2d59b30: call   1fa9010 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x2d59b35: mov    rdi,r15
    0x2d59b38: mov    rsi,rax
    0x2d59b3b: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2d59b40: mov    rsi,r15
    0x2d59b43: call   1e62da0 <GameCore::WorldBuilder::City::Manager::Remove(GameCore::Player::CityID const&)@plt>
    0x2d59b48: mov    rdi,rbx
    0x2d59b4b: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x2d59b50: mov    QWORD PTR [rsp+0x8],rax
    0x2d59b55: mov    rdi,rbx
    0x2d59b58: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2d59b5d: mov    QWORD PTR [rsp],rax
    0x2d59b61: mov    rdi,r12
    0x2d59b64: mov    rsi,r15
    0x2d59b67: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2d59b6c: test   al,al
    0x2d59b6e: jne    2d59b20
    0x2d59b70: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d59b75: mov    rdi,rax
    0x2d59b78: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d59b7d: mov    rdi,rax
    0x2d59b80: call   1f53660 <GameCore::WorldBuilder::Command::Manager::EndBlock()@plt>
    0x2d59b85: add    rsp,0x18
    0x2d59b89: pop    rbx
    0x2d59b8a: pop    r12
    0x2d59b8c: pop    r14
    0x2d59b8e: pop    r15
    0x2d59b90: ret
    */
    throw "TODO: reconstruct 0x2d59a70";
}
// XP2 pending 0x2d59ba0
void GameCore::WorldBuilder::City::Manager::SetCityValue(const GameCore::Player::CityID & kCity, uint uiType, const char * pszName, Data::TypedVariant && kValue) {
    /* XP2 assembly
    0x2d59ba0: push   rbp
    0x2d59ba1: push   r15
    0x2d59ba3: push   r14
    0x2d59ba5: push   r13
    0x2d59ba7: push   r12
    0x2d59ba9: push   rbx
    0x2d59baa: sub    rsp,0x28
    0x2d59bae: mov    r13,r8
    0x2d59bb1: mov    rbp,rcx
    0x2d59bb4: mov    r14d,edx
    0x2d59bb7: mov    r15,rsi
    0x2d59bba: mov    r12,rdi
    0x2d59bbd: mov    rbx,rsp
    0x2d59bc0: mov    rdi,rbx
    0x2d59bc3: call   1e3b790 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d59bc8: mov    rdi,rbx
    0x2d59bcb: mov    rsi,rbp
    0x2d59bce: call   1f5bd50 <GameCore::WorldBuilder::ValueEntry::SetName(char const*)@plt>
    0x2d59bd3: mov    rdi,rsp
    0x2d59bd6: mov    rsi,r13
    0x2d59bd9: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d59bde: mov    rcx,rsp
    0x2d59be1: mov    rdi,r12
    0x2d59be4: mov    rsi,r15
    0x2d59be7: mov    edx,r14d
    0x2d59bea: call   1f37c50 <GameCore::WorldBuilder::City::Manager::SetCityValue(GameCore::Player::CityID const&, unsigned int, GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d59bef: mov    rdi,rsp
    0x2d59bf2: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d59bf7: add    rsp,0x28
    0x2d59bfb: pop    rbx
    0x2d59bfc: pop    r12
    0x2d59bfe: pop    r13
    0x2d59c00: pop    r14
    0x2d59c02: pop    r15
    0x2d59c04: pop    rbp
    0x2d59c05: ret
    0x2d59c06: mov    rbx,rax
    0x2d59c09: mov    rdi,rsp
    0x2d59c0c: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d59c11: mov    rdi,rbx
    0x2d59c14: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d59ba0";
}
// XP2 pending 0x2d59c20
void GameCore::WorldBuilder::City::Manager::SetCityValue(const GameCore::Player::CityID & kCity, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue) {
    /* XP2 assembly
    0x2d59c20: push   rbp
    0x2d59c21: push   r15
    0x2d59c23: push   r14
    0x2d59c25: push   rbx
    0x2d59c26: push   rax
    0x2d59c27: mov    r14,rcx
    0x2d59c2a: mov    r15d,edx
    0x2d59c2d: mov    rbx,rsi
    0x2d59c30: mov    rbp,rdi
    0x2d59c33: mov    rdi,rbx
    0x2d59c36: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2d59c3b: test   rax,rax
    0x2d59c3e: je     2d59c75
    0x2d59c40: mov    esi,0x2
    0x2d59c45: mov    rdi,rbp
    0x2d59c48: mov    edx,r15d
    0x2d59c4b: call   1f6b7d0 <GameCore::WorldBuilder::City::Manager::FindValueHandler(GameCore::Player::ComponentID::Type, unsigned int)@plt>
    0x2d59c50: test   rax,rax
    0x2d59c53: je     2d59c75
    0x2d59c55: mov    rcx,QWORD PTR [rax]
    0x2d59c58: mov    r8,QWORD PTR [rcx+0x38]
    0x2d59c5c: mov    rdi,rax
    0x2d59c5f: mov    rsi,rbx
    0x2d59c62: mov    edx,r15d
    0x2d59c65: mov    rcx,r14
    0x2d59c68: add    rsp,0x8
    0x2d59c6c: pop    rbx
    0x2d59c6d: pop    r14
    0x2d59c6f: pop    r15
    0x2d59c71: pop    rbp
    0x2d59c72: jmp    r8
    0x2d59c75: add    rsp,0x8
    0x2d59c79: pop    rbx
    0x2d59c7a: pop    r14
    0x2d59c7c: pop    r15
    0x2d59c7e: pop    rbp
    0x2d59c7f: ret
    */
    throw "TODO: reconstruct 0x2d59c20";
}
// XP2 pending 0x2d59cd0
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::City::Manager::GetCityValue(const GameCore::Player::CityID & kCity, uint uiType) {
    /* XP2 assembly
    0x2d59cd0: push   r14
    0x2d59cd2: push   rbx
    0x2d59cd3: push   rax
    0x2d59cd4: mov    ebx,edx
    0x2d59cd6: mov    r14,rsi
    0x2d59cd9: mov    esi,0x2
    0x2d59cde: call   1f6b7d0 <GameCore::WorldBuilder::City::Manager::FindValueHandler(GameCore::Player::ComponentID::Type, unsigned int)@plt>
    0x2d59ce3: test   rax,rax
    0x2d59ce6: je     2d59cfb
    0x2d59ce8: mov    r8,QWORD PTR [rax]
    0x2d59ceb: xor    ecx,ecx
    0x2d59ced: mov    rdi,rax
    0x2d59cf0: mov    rsi,r14
    0x2d59cf3: mov    edx,ebx
    0x2d59cf5: call   QWORD PTR [r8+0x40]
    0x2d59cf9: jmp    2d59d02
    0x2d59cfb: lea    rax,[rip+0xeadd0e]        # 3c07a10 <GameCore::WorldBuilder::City::ms_kEmptyValueEntry>
    0x2d59d02: add    rsp,0x8
    0x2d59d06: pop    rbx
    0x2d59d07: pop    r14
    0x2d59d09: ret
    */
    throw "TODO: reconstruct 0x2d59cd0";
}
// XP2 pending 0x2d59d10
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::City::Manager::GetCityValue(const GameCore::Player::CityID & kCity, uint uiType, const char * pszName) {
    /* XP2 assembly
    0x2d59d10: push   rbp
    0x2d59d11: push   r15
    0x2d59d13: push   r14
    0x2d59d15: push   rbx
    0x2d59d16: push   rax
    0x2d59d17: mov    r14,rcx
    0x2d59d1a: mov    ebp,edx
    0x2d59d1c: mov    r15,rsi
    0x2d59d1f: mov    esi,0x2
    0x2d59d24: call   1f6b7d0 <GameCore::WorldBuilder::City::Manager::FindValueHandler(GameCore::Player::ComponentID::Type, unsigned int)@plt>
    0x2d59d29: test   rax,rax
    0x2d59d2c: je     2d59d41
    0x2d59d2e: mov    rbx,QWORD PTR [rax]
    0x2d59d31: mov    rdi,rax
    0x2d59d34: mov    rsi,r15
    0x2d59d37: mov    edx,ebp
    0x2d59d39: mov    rcx,r14
    0x2d59d3c: call   QWORD PTR [rbx+0x40]
    0x2d59d3f: jmp    2d59d48
    0x2d59d41: lea    rax,[rip+0xeadcc8]        # 3c07a10 <GameCore::WorldBuilder::City::ms_kEmptyValueEntry>
    0x2d59d48: add    rsp,0x8
    0x2d59d4c: pop    rbx
    0x2d59d4d: pop    r14
    0x2d59d4f: pop    r15
    0x2d59d51: pop    rbp
    0x2d59d52: ret
    */
    throw "TODO: reconstruct 0x2d59d10";
}
// XP2 pending 0x2d59ed0
void GameCore::WorldBuilder::City::Manager::SetPlotOwner(const GameCore::PlotCoord & kLocation, const GameCore::Player::CityID & kCity) {
    /* XP2 assembly
    0x2d59ed0: push   rbp
    0x2d59ed1: push   r15
    0x2d59ed3: push   r14
    0x2d59ed5: push   rbx
    0x2d59ed6: sub    rsp,0x18
    0x2d59eda: mov    r14,rdx
    0x2d59edd: mov    rbx,rsi
    0x2d59ee0: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d59ee5: mov    rcx,QWORD PTR [rax]
    0x2d59ee8: mov    rdi,rax
    0x2d59eeb: mov    rsi,rbx
    0x2d59eee: call   QWORD PTR [rcx+0x70]
    0x2d59ef1: mov    rbx,rax
    0x2d59ef4: test   rbx,rbx
    0x2d59ef7: je     2d59fd1
    0x2d59efd: mov    rax,QWORD PTR [rbx]
    0x2d59f00: mov    rdi,rbx
    0x2d59f03: call   QWORD PTR [rax+0x38]
    0x2d59f06: mov    rdi,rsp
    0x2d59f09: mov    rsi,rax
    0x2d59f0c: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2d59f11: mov    rax,QWORD PTR [rbx]
    0x2d59f14: mov    rdi,rbx
    0x2d59f17: call   QWORD PTR [rax+0x38]
    0x2d59f1a: mov    rdi,rax
    0x2d59f1d: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x2d59f22: cmp    eax,0xffffffff
    0x2d59f25: jne    2d59fd1
    0x2d59f2b: mov    rdi,r14
    0x2d59f2e: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d59f33: cmp    eax,0xffffffff
    0x2d59f36: je     2d59f58
    0x2d59f38: mov    rdi,r14
    0x2d59f3b: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d59f40: test   rax,rax
    0x2d59f43: je     2d59fd1
    0x2d59f49: mov    rdi,rsp
    0x2d59f4c: mov    rsi,r14
    0x2d59f4f: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x2d59f54: test   al,al
    0x2d59f56: je     2d59fd1
    0x2d59f58: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d59f5d: mov    r15d,eax
    0x2d59f60: lea    rdx,[rip+0x22f27e]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d59f67: mov    edi,0x20
    0x2d59f6c: mov    ecx,0x381
    0x2d59f71: mov    r8d,0x33
    0x2d59f77: xor    r9d,r9d
    0x2d59f7a: mov    esi,r15d
    0x2d59f7d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d59f82: mov    rbp,rax
    0x2d59f85: lea    rdi,[rsp+0x10]
    0x2d59f8a: mov    rsi,rsp
    0x2d59f8d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2d59f92: lea    rdi,[rsp+0x8]
    0x2d59f97: mov    rsi,r14
    0x2d59f9a: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2d59f9f: lea    rsi,[rsp+0x10]
    0x2d59fa4: lea    rdx,[rsp+0x8]
    0x2d59fa9: mov    rdi,rbp
    0x2d59fac: mov    rcx,rbx
    0x2d59faf: call   1f38f10 <GameCore::WorldBuilder::City::CommandSetPlotOwner::CommandSetPlotOwner(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::Map::Plot::Instance*)@plt>
    0x2d59fb4: mov    esi,0x1
    0x2d59fb9: mov    rdi,rbp
    0x2d59fbc: call   1e6ea60 <GameCore::WorldBuilder::City::CommandSetPlotOwner::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    0x2d59fc1: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d59fc6: mov    rdi,rax
    0x2d59fc9: mov    rsi,rbp
    0x2d59fcc: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d59fd1: add    rsp,0x18
    0x2d59fd5: pop    rbx
    0x2d59fd6: pop    r14
    0x2d59fd8: pop    r15
    0x2d59fda: pop    rbp
    0x2d59fdb: ret
    0x2d59fdc: mov    rbx,rax
    0x2d59fdf: lea    rdx,[rip+0x22f1ff]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d59fe6: mov    ecx,0x381
    0x2d59feb: mov    r8d,0x33
    0x2d59ff1: xor    r9d,r9d
    0x2d59ff4: mov    rdi,rbp
    0x2d59ff7: mov    esi,r15d
    0x2d59ffa: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d59fff: mov    rdi,rbx
    0x2d5a002: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d59ed0";
}
// XP2 pending 0x2d5a010
bool GameCore::WorldBuilder::City::Manager::CreateBuilding(const GameCore::Player::CityID & kCity, GameCore::BuildingTypes eBuilding, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation, GameCore::Requirements::Results * pkResult) {
    /* XP2 assembly
    0x2d5a010: push   rbp
    0x2d5a011: push   r15
    0x2d5a013: push   r14
    0x2d5a015: push   r13
    0x2d5a017: push   r12
    0x2d5a019: push   rbx
    0x2d5a01a: sub    rsp,0x18
    0x2d5a01e: mov    r14,r9
    0x2d5a021: mov    rbp,r8
    0x2d5a024: mov    r12d,ecx
    0x2d5a027: mov    r15d,edx
    0x2d5a02a: mov    rbx,rsi
    0x2d5a02d: mov    rdi,rbx
    0x2d5a030: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d5a035: test   rax,rax
    0x2d5a038: je     2d5a0ed
    0x2d5a03e: mov    edi,r15d
    0x2d5a041: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x2d5a046: cmp    eax,0xffffffff
    0x2d5a049: je     2d5a0ed
    0x2d5a04f: mov    QWORD PTR [rsp+0x8],rbp
    0x2d5a054: mov    QWORD PTR [rsp],r14
    0x2d5a058: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5a05d: mov    ebp,eax
    0x2d5a05f: lea    rdx,[rip+0x22f17f]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a066: mov    edi,0x20
    0x2d5a06b: mov    ecx,0x390
    0x2d5a070: mov    r8d,0x33
    0x2d5a076: xor    r9d,r9d
    0x2d5a079: mov    esi,ebp
    0x2d5a07b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5a080: mov    r13,rax
    0x2d5a083: mov    rdi,r13
    0x2d5a086: call   1ea0970 <GameCore::WorldBuilder::City::CommandCreateBuilding::CommandCreateBuilding()@plt>
    0x2d5a08b: lea    r14,[rsp+0x10]
    0x2d5a090: mov    rdi,r14
    0x2d5a093: mov    rsi,rbx
    0x2d5a096: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2d5a09b: mov    rdi,r13
    0x2d5a09e: mov    rsi,r14
    0x2d5a0a1: mov    edx,r15d
    0x2d5a0a4: mov    ecx,r12d
    0x2d5a0a7: mov    r8,QWORD PTR [rsp+0x8]
    0x2d5a0ac: call   1f809c0 <GameCore::WorldBuilder::City::CommandCreateBuilding::Initialize(GameCore::Player::CityID, GameCore::BuildingTypes, unsigned int, GameCore::PlotCoord const&)@plt>
    0x2d5a0b1: test   al,al
    0x2d5a0b3: je     2d5a0de
    0x2d5a0b5: mov    esi,0x1
    0x2d5a0ba: mov    rdi,r13
    0x2d5a0bd: mov    rdx,QWORD PTR [rsp]
    0x2d5a0c1: call   1e970a0 <GameCore::WorldBuilder::City::CommandCreateBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes, GameCore::Requirements::Results&)@plt>
    0x2d5a0c6: test   al,al
    0x2d5a0c8: je     2d5a0de
    0x2d5a0ca: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d5a0cf: mov    rdi,rax
    0x2d5a0d2: mov    rsi,r13
    0x2d5a0d5: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d5a0da: mov    al,0x1
    0x2d5a0dc: jmp    2d5a0ef
    0x2d5a0de: test   r13,r13
    0x2d5a0e1: je     2d5a0ed
    0x2d5a0e3: mov    rax,QWORD PTR [r13+0x0]
    0x2d5a0e7: mov    rdi,r13
    0x2d5a0ea: call   QWORD PTR [rax+0x8]
    0x2d5a0ed: xor    eax,eax
    0x2d5a0ef: add    rsp,0x18
    0x2d5a0f3: pop    rbx
    0x2d5a0f4: pop    r12
    0x2d5a0f6: pop    r13
    0x2d5a0f8: pop    r14
    0x2d5a0fa: pop    r15
    0x2d5a0fc: pop    rbp
    0x2d5a0fd: ret
    0x2d5a0fe: mov    rbx,rax
    0x2d5a101: lea    rdx,[rip+0x22f0dd]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a108: mov    ecx,0x390
    0x2d5a10d: mov    r8d,0x33
    0x2d5a113: xor    r9d,r9d
    0x2d5a116: mov    rdi,r13
    0x2d5a119: mov    esi,ebp
    0x2d5a11b: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d5a120: mov    rdi,rbx
    0x2d5a123: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5a010";
}
// XP2 pending 0x2d5a130
bool GameCore::WorldBuilder::City::Manager::RemoveBuilding(const GameCore::Player::CityID & kCity, GameCore::BuildingTypes eBuilding) {
    /* XP2 assembly
    0x2d5a130: push   rbp
    0x2d5a131: push   r15
    0x2d5a133: push   r14
    0x2d5a135: push   rbx
    0x2d5a136: push   rax
    0x2d5a137: mov    ebp,edx
    0x2d5a139: mov    rbx,rsi
    0x2d5a13c: mov    rdi,rbx
    0x2d5a13f: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d5a144: test   rax,rax
    0x2d5a147: je     2d5a1e4
    0x2d5a14d: mov    edi,ebp
    0x2d5a14f: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x2d5a154: cmp    eax,0xffffffff
    0x2d5a157: je     2d5a1e4
    0x2d5a15d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5a162: mov    r15d,eax
    0x2d5a165: lea    rdx,[rip+0x22f079]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a16c: mov    edi,0x20
    0x2d5a171: mov    ecx,0x3a9
    0x2d5a176: mov    r8d,0x33
    0x2d5a17c: xor    r9d,r9d
    0x2d5a17f: mov    esi,r15d
    0x2d5a182: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5a187: mov    r14,rax
    0x2d5a18a: mov    rdi,r14
    0x2d5a18d: call   1f28840 <GameCore::WorldBuilder::City::CommandRemoveBuilding::CommandRemoveBuilding()@plt>
    0x2d5a192: mov    r15,rsp
    0x2d5a195: mov    rdi,r15
    0x2d5a198: mov    rsi,rbx
    0x2d5a19b: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2d5a1a0: mov    rdi,r14
    0x2d5a1a3: mov    rsi,r15
    0x2d5a1a6: mov    edx,ebp
    0x2d5a1a8: call   1edc770 <GameCore::WorldBuilder::City::CommandRemoveBuilding::Initialize(GameCore::Player::CityID, GameCore::BuildingTypes)@plt>
    0x2d5a1ad: test   al,al
    0x2d5a1af: je     2d5a1d6
    0x2d5a1b1: mov    esi,0x1
    0x2d5a1b6: mov    rdi,r14
    0x2d5a1b9: call   1e8e210 <GameCore::WorldBuilder::City::CommandRemoveBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    0x2d5a1be: test   al,al
    0x2d5a1c0: je     2d5a1d6
    0x2d5a1c2: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d5a1c7: mov    rdi,rax
    0x2d5a1ca: mov    rsi,r14
    0x2d5a1cd: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d5a1d2: mov    al,0x1
    0x2d5a1d4: jmp    2d5a1e6
    0x2d5a1d6: test   r14,r14
    0x2d5a1d9: je     2d5a1e4
    0x2d5a1db: mov    rax,QWORD PTR [r14]
    0x2d5a1de: mov    rdi,r14
    0x2d5a1e1: call   QWORD PTR [rax+0x8]
    0x2d5a1e4: xor    eax,eax
    0x2d5a1e6: add    rsp,0x8
    0x2d5a1ea: pop    rbx
    0x2d5a1eb: pop    r14
    0x2d5a1ed: pop    r15
    0x2d5a1ef: pop    rbp
    0x2d5a1f0: ret
    0x2d5a1f1: mov    rbx,rax
    0x2d5a1f4: lea    rdx,[rip+0x22efea]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a1fb: mov    ecx,0x3a9
    0x2d5a200: mov    r8d,0x33
    0x2d5a206: xor    r9d,r9d
    0x2d5a209: mov    rdi,r14
    0x2d5a20c: mov    esi,r15d
    0x2d5a20f: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d5a214: mov    rdi,rbx
    0x2d5a217: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5a130";
}
// XP2 pending 0x2d5a220
bool GameCore::WorldBuilder::City::Manager::RemoveAllBuildings(const GameCore::Player::CityID & kOwningCity) {
    /* XP2 assembly
    0x2d5a220: xor    eax,eax
    0x2d5a222: ret
    */
    throw "TODO: reconstruct 0x2d5a220";
}
// XP2 pending 0x2d5a230
bool GameCore::WorldBuilder::City::Manager::CreateDistrict(const GameCore::Player::CityID & kCity, GameCore::DistrictTypes eDistrict, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation, GameCore::Requirements::Results * pkResult) {
    /* XP2 assembly
    0x2d5a230: push   rbp
    0x2d5a231: push   r15
    0x2d5a233: push   r14
    0x2d5a235: push   r13
    0x2d5a237: push   r12
    0x2d5a239: push   rbx
    0x2d5a23a: sub    rsp,0x18
    0x2d5a23e: mov    r14,r9
    0x2d5a241: mov    rbp,r8
    0x2d5a244: mov    r12d,ecx
    0x2d5a247: mov    r15d,edx
    0x2d5a24a: mov    rbx,rsi
    0x2d5a24d: mov    rdi,rbx
    0x2d5a250: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d5a255: test   rax,rax
    0x2d5a258: je     2d5a30d
    0x2d5a25e: mov    edi,r15d
    0x2d5a261: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2d5a266: cmp    eax,0xffffffff
    0x2d5a269: je     2d5a30d
    0x2d5a26f: mov    QWORD PTR [rsp+0x8],rbp
    0x2d5a274: mov    QWORD PTR [rsp],r14
    0x2d5a278: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5a27d: mov    ebp,eax
    0x2d5a27f: lea    rdx,[rip+0x22ef5f]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a286: mov    edi,0x20
    0x2d5a28b: mov    ecx,0x3c8
    0x2d5a290: mov    r8d,0x33
    0x2d5a296: xor    r9d,r9d
    0x2d5a299: mov    esi,ebp
    0x2d5a29b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5a2a0: mov    r13,rax
    0x2d5a2a3: mov    rdi,r13
    0x2d5a2a6: call   1e66490 <GameCore::WorldBuilder::City::CommandCreateDistrict::CommandCreateDistrict()@plt>
    0x2d5a2ab: lea    r14,[rsp+0x10]
    0x2d5a2b0: mov    rdi,r14
    0x2d5a2b3: mov    rsi,rbx
    0x2d5a2b6: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2d5a2bb: mov    rdi,r13
    0x2d5a2be: mov    rsi,r14
    0x2d5a2c1: mov    edx,r15d
    0x2d5a2c4: mov    ecx,r12d
    0x2d5a2c7: mov    r8,QWORD PTR [rsp+0x8]
    0x2d5a2cc: call   1efe150 <GameCore::WorldBuilder::City::CommandCreateDistrict::Initialize(GameCore::Player::CityID, GameCore::DistrictTypes, unsigned int, GameCore::PlotCoord const&)@plt>
    0x2d5a2d1: test   al,al
    0x2d5a2d3: je     2d5a2fe
    0x2d5a2d5: mov    esi,0x1
    0x2d5a2da: mov    rdi,r13
    0x2d5a2dd: mov    rdx,QWORD PTR [rsp]
    0x2d5a2e1: call   1e0bf00 <GameCore::WorldBuilder::City::CommandCreateDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes, GameCore::Requirements::Results&)@plt>
    0x2d5a2e6: test   al,al
    0x2d5a2e8: je     2d5a2fe
    0x2d5a2ea: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d5a2ef: mov    rdi,rax
    0x2d5a2f2: mov    rsi,r13
    0x2d5a2f5: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d5a2fa: mov    al,0x1
    0x2d5a2fc: jmp    2d5a30f
    0x2d5a2fe: test   r13,r13
    0x2d5a301: je     2d5a30d
    0x2d5a303: mov    rax,QWORD PTR [r13+0x0]
    0x2d5a307: mov    rdi,r13
    0x2d5a30a: call   QWORD PTR [rax+0x8]
    0x2d5a30d: xor    eax,eax
    0x2d5a30f: add    rsp,0x18
    0x2d5a313: pop    rbx
    0x2d5a314: pop    r12
    0x2d5a316: pop    r13
    0x2d5a318: pop    r14
    0x2d5a31a: pop    r15
    0x2d5a31c: pop    rbp
    0x2d5a31d: ret
    0x2d5a31e: mov    rbx,rax
    0x2d5a321: lea    rdx,[rip+0x22eebd]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a328: mov    ecx,0x3c8
    0x2d5a32d: mov    r8d,0x33
    0x2d5a333: xor    r9d,r9d
    0x2d5a336: mov    rdi,r13
    0x2d5a339: mov    esi,ebp
    0x2d5a33b: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d5a340: mov    rdi,rbx
    0x2d5a343: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5a230";
}
// XP2 pending 0x2d5a350
bool GameCore::WorldBuilder::City::Manager::RemoveDistrict(const GameCore::Player::CityID & kCity, GameCore::DistrictTypes eDistrict) {
    /* XP2 assembly
    0x2d5a350: push   rbp
    0x2d5a351: push   r15
    0x2d5a353: push   r14
    0x2d5a355: push   rbx
    0x2d5a356: push   rax
    0x2d5a357: mov    ebp,edx
    0x2d5a359: mov    rbx,rsi
    0x2d5a35c: mov    rdi,rbx
    0x2d5a35f: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d5a364: test   rax,rax
    0x2d5a367: je     2d5a404
    0x2d5a36d: mov    edi,ebp
    0x2d5a36f: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2d5a374: cmp    eax,0xffffffff
    0x2d5a377: je     2d5a404
    0x2d5a37d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5a382: mov    r15d,eax
    0x2d5a385: lea    rdx,[rip+0x22ee59]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a38c: mov    edi,0x20
    0x2d5a391: mov    ecx,0x3e1
    0x2d5a396: mov    r8d,0x33
    0x2d5a39c: xor    r9d,r9d
    0x2d5a39f: mov    esi,r15d
    0x2d5a3a2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5a3a7: mov    r14,rax
    0x2d5a3aa: mov    rdi,r14
    0x2d5a3ad: call   1ea8b30 <GameCore::WorldBuilder::City::CommandRemoveDistrict::CommandRemoveDistrict()@plt>
    0x2d5a3b2: mov    r15,rsp
    0x2d5a3b5: mov    rdi,r15
    0x2d5a3b8: mov    rsi,rbx
    0x2d5a3bb: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2d5a3c0: mov    rdi,r14
    0x2d5a3c3: mov    rsi,r15
    0x2d5a3c6: mov    edx,ebp
    0x2d5a3c8: call   1f91e70 <GameCore::WorldBuilder::City::CommandRemoveDistrict::Initialize(GameCore::Player::CityID, GameCore::DistrictTypes)@plt>
    0x2d5a3cd: test   al,al
    0x2d5a3cf: je     2d5a3f6
    0x2d5a3d1: mov    esi,0x1
    0x2d5a3d6: mov    rdi,r14
    0x2d5a3d9: call   1e354e0 <GameCore::WorldBuilder::City::CommandRemoveDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    0x2d5a3de: test   al,al
    0x2d5a3e0: je     2d5a3f6
    0x2d5a3e2: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d5a3e7: mov    rdi,rax
    0x2d5a3ea: mov    rsi,r14
    0x2d5a3ed: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d5a3f2: mov    al,0x1
    0x2d5a3f4: jmp    2d5a406
    0x2d5a3f6: test   r14,r14
    0x2d5a3f9: je     2d5a404
    0x2d5a3fb: mov    rax,QWORD PTR [r14]
    0x2d5a3fe: mov    rdi,r14
    0x2d5a401: call   QWORD PTR [rax+0x8]
    0x2d5a404: xor    eax,eax
    0x2d5a406: add    rsp,0x8
    0x2d5a40a: pop    rbx
    0x2d5a40b: pop    r14
    0x2d5a40d: pop    r15
    0x2d5a40f: pop    rbp
    0x2d5a410: ret
    0x2d5a411: mov    rbx,rax
    0x2d5a414: lea    rdx,[rip+0x22edca]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a41b: mov    ecx,0x3e1
    0x2d5a420: mov    r8d,0x33
    0x2d5a426: xor    r9d,r9d
    0x2d5a429: mov    rdi,r14
    0x2d5a42c: mov    esi,r15d
    0x2d5a42f: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d5a434: mov    rdi,rbx
    0x2d5a437: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5a350";
}
// XP2 pending 0x2d5a440
bool GameCore::WorldBuilder::City::Manager::RemoveAllDistricts(const GameCore::Player::CityID & kOwningCity) {
    /* XP2 assembly
    0x2d5a440: xor    eax,eax
    0x2d5a442: ret
    */
    throw "TODO: reconstruct 0x2d5a440";
}
// XP2 pending 0x2d59d60
void GameCore::WorldBuilder::City::Manager::SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, const char * pszName, Data::TypedVariant && kValue) {
    /* XP2 assembly
    0x2d59d60: push   rbp
    0x2d59d61: push   r15
    0x2d59d63: push   r14
    0x2d59d65: push   r13
    0x2d59d67: push   r12
    0x2d59d69: push   rbx
    0x2d59d6a: sub    rsp,0x28
    0x2d59d6e: mov    r13,r8
    0x2d59d71: mov    rbp,rcx
    0x2d59d74: mov    r14d,edx
    0x2d59d77: mov    r15,rsi
    0x2d59d7a: mov    r12,rdi
    0x2d59d7d: mov    rbx,rsp
    0x2d59d80: mov    rdi,rbx
    0x2d59d83: call   1e3b790 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d59d88: mov    rdi,rbx
    0x2d59d8b: mov    rsi,rbp
    0x2d59d8e: call   1f5bd50 <GameCore::WorldBuilder::ValueEntry::SetName(char const*)@plt>
    0x2d59d93: mov    rdi,rsp
    0x2d59d96: mov    rsi,r13
    0x2d59d99: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d59d9e: mov    rcx,rsp
    0x2d59da1: mov    rdi,r12
    0x2d59da4: mov    rsi,r15
    0x2d59da7: mov    edx,r14d
    0x2d59daa: call   1e30600 <GameCore::WorldBuilder::City::Manager::SetDistrictValue(GameCore::Player::DistrictID const&, unsigned int, GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d59daf: mov    rdi,rsp
    0x2d59db2: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d59db7: add    rsp,0x28
    0x2d59dbb: pop    rbx
    0x2d59dbc: pop    r12
    0x2d59dbe: pop    r13
    0x2d59dc0: pop    r14
    0x2d59dc2: pop    r15
    0x2d59dc4: pop    rbp
    0x2d59dc5: ret
    0x2d59dc6: mov    rbx,rax
    0x2d59dc9: mov    rdi,rsp
    0x2d59dcc: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d59dd1: mov    rdi,rbx
    0x2d59dd4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d59d60";
}
// XP2 pending 0x2d59de0
void GameCore::WorldBuilder::City::Manager::SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue) {
    /* XP2 assembly
    0x2d59de0: push   rbp
    0x2d59de1: push   r15
    0x2d59de3: push   r14
    0x2d59de5: push   rbx
    0x2d59de6: push   rax
    0x2d59de7: mov    r14,rcx
    0x2d59dea: mov    r15d,edx
    0x2d59ded: mov    rbx,rsi
    0x2d59df0: mov    rbp,rdi
    0x2d59df3: mov    rdi,rbx
    0x2d59df6: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x2d59dfb: test   rax,rax
    0x2d59dfe: je     2d59e35
    0x2d59e00: mov    esi,0x3
    0x2d59e05: mov    rdi,rbp
    0x2d59e08: mov    edx,r15d
    0x2d59e0b: call   1f6b7d0 <GameCore::WorldBuilder::City::Manager::FindValueHandler(GameCore::Player::ComponentID::Type, unsigned int)@plt>
    0x2d59e10: test   rax,rax
    0x2d59e13: je     2d59e35
    0x2d59e15: mov    rcx,QWORD PTR [rax]
    0x2d59e18: mov    r8,QWORD PTR [rcx+0x38]
    0x2d59e1c: mov    rdi,rax
    0x2d59e1f: mov    rsi,rbx
    0x2d59e22: mov    edx,r15d
    0x2d59e25: mov    rcx,r14
    0x2d59e28: add    rsp,0x8
    0x2d59e2c: pop    rbx
    0x2d59e2d: pop    r14
    0x2d59e2f: pop    r15
    0x2d59e31: pop    rbp
    0x2d59e32: jmp    r8
    0x2d59e35: add    rsp,0x8
    0x2d59e39: pop    rbx
    0x2d59e3a: pop    r14
    0x2d59e3c: pop    r15
    0x2d59e3e: pop    rbp
    0x2d59e3f: ret
    */
    throw "TODO: reconstruct 0x2d59de0";
}
// XP2 pending 0x2d59e40
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::City::Manager::GetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType) {
    /* XP2 assembly
    0x2d59e40: push   r14
    0x2d59e42: push   rbx
    0x2d59e43: push   rax
    0x2d59e44: mov    ebx,edx
    0x2d59e46: mov    r14,rsi
    0x2d59e49: mov    esi,0x3
    0x2d59e4e: call   1f6b7d0 <GameCore::WorldBuilder::City::Manager::FindValueHandler(GameCore::Player::ComponentID::Type, unsigned int)@plt>
    0x2d59e53: test   rax,rax
    0x2d59e56: je     2d59e6b
    0x2d59e58: mov    r8,QWORD PTR [rax]
    0x2d59e5b: xor    ecx,ecx
    0x2d59e5d: mov    rdi,rax
    0x2d59e60: mov    rsi,r14
    0x2d59e63: mov    edx,ebx
    0x2d59e65: call   QWORD PTR [r8+0x40]
    0x2d59e69: jmp    2d59e72
    0x2d59e6b: lea    rax,[rip+0xeadb9e]        # 3c07a10 <GameCore::WorldBuilder::City::ms_kEmptyValueEntry>
    0x2d59e72: add    rsp,0x8
    0x2d59e76: pop    rbx
    0x2d59e77: pop    r14
    0x2d59e79: ret
    */
    throw "TODO: reconstruct 0x2d59e40";
}
// XP2 pending 0x2d59e80
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::City::Manager::GetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, const char * pszName) {
    /* XP2 assembly
    0x2d59e80: push   rbp
    0x2d59e81: push   r15
    0x2d59e83: push   r14
    0x2d59e85: push   rbx
    0x2d59e86: push   rax
    0x2d59e87: mov    r14,rcx
    0x2d59e8a: mov    ebp,edx
    0x2d59e8c: mov    r15,rsi
    0x2d59e8f: mov    esi,0x3
    0x2d59e94: call   1f6b7d0 <GameCore::WorldBuilder::City::Manager::FindValueHandler(GameCore::Player::ComponentID::Type, unsigned int)@plt>
    0x2d59e99: test   rax,rax
    0x2d59e9c: je     2d59eb1
    0x2d59e9e: mov    rbx,QWORD PTR [rax]
    0x2d59ea1: mov    rdi,rax
    0x2d59ea4: mov    rsi,r15
    0x2d59ea7: mov    edx,ebp
    0x2d59ea9: mov    rcx,r14
    0x2d59eac: call   QWORD PTR [rbx+0x40]
    0x2d59eaf: jmp    2d59eb8
    0x2d59eb1: lea    rax,[rip+0xeadb58]        # 3c07a10 <GameCore::WorldBuilder::City::ms_kEmptyValueEntry>
    0x2d59eb8: add    rsp,0x8
    0x2d59ebc: pop    rbx
    0x2d59ebd: pop    r14
    0x2d59ebf: pop    r15
    0x2d59ec1: pop    rbp
    0x2d59ec2: ret
    */
    throw "TODO: reconstruct 0x2d59e80";
}
// XP2 pending 0x2d5cbe0
const GameCore::WorldBuilder::ChangedObjects & GameCore::WorldBuilder::City::Manager::GetChangedObjects() const {
    /* XP2 assembly
    0x2d5cbe0: lea    rax,[rdi+0x90]
    0x2d5cbe7: ret
    */
    throw "TODO: reconstruct 0x2d5cbe0";
}
// XP2 pending 0x2d5a470
GameCore::WorldBuilder::City::Manager & GameCore::WorldBuilder::City::Manager::GetInstance() {
    /* XP2 assembly
    0x2d5a470: push   rax
    0x2d5a471: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d5a476: mov    rdi,rax
    0x2d5a479: call   1f94490 <GameCore::WorldBuilder::Manager::GetCityManager()@plt>
    0x2d5a47e: pop    rcx
    0x2d5a47f: ret
    */
    throw "TODO: reconstruct 0x2d5a470";
}
// XP2 pending 0x2d59c80
GameCore::WorldBuilder::ValueChangeHandler * GameCore::WorldBuilder::City::Manager::FindValueHandler(GameCore::Player::ComponentID::Type eComponentType, uint uiType) {
    /* XP2 assembly
    0x2d59c80: push   r14
    0x2d59c82: push   rbx
    0x2d59c83: push   rax
    0x2d59c84: mov    DWORD PTR [rsp+0x4],edx
    0x2d59c88: call   1e5bbc0 <GameCore::WorldBuilder::City::Manager::GetValueHandlerMap(GameCore::Player::ComponentID::Type)@plt>
    0x2d59c8d: mov    rbx,rax
    0x2d59c90: test   rbx,rbx
    0x2d59c93: je     2d59cb8
    0x2d59c95: lea    rsi,[rsp+0x4]
    0x2d59c9a: mov    rdi,rbx
    0x2d59c9d: call   1fa72c0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::find(unsigned int const&)@plt>
    0x2d59ca2: mov    r14,rax
    0x2d59ca5: mov    rdi,rbx
    0x2d59ca8: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d59cad: cmp    r14,rax
    0x2d59cb0: je     2d59cb8
    0x2d59cb2: mov    rax,QWORD PTR [r14+0x18]
    0x2d59cb6: jmp    2d59cba
    0x2d59cb8: xor    eax,eax
    0x2d59cba: add    rsp,0x8
    0x2d59cbe: pop    rbx
    0x2d59cbf: pop    r14
    0x2d59cc1: ret
    */
    throw "TODO: reconstruct 0x2d59c80";
}
// XP2 pending 0x2d597f0
void GameCore::WorldBuilder::City::Manager::RegisterValueHandler(GameCore::Player::ComponentID::Type eComponentType, uint uiType, GameCore::WorldBuilder::ValueChangeHandler * pkHandler) {
    /* XP2 assembly
    0x2d597f0: push   r15
    0x2d597f2: push   r14
    0x2d597f4: push   rbx
    0x2d597f5: sub    rsp,0x10
    0x2d597f9: mov    r14,rcx
    0x2d597fc: mov    DWORD PTR [rsp+0xc],edx
    0x2d59800: call   1e5bbc0 <GameCore::WorldBuilder::City::Manager::GetValueHandlerMap(GameCore::Player::ComponentID::Type)@plt>
    0x2d59805: mov    rbx,rax
    0x2d59808: test   rbx,rbx
    0x2d5980b: je     2d59866
    0x2d5980d: lea    rsi,[rsp+0xc]
    0x2d59812: mov    rdi,rbx
    0x2d59815: call   1fa72c0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::find(unsigned int const&)@plt>
    0x2d5981a: mov    r15,rax
    0x2d5981d: mov    rdi,rbx
    0x2d59820: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d59825: cmp    r15,rax
    0x2d59828: je     2d59844
    0x2d5982a: mov    rdi,QWORD PTR [r15+0x18]
    0x2d5982e: test   rdi,rdi
    0x2d59831: je     2d59839
    0x2d59833: mov    rax,QWORD PTR [rdi]
    0x2d59836: call   QWORD PTR [rax+0x28]
    0x2d59839: test   r14,r14
    0x2d5983c: je     2d5985b
    0x2d5983e: mov    QWORD PTR [r15+0x18],r14
    0x2d59842: jmp    2d59849
    0x2d59844: test   r14,r14
    0x2d59847: je     2d59866
    0x2d59849: lea    rsi,[rsp+0xc]
    0x2d5984e: mov    rdi,rbx
    0x2d59851: call   1f89740 <std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> > >::operator[](unsigned int const&)@plt>
    0x2d59856: mov    QWORD PTR [rax],r14
    0x2d59859: jmp    2d59866
    0x2d5985b: mov    rdi,rbx
    0x2d5985e: mov    rsi,r15
    0x2d59861: call   1e99130 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::erase(std::__1::__list_const_iterator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*>, void*>)@plt>
    0x2d59866: add    rsp,0x10
    0x2d5986a: pop    rbx
    0x2d5986b: pop    r14
    0x2d5986d: pop    r15
    0x2d5986f: ret
    */
    throw "TODO: reconstruct 0x2d597f0";
}
// XP2 pending 0x2d59750
void GameCore::WorldBuilder::City::Manager::ClearValueHandlers() {
    /* XP2 assembly
    0x2d59750: push   r15
    0x2d59752: push   r14
    0x2d59754: push   rbx
    0x2d59755: mov    r14,rdi
    0x2d59758: call   1f785f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::begin()@plt>
    0x2d5975d: mov    rbx,rax
    0x2d59760: jmp    2d59774
    0x2d59762: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d59770: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d59774: mov    rdi,r14
    0x2d59777: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d5977c: cmp    rax,rbx
    0x2d5977f: je     2d59792
    0x2d59781: mov    rdi,QWORD PTR [rbx+0x18]
    0x2d59785: test   rdi,rdi
    0x2d59788: je     2d59770
    0x2d5978a: mov    rax,QWORD PTR [rdi]
    0x2d5978d: call   QWORD PTR [rax+0x28]
    0x2d59790: jmp    2d59770
    0x2d59792: lea    r15,[r14+0x48]
    0x2d59796: mov    rdi,r15
    0x2d59799: call   1f785f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::begin()@plt>
    0x2d5979e: mov    rbx,rax
    0x2d597a1: jmp    2d597b4
    0x2d597a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d597b0: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d597b4: mov    rdi,r15
    0x2d597b7: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d597bc: cmp    rax,rbx
    0x2d597bf: je     2d597d2
    0x2d597c1: mov    rdi,QWORD PTR [rbx+0x18]
    0x2d597c5: test   rdi,rdi
    0x2d597c8: je     2d597b0
    0x2d597ca: mov    rax,QWORD PTR [rdi]
    0x2d597cd: call   QWORD PTR [rax+0x28]
    0x2d597d0: jmp    2d597b0
    0x2d597d2: mov    rdi,r14
    0x2d597d5: call   1ed1710 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::clear()@plt>
    0x2d597da: mov    rdi,r15
    0x2d597dd: pop    rbx
    0x2d597de: pop    r14
    0x2d597e0: pop    r15
    0x2d597e2: jmp    1ed1710 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x2d59750";
}
// XP2 pending 0x2d5a450
GameCore::WorldBuilder::City::Manager::ValueHandlerMap * GameCore::WorldBuilder::City::Manager::GetValueHandlerMap(GameCore::Player::ComponentID::Type eComponentType) {
    /* XP2 assembly
    0x2d5a450: cmp    esi,0x3
    0x2d5a453: je     2d5a45e
    0x2d5a455: cmp    esi,0x2
    0x2d5a458: jne    2d5a466
    0x2d5a45a: mov    rax,rdi
    0x2d5a45d: ret
    0x2d5a45e: add    rdi,0x48
    0x2d5a462: mov    rax,rdi
    0x2d5a465: ret
    0x2d5a466: xor    edi,edi
    0x2d5a468: mov    rax,rdi
    0x2d5a46b: ret
    */
    throw "TODO: reconstruct 0x2d5a450";
}
#endif // XP2 scaffold
