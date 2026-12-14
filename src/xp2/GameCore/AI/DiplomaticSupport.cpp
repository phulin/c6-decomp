#include "xp2/GameCore/AI/DiplomaticSupport.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x209ac00
DiplomaticSupport::DiplomaticSupport() {
    /* XP2 assembly
    0x209ac00: push   r15
    0x209ac02: push   r14
    0x209ac04: push   r12
    0x209ac06: push   rbx
    0x209ac07: sub    rsp,0x18
    0x209ac0b: mov    r12,rdi
    0x209ac0e: lea    r14,[rip+0xd6006f]        # 2dfac84 <_fini+0xcb0>
    0x209ac15: lea    r15,[rsp+0x10]
    0x209ac1a: mov    rdi,r15
    0x209ac1d: mov    rsi,r14
    0x209ac20: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x209ac25: mov    rdi,r12
    0x209ac28: mov    rsi,r15
    0x209ac2b: call   1e70690 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::hash_map(eastl::allocator const&)@plt>
    0x209ac30: lea    rbx,[r12+0x28]
    0x209ac35: lea    r15,[rsp+0x8]
    0x209ac3a: mov    rdi,r15
    0x209ac3d: mov    rsi,r14
    0x209ac40: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x209ac45: mov    rdi,rbx
    0x209ac48: mov    rsi,r15
    0x209ac4b: call   1e81c90 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::hash_map(eastl::allocator const&)@plt>
    0x209ac50: add    rsp,0x18
    0x209ac54: pop    rbx
    0x209ac55: pop    r12
    0x209ac57: pop    r14
    0x209ac59: pop    r15
    0x209ac5b: ret
    0x209ac5c: mov    rbx,rax
    0x209ac5f: mov    rdi,r12
    0x209ac62: call   1e73960 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    0x209ac67: mov    rdi,rbx
    0x209ac6a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x209ac00);
}

// XP2 pending 0x209ac70
void DiplomaticSupport::Initialize() {
    /* XP2 assembly
    0x209ac70: push   r15
    0x209ac72: push   r14
    0x209ac74: push   rbx
    0x209ac75: sub    rsp,0x40
    0x209ac79: mov    r15,rdi
    0x209ac7c: mov    rdx,QWORD PTR [rip+0x1a6cd7d]        # 3b07a00 <GameCore::AI::DiplomaticSupport::AtWar(GameCore::Player::Instance const&, GameCore::Player::Instance const&)+0x1a6c190>
    0x209ac83: lea    rdi,[rsp+0x10]
    0x209ac88: xor    ecx,ecx
    0x209ac8a: mov    rsi,r15
    0x209ac8d: call   1fa95f0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance const&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&))@plt>
    0x209ac92: lea    rdi,[rip+0xd6d233]        # 2e07ecc <typeinfo name for GameCore::AI::StateVector+0x1c>
    0x209ac99: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209ac9e: mov    DWORD PTR [rsp+0xc],eax
    0x209aca2: lea    rsi,[rsp+0xc]
    0x209aca7: mov    rdi,r15
    0x209acaa: call   1efe220 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209acaf: lea    rbx,[rsp+0x10]
    0x209acb4: mov    rdi,rax
    0x209acb7: mov    rsi,rbx
    0x209acba: call   1fa3850 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>&&)@plt>
    0x209acbf: mov    rdi,rbx
    0x209acc2: call   1f32220 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209acc7: mov    rdx,QWORD PTR [rip+0x1a77d6a]        # 3b12a38 <GameCore::AI::DiplomaticSupport::AtPeace(GameCore::Player::Instance const&, GameCore::Player::Instance const&)+0x1a771a8>
    0x209acce: lea    rdi,[rsp+0x10]
    0x209acd3: xor    ecx,ecx
    0x209acd5: mov    rsi,r15
    0x209acd8: call   1fa95f0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance const&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&))@plt>
    0x209acdd: lea    rdi,[rip+0xd6d1ee]        # 2e07ed2 <typeinfo name for GameCore::AI::StateVector+0x22>
    0x209ace4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209ace9: mov    DWORD PTR [rsp+0xc],eax
    0x209aced: lea    rsi,[rsp+0xc]
    0x209acf2: mov    rdi,r15
    0x209acf5: call   1efe220 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209acfa: lea    rbx,[rsp+0x10]
    0x209acff: mov    rdi,rax
    0x209ad02: mov    rsi,rbx
    0x209ad05: call   1fa3850 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>&&)@plt>
    0x209ad0a: mov    rdi,rbx
    0x209ad0d: call   1f32220 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209ad12: mov    rdx,QWORD PTR [rip+0x1a72e97]        # 3b0dbb0 <GameCore::AI::DiplomaticSupport::CanDenounce(GameCore::Player::Instance const&, GameCore::Player::Instance const&)+0x1a72300>
    0x209ad19: lea    rdi,[rsp+0x10]
    0x209ad1e: xor    ecx,ecx
    0x209ad20: mov    rsi,r15
    0x209ad23: call   1fa95f0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance const&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&))@plt>
    0x209ad28: lea    rdi,[rip+0xd6d1ab]        # 2e07eda <typeinfo name for GameCore::AI::StateVector+0x2a>
    0x209ad2f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209ad34: mov    DWORD PTR [rsp+0xc],eax
    0x209ad38: lea    rsi,[rsp+0xc]
    0x209ad3d: mov    rdi,r15
    0x209ad40: call   1efe220 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209ad45: lea    rbx,[rsp+0x10]
    0x209ad4a: mov    rdi,rax
    0x209ad4d: mov    rsi,rbx
    0x209ad50: call   1fa3850 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>&&)@plt>
    0x209ad55: mov    rdi,rbx
    0x209ad58: call   1f32220 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209ad5d: mov    rdx,QWORD PTR [rip+0x1a84ffc]        # 3b1fd60 <GameCore::AI::DiplomaticSupport::CanGoToWar(GameCore::Player::Instance const&, GameCore::Player::Instance const&)+0x1a843e0>
    0x209ad64: lea    rdi,[rsp+0x10]
    0x209ad69: xor    ecx,ecx
    0x209ad6b: mov    rsi,r15
    0x209ad6e: call   1fa95f0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance const&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&))@plt>
    0x209ad73: lea    rdi,[rip+0xd6d16c]        # 2e07ee6 <typeinfo name for GameCore::AI::StateVector+0x36>
    0x209ad7a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209ad7f: mov    DWORD PTR [rsp+0xc],eax
    0x209ad83: lea    rsi,[rsp+0xc]
    0x209ad88: mov    rdi,r15
    0x209ad8b: call   1efe220 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209ad90: lea    rbx,[rsp+0x10]
    0x209ad95: mov    rdi,rax
    0x209ad98: mov    rsi,rbx
    0x209ad9b: call   1fa3850 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>&&)@plt>
    0x209ada0: mov    rdi,rbx
    0x209ada3: call   1f32220 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209ada8: mov    rdx,QWORD PTR [rip+0x1a799e9]        # 3b14798 <GameCore::AI::DiplomaticSupport::ReadyForWar(GameCore::Player::Instance const&, GameCore::Player::Instance const&)+0x1a78ce8>
    0x209adaf: lea    rdi,[rsp+0x10]
    0x209adb4: xor    ecx,ecx
    0x209adb6: mov    rsi,r15
    0x209adb9: call   1fa95f0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance const&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&))@plt>
    0x209adbe: lea    rdi,[rip+0xd6d12c]        # 2e07ef1 <typeinfo name for GameCore::AI::StateVector+0x41>
    0x209adc5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209adca: mov    DWORD PTR [rsp+0xc],eax
    0x209adce: lea    rsi,[rsp+0xc]
    0x209add3: mov    rdi,r15
    0x209add6: call   1efe220 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209addb: lea    rbx,[rsp+0x10]
    0x209ade0: mov    rdi,rax
    0x209ade3: mov    rsi,rbx
    0x209ade6: call   1fa3850 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>&&)@plt>
    0x209adeb: mov    rdi,rbx
    0x209adee: call   1f32220 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209adf3: mov    rdx,QWORD PTR [rip+0x1a7bc7e]        # 3b16a78 <GameCore::AI::DiplomaticSupport::CanDeclareFriendship(GameCore::Player::Instance const&, GameCore::Player::Instance const&)+0x1a7afb8>
    0x209adfa: lea    rdi,[rsp+0x10]
    0x209adff: xor    ecx,ecx
    0x209ae01: mov    rsi,r15
    0x209ae04: call   1fa95f0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance const&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&))@plt>
    0x209ae09: lea    rdi,[rip+0xd6d0ed]        # 2e07efd <typeinfo name for GameCore::AI::StateVector+0x4d>
    0x209ae10: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209ae15: mov    DWORD PTR [rsp+0xc],eax
    0x209ae19: lea    rsi,[rsp+0xc]
    0x209ae1e: mov    rdi,r15
    0x209ae21: call   1efe220 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209ae26: lea    rbx,[rsp+0x10]
    0x209ae2b: mov    rdi,rax
    0x209ae2e: mov    rsi,rbx
    0x209ae31: call   1fa3850 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>&&)@plt>
    0x209ae36: mov    rdi,rbx
    0x209ae39: call   1f32220 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209ae3e: mov    rdx,QWORD PTR [rip+0x1a86f8b]        # 3b21dd0 <GameCore::AI::DiplomaticSupport::CanOfferAlliance(GameCore::Player::Instance const&, GameCore::Player::Instance const&)+0x1a861c0>
    0x209ae45: lea    rdi,[rsp+0x10]
    0x209ae4a: xor    ecx,ecx
    0x209ae4c: mov    rsi,r15
    0x209ae4f: call   1fa95f0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance const&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&))@plt>
    0x209ae54: lea    rdi,[rip+0xd6d0b7]        # 2e07f12 <typeinfo name for GameCore::AI::StateVector+0x62>
    0x209ae5b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209ae60: mov    DWORD PTR [rsp+0xc],eax
    0x209ae64: lea    rsi,[rsp+0xc]
    0x209ae69: mov    rdi,r15
    0x209ae6c: call   1efe220 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209ae71: lea    rbx,[rsp+0x10]
    0x209ae76: mov    rdi,rax
    0x209ae79: mov    rsi,rbx
    0x209ae7c: call   1fa3850 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>&&)@plt>
    0x209ae81: mov    rdi,rbx
    0x209ae84: call   1f32220 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209ae89: mov    rdx,QWORD PTR [rip+0x1a79b48]        # 3b149d8 <GameCore::AI::DiplomaticSupport::DeclaredFriend(GameCore::Player::Instance const&, GameCore::Player::Instance const&)+0x1a78b88>
    0x209ae90: lea    rdi,[rsp+0x10]
    0x209ae95: xor    ecx,ecx
    0x209ae97: mov    rsi,r15
    0x209ae9a: call   1fa95f0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance const&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&))@plt>
    0x209ae9f: lea    rdi,[rip+0xd6d07d]        # 2e07f23 <typeinfo name for GameCore::AI::StateVector+0x73>
    0x209aea6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209aeab: mov    DWORD PTR [rsp+0xc],eax
    0x209aeaf: lea    rsi,[rsp+0xc]
    0x209aeb4: mov    rdi,r15
    0x209aeb7: call   1efe220 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209aebc: lea    rbx,[rsp+0x10]
    0x209aec1: mov    rdi,rax
    0x209aec4: mov    rsi,rbx
    0x209aec7: call   1fa3850 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>&&)@plt>
    0x209aecc: mov    rdi,rbx
    0x209aecf: call   1f32220 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209aed4: mov    rdx,QWORD PTR [rip+0x1a7779d]        # 3b12678 <GameCore::AI::DiplomaticSupport::HasMaxInfluence(GameCore::Player::Instance const&, GameCore::Player::Instance const&)+0x1a767f8>
    0x209aedb: lea    rdi,[rsp+0x10]
    0x209aee0: xor    ecx,ecx
    0x209aee2: mov    rsi,r15
    0x209aee5: call   1fa95f0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance const&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&))@plt>
    0x209aeea: lea    rdi,[rip+0xd6d041]        # 2e07f32 <typeinfo name for GameCore::AI::StateVector+0x82>
    0x209aef1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209aef6: mov    DWORD PTR [rsp+0xc],eax
    0x209aefa: lea    rsi,[rsp+0xc]
    0x209aeff: mov    rdi,r15
    0x209af02: call   1efe220 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209af07: lea    rbx,[rsp+0x10]
    0x209af0c: mov    rdi,rax
    0x209af0f: mov    rsi,rbx
    0x209af12: call   1fa3850 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>&&)@plt>
    0x209af17: mov    rdi,rbx
    0x209af1a: call   1f32220 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209af1f: mov    rdx,QWORD PTR [rip+0x1a75702]        # 3b10628 <GameCore::AI::DiplomaticSupport::NotMaxInfluence(GameCore::Player::Instance const&, GameCore::Player::Instance const&)+0x1a74778>
    0x209af26: lea    rdi,[rsp+0x10]
    0x209af2b: xor    ecx,ecx
    0x209af2d: mov    rsi,r15
    0x209af30: call   1fa95f0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance const&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&))@plt>
    0x209af35: lea    rdi,[rip+0xd6d006]        # 2e07f42 <typeinfo name for GameCore::AI::StateVector+0x92>
    0x209af3c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209af41: mov    DWORD PTR [rsp+0xc],eax
    0x209af45: lea    rsi,[rsp+0xc]
    0x209af4a: mov    rdi,r15
    0x209af4d: call   1efe220 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209af52: lea    rbx,[rsp+0x10]
    0x209af57: mov    rdi,rax
    0x209af5a: mov    rsi,rbx
    0x209af5d: call   1fa3850 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>&&)@plt>
    0x209af62: mov    rdi,rbx
    0x209af65: call   1f32220 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209af6a: mov    rdx,QWORD PTR [rip+0x1a6f07f]        # 3b09ff0 <GameCore::AI::DiplomaticSupport::GoToWar(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a6e110>
    0x209af71: lea    rdi,[rsp+0x10]
    0x209af76: xor    ecx,ecx
    0x209af78: mov    rsi,r15
    0x209af7b: call   1e6f600 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x209af80: lea    rdi,[rip+0xd6cf62]        # 2e07ee9 <typeinfo name for GameCore::AI::StateVector+0x39>
    0x209af87: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209af8c: lea    r14,[r15+0x28]
    0x209af90: mov    DWORD PTR [rsp+0xc],eax
    0x209af94: lea    rsi,[rsp+0xc]
    0x209af99: mov    rdi,r14
    0x209af9c: call   1e4cff0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209afa1: lea    rbx,[rsp+0x10]
    0x209afa6: mov    rdi,rax
    0x209afa9: mov    rsi,rbx
    0x209afac: call   1e50ae0 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>&&)@plt>
    0x209afb1: mov    rdi,rbx
    0x209afb4: call   1f0d1c0 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209afb9: mov    rdx,QWORD PTR [rip+0x1a7db08]        # 3b18ac8 <GameCore::AI::DiplomaticSupport::MakePeace(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7c8e8>
    0x209afc0: lea    rdi,[rsp+0x10]
    0x209afc5: xor    ecx,ecx
    0x209afc7: mov    rsi,r15
    0x209afca: call   1e6f600 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x209afcf: lea    rdi,[rip+0xd6cf7c]        # 2e07f52 <typeinfo name for GameCore::AI::StateVector+0xa2>
    0x209afd6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209afdb: mov    DWORD PTR [rsp+0xc],eax
    0x209afdf: lea    rsi,[rsp+0xc]
    0x209afe4: mov    rdi,r14
    0x209afe7: call   1e4cff0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209afec: lea    rbx,[rsp+0x10]
    0x209aff1: mov    rdi,rax
    0x209aff4: mov    rsi,rbx
    0x209aff7: call   1e50ae0 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>&&)@plt>
    0x209affc: mov    rdi,rbx
    0x209afff: call   1f0d1c0 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209b004: mov    rdx,QWORD PTR [rip+0x1a85295]        # 3b202a0 <GameCore::AI::DiplomaticSupport::OnDenouncePlayer(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a84080>
    0x209b00b: lea    rdi,[rsp+0x10]
    0x209b010: xor    ecx,ecx
    0x209b012: mov    rsi,r15
    0x209b015: call   1e6f600 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x209b01a: lea    rdi,[rip+0xd6cf3b]        # 2e07f5c <typeinfo name for GameCore::AI::StateVector+0xac>
    0x209b021: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b026: mov    DWORD PTR [rsp+0xc],eax
    0x209b02a: lea    rsi,[rsp+0xc]
    0x209b02f: mov    rdi,r14
    0x209b032: call   1e4cff0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209b037: lea    rbx,[rsp+0x10]
    0x209b03c: mov    rdi,rax
    0x209b03f: mov    rsi,rbx
    0x209b042: call   1e50ae0 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>&&)@plt>
    0x209b047: mov    rdi,rbx
    0x209b04a: call   1f0d1c0 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209b04f: mov    rdx,QWORD PTR [rip+0x1a85f6a]        # 3b20fc0 <GameCore::AI::DiplomaticSupport::OnDeclareFriendship(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a84b20>
    0x209b056: lea    rdi,[rsp+0x10]
    0x209b05b: xor    ecx,ecx
    0x209b05d: mov    rsi,r15
    0x209b060: call   1e6f600 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x209b065: lea    rdi,[rip+0xd6cf01]        # 2e07f6d <typeinfo name for GameCore::AI::StateVector+0xbd>
    0x209b06c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b071: mov    DWORD PTR [rsp+0xc],eax
    0x209b075: lea    rsi,[rsp+0xc]
    0x209b07a: mov    rdi,r14
    0x209b07d: call   1e4cff0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209b082: lea    rbx,[rsp+0x10]
    0x209b087: mov    rdi,rax
    0x209b08a: mov    rsi,rbx
    0x209b08d: call   1e50ae0 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>&&)@plt>
    0x209b092: mov    rdi,rbx
    0x209b095: call   1f0d1c0 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209b09a: mov    rdx,QWORD PTR [rip+0x1a710ff]        # 3b0c1a0 <GameCore::AI::DiplomaticSupport::OnOfferAlliance(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a6fc20>
    0x209b0a1: lea    rdi,[rsp+0x10]
    0x209b0a6: xor    ecx,ecx
    0x209b0a8: mov    rsi,r15
    0x209b0ab: call   1e6f600 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x209b0b0: lea    rdi,[rip+0xd6ceca]        # 2e07f81 <typeinfo name for GameCore::AI::StateVector+0xd1>
    0x209b0b7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b0bc: mov    DWORD PTR [rsp+0xc],eax
    0x209b0c0: lea    rsi,[rsp+0xc]
    0x209b0c5: mov    rdi,r14
    0x209b0c8: call   1e4cff0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209b0cd: lea    rbx,[rsp+0x10]
    0x209b0d2: mov    rdi,rax
    0x209b0d5: mov    rsi,rbx
    0x209b0d8: call   1e50ae0 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>&&)@plt>
    0x209b0dd: mov    rdi,rbx
    0x209b0e0: call   1f0d1c0 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209b0e5: mov    rdx,QWORD PTR [rip+0x1a7c8b4]        # 3b179a0 <GameCore::AI::DiplomaticSupport::OnWarDeclared(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7b0a0>
    0x209b0ec: lea    rdi,[rsp+0x10]
    0x209b0f1: xor    ecx,ecx
    0x209b0f3: mov    rsi,r15
    0x209b0f6: call   1e6f600 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x209b0fb: lea    rdi,[rip+0xd6ce8f]        # 2e07f91 <typeinfo name for GameCore::AI::StateVector+0xe1>
    0x209b102: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b107: mov    DWORD PTR [rsp+0xc],eax
    0x209b10b: lea    rsi,[rsp+0xc]
    0x209b110: mov    rdi,r14
    0x209b113: call   1e4cff0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209b118: lea    rbx,[rsp+0x10]
    0x209b11d: mov    rdi,rax
    0x209b120: mov    rsi,rbx
    0x209b123: call   1e50ae0 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>&&)@plt>
    0x209b128: mov    rdi,rbx
    0x209b12b: call   1f0d1c0 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209b130: lea    rdi,[rip+0xd6ce68]        # 2e07f9f <typeinfo name for GameCore::AI::StateVector+0xef>
    0x209b137: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b13c: mov    edi,eax
    0x209b13e: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b143: mov    rcx,QWORD PTR [rip+0x1a6eaae]        # 3b09bf8 <GameCore::AI::INDEX_DIPLOACTION_RESIDENT_EMBASSY-0xf6dbc>
    0x209b14a: mov    DWORD PTR [rcx],eax
    0x209b14c: lea    rdi,[rip+0xd6ce69]        # 2e07fbc <typeinfo name for GameCore::AI::StateVector+0x10c>
    0x209b153: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b158: mov    edi,eax
    0x209b15a: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b15f: mov    rcx,QWORD PTR [rip+0x1a73732]        # 3b0e898 <GameCore::AI::INDEX_DIPLOACTION_DEMAND_TRIBUTE-0xf20e8>
    0x209b166: mov    DWORD PTR [rcx],eax
    0x209b168: lea    rdi,[rip+0xd6ce68]        # 2e07fd7 <typeinfo name for GameCore::AI::StateVector+0x127>
    0x209b16f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b174: mov    edi,eax
    0x209b176: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b17b: mov    rcx,QWORD PTR [rip+0x1a81c0e]        # 3b1cd90 <GameCore::AI::INDEX_DIPLOACTION_OPEN_BORDERS-0xe3c14>
    0x209b182: mov    DWORD PTR [rcx],eax
    0x209b184: lea    rdi,[rip+0xd6ce65]        # 2e07ff0 <typeinfo name for GameCore::AI::StateVector+0x140>
    0x209b18b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b190: mov    edi,eax
    0x209b192: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b197: mov    rcx,QWORD PTR [rip+0x1a71422]        # 3b0c5c0 <GameCore::AI::INDEX_DIPLOACTION_DEFENSIVE_PACT-0xf43bc>
    0x209b19e: mov    DWORD PTR [rcx],eax
    0x209b1a0: lea    rdi,[rip+0xd6ce64]        # 2e0800b <typeinfo name for GameCore::AI::StateVector+0x15b>
    0x209b1a7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b1ac: mov    edi,eax
    0x209b1ae: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b1b3: mov    rcx,QWORD PTR [rip+0x1a78306]        # 3b134c0 <GameCore::AI::INDEX_DIPLOACTION_JOINT_WAR-0xed4d4>
    0x209b1ba: mov    DWORD PTR [rcx],eax
    0x209b1bc: lea    rdi,[rip+0xd6ce5e]        # 2e08021 <typeinfo name for GameCore::AI::StateVector+0x171>
    0x209b1c3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b1c8: mov    edi,eax
    0x209b1ca: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b1cf: mov    rcx,QWORD PTR [rip+0x1a6f8b2]        # 3b0aa88 <GameCore::AI::INDEX_DIPLOACTION_THIRD_PARTY_WAR-0xf5f10>
    0x209b1d6: mov    DWORD PTR [rcx],eax
    0x209b1d8: lea    rdi,[rip+0xd6ce5e]        # 2e0803d <typeinfo name for GameCore::AI::StateVector+0x18d>
    0x209b1df: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b1e4: mov    edi,eax
    0x209b1e6: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b1eb: mov    rcx,QWORD PTR [rip+0x1a78376]        # 3b13568 <GameCore::AI::INDEX_DIPLOACTION_RESEARCH_AGREEMENT-0xed448>
    0x209b1f2: mov    DWORD PTR [rcx],eax
    0x209b1f4: lea    rdi,[rip+0xd6ce61]        # 2e0805c <typeinfo name for GameCore::AI::StateVector+0x1ac>
    0x209b1fb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b200: mov    edi,eax
    0x209b202: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b207: mov    rcx,QWORD PTR [rip+0x1a8399a]        # 3b1eba8 <GameCore::AI::INDEX_DIPLOACTION_REQUEST_ASSISTANCE-0xe1e04>
    0x209b20e: mov    DWORD PTR [rcx],eax
    0x209b210: lea    rdi,[rip+0xd6ce64]        # 2e0807b <typeinfo name for GameCore::AI::StateVector+0x1cb>
    0x209b217: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b21c: mov    edi,eax
    0x209b21e: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b223: mov    rcx,QWORD PTR [rip+0x1a766ee]        # 3b11918 <GameCore::AI::INDEX_DIPLOACTION_DENOUNCE-0xef06c>
    0x209b22a: mov    DWORD PTR [rcx],eax
    0x209b22c: lea    rdi,[rip+0xd6ce5d]        # 2e08090 <typeinfo name for GameCore::AI::StateVector+0x1e0>
    0x209b233: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b238: mov    edi,eax
    0x209b23a: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b23f: mov    rcx,QWORD PTR [rip+0x1a7360a]        # 3b0e850 <GameCore::AI::INDEX_DIPLOACTION_MAKE_PEACE-0xf214c>
    0x209b246: mov    DWORD PTR [rcx],eax
    0x209b248: lea    rdi,[rip+0xd6ce58]        # 2e080a7 <typeinfo name for GameCore::AI::StateVector+0x1f7>
    0x209b24f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b254: mov    edi,eax
    0x209b256: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b25b: mov    rcx,QWORD PTR [rip+0x1a789ae]        # 3b13c10 <GameCore::AI::INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION-0xecd78>
    0x209b262: mov    DWORD PTR [rcx],eax
    0x209b264: lea    rdi,[rip+0xd6ce5e]        # 2e080c9 <typeinfo name for GameCore::AI::StateVector+0x219>
    0x209b26b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b270: mov    edi,eax
    0x209b272: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b277: mov    rcx,QWORD PTR [rip+0x1a86c42]        # 3b21ec0 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE-0xdeab4>
    0x209b27e: mov    DWORD PTR [rcx],eax
    0x209b280: lea    rdi,[rip+0xd6ce57]        # 2e080de <typeinfo name for GameCore::AI::StateVector+0x22e>
    0x209b287: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b28c: mov    edi,eax
    0x209b28e: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b293: mov    rcx,QWORD PTR [rip+0x1a803fe]        # 3b1b698 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FRIENDSHIP-0xe52e0>
    0x209b29a: mov    DWORD PTR [rcx],eax
    0x209b29c: lea    rdi,[rip+0xd6ce5a]        # 2e080fd <typeinfo name for GameCore::AI::StateVector+0x24d>
    0x209b2a3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b2a8: mov    edi,eax
    0x209b2aa: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b2af: mov    rcx,QWORD PTR [rip+0x1a82742]        # 3b1d9f8 <GameCore::AI::INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN-0xe2f98>
    0x209b2b6: mov    DWORD PTR [rcx],eax
    0x209b2b8: lea    rdi,[rip+0xd6ce60]        # 2e0811f <typeinfo name for GameCore::AI::StateVector+0x26f>
    0x209b2bf: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b2c4: mov    edi,eax
    0x209b2c6: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b2cb: mov    rcx,QWORD PTR [rip+0x1a6ae86]        # 3b06158 <GameCore::AI::INDEX_DIPLOACTION_GIFT_UNIT-0xfa834>
    0x209b2d2: mov    DWORD PTR [rcx],eax
    0x209b2d4: lea    rdi,[rip+0xd6ce5a]        # 2e08135 <typeinfo name for GameCore::AI::StateVector+0x285>
    0x209b2db: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b2e0: mov    edi,eax
    0x209b2e2: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b2e7: mov    rcx,QWORD PTR [rip+0x1a6fa8a]        # 3b0ad78 <GameCore::AI::INDEX_DIPLOACTION_MILITARY_REQUEST-0xf5c28>
    0x209b2ee: mov    DWORD PTR [rcx],eax
    0x209b2f0: lea    rdi,[rip+0xd6ce5b]        # 2e08152 <typeinfo name for GameCore::AI::StateVector+0x2a2>
    0x209b2f7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b2fc: mov    edi,eax
    0x209b2fe: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b303: mov    rcx,QWORD PTR [rip+0x1a6b57e]        # 3b06888 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV-0xfa140>
    0x209b30a: mov    DWORD PTR [rcx],eax
    0x209b30c: lea    rdi,[rip+0xd6ce61]        # 2e08174 <typeinfo name for GameCore::AI::StateVector+0x2c4>
    0x209b313: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b318: mov    edi,eax
    0x209b31a: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b31f: mov    rcx,QWORD PTR [rip+0x1a70fba]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x209b326: mov    DWORD PTR [rcx],eax
    0x209b328: lea    rdi,[rip+0xd6ce66]        # 2e08195 <typeinfo name for GameCore::AI::StateVector+0x2e5>
    0x209b32f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b334: mov    edi,eax
    0x209b336: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b33b: mov    rcx,QWORD PTR [rip+0x1a78f16]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x209b342: mov    DWORD PTR [rcx],eax
    0x209b344: lea    rdi,[rip+0xd6ce69]        # 2e081b4 <typeinfo name for GameCore::AI::StateVector+0x304>
    0x209b34b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b350: mov    edi,eax
    0x209b352: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b357: mov    rcx,QWORD PTR [rip+0x1a74792]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x209b35e: mov    DWORD PTR [rcx],eax
    0x209b360: lea    rdi,[rip+0xd6ce6a]        # 2e081d1 <typeinfo name for GameCore::AI::StateVector+0x321>
    0x209b367: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b36c: mov    edi,eax
    0x209b36e: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b373: mov    rcx,QWORD PTR [rip+0x1a86af6]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x209b37a: mov    DWORD PTR [rcx],eax
    0x209b37c: lea    rdi,[rip+0xd6ce71]        # 2e081f4 <typeinfo name for GameCore::AI::StateVector+0x344>
    0x209b383: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b388: mov    edi,eax
    0x209b38a: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b38f: mov    rcx,QWORD PTR [rip+0x1a6fa22]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x209b396: mov    DWORD PTR [rcx],eax
    0x209b398: lea    rdi,[rip+0xd6ce78]        # 2e08217 <typeinfo name for GameCore::AI::StateVector+0x367>
    0x209b39f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b3a4: mov    edi,eax
    0x209b3a6: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b3ab: mov    rcx,QWORD PTR [rip+0x1a7e01e]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x209b3b2: mov    DWORD PTR [rcx],eax
    0x209b3b4: lea    rdi,[rip+0xd6ce81]        # 2e0823c <typeinfo name for GameCore::AI::StateVector+0x38c>
    0x209b3bb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b3c0: mov    edi,eax
    0x209b3c2: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b3c7: mov    rcx,QWORD PTR [rip+0x1a78442]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x209b3ce: mov    DWORD PTR [rcx],eax
    0x209b3d0: lea    rdi,[rip+0xd6ce86]        # 2e0825d <typeinfo name for GameCore::AI::StateVector+0x3ad>
    0x209b3d7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b3dc: mov    edi,eax
    0x209b3de: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b3e3: mov    rcx,QWORD PTR [rip+0x1a7580e]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x209b3ea: mov    DWORD PTR [rcx],eax
    0x209b3ec: lea    rdi,[rip+0xd6ce8e]        # 2e08281 <typeinfo name for GameCore::AI::StateVector+0x3d1>
    0x209b3f3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b3f8: mov    edi,eax
    0x209b3fa: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b3ff: mov    rcx,QWORD PTR [rip+0x1a6b89a]        # 3b06ca0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR-0xf9d4c>
    0x209b406: mov    DWORD PTR [rcx],eax
    0x209b408: lea    rdi,[rip+0xd6ce95]        # 2e082a4 <typeinfo name for GameCore::AI::StateVector+0x3f4>
    0x209b40f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b414: mov    edi,eax
    0x209b416: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b41b: mov    rcx,QWORD PTR [rip+0x1a85d7e]        # 3b211a0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION-0xdf850>
    0x209b422: mov    DWORD PTR [rcx],eax
    0x209b424: lea    rdi,[rip+0xd6cea0]        # 2e082cb <typeinfo name for GameCore::AI::StateVector+0x41b>
    0x209b42b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b430: mov    edi,eax
    0x209b432: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b437: mov    rcx,QWORD PTR [rip+0x1a81122]        # 3b1c560 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR-0xe4494>
    0x209b43e: mov    DWORD PTR [rcx],eax
    0x209b440: lea    rdi,[rip+0xd6cea8]        # 2e082ef <typeinfo name for GameCore::AI::StateVector+0x43f>
    0x209b447: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b44c: mov    edi,eax
    0x209b44e: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b453: mov    rcx,QWORD PTR [rip+0x1a6e4f6]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x209b45a: mov    DWORD PTR [rcx],eax
    0x209b45c: lea    rdi,[rip+0xd6cea6]        # 2e08309 <typeinfo name for GameCore::AI::StateVector+0x459>
    0x209b463: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b468: mov    edi,eax
    0x209b46a: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b46f: mov    rcx,QWORD PTR [rip+0x1a8167a]        # 3b1caf0 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_RESEARCH-0xe3f08>
    0x209b476: mov    DWORD PTR [rcx],eax
    0x209b478: lea    rdi,[rip+0xd6cea8]        # 2e08327 <typeinfo name for GameCore::AI::StateVector+0x477>
    0x209b47f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b484: mov    edi,eax
    0x209b486: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b48b: mov    rcx,QWORD PTR [rip+0x1a7b006]        # 3b16498 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_MILITARY-0xea564>
    0x209b492: mov    DWORD PTR [rcx],eax
    0x209b494: lea    rdi,[rip+0xd6ceaa]        # 2e08345 <typeinfo name for GameCore::AI::StateVector+0x495>
    0x209b49b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b4a0: mov    edi,eax
    0x209b4a2: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b4a7: mov    rcx,QWORD PTR [rip+0x1a7483a]        # 3b0fce8 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_ECONOMIC-0xf0d18>
    0x209b4ae: mov    DWORD PTR [rcx],eax
    0x209b4b0: lea    rdi,[rip+0xd6ceac]        # 2e08363 <typeinfo name for GameCore::AI::StateVector+0x4b3>
    0x209b4b7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b4bc: mov    edi,eax
    0x209b4be: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b4c3: mov    rcx,QWORD PTR [rip+0x1a78bce]        # 3b14098 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_CULTURAL-0xec96c>
    0x209b4ca: mov    DWORD PTR [rcx],eax
    0x209b4cc: lea    rdi,[rip+0xd6ceae]        # 2e08381 <typeinfo name for GameCore::AI::StateVector+0x4d1>
    0x209b4d3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b4d8: mov    edi,eax
    0x209b4da: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b4df: mov    rcx,QWORD PTR [rip+0x1a6db52]        # 3b09038 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS-0xf79d0>
    0x209b4e6: mov    DWORD PTR [rcx],eax
    0x209b4e8: lea    rdi,[rip+0xd6ceb1]        # 2e083a0 <typeinfo name for GameCore::AI::StateVector+0x4f0>
    0x209b4ef: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b4f4: mov    edi,eax
    0x209b4f6: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b4fb: mov    rcx,QWORD PTR [rip+0x1a7664e]        # 3b11b50 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_TEAMUP-0xeeebc>
    0x209b502: mov    DWORD PTR [rcx],eax
    0x209b504: lea    rdi,[rip+0xd6ceb1]        # 2e083bc <typeinfo name for GameCore::AI::StateVector+0x50c>
    0x209b50b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b510: mov    edi,eax
    0x209b512: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b517: mov    rcx,QWORD PTR [rip+0x1a7fab2]        # 3b1afd0 <GameCore::AI::INDEX_DIPLOACTION_VIEW_TRADE-0xe59e8>
    0x209b51e: mov    DWORD PTR [rcx],eax
    0x209b520: lea    rdi,[rip+0xd6ceac]        # 2e083d3 <typeinfo name for GameCore::AI::StateVector+0x523>
    0x209b527: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b52c: mov    edi,eax
    0x209b52e: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b533: mov    rcx,QWORD PTR [rip+0x1a7acbe]        # 3b161f8 <GameCore::AI::INDEX_DIPLOACTION_VIEW_DEMAND-0xea7c4>
    0x209b53a: mov    DWORD PTR [rcx],eax
    0x209b53c: lea    rdi,[rip+0xd6ceb0]        # 2e083f3 <typeinfo name for GameCore::AI::StateVector+0x543>
    0x209b543: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b548: mov    edi,eax
    0x209b54a: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b54f: mov    rcx,QWORD PTR [rip+0x1a6f162]        # 3b0a6b8 <GameCore::AI::INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON-0xf6308>
    0x209b556: mov    DWORD PTR [rcx],eax
    0x209b558: lea    rdi,[rip+0xd6ceb3]        # 2e08412 <typeinfo name for GameCore::AI::StateVector+0x562>
    0x209b55f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b564: mov    edi,eax
    0x209b566: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b56b: mov    rcx,QWORD PTR [rip+0x1a739be]        # 3b0ef30 <GameCore::AI::INDEX_DIPLOACTION_LIBERATE_CITY-0xf1a94>
    0x209b572: mov    DWORD PTR [rcx],eax
    0x209b574: lea    rdi,[rip+0xd6ceb1]        # 2e0842c <typeinfo name for GameCore::AI::StateVector+0x57c>
    0x209b57b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b580: mov    edi,eax
    0x209b582: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b587: mov    rcx,QWORD PTR [rip+0x1a71212]        # 3b0c7a0 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY-0xf4270>
    0x209b58e: mov    DWORD PTR [rcx],eax
    0x209b590: lea    rdi,[rip+0xd6ceb7]        # 2e0844e <typeinfo name for GameCore::AI::StateVector+0x59e>
    0x209b597: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b59c: mov    edi,eax
    0x209b59e: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b5a3: mov    rcx,QWORD PTR [rip+0x1a70b9e]        # 3b0c148 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT-0xf48cc>
    0x209b5aa: mov    DWORD PTR [rcx],eax
    0x209b5ac: lea    rdi,[rip+0xd6cec1]        # 2e08474 <typeinfo name for GameCore::AI::StateVector+0x5c4>
    0x209b5b3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b5b8: mov    edi,eax
    0x209b5ba: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b5bf: mov    rcx,QWORD PTR [rip+0x1a6a922]        # 3b05ee8 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS-0xfab30>
    0x209b5c6: mov    DWORD PTR [rcx],eax
    0x209b5c8: lea    rdi,[rip+0xd6ced1]        # 2e084a0 <typeinfo name for GameCore::AI::StateVector+0x5f0>
    0x209b5cf: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b5d4: mov    edi,eax
    0x209b5d6: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b5db: mov    rcx,QWORD PTR [rip+0x1a7be66]        # 3b17448 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR-0xe95d4>
    0x209b5e2: mov    DWORD PTR [rcx],eax
    0x209b5e4: lea    rdi,[rip+0xd6cee3]        # 2e084ce <typeinfo name for GameCore::AI::StateVector+0x61e>
    0x209b5eb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b5f0: mov    edi,eax
    0x209b5f2: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b5f7: mov    rcx,QWORD PTR [rip+0x1a7618a]        # 3b11788 <GameCore::AI::INDEX_DIPLOACTION_KEEP_DONT_ATTACK_CITY_STATE-0xef298>
    0x209b5fe: mov    DWORD PTR [rcx],eax
    0x209b600: lea    rdi,[rip+0xd6ceef]        # 2e084f6 <typeinfo name for GameCore::AI::StateVector+0x646>
    0x209b607: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b60c: mov    edi,eax
    0x209b60e: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b613: mov    rcx,QWORD PTR [rip+0x1a6ace6]        # 3b06300 <GameCore::AI::INDEX_DIPLOACTION_KEEP_DONT_ATTACK_ALLY-0xfa724>
    0x209b61a: mov    DWORD PTR [rcx],eax
    0x209b61c: lea    rdi,[rip+0xd6cef5]        # 2e08518 <typeinfo name for GameCore::AI::StateVector+0x668>
    0x209b623: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b628: mov    edi,eax
    0x209b62a: call   1f0ef40 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticActions)@plt>
    0x209b62f: mov    rcx,QWORD PTR [rip+0x1a6e7d2]        # 3b09e08 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_PEACE_DEAL-0xf6c20>
    0x209b636: mov    DWORD PTR [rcx],eax
    0x209b638: lea    rdi,[rip+0xd6cef8]        # 2e08537 <typeinfo name for GameCore::AI::StateVector+0x687>
    0x209b63f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b644: mov    edi,eax
    0x209b646: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b64b: mov    rcx,QWORD PTR [rip+0x1a6f12e]        # 3b0a780 <GameCore::AI::INDEX_DIPLO_STATE_ALLIED-0xf62ac>
    0x209b652: mov    DWORD PTR [rcx],eax
    0x209b654: lea    rdi,[rip+0xd6ceef]        # 2e0854a <typeinfo name for GameCore::AI::StateVector+0x69a>
    0x209b65b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b660: mov    edi,eax
    0x209b662: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b667: mov    rcx,QWORD PTR [rip+0x1a7e8e2]        # 3b19f50 <GameCore::AI::INDEX_DIPLO_STATE_DECLARED_FRIEND-0xe6ae0>
    0x209b66e: mov    DWORD PTR [rcx],eax
    0x209b670: lea    rdi,[rip+0xd6ceef]        # 2e08566 <typeinfo name for GameCore::AI::StateVector+0x6b6>
    0x209b677: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b67c: mov    edi,eax
    0x209b67e: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b683: mov    rcx,QWORD PTR [rip+0x1a81e7e]        # 3b1d508 <GameCore::AI::INDEX_DIPLO_STATE_FRIENDLY-0xe352c>
    0x209b68a: mov    DWORD PTR [rcx],eax
    0x209b68c: lea    rdi,[rip+0xd6cee8]        # 2e0857b <typeinfo name for GameCore::AI::StateVector+0x6cb>
    0x209b693: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b698: mov    edi,eax
    0x209b69a: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b69f: mov    rcx,QWORD PTR [rip+0x1a7e29a]        # 3b19940 <GameCore::AI::INDEX_DIPLO_STATE_NEUTRAL-0xe70f8>
    0x209b6a6: mov    DWORD PTR [rcx],eax
    0x209b6a8: lea    rdi,[rip+0xd6cee0]        # 2e0858f <typeinfo name for GameCore::AI::StateVector+0x6df>
    0x209b6af: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b6b4: mov    edi,eax
    0x209b6b6: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b6bb: mov    rcx,QWORD PTR [rip+0x1a6dede]        # 3b095a0 <GameCore::AI::INDEX_DIPLO_STATE_UNFRIENDLY-0xf749c>
    0x209b6c2: mov    DWORD PTR [rcx],eax
    0x209b6c4: lea    rdi,[rip+0xd6cedb]        # 2e085a6 <typeinfo name for GameCore::AI::StateVector+0x6f6>
    0x209b6cb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b6d0: mov    edi,eax
    0x209b6d2: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b6d7: mov    rcx,QWORD PTR [rip+0x1a72f32]        # 3b0e610 <GameCore::AI::INDEX_DIPLO_STATE_DENOUNCED-0xf2430>
    0x209b6de: mov    DWORD PTR [rcx],eax
    0x209b6e0: lea    rdi,[rip+0xd6ced5]        # 2e085bc <typeinfo name for GameCore::AI::StateVector+0x70c>
    0x209b6e7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b6ec: mov    edi,eax
    0x209b6ee: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b6f3: mov    rcx,QWORD PTR [rip+0x1a7bf76]        # 3b17670 <GameCore::AI::INDEX_DIPLO_STATE_WAR-0xe93d4>
    0x209b6fa: mov    DWORD PTR [rcx],eax
    0x209b6fc: lea    rdi,[rip+0xd6cec9]        # 2e085cc <typeinfo name for GameCore::AI::StateVector+0x71c>
    0x209b703: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b708: mov    edi,eax
    0x209b70a: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b70f: mov    rcx,QWORD PTR [rip+0x1a851aa]        # 3b208c0 <GameCore::AI::INDEX_DIPLO_STATE_NO_INFLUENCE-0xe0188>
    0x209b716: mov    DWORD PTR [rcx],eax
    0x209b718: lea    rdi,[rip+0xd6cec6]        # 2e085e5 <typeinfo name for GameCore::AI::StateVector+0x735>
    0x209b71f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b724: mov    edi,eax
    0x209b726: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b72b: mov    rcx,QWORD PTR [rip+0x1a6e93e]        # 3b0a070 <GameCore::AI::INDEX_DIPLO_STATE_INFLUENTIAL-0xf69dc>
    0x209b732: mov    DWORD PTR [rcx],eax
    0x209b734: lea    rdi,[rip+0xd6cec2]        # 2e085fd <typeinfo name for GameCore::AI::StateVector+0x74d>
    0x209b73b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b740: mov    edi,eax
    0x209b742: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b747: mov    rcx,QWORD PTR [rip+0x1a75542]        # 3b10c90 <GameCore::AI::INDEX_DIPLO_STATE_MAX_INFLUENCE-0xefdc0>
    0x209b74e: mov    DWORD PTR [rcx],eax
    0x209b750: lea    rdi,[rip+0xd6cec0]        # 2e08617 <typeinfo name for GameCore::AI::StateVector+0x767>
    0x209b757: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b75c: mov    edi,eax
    0x209b75e: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b763: mov    rcx,QWORD PTR [rip+0x1a6f446]        # 3b0abb0 <GameCore::AI::INDEX_DIPLO_STATE_WAR_WITH_MINOR-0xf5ea4>
    0x209b76a: mov    DWORD PTR [rcx],eax
    0x209b76c: lea    rdi,[rip+0xd6cebf]        # 2e08632 <typeinfo name for GameCore::AI::StateVector+0x782>
    0x209b773: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b778: mov    edi,eax
    0x209b77a: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b77f: mov    rcx,QWORD PTR [rip+0x1a73392]        # 3b0eb18 <GameCore::AI::INDEX_DIPLO_STATE_AWARE-0xf1f40>
    0x209b786: mov    DWORD PTR [rcx],eax
    0x209b788: lea    rdi,[rip+0xd6ceb5]        # 2e08644 <typeinfo name for GameCore::AI::StateVector+0x794>
    0x209b78f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b794: mov    edi,eax
    0x209b796: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b79b: mov    rcx,QWORD PTR [rip+0x1a6ef4e]        # 3b0a6f0 <GameCore::AI::INDEX_DIPLO_STATE_PATRON-0xf636c>
    0x209b7a2: mov    DWORD PTR [rcx],eax
    0x209b7a4: lea    rdi,[rip+0xd6ceac]        # 2e08657 <typeinfo name for GameCore::AI::StateVector+0x7a7>
    0x209b7ab: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b7b0: mov    edi,eax
    0x209b7b2: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b7b7: mov    rcx,QWORD PTR [rip+0x1a6b072]        # 3b06830 <GameCore::AI::INDEX_DIPLO_STATE_PROTECTOR-0xfa230>
    0x209b7be: mov    DWORD PTR [rcx],eax
    0x209b7c0: lea    rdi,[rip+0xd6cea6]        # 2e0866d <typeinfo name for GameCore::AI::StateVector+0x7bd>
    0x209b7c7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b7cc: mov    edi,eax
    0x209b7ce: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b7d3: mov    rcx,QWORD PTR [rip+0x1a7eb16]        # 3b1a2f0 <GameCore::AI::INDEX_DIPLO_STATE_WAR_WITH_MAJOR-0xe6774>
    0x209b7da: mov    DWORD PTR [rcx],eax
    0x209b7dc: lea    rdi,[rip+0xd6cea5]        # 2e08688 <typeinfo name for GameCore::AI::StateVector+0x7d8>
    0x209b7e3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b7e8: mov    edi,eax
    0x209b7ea: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b7ef: mov    rcx,QWORD PTR [rip+0x1a73dda]        # 3b0f5d0 <GameCore::AI::INDEX_DIPLO_STATE_MINOR_MINOR-0xf1498>
    0x209b7f6: mov    DWORD PTR [rcx],eax
    0x209b7f8: lea    rdi,[rip+0xd6cea1]        # 2e086a0 <typeinfo name for GameCore::AI::StateVector+0x7f0>
    0x209b7ff: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209b804: mov    edi,eax
    0x209b806: call   1e27e30 <GameCore::Types::GetIndex(GameCore::AI::DiplomaticStates)@plt>
    0x209b80b: mov    rcx,QWORD PTR [rip+0x1a7fcbe]        # 3b1b4d0 <GameCore::AI::INDEX_DIPLO_STATE_MINOR_MINOR_WAR-0xe559c>
    0x209b812: mov    DWORD PTR [rcx],eax
    0x209b814: add    rsp,0x40
    0x209b818: pop    rbx
    0x209b819: pop    r14
    0x209b81b: pop    r15
    0x209b81d: ret
    0x209b81e: jmp    209b828
    0x209b820: jmp    209b828
    0x209b822: jmp    209b828
    0x209b824: jmp    209b828
    0x209b826: jmp    209b828
    0x209b828: mov    rbx,rax
    0x209b82b: lea    rdi,[rsp+0x10]
    0x209b830: call   1f0d1c0 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209b835: mov    rdi,rbx
    0x209b838: call   1f76d40 <_Unwind_Resume@plt>
    0x209b83d: jmp    209b84f
    0x209b83f: jmp    209b84f
    0x209b841: jmp    209b84f
    0x209b843: jmp    209b84f
    0x209b845: jmp    209b84f
    0x209b847: jmp    209b84f
    0x209b849: jmp    209b84f
    0x209b84b: jmp    209b84f
    0x209b84d: jmp    209b84f
    0x209b84f: mov    rbx,rax
    0x209b852: lea    rdi,[rsp+0x10]
    0x209b857: call   1f32220 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::~function()@plt>
    0x209b85c: mov    rdi,rbx
    0x209b85f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x209ac70);
}

// XP2 pending 0x209b870
bool DiplomaticSupport::AtWar(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209b870: push   rbx
    0x209b871: mov    rbx,rsi
    0x209b874: mov    rdi,rdx
    0x209b877: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209b87c: mov    rdi,rbx
    0x209b87f: mov    esi,eax
    0x209b881: pop    rbx
    0x209b882: jmp    1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x209b870);
}

// XP2 pending 0x209b890
bool DiplomaticSupport::AtPeace(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209b890: push   rbx
    0x209b891: mov    rbx,rsi
    0x209b894: mov    rdi,rdx
    0x209b897: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209b89c: mov    rdi,rbx
    0x209b89f: mov    esi,eax
    0x209b8a1: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x209b8a6: xor    al,0x1
    0x209b8a8: pop    rbx
    0x209b8a9: ret
    */
    xp2::unimplemented(0x209b890);
}

