#include "xp2/GameCore/WorldBuilder/City/BaseCommand.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::WorldBuilder::City {

// XP2 pending 0x2d58520
BaseCommand::BaseCommand() {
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
    xp2::unimplemented(0x2d58520);
}

// XP2 pending 0x2d58560
BaseCommand::BaseCommand(GameCore::City::Instance * pkCity) {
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
    xp2::unimplemented(0x2d58560);
}

// XP2 pending 0x2d585d0
BaseCommand::BaseCommand(GameCore::Player::CityID kCityID) {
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
    xp2::unimplemented(0x2d585d0);
}

// XP2 pending 0x2d58620
bool BaseCommand::IsValidID() const {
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
    xp2::unimplemented(0x2d58620);
}

// XP2 pending 0x2d58680
bool BaseCommand::IsValidPlayer() const {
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
    xp2::unimplemented(0x2d58680);
}

// XP2 pending 0x2d586b0
GameCore::Player::Instance * BaseCommand::GetPlayer() {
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
    xp2::unimplemented(0x2d586b0);
}

// XP2 pending 0x2d58700
GameCore::Player::Cities * BaseCommand::GetPlayerCities() {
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
    xp2::unimplemented(0x2d58700);
}

// XP2 pending 0x2d58720
GameCore::City::Instance * BaseCommand::GetCity() {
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
    xp2::unimplemented(0x2d58720);
}

// XP2 pending 0x2d5a970
BaseCommand::~BaseCommand() {
    /* XP2 assembly
    0x2d5a970: ud2
    */
    xp2::unimplemented(0x2d5a970);
}

} // namespace xp2::GameCore::WorldBuilder::City
