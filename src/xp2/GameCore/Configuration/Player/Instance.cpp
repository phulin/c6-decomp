#include "xp2/GameCore/Configuration/Player/Instance.hpp"

namespace xp2::GameCore::Configuration::Player {

// XP2 pending 0x28eae80
void Instance::UnInitialize() {
    /* XP2 assembly
    0x28eae80: push   r14
    0x28eae82: push   rbx
    0x28eae83: push   rax
    0x28eae84: mov    rbx,rdi
    0x28eae87: mov    esi,0x2
    0x28eae8c: call   1fb29c0 <GameCore::Configuration::Player::Instance::SetSlotStatus(GameCore::SlotStatus)@plt>
    0x28eae91: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eae95: mov    rax,QWORD PTR [rdi]
    0x28eae98: mov    r14,QWORD PTR [rip+0x12348a9]        # 3b1f748 <GameCore::Configuration::Player::Key_CivilizationTypeID-0xe5678>
    0x28eae9f: mov    esi,DWORD PTR [r14]
    0x28eaea2: call   QWORD PTR [rax+0x148]
    0x28eaea8: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaeac: mov    rax,QWORD PTR [rdi]
    0x28eaeaf: mov    rcx,QWORD PTR [rip+0x1223dda]        # 3b0ec90 <GameCore::Configuration::Player::Key_CivilizationTypeName-0xf6134>
    0x28eaeb6: mov    esi,DWORD PTR [rcx]
    0x28eaeb8: call   QWORD PTR [rax+0x148]
    0x28eaebe: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaec2: mov    rax,QWORD PTR [rdi]
    0x28eaec5: mov    esi,DWORD PTR [r14]
    0x28eaec8: call   QWORD PTR [rax+0x148]
    0x28eaece: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaed2: mov    rax,QWORD PTR [rdi]
    0x28eaed5: mov    rcx,QWORD PTR [rip+0x122bcac]        # 3b16b88 <GameCore::Configuration::Player::Key_CivilizationDescription-0xee240>
    0x28eaedc: mov    esi,DWORD PTR [rcx]
    0x28eaede: call   QWORD PTR [rax+0x148]
    0x28eaee4: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaee8: mov    rax,QWORD PTR [rdi]
    0x28eaeeb: mov    rcx,QWORD PTR [rip+0x1228fbe]        # 3b13eb0 <GameCore::Configuration::Player::Key_CivilizationShortDescription-0xf0f1c>
    0x28eaef2: mov    esi,DWORD PTR [rcx]
    0x28eaef4: call   QWORD PTR [rax+0x148]
    0x28eaefa: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaefe: mov    rax,QWORD PTR [rdi]
    0x28eaf01: mov    rcx,QWORD PTR [rip+0x121bf50]        # 3b06e58 <GameCore::Configuration::Player::Key_LeaderTypeID-0xfdf78>
    0x28eaf08: mov    esi,DWORD PTR [rcx]
    0x28eaf0a: call   QWORD PTR [rax+0x148]
    0x28eaf10: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaf14: mov    rax,QWORD PTR [rdi]
    0x28eaf17: mov    rcx,QWORD PTR [rip+0x121b502]        # 3b06420 <GameCore::Configuration::Player::Key_LeaderTypeName-0xfe9b4>
    0x28eaf1e: mov    esi,DWORD PTR [rcx]
    0x28eaf20: call   QWORD PTR [rax+0x148]
    0x28eaf26: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaf2a: mov    rax,QWORD PTR [rdi]
    0x28eaf2d: mov    rcx,QWORD PTR [rip+0x1235a94]        # 3b209c8 <GameCore::Configuration::Player::Key_LeaderDescription-0xe4410>
    0x28eaf34: mov    esi,DWORD PTR [rcx]
    0x28eaf36: call   QWORD PTR [rax+0x148]
    0x28eaf3c: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaf40: mov    rax,QWORD PTR [rdi]
    0x28eaf43: mov    rcx,QWORD PTR [rip+0x1220fee]        # 3b0bf38 <GameCore::Configuration::Player::Key_LeaderShortDescription-0xf8ea4>
    0x28eaf4a: mov    esi,DWORD PTR [rcx]
    0x28eaf4c: call   QWORD PTR [rax+0x148]
    0x28eaf52: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaf56: mov    rax,QWORD PTR [rdi]
    0x28eaf59: mov    rcx,QWORD PTR [rip+0x121f428]        # 3b0a388 <GameCore::Configuration::Player::Key_LeaderName-0xfaa58>
    0x28eaf60: mov    esi,DWORD PTR [rcx]
    0x28eaf62: call   QWORD PTR [rax+0x148]
    0x28eaf68: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaf6c: mov    rax,QWORD PTR [rdi]
    0x28eaf6f: mov    rcx,QWORD PTR [rip+0x121f5ba]        # 3b0a530 <GameCore::Configuration::Player::Key_LeaderRandomPoolID-0xfa8b4>
    0x28eaf76: mov    esi,DWORD PTR [rcx]
    0x28eaf78: call   QWORD PTR [rax+0x148]
    0x28eaf7e: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaf82: mov    rax,QWORD PTR [rdi]
    0x28eaf85: mov    rcx,QWORD PTR [rip+0x122a424]        # 3b153b0 <GameCore::Configuration::Player::Key_Team-0xefa38>
    0x28eaf8c: mov    esi,DWORD PTR [rcx]
    0x28eaf8e: call   QWORD PTR [rax+0x148]
    0x28eaf94: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaf98: mov    rax,QWORD PTR [rdi]
    0x28eaf9b: mov    rax,QWORD PTR [rax+0x148]
    0x28eafa2: mov    rcx,QWORD PTR [rip+0x1236067]        # 3b21010 <GameCore::Configuration::Player::Key_NickName-0xe3ddc>
    0x28eafa9: mov    esi,DWORD PTR [rcx]
    0x28eafab: add    rsp,0x8
    0x28eafaf: pop    rbx
    0x28eafb0: pop    r14
    0x28eafb2: jmp    rax
    */
    xp2::unimplemented(0x28eae80);
}

// XP2 pending 0x28eb2f0
const char * Instance::GetCivilizationLevelTypeName() const {
    /* XP2 assembly
    0x28eb2f0: push   rax
    0x28eb2f1: mov    rdi,QWORD PTR [rdi+0x10]
    0x28eb2f5: mov    rax,QWORD PTR [rdi]
    0x28eb2f8: mov    rcx,QWORD PTR [rip+0x122d8a1]        # 3b18ba0 <GameCore::Configuration::Player::Key_CivilizationLevelTypeName-0xec258>
    0x28eb2ff: mov    esi,DWORD PTR [rcx]
    0x28eb301: call   QWORD PTR [rax+0x70]
    0x28eb304: mov    rdi,rax
    0x28eb307: pop    rax
    0x28eb308: jmp    1f73750 <Data::TypedVariant::operator char const*() const@plt>
    */
    xp2::unimplemented(0x28eb2f0);
}

// XP2 pending 0x28ebf40
const char * Instance::GetAgendaTypeName() const {
    /* XP2 assembly
    0x28ebf40: push   rax
    0x28ebf41: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ebf45: mov    rax,QWORD PTR [rdi]
    0x28ebf48: mov    rcx,QWORD PTR [rip+0x121bca1]        # 3b07bf0 <GameCore::Configuration::Player::Key_AgendaTypeName-0xfd214>
    0x28ebf4f: mov    esi,DWORD PTR [rcx]
    0x28ebf51: call   QWORD PTR [rax+0x70]
    0x28ebf54: mov    rdi,rax
    0x28ebf57: pop    rax
    0x28ebf58: jmp    1f73750 <Data::TypedVariant::operator char const*() const@plt>
    */
    xp2::unimplemented(0x28ebf40);
}

// XP2 pending 0x28ebf60
void Instance::SetStartingEraTypeName(const char * pszTypeName) {
    /* XP2 assembly
    0x28ebf60: push   r14
    0x28ebf62: push   rbx
    0x28ebf63: push   rax
    0x28ebf64: mov    rbx,rsi
    0x28ebf67: mov    r14,rdi
    0x28ebf6a: test   rbx,rbx
    0x28ebf6d: je     28ebfa3
    0x28ebf6f: cmp    BYTE PTR [rbx],0x0
    0x28ebf72: je     28ebfa3
    0x28ebf74: lea    rdi,[rip+0x639dff]        # 2f25d7a <GameCore::Configuration::Game::CurrentVersion+0x49e>
    0x28ebf7b: mov    rsi,rbx
    0x28ebf7e: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x28ebf83: mov    rdi,QWORD PTR [r14+0x10]
    0x28ebf87: test   eax,eax
    0x28ebf89: je     28ebfca
    0x28ebf8b: mov    rax,QWORD PTR [rdi]
    0x28ebf8e: mov    rax,QWORD PTR [rax+0xb8]
    0x28ebf95: mov    rcx,QWORD PTR [rip+0x121f2ac]        # 3b0b248 <GameCore::Configuration::Player::Key_StartingEraTypeName-0xf9bc0>
    0x28ebf9c: mov    esi,DWORD PTR [rcx]
    0x28ebf9e: mov    rdx,rbx
    0x28ebfa1: jmp    28ebfc1
    0x28ebfa3: mov    rdi,QWORD PTR [r14+0x10]
    0x28ebfa7: mov    rax,QWORD PTR [rdi]
    0x28ebfaa: mov    rax,QWORD PTR [rax+0xb8]
    0x28ebfb1: mov    rcx,QWORD PTR [rip+0x121f290]        # 3b0b248 <GameCore::Configuration::Player::Key_StartingEraTypeName-0xf9bc0>
    0x28ebfb8: mov    esi,DWORD PTR [rcx]
    0x28ebfba: lea    rdx,[rip+0x510d91]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x28ebfc1: add    rsp,0x8
    0x28ebfc5: pop    rbx
    0x28ebfc6: pop    r14
    0x28ebfc8: jmp    rax
    0x28ebfca: mov    rax,QWORD PTR [rdi]
    0x28ebfcd: mov    rax,QWORD PTR [rax+0x148]
    0x28ebfd4: mov    rcx,QWORD PTR [rip+0x121f26d]        # 3b0b248 <GameCore::Configuration::Player::Key_StartingEraTypeName-0xf9bc0>
    0x28ebfdb: mov    esi,DWORD PTR [rcx]
    0x28ebfdd: add    rsp,0x8
    0x28ebfe1: pop    rbx
    0x28ebfe2: pop    r14
    0x28ebfe4: jmp    rax
    */
    xp2::unimplemented(0x28ebf60);
}

// XP2 pending 0x28ec020
GameCore::PlayerColorTypes Instance::GetColor() const {
    /* XP2 assembly
    0x28ec020: push   rax
    0x28ec021: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ec025: mov    rax,QWORD PTR [rdi]
    0x28ec028: mov    rcx,QWORD PTR [rip+0x121fe31]        # 3b0be60 <GameCore::Configuration::Player::Key_PlayerColorType-0xf8fac>
    0x28ec02f: mov    esi,DWORD PTR [rcx]
    0x28ec031: call   QWORD PTR [rax+0x68]
    0x28ec034: test   rax,rax
    0x28ec037: je     28ec042
    0x28ec039: mov    rdi,rax
    0x28ec03c: pop    rax
    0x28ec03d: jmp    1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28ec042: xor    eax,eax
    0x28ec044: pop    rcx
    0x28ec045: ret
    */
    xp2::unimplemented(0x28ec020);
}

// XP2 pending 0x28ec0b0
const char * Instance::GetStartingEraTypeName(bool bReturnUnresolvedTypes) const {
    /* XP2 assembly
    0x28ec0b0: push   rax
    0x28ec0b1: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ec0b5: mov    rax,QWORD PTR [rdi]
    0x28ec0b8: mov    rcx,QWORD PTR [rip+0x121f189]        # 3b0b248 <GameCore::Configuration::Player::Key_StartingEraTypeName-0xf9bc0>
    0x28ec0bf: test   esi,esi
    0x28ec0c1: je     28ec0ed
    0x28ec0c3: mov    esi,DWORD PTR [rcx]
    0x28ec0c5: call   QWORD PTR [rax+0x68]
    0x28ec0c8: test   rax,rax
    0x28ec0cb: je     28ec0fb
    0x28ec0cd: mov    rdi,rax
    0x28ec0d0: call   1f9cda0 <char const* Data::TypedVariant::GetAs<char>() const@plt>
    0x28ec0d5: test   rax,rax
    0x28ec0d8: je     28ec104
    0x28ec0da: cmp    BYTE PTR [rax],0x0
    0x28ec0dd: lea    rcx,[rip+0x652259]        # 2f3e33d <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x327d>
    0x28ec0e4: cmovne rcx,rax
    0x28ec0e8: mov    rax,rcx
    0x28ec0eb: pop    rcx
    0x28ec0ec: ret
    0x28ec0ed: mov    esi,DWORD PTR [rcx]
    0x28ec0ef: call   QWORD PTR [rax+0x70]
    0x28ec0f2: mov    rdi,rax
    0x28ec0f5: pop    rax
    0x28ec0f6: jmp    1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28ec0fb: lea    rax,[rip+0x639c78]        # 2f25d7a <GameCore::Configuration::Game::CurrentVersion+0x49e>
    0x28ec102: pop    rcx
    0x28ec103: ret
    0x28ec104: lea    rax,[rip+0x652232]        # 2f3e33d <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x327d>
    0x28ec10b: pop    rcx
    0x28ec10c: ret
    */
    xp2::unimplemented(0x28ec0b0);
}

// XP2 pending 0x28ec240
bool Instance::IsAI() const {
    /* XP2 assembly
    0x28ec240: push   rax
    0x28ec241: call   1fb9118 <GameCore::Configuration::Player::Instance::GetSlotStatus() const@plt>
    0x28ec246: cmp    eax,0x1
    0x28ec249: sete   al
    0x28ec24c: pop    rcx
    0x28ec24d: ret
    */
    xp2::unimplemented(0x28ec240);
}

// XP2 pending 0x28ec250
bool Instance::IsClosed() const {
    /* XP2 assembly
    0x28ec250: push   rax
    0x28ec251: call   1fb9118 <GameCore::Configuration::Player::Instance::GetSlotStatus() const@plt>
    0x28ec256: cmp    eax,0x2
    0x28ec259: sete   al
    0x28ec25c: pop    rcx
    0x28ec25d: ret
    */
    xp2::unimplemented(0x28ec250);
}

// XP2 pending 0x28ec260
bool Instance::IsLocked() const {
    /* XP2 assembly
    0x28ec260: push   rax
    0x28ec261: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ec265: mov    rax,QWORD PTR [rdi]
    0x28ec268: mov    rcx,QWORD PTR [rip+0x1222201]        # 3b0e470 <GameCore::Configuration::Player::Key_IsLocked-0xf69ac>
    0x28ec26f: mov    esi,DWORD PTR [rcx]
    0x28ec271: call   QWORD PTR [rax+0x70]
    0x28ec274: mov    rdi,rax
    0x28ec277: pop    rax
    0x28ec278: jmp    1ed1610 <Data::TypedVariant::operator bool() const@plt>
    */
    xp2::unimplemented(0x28ec260);
}

// XP2 pending 0x28ec280
void Instance::SetLocked(bool bState) {
    /* XP2 assembly
    0x28ec280: mov    eax,esi
    0x28ec282: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ec286: mov    rcx,QWORD PTR [rdi]
    0x28ec289: mov    rcx,QWORD PTR [rcx+0x88]
    0x28ec290: mov    rdx,QWORD PTR [rip+0x12221d9]        # 3b0e470 <GameCore::Configuration::Player::Key_IsLocked-0xf69ac>
    0x28ec297: mov    esi,DWORD PTR [rdx]
    0x28ec299: mov    edx,eax
    0x28ec29b: jmp    rcx
    */
    xp2::unimplemented(0x28ec280);
}

// XP2 pending 0x28ec310
bool Instance::IsAlive() const {
    /* XP2 assembly
    0x28ec310: push   rax
    0x28ec311: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ec315: mov    rax,QWORD PTR [rdi]
    0x28ec318: mov    rcx,QWORD PTR [rip+0x121aaf1]        # 3b06e10 <GameCore::Configuration::Player::Key_IsAlive-0xfe014>
    0x28ec31f: mov    esi,DWORD PTR [rcx]
    0x28ec321: call   QWORD PTR [rax+0x68]
    0x28ec324: test   rax,rax
    0x28ec327: je     28ec338
    0x28ec329: mov    rdi,rax
    0x28ec32c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28ec331: test   eax,eax
    0x28ec333: setne  al
    0x28ec336: pop    rcx
    0x28ec337: ret
    0x28ec338: mov    al,0x1
    0x28ec33a: pop    rcx
    0x28ec33b: ret
    */
    xp2::unimplemented(0x28ec310);
}

// XP2 pending 0x28ec340
bool Instance::IsBarbarian() const {
    /* XP2 assembly
    0x28ec340: push   rax
    0x28ec341: call   1fb9160 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const@plt>
    0x28ec346: cmp    eax,0xd959ec24
    0x28ec34b: sete   al
    0x28ec34e: pop    rcx
    0x28ec34f: ret
    */
    xp2::unimplemented(0x28ec340);
}

} // namespace xp2::GameCore::Configuration::Player