// XP2 pending 0x209b8b0
bool DiplomaticSupport::CanDenounce(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209b8b0: push   rbp
    0x209b8b1: push   r15
    0x209b8b3: push   r14
    0x209b8b5: push   rbx
    0x209b8b6: push   rax
    0x209b8b7: mov    r14,rdx
    0x209b8ba: mov    rbx,rsi
    0x209b8bd: mov    rdi,rbx
    0x209b8c0: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x209b8c5: test   al,al
    0x209b8c7: jne    209b967
    0x209b8cd: mov    rdi,rbx
    0x209b8d0: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x209b8d5: mov    rbp,QWORD PTR [rip+0x1a7603c]        # 3b11918 <GameCore::AI::INDEX_DIPLOACTION_DENOUNCE-0xef06c>
    0x209b8dc: mov    esi,DWORD PTR [rbp+0x0]
    0x209b8df: mov    rdi,rax
    0x209b8e2: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x209b8e7: cmp    eax,0xffffffff
    0x209b8ea: je     209b967
    0x209b8ec: mov    rdi,rbx
    0x209b8ef: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209b8f4: mov    r15,rax
    0x209b8f7: mov    ebp,DWORD PTR [rbp+0x0]
    0x209b8fa: mov    rdi,r14
    0x209b8fd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209b902: mov    ecx,0x0
    0x209b907: mov    r8d,0x0
    0x209b90d: mov    r9d,0x0
    0x209b913: mov    rdi,r15
    0x209b916: mov    esi,ebp
    0x209b918: mov    edx,eax
    0x209b91a: push   0x1
    0x209b91c: push   0x0
    0x209b91e: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x209b923: add    rsp,0x10
    0x209b927: test   al,al
    0x209b929: je     209b967
    0x209b92b: mov    rdi,rbx
    0x209b92e: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209b933: mov    rbx,rax
    0x209b936: mov    rdi,r14
    0x209b939: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209b93e: sub    rsp,0x8
    0x209b942: mov    edx,0x4396d725
    0x209b947: mov    ecx,0x0
    0x209b94c: xor    r8d,r8d
    0x209b94f: mov    r9d,0xffffffff
    0x209b955: mov    rdi,rbx
    0x209b958: mov    esi,eax
    0x209b95a: push   0x0
    0x209b95c: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x209b961: add    rsp,0x18
    0x209b965: jmp    209b96d
    0x209b967: xor    eax,eax
    0x209b969: add    rsp,0x8
    0x209b96d: pop    rbx
    0x209b96e: pop    r14
    0x209b970: pop    r15
    0x209b972: pop    rbp
    0x209b973: ret
    */
    xp2::unimplemented(0x209b8b0);
}

// XP2 pending 0x209b980
bool DiplomaticSupport::CanGoToWar(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209b980: push   rbp
    0x209b981: push   r15
    0x209b983: push   r14
    0x209b985: push   r12
    0x209b987: push   rbx
    0x209b988: sub    rsp,0x20
    0x209b98c: mov    r14,rdx
    0x209b98f: mov    rbx,rsi
    0x209b992: mov    rdi,rbx
    0x209b995: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x209b99a: test   al,al
    0x209b99c: jne    209ba98
    0x209b9a2: mov    rdi,rbx
    0x209b9a5: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209b9aa: mov    rdi,rax
    0x209b9ad: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x209b9b2: cmp    eax,0x2
    0x209b9b5: jg     209ba98
    0x209b9bb: mov    rdi,rbx
    0x209b9be: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x209b9c3: mov    r15,rax
    0x209b9c6: mov    rdi,r14
    0x209b9c9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209b9ce: mov    ebp,eax
    0x209b9d0: lea    r12,[rsp+0x18]
    0x209b9d5: mov    rdi,r12
    0x209b9d8: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x209b9dd: mov    edx,0x1
    0x209b9e2: mov    r8d,0x5
    0x209b9e8: mov    rdi,r15
    0x209b9eb: mov    esi,ebp
    0x209b9ed: mov    rcx,r12
    0x209b9f0: call   1ec3430 <GameCore::AI::Military::HasActiveOperationAgainst(GameCore::PlayerTypes, bool, GameCore::PlotCoord, int) const@plt>
    0x209b9f5: test   al,al
    0x209b9f7: je     209ba98
    0x209b9fd: mov    rdi,rbx
    0x209ba00: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x209ba05: mov    rbp,rax
    0x209ba08: mov    r15,QWORD PTR [rip+0x1a78849]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x209ba0f: mov    esi,DWORD PTR [r15]
    0x209ba12: mov    rdi,rbp
    0x209ba15: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x209ba1a: cmp    eax,0xffffffff
    0x209ba1d: je     209ba98
    0x209ba1f: mov    r15d,DWORD PTR [r15]
    0x209ba22: mov    rdi,r14
    0x209ba25: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209ba2a: lea    r12,[rsp+0x10]
    0x209ba2f: mov    rdi,r12
    0x209ba32: mov    rsi,rbp
    0x209ba35: mov    edx,r15d
    0x209ba38: mov    ecx,eax
    0x209ba3a: call   1eb2780 <GameCore::AI::Diplomatic::DealValue(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes) const@plt>
    0x209ba3f: lea    r15,[rsp+0x8]
    0x209ba44: xor    ebp,ebp
    0x209ba46: xor    esi,esi
    0x209ba48: mov    rdi,r15
    0x209ba4b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209ba50: mov    rdi,r12
    0x209ba53: mov    rsi,r15
    0x209ba56: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x209ba5b: test   al,al
    0x209ba5d: je     209ba9a
    0x209ba5f: mov    rdi,rbx
    0x209ba62: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209ba67: mov    rbx,rax
    0x209ba6a: mov    rdi,r14
    0x209ba6d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209ba72: mov    QWORD PTR [rsp],0x0
    0x209ba7a: mov    edx,0x73b8c966
    0x209ba7f: xor    ecx,ecx
    0x209ba81: xor    r8d,r8d
    0x209ba84: mov    r9d,0xffffffff
    0x209ba8a: mov    rdi,rbx
    0x209ba8d: mov    esi,eax
    0x209ba8f: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x209ba94: mov    ebp,eax
    0x209ba96: jmp    209ba9a
    0x209ba98: xor    ebp,ebp
    0x209ba9a: mov    eax,ebp
    0x209ba9c: add    rsp,0x20
    0x209baa0: pop    rbx
    0x209baa1: pop    r12
    0x209baa3: pop    r14
    0x209baa5: pop    r15
    0x209baa7: pop    rbp
    0x209baa8: ret
    */
    xp2::unimplemented(0x209b980);
}

// XP2 pending 0x209bab0
bool DiplomaticSupport::ReadyForWar(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209bab0: xor    eax,eax
    0x209bab2: ret
    */
    xp2::unimplemented(0x209bab0);
}

// XP2 pending 0x209bac0
bool DiplomaticSupport::CanDeclareFriendship(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209bac0: push   rbp
    0x209bac1: push   r15
    0x209bac3: push   r14
    0x209bac5: push   r13
    0x209bac7: push   r12
    0x209bac9: push   rbx
    0x209baca: sub    rsp,0x18
    0x209bace: mov    r15,rdx
    0x209bad1: mov    r14,rsi
    0x209bad4: mov    rdi,r14
    0x209bad7: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209badc: mov    r12,rax
    0x209badf: mov    r13,QWORD PTR [rip+0x1a7fbb2]        # 3b1b698 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FRIENDSHIP-0xe52e0>
    0x209bae6: mov    ebx,DWORD PTR [r13+0x0]
    0x209baea: mov    rdi,r15
    0x209baed: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209baf2: xor    ebp,ebp
    0x209baf4: mov    ecx,0x0
    0x209baf9: mov    r8d,0x0
    0x209baff: mov    r9d,0x0
    0x209bb05: mov    rdi,r12
    0x209bb08: mov    esi,ebx
    0x209bb0a: mov    edx,eax
    0x209bb0c: push   0x1
    0x209bb0e: push   0x0
    0x209bb10: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x209bb15: add    rsp,0x10
    0x209bb19: test   al,al
    0x209bb1b: je     209bbfb
    0x209bb21: mov    rdi,r14
    0x209bb24: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x209bb29: mov    rbx,rax
    0x209bb2c: mov    rdi,r15
    0x209bb2f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209bb34: mov    edx,DWORD PTR [r13+0x0]
    0x209bb38: mov    rdi,rbx
    0x209bb3b: mov    esi,eax
    0x209bb3d: call   1e20400 <GameCore::AI::Diplomatic::GetPartnerActionClosed(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x209bb42: test   al,al
    0x209bb44: je     209bb4d
    0x209bb46: xor    ebp,ebp
    0x209bb48: jmp    209bbfb
    0x209bb4d: mov    rdi,r15
    0x209bb50: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x209bb55: test   al,al
    0x209bb57: je     209bb9a
    0x209bb59: mov    rdi,r14
    0x209bb5c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209bb61: mov    rbx,rax
    0x209bb64: mov    rdi,r15
    0x209bb67: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209bb6c: mov    rdi,rbx
    0x209bb6f: mov    esi,eax
    0x209bb71: call   1f6f310 <GameCore::Player::Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x209bb76: mov    ebx,eax
    0x209bb78: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x209bb7d: mov    rdi,rax
    0x209bb80: call   1f4dc70 <GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() const@plt>
    0x209bb85: mov    ebp,eax
    0x209bb87: add    ebp,ebx
    0x209bb89: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x209bb8e: mov    rdi,rax
    0x209bb91: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x209bb96: cmp    ebp,eax
    0x209bb98: jg     209bb46
    0x209bb9a: mov    rdi,r14
    0x209bb9d: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x209bba2: mov    rdi,rax
    0x209bba5: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x209bbaa: mov    rbx,rax
    0x209bbad: mov    rdi,r15
    0x209bbb0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209bbb5: mov    rdi,rbx
    0x209bbb8: mov    esi,eax
    0x209bbba: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x209bbbf: mov    edx,DWORD PTR [r13+0x0]
    0x209bbc3: lea    rbx,[rsp+0x10]
    0x209bbc8: xor    ecx,ecx
    0x209bbca: xor    r8d,r8d
    0x209bbcd: xor    r9d,r9d
    0x209bbd0: mov    rdi,rbx
    0x209bbd3: mov    rsi,rax
    0x209bbd6: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x209bbdb: lea    rbp,[rsp+0x8]
    0x209bbe0: xor    esi,esi
    0x209bbe2: mov    rdi,rbp
    0x209bbe5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209bbea: mov    rdi,rbx
    0x209bbed: mov    rsi,rbp
    0x209bbf0: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x209bbf5: mov    ebp,eax
    0x209bbf7: xor    bpl,0x1
    0x209bbfb: mov    eax,ebp
    0x209bbfd: add    rsp,0x18
    0x209bc01: pop    rbx
    0x209bc02: pop    r12
    0x209bc04: pop    r13
    0x209bc06: pop    r14
    0x209bc08: pop    r15
    0x209bc0a: pop    rbp
    0x209bc0b: ret
    */
    xp2::unimplemented(0x209bac0);
}

// XP2 pending 0x209bc10
bool DiplomaticSupport::CanOfferAlliance(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209bc10: push   rbp
    0x209bc11: push   r15
    0x209bc13: push   r14
    0x209bc15: push   r13
    0x209bc17: push   r12
    0x209bc19: push   rbx
    0x209bc1a: sub    rsp,0x48
    0x209bc1e: mov    r14,rdx
    0x209bc21: mov    QWORD PTR [rsp+0x8],rsi
    0x209bc26: mov    rdi,r14
    0x209bc29: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x209bc2e: test   al,al
    0x209bc30: je     209bc79
    0x209bc32: mov    rdi,QWORD PTR [rsp+0x8]
    0x209bc37: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209bc3c: mov    rbx,rax
    0x209bc3f: mov    rdi,r14
    0x209bc42: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209bc47: mov    rdi,rbx
    0x209bc4a: mov    esi,eax
    0x209bc4c: call   1f6f310 <GameCore::Player::Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x209bc51: mov    ebx,eax
    0x209bc53: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x209bc58: mov    rdi,rax
    0x209bc5b: call   1f4dc70 <GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() const@plt>
    0x209bc60: mov    ebp,eax
    0x209bc62: add    ebp,ebx
    0x209bc64: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x209bc69: mov    rdi,rax
    0x209bc6c: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x209bc71: cmp    ebp,eax
    0x209bc73: jg     209be31
    0x209bc79: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x209bc7e: mov    rbp,rax
    0x209bc81: mov    rdi,rbp
    0x209bc84: call   1ed6ca0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::begin() const@plt>
    0x209bc89: mov    rbx,rax
    0x209bc8c: mov    rdi,rbp
    0x209bc8f: call   1f681e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::end() const@plt>
    0x209bc94: mov    QWORD PTR [rsp+0x18],rax
    0x209bc99: cmp    rbx,rax
    0x209bc9c: je     209be31
    0x209bca2: mov    r13d,0xffffffff
    0x209bca8: nop    DWORD PTR [rax+rax*1+0x0]
    0x209bcb0: mov    rdi,QWORD PTR [rbx]
    0x209bcb3: call   1e494d0 <GameCore::Definition::Alliance::GetCollectionIndex() const@plt>
    0x209bcb8: mov    rdi,QWORD PTR [rbx]
    0x209bcbb: call   1f88cc0 <GameCore::Definition::Alliance::GetActionCollection() const@plt>
    0x209bcc0: mov    r12,rax
    0x209bcc3: mov    rdi,r12
    0x209bcc6: call   1e87450 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x209bccb: mov    rbp,rax
    0x209bcce: mov    rdi,r12
    0x209bcd1: call   1ea8c50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x209bcd6: cmp    rbp,rax
    0x209bcd9: je     209bce7
    0x209bcdb: mov    rdi,QWORD PTR [rbp+0x0]
    0x209bcdf: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x209bce4: mov    r13d,eax
    0x209bce7: cmp    r13d,0xffffffff
    0x209bceb: je     209be22
    0x209bcf1: mov    rdi,QWORD PTR [rsp+0x8]
    0x209bcf6: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209bcfb: mov    rbp,rax
    0x209bcfe: mov    rdi,r14
    0x209bd01: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209bd06: mov    ecx,0x0
    0x209bd0b: mov    r8d,0x0
    0x209bd11: mov    r9d,0x0
    0x209bd17: mov    rdi,rbp
    0x209bd1a: mov    esi,r13d
    0x209bd1d: mov    edx,eax
    0x209bd1f: push   0x1
    0x209bd21: push   0x0
    0x209bd23: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x209bd28: add    rsp,0x10
    0x209bd2c: test   al,al
    0x209bd2e: je     209be22
    0x209bd34: mov    rdi,r14
    0x209bd37: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x209bd3c: mov    cl,0x1
    0x209bd3e: mov    DWORD PTR [rsp+0x4],ecx
    0x209bd42: test   al,al
    0x209bd44: jne    209be39
    0x209bd4a: mov    rdi,r14
    0x209bd4d: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x209bd52: mov    rdi,rax
    0x209bd55: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x209bd5a: mov    rbp,rax
    0x209bd5d: mov    r12,QWORD PTR [rsp+0x8]
    0x209bd62: mov    rdi,r12
    0x209bd65: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209bd6a: mov    rdi,rbp
    0x209bd6d: mov    esi,eax
    0x209bd6f: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x209bd74: xor    ecx,ecx
    0x209bd76: xor    r8d,r8d
    0x209bd79: mov    r9d,0x1
    0x209bd7f: lea    rbp,[rsp+0x10]
    0x209bd84: mov    rdi,rbp
    0x209bd87: mov    rsi,rax
    0x209bd8a: mov    edx,r13d
    0x209bd8d: call   1f073d0 <GameCore::AI::DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x209bd92: mov    esi,0x1
    0x209bd97: mov    r15,r14
    0x209bd9a: lea    r14,[rsp+0x38]
    0x209bd9f: mov    rdi,r14
    0x209bda2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209bda7: mov    rax,QWORD PTR [rip+0x1a70c52]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x209bdae: mov    edx,DWORD PTR [rax]
    0x209bdb0: lea    rbp,[rsp+0x40]
    0x209bdb5: mov    rdi,rbp
    0x209bdb8: mov    rsi,r14
    0x209bdbb: mov    r14,r15
    0x209bdbe: mov    rcx,r12
    0x209bdc1: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x209bdc6: lea    r15,[rsp+0x30]
    0x209bdcb: mov    rdi,r15
    0x209bdce: lea    rsi,[rsp+0x10]
    0x209bdd3: mov    rdx,rbp
    0x209bdd6: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x209bddb: mov    rdi,r12
    0x209bdde: call   1ee1290 <GameCore::Player::Instance::GetEconomicAI() const@plt>
    0x209bde3: mov    rbp,rax
    0x209bde6: lea    r12,[rsp+0x28]
    0x209bdeb: mov    rdi,r12
    0x209bdee: mov    rsi,r15
    0x209bdf1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x209bdf6: lea    r15,[rsp+0x20]
    0x209bdfb: mov    rdi,r15
    0x209bdfe: movss  xmm0,DWORD PTR [rip+0xd6054e]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x209be06: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x209be0b: mov    edx,0x2
    0x209be10: mov    rdi,rbp
    0x209be13: mov    rsi,r12
    0x209be16: mov    rcx,r15
    0x209be19: call   1fa7f40 <GameCore::AI::Economic::CanAfford(FixedPointT<8u>, GameCore::AI::Economic::SAVINGS_TYPE, FixedPointT<8u>) const@plt>
    0x209be1e: test   al,al
    0x209be20: jne    209be39
    0x209be22: add    rbx,0x8
    0x209be26: cmp    QWORD PTR [rsp+0x18],rbx
    0x209be2b: jne    209bcb0
    0x209be31: mov    DWORD PTR [rsp+0x4],0x0
    0x209be39: mov    eax,DWORD PTR [rsp+0x4]
    0x209be3d: add    rsp,0x48
    0x209be41: pop    rbx
    0x209be42: pop    r12
    0x209be44: pop    r13
    0x209be46: pop    r14
    0x209be48: pop    r15
    0x209be4a: pop    rbp
    0x209be4b: ret
    */
    xp2::unimplemented(0x209bc10);
}

// XP2 pending 0x209be50
bool DiplomaticSupport::DeclaredFriend(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209be50: push   r14
    0x209be52: push   rbx
    0x209be53: push   rax
    0x209be54: mov    r14,rdx
    0x209be57: mov    rdi,rsi
    0x209be5a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209be5f: mov    rbx,rax
    0x209be62: mov    rdi,r14
    0x209be65: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209be6a: mov    rdi,rbx
    0x209be6d: mov    esi,eax
    0x209be6f: add    rsp,0x8
    0x209be73: pop    rbx
    0x209be74: pop    r14
    0x209be76: jmp    1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x209be50);
}

// XP2 pending 0x209be80
bool DiplomaticSupport::HasMaxInfluence(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209be80: push   rbp
    0x209be81: push   rbx
    0x209be82: push   rax
    0x209be83: mov    rbx,rsi
    0x209be86: mov    rdi,rdx
    0x209be89: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x209be8e: mov    rdi,rax
    0x209be91: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x209be96: mov    ebp,eax
    0x209be98: mov    rdi,rbx
    0x209be9b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209bea0: cmp    ebp,eax
    0x209bea2: sete   al
    0x209bea5: add    rsp,0x8
    0x209bea9: pop    rbx
    0x209beaa: pop    rbp
    0x209beab: ret
    */
    xp2::unimplemented(0x209be80);
}

// XP2 pending 0x209beb0
bool DiplomaticSupport::NotMaxInfluence(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209beb0: push   rbp
    0x209beb1: push   rbx
    0x209beb2: push   rax
    0x209beb3: mov    rbx,rsi
    0x209beb6: mov    rdi,rdx
    0x209beb9: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x209bebe: mov    rdi,rax
    0x209bec1: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x209bec6: mov    ebp,eax
    0x209bec8: mov    rdi,rbx
    0x209becb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209bed0: cmp    ebp,eax
    0x209bed2: setne  al
    0x209bed5: add    rsp,0x8
    0x209bed9: pop    rbx
    0x209beda: pop    rbp
    0x209bedb: ret
    */
    xp2::unimplemented(0x209beb0);
}

// XP2 pending 0x209bee0
bool DiplomaticSupport::GoToWar(GameCore::Player::Instance & diplo, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209bee0: push   rbp
    0x209bee1: push   r15
    0x209bee3: push   r14
    0x209bee5: push   r13
    0x209bee7: push   r12
    0x209bee9: push   rbx
    0x209beea: sub    rsp,0x28
    0x209beee: mov    r14,rdx
    0x209bef1: mov    r15,rsi
    0x209bef4: mov    rdi,r15
    0x209bef7: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x209befc: mov    r12,rax
    0x209beff: mov    rdi,r14
    0x209bf02: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209bf07: mov    ebp,eax
    0x209bf09: lea    r13,[rsp+0x20]
    0x209bf0e: mov    rdi,r13
    0x209bf11: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x209bf16: xor    ebx,ebx
    0x209bf18: xor    edx,edx
    0x209bf1a: mov    r8d,0x5
    0x209bf20: mov    rdi,r12
    0x209bf23: mov    esi,ebp
    0x209bf25: mov    rcx,r13
    0x209bf28: call   1ec3430 <GameCore::AI::Military::HasActiveOperationAgainst(GameCore::PlayerTypes, bool, GameCore::PlotCoord, int) const@plt>
    0x209bf2d: test   al,al
    0x209bf2f: jne    209c180
    0x209bf35: lea    rbx,[rsp+0x8]
    0x209bf3a: mov    rdi,rbx
    0x209bf3d: call   1e146e0 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x209bf42: mov    esi,0x14
    0x209bf47: mov    rdi,rbx
    0x209bf4a: call   1e44ee0 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x209bf4f: mov    rsi,QWORD PTR [rip+0x1a7038a]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x209bf56: lea    rdi,[rsp+0x8]
    0x209bf5b: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x209bf60: mov    rsi,QWORD PTR [rip+0x1a782f1]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x209bf67: lea    rdi,[rsp+0x8]
    0x209bf6c: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x209bf71: mov    rsi,QWORD PTR [rip+0x1a73b78]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x209bf78: lea    rdi,[rsp+0x8]
    0x209bf7d: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x209bf82: mov    rsi,QWORD PTR [rip+0x1a85ee7]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x209bf89: lea    rdi,[rsp+0x8]
    0x209bf8e: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x209bf93: mov    rsi,QWORD PTR [rip+0x1a6ee1e]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x209bf9a: lea    rdi,[rsp+0x8]
    0x209bf9f: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x209bfa4: mov    rsi,QWORD PTR [rip+0x1a7d425]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x209bfab: lea    rdi,[rsp+0x8]
    0x209bfb0: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x209bfb5: mov    rsi,QWORD PTR [rip+0x1a77854]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x209bfbc: lea    rdi,[rsp+0x8]
    0x209bfc1: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x209bfc6: mov    rsi,QWORD PTR [rip+0x1a74c2b]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x209bfcd: lea    rdi,[rsp+0x8]
    0x209bfd2: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x209bfd7: mov    rsi,QWORD PTR [rip+0x1a6acc2]        # 3b06ca0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR-0xf9d4c>
    0x209bfde: lea    rdi,[rsp+0x8]
    0x209bfe3: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x209bfe8: mov    rsi,QWORD PTR [rip+0x1a851b1]        # 3b211a0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION-0xdf850>
    0x209bfef: lea    rdi,[rsp+0x8]
    0x209bff4: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x209bff9: mov    rsi,QWORD PTR [rip+0x1a80560]        # 3b1c560 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR-0xe4494>
    0x209c000: lea    rdi,[rsp+0x8]
    0x209c005: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x209c00a: mov    rdi,r15
    0x209c00d: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x209c012: mov    rbx,rax
    0x209c015: mov    rdi,r14
    0x209c018: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c01d: lea    rsi,[rsp+0x8]
    0x209c022: mov    ecx,0x1
    0x209c027: xor    r8d,r8d
    0x209c02a: xor    r9d,r9d
    0x209c02d: mov    rdi,rbx
    0x209c030: mov    edx,eax
    0x209c032: call   1f60510 <GameCore::AI::Diplomatic::GetBestAction(Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::PlayerTypes, bool, bool, FixedPointT<8u>*) const@plt>
    0x209c037: mov    r12d,eax
    0x209c03a: mov    rdi,r15
    0x209c03d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209c042: mov    rbx,rax
    0x209c045: mov    rdi,r14
    0x209c048: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c04d: mov    QWORD PTR [rsp],0x0
    0x209c055: mov    ebp,0x73b8c966
    0x209c05a: mov    edx,0x73b8c966
    0x209c05f: xor    ecx,ecx
    0x209c061: xor    r8d,r8d
    0x209c064: mov    r9d,0xffffffff
    0x209c06a: mov    rdi,rbx
    0x209c06d: mov    esi,eax
    0x209c06f: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x209c074: test   al,al
    0x209c076: mov    r13d,0x4396d725
    0x209c07c: cmove  ebp,r13d
    0x209c080: mov    rax,QWORD PTR [rip+0x1a70259]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x209c087: cmp    r12d,DWORD PTR [rax]
    0x209c08a: je     209c14c
    0x209c090: mov    r13d,0x73b8c966
    0x209c096: mov    rax,QWORD PTR [rip+0x1a781bb]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x209c09d: cmp    r12d,DWORD PTR [rax]
    0x209c0a0: je     209c14c
    0x209c0a6: mov    r13d,0x9e5f2ae
    0x209c0ac: mov    rax,QWORD PTR [rip+0x1a73a3d]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x209c0b3: cmp    r12d,DWORD PTR [rax]
    0x209c0b6: je     209c14c
    0x209c0bc: mov    r13d,0xfff75c0e
    0x209c0c2: mov    rax,QWORD PTR [rip+0x1a85da7]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x209c0c9: cmp    r12d,DWORD PTR [rax]
    0x209c0cc: je     209c14c
    0x209c0ce: mov    r13d,0x75729ccc
    0x209c0d4: mov    rax,QWORD PTR [rip+0x1a6ecdd]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x209c0db: cmp    r12d,DWORD PTR [rax]
    0x209c0de: je     209c14c
    0x209c0e0: mov    r13d,0x114b1c94
    0x209c0e6: mov    rax,QWORD PTR [rip+0x1a7d2e3]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x209c0ed: cmp    r12d,DWORD PTR [rax]
    0x209c0f0: je     209c14c
    0x209c0f2: mov    r13d,0x21d37fe8
    0x209c0f8: mov    rax,QWORD PTR [rip+0x1a77711]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x209c0ff: cmp    r12d,DWORD PTR [rax]
    0x209c102: je     209c14c
    0x209c104: mov    r13d,0x4599ae3f
    0x209c10a: mov    rax,QWORD PTR [rip+0x1a74ae7]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x209c111: cmp    r12d,DWORD PTR [rax]
    0x209c114: je     209c14c
    0x209c116: mov    r13d,0xd75800ed
    0x209c11c: mov    rax,QWORD PTR [rip+0x1a6ab7d]        # 3b06ca0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR-0xf9d4c>
    0x209c123: cmp    r12d,DWORD PTR [rax]
    0x209c126: je     209c14c
    0x209c128: mov    r13d,0x38eb3cec
    0x209c12e: mov    rax,QWORD PTR [rip+0x1a8506b]        # 3b211a0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION-0xdf850>
    0x209c135: cmp    r12d,DWORD PTR [rax]
    0x209c138: je     209c14c
    0x209c13a: mov    r13d,0xab59e8ec
    0x209c140: mov    rax,QWORD PTR [rip+0x1a80419]        # 3b1c560 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR-0xe4494>
    0x209c147: cmp    r12d,DWORD PTR [rax]
    0x209c14a: jne    209c191
    0x209c14c: mov    rdi,r15
    0x209c14f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c154: mov    ebx,eax
    0x209c156: mov    rdi,r14
    0x209c159: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c15e: xor    ecx,ecx
    0x209c160: mov    edi,ebx
    0x209c162: mov    esi,eax
    0x209c164: mov    edx,r13d
    0x209c167: call   1e5d950 <GameCore::Diplomacy::Action::SetWarState::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::WarTypes, bool)@plt>
    0x209c16c: mov    rdi,rax
    0x209c16f: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x209c174: lea    rdi,[rsp+0x8]
    0x209c179: call   1f82b10 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x209c17e: mov    bl,0x1
    0x209c180: mov    eax,ebx
    0x209c182: add    rsp,0x28
    0x209c186: pop    rbx
    0x209c187: pop    r12
    0x209c189: pop    r13
    0x209c18b: pop    r14
    0x209c18d: pop    r15
    0x209c18f: pop    rbp
    0x209c190: ret
    0x209c191: mov    rdi,r15
    0x209c194: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c199: mov    ebx,eax
    0x209c19b: mov    rdi,r14
    0x209c19e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c1a3: xor    ecx,ecx
    0x209c1a5: mov    edi,ebx
    0x209c1a7: mov    esi,eax
    0x209c1a9: mov    edx,ebp
    0x209c1ab: call   1e5d950 <GameCore::Diplomacy::Action::SetWarState::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::WarTypes, bool)@plt>
    0x209c1b0: mov    rdi,rax
    0x209c1b3: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x209c1b8: jmp    209c174
    0x209c1ba: jmp    209c1c0
    0x209c1bc: jmp    209c1c0
    0x209c1be: jmp    209c1c0
    0x209c1c0: mov    rbx,rax
    0x209c1c3: lea    rdi,[rsp+0x8]
    0x209c1c8: call   1f82b10 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x209c1cd: mov    rdi,rbx
    0x209c1d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x209bee0);
}

// XP2 pending 0x209c1e0
bool DiplomaticSupport::MakePeace(GameCore::Player::Instance & diplo, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209c1e0: push   rbp
    0x209c1e1: push   rbx
    0x209c1e2: push   rax
    0x209c1e3: mov    rbx,rdx
    0x209c1e6: mov    rdi,rsi
    0x209c1e9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c1ee: mov    ebp,eax
    0x209c1f0: mov    rdi,rbx
    0x209c1f3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c1f8: mov    edx,0xffffffff
    0x209c1fd: xor    ecx,ecx
    0x209c1ff: mov    edi,ebp
    0x209c201: mov    esi,eax
    0x209c203: call   1e5d950 <GameCore::Diplomacy::Action::SetWarState::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::WarTypes, bool)@plt>
    0x209c208: mov    rdi,rax
    0x209c20b: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x209c210: mov    al,0x1
    0x209c212: add    rsp,0x8
    0x209c216: pop    rbx
    0x209c217: pop    rbp
    0x209c218: ret
    */
    xp2::unimplemented(0x209c1e0);
}

// XP2 pending 0x209c220
bool DiplomaticSupport::OnDenouncePlayer(GameCore::Player::Instance & diplo, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209c220: push   rbp
    0x209c221: push   r15
    0x209c223: push   r14
    0x209c225: push   r13
    0x209c227: push   r12
    0x209c229: push   rbx
    0x209c22a: sub    rsp,0x48
    0x209c22e: mov    r14,rdx
    0x209c231: mov    r15,rsi
    0x209c234: mov    rdi,r15
    0x209c237: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209c23c: mov    rbp,rax
    0x209c23f: mov    rax,QWORD PTR [rip+0x1a756d2]        # 3b11918 <GameCore::AI::INDEX_DIPLOACTION_DENOUNCE-0xef06c>
    0x209c246: mov    ebx,DWORD PTR [rax]
    0x209c248: mov    rdi,r14
    0x209c24b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c250: xor    r12d,r12d
    0x209c253: mov    ecx,0x0
    0x209c258: mov    r8d,0x0
    0x209c25e: mov    r9d,0x0
    0x209c264: mov    rdi,rbp
    0x209c267: mov    esi,ebx
    0x209c269: mov    edx,eax
    0x209c26b: push   0x1
    0x209c26d: push   0x0
    0x209c26f: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x209c274: add    rsp,0x10
    0x209c278: test   al,al
    0x209c27a: je     209c46c
    0x209c280: mov    rdi,r15
    0x209c283: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c288: mov    ebx,eax
    0x209c28a: mov    rdi,r14
    0x209c28d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c292: mov    edx,0x2
    0x209c297: mov    edi,ebx
    0x209c299: mov    esi,eax
    0x209c29b: call   1e05e40 <GameCore::Diplomacy::Manager::HasPendingSessionStatements(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection)@plt>
    0x209c2a0: test   al,al
    0x209c2a2: je     209c2ac
    0x209c2a4: xor    r12d,r12d
    0x209c2a7: jmp    209c46c
    0x209c2ac: lea    rdi,[rsp+0x8]
    0x209c2b1: call   1f72dd0 <GameCore::Diplomacy::AI::AiStateInformation::AiStateInformation()@plt>
    0x209c2b6: mov    DWORD PTR [rsp+0x8],0x1
    0x209c2be: mov    rdi,rsp
    0x209c2c1: xor    esi,esi
    0x209c2c3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209c2c8: mov    rdi,r15
    0x209c2cb: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209c2d0: mov    rdi,rax
    0x209c2d3: call   1f49a30 <GameCore::Player::Diplomacy::GetBlackboard() const@plt>
    0x209c2d8: mov    rbx,rax
    0x209c2db: mov    QWORD PTR [rsp+0x28],r14
    0x209c2e0: mov    rdi,r14
    0x209c2e3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c2e8: mov    rdi,rbx
    0x209c2eb: mov    esi,eax
    0x209c2ed: call   1e45370 <GameCore::Player::DiplomacyBlackboard::GetAllDiplomaticModifiersFrom(GameCore::PlayerTypes) const@plt>
    0x209c2f2: mov    rbx,rax
    0x209c2f5: mov    rdi,rbx
    0x209c2f8: call   1ed9090 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> >, true, true>::begin() const@plt>
    0x209c2fd: mov    QWORD PTR [rsp+0x20],rax
    0x209c302: mov    rdi,rbx
    0x209c305: call   1f3f9c0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> >, true, true>::end() const@plt>
    0x209c30a: mov    QWORD PTR [rsp+0x18],rax
    0x209c30f: lea    rdi,[rsp+0x20]
    0x209c314: lea    rsi,[rsp+0x18]
    0x209c319: call   1f107e0 <bool eastl::operator!=<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const*, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const*, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const*, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const&> const&)@plt>
    0x209c31e: test   al,al
    0x209c320: je     209c415
    0x209c326: lea    r14,[rsp+0x20]
    0x209c32b: lea    r12,[rsp+0x38]
    0x209c330: mov    rbx,rsp
    0x209c333: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209c340: mov    rdi,r14
    0x209c343: call   1f83b00 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const*, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const&>::operator*() const@plt>
    0x209c348: mov    rbp,rax
    0x209c34b: cmp    DWORD PTR [rsp+0xc],0xffffffff
    0x209c350: je     209c376
    0x209c352: lea    rsi,[rbp+0x8]
    0x209c356: lea    r13,[rsp+0x30]
    0x209c35b: mov    rdi,r13
    0x209c35e: call   1faf620 <GameCore::Player::DiplomaticModifierTracker::Value() const@plt>
    0x209c363: mov    rdi,r13
    0x209c366: mov    rsi,rbx
    0x209c369: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x209c36e: test   al,al
    0x209c370: je     209c3f8
    0x209c376: mov    rsi,rbp
    0x209c379: add    rsi,0x8
    0x209c37d: mov    rdi,r12
    0x209c380: call   1faf620 <GameCore::Player::DiplomaticModifierTracker::Value() const@plt>
    0x209c385: mov    rdi,rbx
    0x209c388: mov    rsi,r12
    0x209c38b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x209c390: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x209c395: mov    rdi,rax
    0x209c398: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x209c39d: mov    rdi,rax
    0x209c3a0: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x209c3a5: mov    edx,DWORD PTR [rbp+0x0]
    0x209c3a8: mov    rdi,r12
    0x209c3ab: mov    rsi,rax
    0x209c3ae: call   1f56720 <GameEffects::ModifierSystem::GetModifier(int) const@plt>
    0x209c3b3: mov    rdi,QWORD PTR [rsp+0x38]
    0x209c3b8: test   rdi,rdi
    0x209c3bb: je     209c3f0
    0x209c3bd: mov    rax,QWORD PTR [rdi]
    0x209c3c0: call   QWORD PTR [rax+0x20]
    0x209c3c3: mov    rdi,QWORD PTR [rax]
    0x209c3c6: mov    rax,QWORD PTR [rdi]
    0x209c3c9: call   QWORD PTR [rax+0x10]
    0x209c3cc: mov    rdi,rax
    0x209c3cf: add    rdi,0x1
    0x209c3d3: test   BYTE PTR [rax],0x1
    0x209c3d6: cmovne rdi,QWORD PTR [rax+0x10]
    0x209c3db: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209c3e0: mov    DWORD PTR [rsp+0xc],eax
    0x209c3e4: jmp    209c3f0
    0x209c3e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x209c3f0: mov    rdi,r12
    0x209c3f3: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x209c3f8: mov    rdi,r14
    0x209c3fb: call   1e6c450 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const*, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const&>::operator++()@plt>
    0x209c400: mov    rdi,r14
    0x209c403: lea    rsi,[rsp+0x18]
    0x209c408: call   1f107e0 <bool eastl::operator!=<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const*, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const*, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const*, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const&> const&)@plt>
    0x209c40d: test   al,al
    0x209c40f: jne    209c340
    0x209c415: mov    rdi,r15
    0x209c418: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c41d: mov    ebx,eax
    0x209c41f: mov    rbp,QWORD PTR [rsp+0x28]
    0x209c424: mov    rdi,rbp
    0x209c427: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c42c: lea    rcx,[rsp+0x8]
    0x209c431: mov    edx,0x1
    0x209c436: mov    edi,ebx
    0x209c438: mov    esi,eax
    0x209c43a: call   1ef8890 <GameCore::Diplomacy::Action::SetDenounced::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, bool, GameCore::Diplomacy::AI::AiStateInformation const*)@plt>
    0x209c43f: mov    rdi,rax
    0x209c442: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x209c447: mov    rdi,r15
    0x209c44a: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x209c44f: mov    rbx,rax
    0x209c452: mov    rdi,rbp
    0x209c455: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c45a: mov    edx,0x1
    0x209c45f: mov    rdi,rbx
    0x209c462: mov    esi,eax
    0x209c464: call   1fb9560 <GameCore::AI::Military::PrepareForWarWith(GameCore::PlayerTypes, bool)@plt>
    0x209c469: mov    r12b,0x1
    0x209c46c: mov    eax,r12d
    0x209c46f: add    rsp,0x48
    0x209c473: pop    rbx
    0x209c474: pop    r12
    0x209c476: pop    r13
    0x209c478: pop    r14
    0x209c47a: pop    r15
    0x209c47c: pop    rbp
    0x209c47d: ret
    0x209c47e: mov    rbx,rax
    0x209c481: lea    rdi,[rsp+0x38]
    0x209c486: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x209c48b: mov    rdi,rbx
    0x209c48e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x209c220);
}

// XP2 pending 0x209c4a0
bool DiplomaticSupport::OnDeclareFriendship(GameCore::Player::Instance & diplo, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209c4a0: push   rbp
    0x209c4a1: push   r15
    0x209c4a3: push   r14
    0x209c4a5: push   rbx
    0x209c4a6: push   rax
    0x209c4a7: mov    r14,rdx
    0x209c4aa: mov    r15,rsi
    0x209c4ad: mov    rdi,r15
    0x209c4b0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209c4b5: mov    rbx,rax
    0x209c4b8: mov    rax,QWORD PTR [rip+0x1a7f1d9]        # 3b1b698 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FRIENDSHIP-0xe52e0>
    0x209c4bf: mov    ebp,DWORD PTR [rax]
    0x209c4c1: mov    rdi,r14
    0x209c4c4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c4c9: mov    ecx,0x0
    0x209c4ce: mov    r8d,0x0
    0x209c4d4: mov    r9d,0x0
    0x209c4da: mov    rdi,rbx
    0x209c4dd: mov    esi,ebp
    0x209c4df: mov    edx,eax
    0x209c4e1: push   0x1
    0x209c4e3: push   0x0
    0x209c4e5: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x209c4ea: add    rsp,0x10
    0x209c4ee: test   al,al
    0x209c4f0: je     209c56e
    0x209c4f2: mov    rdi,r15
    0x209c4f5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c4fa: mov    ebx,eax
    0x209c4fc: mov    rdi,r14
    0x209c4ff: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c504: mov    edx,0x2
    0x209c509: mov    edi,ebx
    0x209c50b: mov    esi,eax
    0x209c50d: call   1e05e40 <GameCore::Diplomacy::Manager::HasPendingSessionStatements(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection)@plt>
    0x209c512: test   al,al
    0x209c514: jne    209c56e
    0x209c516: mov    rdi,r15
    0x209c519: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c51e: mov    ebx,eax
    0x209c520: mov    rdi,r14
    0x209c523: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c528: mov    edx,0x1
    0x209c52d: xor    ecx,ecx
    0x209c52f: mov    edi,ebx
    0x209c531: mov    esi,eax
    0x209c533: call   1e50e90 <GameCore::Diplomacy::Action::SetFriend::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, bool, bool)@plt>
    0x209c538: mov    rdi,rax
    0x209c53b: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x209c540: mov    rdi,r15
    0x209c543: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x209c548: mov    rbx,rax
    0x209c54b: mov    rdi,r14
    0x209c54e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c553: mov    ebp,eax
    0x209c555: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x209c55a: mov    rdi,rax
    0x209c55d: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x209c562: mov    rdi,rbx
    0x209c565: mov    esi,ebp
    0x209c567: mov    edx,eax
    0x209c569: call   1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    0x209c56e: xor    eax,eax
    0x209c570: add    rsp,0x8
    0x209c574: pop    rbx
    0x209c575: pop    r14
    0x209c577: pop    r15
    0x209c579: pop    rbp
    0x209c57a: ret
    */
    xp2::unimplemented(0x209c4a0);
}

// XP2 pending 0x209c580
bool DiplomaticSupport::OnOfferAlliance(GameCore::Player::Instance & diplo, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x209c580: push   rbp
    0x209c581: push   r15
    0x209c583: push   r14
    0x209c585: push   r13
    0x209c587: push   r12
    0x209c589: push   rbx
    0x209c58a: sub    rsp,0x58
    0x209c58e: mov    r14,rdx
    0x209c591: mov    r15,rsi
    0x209c594: mov    rdi,r15
    0x209c597: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209c59c: mov    rbx,rax
    0x209c59f: mov    rax,QWORD PTR [rip+0x1a8591a]        # 3b21ec0 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE-0xdeab4>
    0x209c5a6: mov    ebp,DWORD PTR [rax]
    0x209c5a8: mov    rdi,r14
    0x209c5ab: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c5b0: mov    ecx,0x0
    0x209c5b5: mov    r8d,0x0
    0x209c5bb: mov    r9d,0x0
    0x209c5c1: mov    rdi,rbx
    0x209c5c4: mov    esi,ebp
    0x209c5c6: mov    edx,eax
    0x209c5c8: push   0x1
    0x209c5ca: push   0x0
    0x209c5cc: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x209c5d1: add    rsp,0x10
    0x209c5d5: test   al,al
    0x209c5d7: je     209c8e9
    0x209c5dd: mov    rdi,r15
    0x209c5e0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c5e5: mov    ebx,eax
    0x209c5e7: mov    rdi,r14
    0x209c5ea: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c5ef: mov    edx,0x2
    0x209c5f4: mov    edi,ebx
    0x209c5f6: mov    esi,eax
    0x209c5f8: call   1e05e40 <GameCore::Diplomacy::Manager::HasPendingSessionStatements(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection)@plt>
    0x209c5fd: test   al,al
    0x209c5ff: jne    209c8e9
    0x209c605: mov    QWORD PTR [rsp+0x40],r14
    0x209c60a: lea    rdi,[rsp+0x30]
    0x209c60f: xor    esi,esi
    0x209c611: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209c616: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x209c61b: mov    rbx,rax
    0x209c61e: mov    rdi,rbx
    0x209c621: call   1ed6ca0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::begin() const@plt>
    0x209c626: mov    r14,rax
    0x209c629: mov    rdi,rbx
    0x209c62c: call   1f681e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::end() const@plt>
    0x209c631: mov    r13,rax
    0x209c634: cmp    r14,r13
    0x209c637: je     209c8e9
    0x209c63d: mov    QWORD PTR [rsp+0x8],r15
    0x209c642: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x209c64a: lea    r12,[rsp+0x30]
    0x209c64f: mov    QWORD PTR [rsp+0x38],r13
    0x209c654: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209c660: mov    rdi,QWORD PTR [r14]
    0x209c663: call   1e494d0 <GameCore::Definition::Alliance::GetCollectionIndex() const@plt>
    0x209c668: mov    rdi,QWORD PTR [r14]
    0x209c66b: call   1f88cc0 <GameCore::Definition::Alliance::GetActionCollection() const@plt>
    0x209c670: mov    rbp,rax
    0x209c673: mov    rdi,rbp
    0x209c676: call   1e87450 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x209c67b: mov    rbx,rax
    0x209c67e: mov    rdi,rbp
    0x209c681: call   1ea8c50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x209c686: cmp    rbx,rax
    0x209c689: je     209c8a0
    0x209c68f: mov    rdi,QWORD PTR [rbx]
    0x209c692: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x209c697: mov    r15d,eax
    0x209c69a: cmp    r15d,0xffffffff
    0x209c69e: je     209c8a0
    0x209c6a4: mov    rdi,QWORD PTR [rsp+0x8]
    0x209c6a9: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209c6ae: mov    rbx,rax
    0x209c6b1: mov    rbp,QWORD PTR [rsp+0x40]
    0x209c6b6: mov    rdi,rbp
    0x209c6b9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c6be: mov    ecx,0x0
    0x209c6c3: mov    r8d,0x0
    0x209c6c9: mov    r9d,0x0
    0x209c6cf: mov    rdi,rbx
    0x209c6d2: mov    esi,r15d
    0x209c6d5: mov    edx,eax
    0x209c6d7: push   0x1
    0x209c6d9: push   0x0
    0x209c6db: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x209c6e0: add    rsp,0x10
    0x209c6e4: test   al,al
    0x209c6e6: je     209c8a0
    0x209c6ec: mov    rdi,rbp
    0x209c6ef: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x209c6f4: test   al,al
    0x209c6f6: je     209c760
    0x209c6f8: mov    rdi,QWORD PTR [rsp+0x8]
    0x209c6fd: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x209c702: mov    rdi,rax
    0x209c705: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x209c70a: mov    rbx,rax
    0x209c70d: mov    rdi,rbp
    0x209c710: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c715: mov    rdi,rbx
    0x209c718: mov    esi,eax
    0x209c71a: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x209c71f: xor    ecx,ecx
    0x209c721: xor    r8d,r8d
    0x209c724: xor    r9d,r9d
    0x209c727: mov    rbx,rsp
    0x209c72a: mov    rdi,rbx
    0x209c72d: mov    rsi,rax
    0x209c730: mov    edx,r15d
    0x209c733: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x209c738: mov    rdi,rbx
    0x209c73b: mov    rsi,r12
    0x209c73e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x209c743: test   al,al
    0x209c745: je     209c8a0
    0x209c74b: mov    rdi,r12
    0x209c74e: mov    rsi,rsp
    0x209c751: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x209c756: mov    DWORD PTR [rsp+0x4],r15d
    0x209c75b: jmp    209c8a0
    0x209c760: mov    rdi,rbp
    0x209c763: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x209c768: mov    rdi,rax
    0x209c76b: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x209c770: mov    rbx,rax
    0x209c773: mov    r13,QWORD PTR [rsp+0x8]
    0x209c778: mov    rdi,r13
    0x209c77b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c780: mov    rdi,rbx
    0x209c783: mov    esi,eax
    0x209c785: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x209c78a: xor    ecx,ecx
    0x209c78c: xor    r8d,r8d
    0x209c78f: mov    r9d,0x1
    0x209c795: mov    rbx,rsp
    0x209c798: mov    rdi,rbx
    0x209c79b: mov    rsi,rax
    0x209c79e: mov    edx,r15d
    0x209c7a1: call   1f073d0 <GameCore::AI::DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x209c7a6: mov    esi,0x1
    0x209c7ab: lea    rbx,[rsp+0x50]
    0x209c7b0: mov    rdi,rbx
    0x209c7b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209c7b8: mov    rax,QWORD PTR [rip+0x1a70241]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x209c7bf: mov    edx,DWORD PTR [rax]
    0x209c7c1: lea    rax,[rsp+0x28]
    0x209c7c6: mov    rdi,rax
    0x209c7c9: mov    rsi,rbx
    0x209c7cc: mov    rcx,r13
    0x209c7cf: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x209c7d4: lea    rax,[rsp+0x20]
    0x209c7d9: mov    rdi,rax
    0x209c7dc: mov    rsi,rsp
    0x209c7df: lea    rdx,[rsp+0x28]
    0x209c7e4: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x209c7e9: mov    rdi,r13
    0x209c7ec: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x209c7f1: mov    rbx,rax
    0x209c7f4: lea    rax,[rsp+0x18]
    0x209c7f9: mov    rdi,rax
    0x209c7fc: lea    rsi,[rsp+0x20]
    0x209c801: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x209c806: lea    rax,[rsp+0x10]
    0x209c80b: mov    rdi,rax
    0x209c80e: movss  xmm0,DWORD PTR [rip+0xd5fb3e]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x209c816: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x209c81b: mov    edx,0x2
    0x209c820: mov    rdi,rbx
    0x209c823: lea    rsi,[rsp+0x18]
    0x209c828: lea    rcx,[rsp+0x10]
    0x209c82d: call   1fa7f40 <GameCore::AI::Economic::CanAfford(FixedPointT<8u>, GameCore::AI::Economic::SAVINGS_TYPE, FixedPointT<8u>) const@plt>
    0x209c832: test   al,al
    0x209c834: je     209c895
    0x209c836: mov    rdi,r13
    0x209c839: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x209c83e: mov    rdi,rax
    0x209c841: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x209c846: mov    rbx,rax
    0x209c849: mov    rdi,rbp
    0x209c84c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c851: mov    rdi,rbx
    0x209c854: mov    esi,eax
    0x209c856: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x209c85b: xor    ecx,ecx
    0x209c85d: xor    r8d,r8d
    0x209c860: xor    r9d,r9d
    0x209c863: lea    rbp,[rsp+0x48]
    0x209c868: mov    rdi,rbp
    0x209c86b: mov    rsi,rax
    0x209c86e: mov    edx,r15d
    0x209c871: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x209c876: mov    rdi,rbp
    0x209c879: mov    rsi,r12
    0x209c87c: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x209c881: test   al,al
    0x209c883: je     209c895
    0x209c885: mov    rdi,r12
    0x209c888: mov    rsi,rbp
    0x209c88b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x209c890: mov    DWORD PTR [rsp+0x4],r15d
    0x209c895: mov    r13,QWORD PTR [rsp+0x38]
    0x209c89a: nop    WORD PTR [rax+rax*1+0x0]
    0x209c8a0: add    r14,0x8
    0x209c8a4: cmp    r13,r14
    0x209c8a7: jne    209c660
    0x209c8ad: mov    ebp,DWORD PTR [rsp+0x4]
    0x209c8b1: cmp    ebp,0xffffffff
    0x209c8b4: mov    rdi,QWORD PTR [rsp+0x8]
    0x209c8b9: je     209c8e9
    0x209c8bb: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x209c8c0: mov    rdi,rax
    0x209c8c3: call   1f74380 <GameCore::AI::Diplomatic::EditDiploActionEvaluators()@plt>
    0x209c8c8: mov    rbx,rax
    0x209c8cb: mov    rdi,QWORD PTR [rsp+0x40]
    0x209c8d0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209c8d5: mov    rdi,rbx
    0x209c8d8: mov    esi,eax
    0x209c8da: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x209c8df: mov    rdi,rax
    0x209c8e2: mov    esi,ebp
    0x209c8e4: call   1e30870 <GameCore::AI::DiplomaticActionHandler::TakeAction(GameCore::AI::DiplomaticActions)@plt>
    0x209c8e9: xor    eax,eax
    0x209c8eb: add    rsp,0x58
    0x209c8ef: pop    rbx
    0x209c8f0: pop    r12
    0x209c8f2: pop    r13
    0x209c8f4: pop    r14
    0x209c8f6: pop    r15
    0x209c8f8: pop    rbp
    0x209c8f9: ret
    */
    xp2::unimplemented(0x209c580);
}

// XP2 pending 0x209c900
bool DiplomaticSupport::OnWarDeclared(GameCore::Player::Instance & diplo, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x209c900: mov    al,0x1
    0x209c902: ret
    */
    xp2::unimplemented(0x209c900);
}

// XP2 pending 0x209c910
void DiplomaticSupport::Uninitialize() {
    /* XP2 assembly
    0x209c910: push   rbx
    0x209c911: mov    rbx,rdi
    0x209c914: call   1e82160 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::clear()@plt>
    0x209c919: add    rbx,0x28
    0x209c91d: mov    rdi,rbx
    0x209c920: pop    rbx
    0x209c921: jmp    1f877c0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::clear()@plt>
    */
    xp2::unimplemented(0x209c910);
}

// XP2 pending 0x209c930
void DiplomaticSupport::SetupFunctions(GameCore::AI::DiplomaticTransition & state) const {
    /* XP2 assembly
    0x209c930: push   r15
    0x209c932: push   r14
    0x209c934: push   rbx
    0x209c935: sub    rsp,0x20
    0x209c939: mov    rbx,rsi
    0x209c93c: mov    r14,rdi
    0x209c93f: mov    QWORD PTR [rbx+0x58],0x0
    0x209c947: cmp    DWORD PTR [rbx+0x50],0xffffffff
    0x209c94b: je     209c987
    0x209c94d: lea    r15,[rbx+0x50]
    0x209c951: mov    rdi,r14
    0x209c954: mov    rsi,r15
    0x209c957: call   1f48460 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::count(unsigned int const&) const@plt>
    0x209c95c: test   eax,eax
    0x209c95e: je     209c987
    0x209c960: mov    rdi,r14
    0x209c963: mov    rsi,r15
    0x209c966: call   1f1a8f0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&) const@plt>
    0x209c96b: mov    QWORD PTR [rsp+0x10],rax
    0x209c970: mov    QWORD PTR [rsp+0x18],rdx
    0x209c975: lea    rdi,[rsp+0x10]
    0x209c97a: call   1f2f610 <eastl::hashtable_iterator<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> >, true, false>::operator->() const@plt>
    0x209c97f: add    rax,0x10
    0x209c983: mov    QWORD PTR [rbx+0x58],rax
    0x209c987: mov    QWORD PTR [rbx+0x60],0x0
    0x209c98f: cmp    DWORD PTR [rbx+0x54],0xffffffff
    0x209c993: je     209c9d0
    0x209c995: lea    r15,[rbx+0x54]
    0x209c999: add    r14,0x28
    0x209c99d: mov    rdi,r14
    0x209c9a0: mov    rsi,r15
    0x209c9a3: call   1f3b3c0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::count(unsigned int const&) const@plt>
    0x209c9a8: test   eax,eax
    0x209c9aa: je     209c9d0
    0x209c9ac: mov    rdi,r14
    0x209c9af: mov    rsi,r15
    0x209c9b2: call   1e2e0b0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&) const@plt>
    0x209c9b7: mov    QWORD PTR [rsp],rax
    0x209c9bb: mov    QWORD PTR [rsp+0x8],rdx
    0x209c9c0: mov    rdi,rsp
    0x209c9c3: call   1f47680 <eastl::hashtable_iterator<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> >, true, false>::operator->() const@plt>
    0x209c9c8: add    rax,0x10
    0x209c9cc: mov    QWORD PTR [rbx+0x60],rax
    0x209c9d0: add    rsp,0x20
    0x209c9d4: pop    rbx
    0x209c9d5: pop    r14
    0x209c9d7: pop    r15
    0x209c9d9: ret
    */
    xp2::unimplemented(0x209c930);
}

// XP2 pending 0x21018d0
DiplomaticSupport::~DiplomaticSupport() {
    /* XP2 assembly
    0x21018d0: push   rbx
    0x21018d1: mov    rbx,rdi
    0x21018d4: lea    rdi,[rbx+0x28]
    0x21018d8: call   1ee9c00 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    0x21018dd: mov    rdi,rbx
    0x21018e0: pop    rbx
    0x21018e1: jmp    1e73960 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    */
    xp2::unimplemented(0x21018d0);
}

} // namespace xp2::GameCore::AI
