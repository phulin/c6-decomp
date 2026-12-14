#include "xp2/GameCore/AI/VictorySupportFunctions.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x21018a0
VictorySupportFunctions::~VictorySupportFunctions() {
    /* XP2 assembly
    0x21018a0: jmp    1eae8f0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    */
    xp2::unimplemented(0x21018a0);
}

// XP2 pending 0x21d9db0
bool VictorySupportFunctions::MeetsCondition(unsigned int conditionHash, const GameCore::Player::Instance & player, int threshold, const char * stringVal) {
    /* XP2 assembly
    0x21d9db0: push   rbp
    0x21d9db1: push   r15
    0x21d9db3: push   r14
    0x21d9db5: push   r13
    0x21d9db7: push   r12
    0x21d9db9: push   rbx
    0x21d9dba: sub    rsp,0x28
    0x21d9dbe: mov    r14,r8
    0x21d9dc1: mov    r15d,ecx
    0x21d9dc4: mov    r12,rdx
    0x21d9dc7: mov    rbp,rdi
    0x21d9dca: mov    DWORD PTR [rsp+0x4],esi
    0x21d9dce: lea    r13,[rsp+0x18]
    0x21d9dd3: lea    rdx,[rsp+0x4]
    0x21d9dd8: mov    rdi,r13
    0x21d9ddb: mov    rsi,rbp
    0x21d9dde: call   1e52c70 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&)@plt>
    0x21d9de3: lea    rbx,[rsp+0x8]
    0x21d9de8: mov    rdi,rbx
    0x21d9deb: mov    rsi,rbp
    0x21d9dee: call   1f83780 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x21d9df3: mov    rdi,r13
    0x21d9df6: mov    rsi,rbx
    0x21d9df9: call   1e77d00 <bool eastl::operator!=<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> >, false>(eastl::hashtable_iterator_base<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> >, false> const&)@plt>
    0x21d9dfe: test   al,al
    0x21d9e00: je     21d9e22
    0x21d9e02: lea    rsi,[rsp+0x4]
    0x21d9e07: mov    rdi,rbp
    0x21d9e0a: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21d9e0f: mov    rdi,rax
    0x21d9e12: mov    rsi,r12
    0x21d9e15: mov    edx,r15d
    0x21d9e18: mov    rcx,r14
    0x21d9e1b: call   1e70e20 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator()(GameCore::Player::Instance const&, int, char const*) const@plt>
    0x21d9e20: jmp    21d9e24
    0x21d9e22: xor    eax,eax
    0x21d9e24: add    rsp,0x28
    0x21d9e28: pop    rbx
    0x21d9e29: pop    r12
    0x21d9e2b: pop    r13
    0x21d9e2d: pop    r14
    0x21d9e2f: pop    r15
    0x21d9e31: pop    rbp
    0x21d9e32: ret
    */
    xp2::unimplemented(0x21d9db0);
}

// XP2 pending 0x21d9ee0
VictorySupportFunctions::VictorySupportFunctions() {
    /* XP2 assembly
    0x21d9ee0: push   r14
    0x21d9ee2: push   rbx
    0x21d9ee3: push   rax
    0x21d9ee4: mov    rbx,rdi
    0x21d9ee7: lea    rsi,[rip+0xc20d96]        # 2dfac84 <_fini+0xcb0>
    0x21d9eee: mov    r14,rsp
    0x21d9ef1: mov    rdi,r14
    0x21d9ef4: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x21d9ef9: mov    rdi,rbx
    0x21d9efc: mov    rsi,r14
    0x21d9eff: call   1e33560 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::hash_map(eastl::allocator const&)@plt>
    0x21d9f04: add    rsp,0x8
    0x21d9f08: pop    rbx
    0x21d9f09: pop    r14
    0x21d9f0b: ret
    */
    xp2::unimplemented(0x21d9ee0);
}

// XP2 pending 0x21d9f10
void VictorySupportFunctions::Initialize() {
    /* XP2 assembly
    0x21d9f10: push   r14
    0x21d9f12: push   rbx
    0x21d9f13: sub    rsp,0x48
    0x21d9f17: mov    rbx,rdi
    0x21d9f1a: mov    QWORD PTR [rsp+0x10],rbx
    0x21d9f1f: lea    rdi,[rip+0xc59fed]        # 2e33f13 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x133>
    0x21d9f26: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d9f2b: mov    DWORD PTR [rsp+0xc],eax
    0x21d9f2f: lea    rsi,[rsp+0xc]
    0x21d9f34: mov    rdi,rbx
    0x21d9f37: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21d9f3c: lea    rsi,[rsp+0x10]
    0x21d9f41: mov    rdi,rax
    0x21d9f44: call   21daa70 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_0, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_0&&)>
    0x21d9f49: mov    rdx,QWORD PTR [rip+0x193c798]        # 3b166e8 <GameCore::AI::VictorySupportFunctions::FoundedReligion(GameCore::Player::Instance const&, int, char const*)+0x193bc38>
    0x21d9f50: lea    rdi,[rsp+0x10]
    0x21d9f55: xor    ecx,ecx
    0x21d9f57: mov    rsi,rbx
    0x21d9f5a: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21d9f5f: lea    rdi,[rip+0xc59fbd]        # 2e33f23 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x143>
    0x21d9f66: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d9f6b: mov    DWORD PTR [rsp+0xc],eax
    0x21d9f6f: lea    rsi,[rsp+0xc]
    0x21d9f74: mov    rdi,rbx
    0x21d9f77: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21d9f7c: lea    r14,[rsp+0x10]
    0x21d9f81: mov    rdi,rax
    0x21d9f84: mov    rsi,r14
    0x21d9f87: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21d9f8c: mov    rdi,r14
    0x21d9f8f: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21d9f94: mov    rdx,QWORD PTR [rip+0x193ea25]        # 3b189c0 <GameCore::AI::VictorySupportFunctions::UnconvertedCities(GameCore::Player::Instance const&, int, char const*)+0x193def0>
    0x21d9f9b: lea    rdi,[rsp+0x10]
    0x21d9fa0: xor    ecx,ecx
    0x21d9fa2: mov    rsi,rbx
    0x21d9fa5: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21d9faa: lea    rdi,[rip+0xc59f83]        # 2e33f34 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x154>
    0x21d9fb1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d9fb6: mov    DWORD PTR [rsp+0xc],eax
    0x21d9fba: lea    rsi,[rsp+0xc]
    0x21d9fbf: mov    rdi,rbx
    0x21d9fc2: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21d9fc7: lea    r14,[rsp+0x10]
    0x21d9fcc: mov    rdi,rax
    0x21d9fcf: mov    rsi,r14
    0x21d9fd2: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21d9fd7: mov    rdi,r14
    0x21d9fda: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21d9fdf: mov    QWORD PTR [rsp+0x10],rbx
    0x21d9fe4: lea    rdi,[rip+0xc59f5c]        # 2e33f47 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x167>
    0x21d9feb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d9ff0: mov    DWORD PTR [rsp+0xc],eax
    0x21d9ff4: lea    rsi,[rsp+0xc]
    0x21d9ff9: mov    rdi,rbx
    0x21d9ffc: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da001: lea    rsi,[rsp+0x10]
    0x21da006: mov    rdi,rax
    0x21da009: call   21dab50 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_1, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_1&&)>
    0x21da00e: mov    QWORD PTR [rsp+0x10],rbx
    0x21da013: lea    rdi,[rip+0xc59f3f]        # 2e33f59 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x179>
    0x21da01a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da01f: mov    DWORD PTR [rsp+0xc],eax
    0x21da023: lea    rsi,[rsp+0xc]
    0x21da028: mov    rdi,rbx
    0x21da02b: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da030: lea    rsi,[rsp+0x10]
    0x21da035: mov    rdi,rax
    0x21da038: call   21dab90 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_2, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_2&&)>
    0x21da03d: mov    QWORD PTR [rsp+0x10],rbx
    0x21da042: lea    rdi,[rip+0xc59f1d]        # 2e33f66 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x186>
    0x21da049: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da04e: mov    DWORD PTR [rsp+0xc],eax
    0x21da052: lea    rsi,[rsp+0xc]
    0x21da057: mov    rdi,rbx
    0x21da05a: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da05f: lea    rsi,[rsp+0x10]
    0x21da064: mov    rdi,rax
    0x21da067: call   21dabd0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_3, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_3&&)>
    0x21da06c: mov    QWORD PTR [rsp+0x10],rbx
    0x21da071: lea    rdi,[rip+0xc59eff]        # 2e33f77 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x197>
    0x21da078: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da07d: mov    DWORD PTR [rsp+0xc],eax
    0x21da081: lea    rsi,[rsp+0xc]
    0x21da086: mov    rdi,rbx
    0x21da089: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da08e: lea    rsi,[rsp+0x10]
    0x21da093: mov    rdi,rax
    0x21da096: call   21dac10 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_4, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_4&&)>
    0x21da09b: mov    QWORD PTR [rsp+0x10],rbx
    0x21da0a0: lea    rdi,[rip+0xc59ee1]        # 2e33f88 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1a8>
    0x21da0a7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da0ac: mov    DWORD PTR [rsp+0xc],eax
    0x21da0b0: lea    rsi,[rsp+0xc]
    0x21da0b5: mov    rdi,rbx
    0x21da0b8: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da0bd: lea    rsi,[rsp+0x10]
    0x21da0c2: mov    rdi,rax
    0x21da0c5: call   21dac50 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_5, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_5&&)>
    0x21da0ca: mov    rdx,QWORD PTR [rip+0x1937017]        # 3b110e8 <GameCore::AI::VictorySupportFunctions::HasGreatWorks(GameCore::Player::Instance const&, int, char const*)+0x1936458>
    0x21da0d1: lea    rdi,[rsp+0x10]
    0x21da0d6: xor    ecx,ecx
    0x21da0d8: mov    rsi,rbx
    0x21da0db: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da0e0: lea    rdi,[rip+0xc59eb4]        # 2e33f9b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1bb>
    0x21da0e7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da0ec: mov    DWORD PTR [rsp+0xc],eax
    0x21da0f0: lea    rsi,[rsp+0xc]
    0x21da0f5: mov    rdi,rbx
    0x21da0f8: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da0fd: lea    r14,[rsp+0x10]
    0x21da102: mov    rdi,rax
    0x21da105: mov    rsi,r14
    0x21da108: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da10d: mov    rdi,r14
    0x21da110: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da115: mov    rdx,QWORD PTR [rip+0x192c434]        # 3b06550 <GameCore::AI::VictorySupportFunctions::TouristsTaken(GameCore::Player::Instance const&, int, char const*)+0x192b840>
    0x21da11c: lea    rdi,[rsp+0x10]
    0x21da121: xor    ecx,ecx
    0x21da123: mov    rsi,rbx
    0x21da126: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da12b: lea    rdi,[rip+0xc59e79]        # 2e33fab <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1cb>
    0x21da132: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da137: mov    DWORD PTR [rsp+0xc],eax
    0x21da13b: lea    rsi,[rsp+0xc]
    0x21da140: mov    rdi,rbx
    0x21da143: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da148: lea    r14,[rsp+0x10]
    0x21da14d: mov    rdi,rax
    0x21da150: mov    rsi,r14
    0x21da153: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da158: mov    rdi,r14
    0x21da15b: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da160: mov    rdx,QWORD PTR [rip+0x193c4a1]        # 3b16608 <GameCore::AI::VictorySupportFunctions::HasTakenCapital(GameCore::Player::Instance const&, int, char const*)+0x193b838>
    0x21da167: lea    rdi,[rsp+0x10]
    0x21da16c: xor    ecx,ecx
    0x21da16e: mov    rsi,rbx
    0x21da171: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da176: lea    rdi,[rip+0xc59e3d]        # 2e33fba <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1da>
    0x21da17d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da182: mov    DWORD PTR [rsp+0xc],eax
    0x21da186: lea    rsi,[rsp+0xc]
    0x21da18b: mov    rdi,rbx
    0x21da18e: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da193: lea    r14,[rsp+0x10]
    0x21da198: mov    rdi,rax
    0x21da19b: mov    rsi,r14
    0x21da19e: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da1a3: mov    rdi,r14
    0x21da1a6: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da1ab: mov    rdx,QWORD PTR [rip+0x19343d6]        # 3b0e588 <GameCore::AI::VictorySupportFunctions::HasOpponents(GameCore::Player::Instance const&, int, char const*)+0x19336f8>
    0x21da1b2: lea    rdi,[rsp+0x10]
    0x21da1b7: xor    ecx,ecx
    0x21da1b9: mov    rsi,rbx
    0x21da1bc: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da1c1: lea    rdi,[rip+0xc59e04]        # 2e33fcc <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1ec>
    0x21da1c8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da1cd: mov    DWORD PTR [rsp+0xc],eax
    0x21da1d1: lea    rsi,[rsp+0xc]
    0x21da1d6: mov    rdi,rbx
    0x21da1d9: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da1de: lea    r14,[rsp+0x10]
    0x21da1e3: mov    rdi,rax
    0x21da1e6: mov    rsi,r14
    0x21da1e9: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da1ee: mov    rdi,r14
    0x21da1f1: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da1f6: mov    rdx,QWORD PTR [rip+0x192ca73]        # 3b06c70 <GameCore::AI::VictorySupportFunctions::AheadInMilitary(GameCore::Player::Instance const&, int, char const*)+0x192bd40>
    0x21da1fd: lea    rdi,[rsp+0x10]
    0x21da202: xor    ecx,ecx
    0x21da204: mov    rsi,rbx
    0x21da207: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da20c: lea    rdi,[rip+0xc59dc7]        # 2e33fda <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1fa>
    0x21da213: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da218: mov    DWORD PTR [rsp+0xc],eax
    0x21da21c: lea    rsi,[rsp+0xc]
    0x21da221: mov    rdi,rbx
    0x21da224: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da229: lea    r14,[rsp+0x10]
    0x21da22e: mov    rdi,rax
    0x21da231: mov    rsi,r14
    0x21da234: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da239: mov    rdi,r14
    0x21da23c: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da241: mov    rdx,QWORD PTR [rip+0x193dbc0]        # 3b17e08 <GameCore::AI::VictorySupportFunctions::AheadInScore(GameCore::Player::Instance const&, int, char const*)+0x193ce08>
    0x21da248: lea    rdi,[rsp+0x10]
    0x21da24d: xor    ecx,ecx
    0x21da24f: mov    rsi,rbx
    0x21da252: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da257: lea    rdi,[rip+0xc59d8b]        # 2e33fe9 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x209>
    0x21da25e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da263: mov    DWORD PTR [rsp+0xc],eax
    0x21da267: lea    rsi,[rsp+0xc]
    0x21da26c: mov    rdi,rbx
    0x21da26f: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da274: lea    r14,[rsp+0x10]
    0x21da279: mov    rdi,rax
    0x21da27c: mov    rsi,r14
    0x21da27f: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da284: mov    rdi,r14
    0x21da287: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da28c: mov    rdx,QWORD PTR [rip+0x1941f9d]        # 3b1c230 <GameCore::AI::VictorySupportFunctions::LeadsNextPlaceInScore(GameCore::Player::Instance const&, int, char const*)+0x1941180>
    0x21da293: lea    rdi,[rsp+0x10]
    0x21da298: xor    ecx,ecx
    0x21da29a: mov    rsi,rbx
    0x21da29d: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da2a2: lea    rdi,[rip+0xc59d4c]        # 2e33ff5 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x215>
    0x21da2a9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da2ae: mov    DWORD PTR [rsp+0xc],eax
    0x21da2b2: lea    rsi,[rsp+0xc]
    0x21da2b7: mov    rdi,rbx
    0x21da2ba: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da2bf: lea    r14,[rsp+0x10]
    0x21da2c4: mov    rdi,rax
    0x21da2c7: mov    rsi,r14
    0x21da2ca: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da2cf: mov    rdi,r14
    0x21da2d2: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da2d7: mov    QWORD PTR [rsp+0x10],rbx
    0x21da2dc: lea    rdi,[rip+0xc59d23]        # 2e34006 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x226>
    0x21da2e3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da2e8: mov    DWORD PTR [rsp+0xc],eax
    0x21da2ec: lea    rsi,[rsp+0xc]
    0x21da2f1: mov    rdi,rbx
    0x21da2f4: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da2f9: lea    rsi,[rsp+0x10]
    0x21da2fe: mov    rdi,rax
    0x21da301: call   21db150 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_6, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_6&&)>
    0x21da306: mov    QWORD PTR [rsp+0x10],rbx
    0x21da30b: lea    rdi,[rip+0xc59d03]        # 2e34015 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x235>
    0x21da312: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da317: mov    DWORD PTR [rsp+0xc],eax
    0x21da31b: lea    rsi,[rsp+0xc]
    0x21da320: mov    rdi,rbx
    0x21da323: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da328: lea    rsi,[rsp+0x10]
    0x21da32d: mov    rdi,rax
    0x21da330: call   21db190 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_7, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_7&&)>
    0x21da335: mov    QWORD PTR [rsp+0x10],rbx
    0x21da33a: lea    rdi,[rip+0xc59cdf]        # 2e34020 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x240>
    0x21da341: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da346: mov    DWORD PTR [rsp+0xc],eax
    0x21da34a: lea    rsi,[rsp+0xc]
    0x21da34f: mov    rdi,rbx
    0x21da352: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da357: lea    rsi,[rsp+0x10]
    0x21da35c: mov    rdi,rax
    0x21da35f: call   21db1d0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_8, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_8&&)>
    0x21da364: mov    QWORD PTR [rsp+0x10],rbx
    0x21da369: lea    rdi,[rip+0xc59cbd]        # 2e3402d <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x24d>
    0x21da370: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da375: mov    DWORD PTR [rsp+0xc],eax
    0x21da379: lea    rsi,[rsp+0xc]
    0x21da37e: mov    rdi,rbx
    0x21da381: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da386: lea    rsi,[rsp+0x10]
    0x21da38b: mov    rdi,rax
    0x21da38e: call   21db210 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_9, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_9&&)>
    0x21da393: mov    QWORD PTR [rsp+0x10],rbx
    0x21da398: lea    rdi,[rip+0xc59c9a]        # 2e34039 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x259>
    0x21da39f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da3a4: mov    DWORD PTR [rsp+0xc],eax
    0x21da3a8: lea    rsi,[rsp+0xc]
    0x21da3ad: mov    rdi,rbx
    0x21da3b0: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da3b5: lea    rsi,[rsp+0x10]
    0x21da3ba: mov    rdi,rax
    0x21da3bd: call   21db250 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_10, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_10&&)>
    0x21da3c2: mov    QWORD PTR [rsp+0x10],rbx
    0x21da3c7: lea    rdi,[rip+0xc59c7a]        # 2e34048 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x268>
    0x21da3ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da3d3: mov    DWORD PTR [rsp+0xc],eax
    0x21da3d7: lea    rsi,[rsp+0xc]
    0x21da3dc: mov    rdi,rbx
    0x21da3df: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da3e4: lea    rsi,[rsp+0x10]
    0x21da3e9: mov    rdi,rax
    0x21da3ec: call   21db290 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_11, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_11&&)>
    0x21da3f1: mov    QWORD PTR [rsp+0x10],rbx
    0x21da3f6: lea    rdi,[rip+0xc59c59]        # 2e34056 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x276>
    0x21da3fd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da402: mov    DWORD PTR [rsp+0xc],eax
    0x21da406: lea    rsi,[rsp+0xc]
    0x21da40b: mov    rdi,rbx
    0x21da40e: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da413: lea    rsi,[rsp+0x10]
    0x21da418: mov    rdi,rax
    0x21da41b: call   21db2d0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_12, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_12&&)>
    0x21da420: mov    QWORD PTR [rsp+0x10],rbx
    0x21da425: lea    rdi,[rip+0xc59c34]        # 2e34060 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x280>
    0x21da42c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da431: mov    DWORD PTR [rsp+0xc],eax
    0x21da435: lea    rsi,[rsp+0xc]
    0x21da43a: mov    rdi,rbx
    0x21da43d: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da442: lea    rsi,[rsp+0x10]
    0x21da447: mov    rdi,rax
    0x21da44a: call   21db310 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_13, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_13&&)>
    0x21da44f: mov    QWORD PTR [rsp+0x10],rbx
    0x21da454: lea    rdi,[rip+0xc59c0f]        # 2e3406a <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x28a>
    0x21da45b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da460: mov    DWORD PTR [rsp+0xc],eax
    0x21da464: lea    rsi,[rsp+0xc]
    0x21da469: mov    rdi,rbx
    0x21da46c: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da471: lea    rsi,[rsp+0x10]
    0x21da476: mov    rdi,rax
    0x21da479: call   21db350 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_14, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_14&&)>
    0x21da47e: mov    rdx,QWORD PTR [rip+0x1947b03]        # 3b21f88 <GameCore::AI::VictorySupportFunctions::HasScientificWonder(GameCore::Player::Instance const&, int, char const*)+0x1946bf8>
    0x21da485: lea    rdi,[rsp+0x10]
    0x21da48a: xor    ecx,ecx
    0x21da48c: mov    rsi,rbx
    0x21da48f: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da494: lea    rdi,[rip+0xc59bde]        # 2e34079 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x299>
    0x21da49b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da4a0: mov    DWORD PTR [rsp+0xc],eax
    0x21da4a4: lea    rsi,[rsp+0xc]
    0x21da4a9: mov    rdi,rbx
    0x21da4ac: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da4b1: lea    r14,[rsp+0x10]
    0x21da4b6: mov    rdi,rax
    0x21da4b9: mov    rsi,r14
    0x21da4bc: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da4c1: mov    rdi,r14
    0x21da4c4: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da4c9: mov    rdx,QWORD PTR [rip+0x1947468]        # 3b21938 <GameCore::AI::VictorySupportFunctions::HasTechLead(GameCore::Player::Instance const&, int, char const*)+0x1946418>
    0x21da4d0: lea    rdi,[rsp+0x10]
    0x21da4d5: xor    ecx,ecx
    0x21da4d7: mov    rsi,rbx
    0x21da4da: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da4df: lea    rdi,[rip+0xc59ba7]        # 2e3408d <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2ad>
    0x21da4e6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da4eb: mov    DWORD PTR [rsp+0xc],eax
    0x21da4ef: lea    rsi,[rsp+0xc]
    0x21da4f4: mov    rdi,rbx
    0x21da4f7: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da4fc: lea    r14,[rsp+0x10]
    0x21da501: mov    rdi,rax
    0x21da504: mov    rsi,r14
    0x21da507: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da50c: mov    rdi,r14
    0x21da50f: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da514: mov    rdx,QWORD PTR [rip+0x1946b25]        # 3b21040 <GameCore::AI::VictorySupportFunctions::FinishedSpaceProject(GameCore::Player::Instance const&, int, char const*)+0x1945a50>
    0x21da51b: lea    rdi,[rsp+0x10]
    0x21da520: xor    ecx,ecx
    0x21da522: mov    rsi,rbx
    0x21da525: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da52a: lea    rdi,[rip+0xc59b6a]        # 2e3409b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2bb>
    0x21da531: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da536: mov    DWORD PTR [rsp+0xc],eax
    0x21da53a: lea    rsi,[rsp+0xc]
    0x21da53f: mov    rdi,rbx
    0x21da542: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da547: lea    r14,[rsp+0x10]
    0x21da54c: mov    rdi,rax
    0x21da54f: mov    rsi,r14
    0x21da552: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da557: mov    rdi,r14
    0x21da55a: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da55f: mov    rdx,QWORD PTR [rip+0x1947802]        # 3b21d68 <GameCore::AI::VictorySupportFunctions::BehindInMilitary(GameCore::Player::Instance const&, int, char const*)+0x19466e8>
    0x21da566: lea    rdi,[rsp+0x10]
    0x21da56b: xor    ecx,ecx
    0x21da56d: mov    rsi,rbx
    0x21da570: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da575: lea    rdi,[rip+0xc59b36]        # 2e340b2 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2d2>
    0x21da57c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da581: mov    DWORD PTR [rsp+0xc],eax
    0x21da585: lea    rsi,[rsp+0xc]
    0x21da58a: mov    rdi,rbx
    0x21da58d: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da592: lea    r14,[rsp+0x10]
    0x21da597: mov    rdi,rax
    0x21da59a: mov    rsi,r14
    0x21da59d: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da5a2: mov    rdi,r14
    0x21da5a5: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da5aa: mov    rdx,QWORD PTR [rip+0x193c057]        # 3b16608 <GameCore::AI::VictorySupportFunctions::HasTakenCapital(GameCore::Player::Instance const&, int, char const*)+0x193b838>
    0x21da5b1: lea    rdi,[rsp+0x10]
    0x21da5b6: xor    ecx,ecx
    0x21da5b8: mov    rsi,rbx
    0x21da5bb: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da5c0: lea    rdi,[rip+0xc59af9]        # 2e340c0 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2e0>
    0x21da5c7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da5cc: mov    DWORD PTR [rsp+0xc],eax
    0x21da5d0: lea    rsi,[rsp+0xc]
    0x21da5d5: mov    rdi,rbx
    0x21da5d8: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da5dd: lea    r14,[rsp+0x10]
    0x21da5e2: mov    rdi,rax
    0x21da5e5: mov    rsi,r14
    0x21da5e8: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da5ed: mov    rdi,r14
    0x21da5f0: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da5f5: mov    rdx,QWORD PTR [rip+0x193c00c]        # 3b16608 <GameCore::AI::VictorySupportFunctions::HasTakenCapital(GameCore::Player::Instance const&, int, char const*)+0x193b838>
    0x21da5fc: lea    rdi,[rsp+0x10]
    0x21da601: xor    ecx,ecx
    0x21da603: mov    rsi,rbx
    0x21da606: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da60b: lea    rdi,[rip+0xc59acc]        # 2e340de <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2fe>
    0x21da612: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da617: mov    DWORD PTR [rsp+0xc],eax
    0x21da61b: lea    rsi,[rsp+0xc]
    0x21da620: mov    rdi,rbx
    0x21da623: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da628: lea    r14,[rsp+0x10]
    0x21da62d: mov    rdi,rax
    0x21da630: mov    rsi,r14
    0x21da633: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da638: mov    rdi,r14
    0x21da63b: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da640: mov    rdx,QWORD PTR [rip+0x193bfc1]        # 3b16608 <GameCore::AI::VictorySupportFunctions::HasTakenCapital(GameCore::Player::Instance const&, int, char const*)+0x193b838>
    0x21da647: lea    rdi,[rsp+0x10]
    0x21da64c: xor    ecx,ecx
    0x21da64e: mov    rsi,rbx
    0x21da651: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da656: lea    rdi,[rip+0xc59aa1]        # 2e340fe <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x31e>
    0x21da65d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da662: mov    DWORD PTR [rsp+0xc],eax
    0x21da666: lea    rsi,[rsp+0xc]
    0x21da66b: mov    rdi,rbx
    0x21da66e: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da673: lea    r14,[rsp+0x10]
    0x21da678: mov    rdi,rax
    0x21da67b: mov    rsi,r14
    0x21da67e: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da683: mov    rdi,r14
    0x21da686: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da68b: mov    rdx,QWORD PTR [rip+0x192ed36]        # 3b093c8 <GameCore::AI::VictorySupportFunctions::HasAgenda(GameCore::Player::Instance const&, int, char const*)+0x192dc58>
    0x21da692: lea    rdi,[rsp+0x10]
    0x21da697: xor    ecx,ecx
    0x21da699: mov    rsi,rbx
    0x21da69c: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da6a1: lea    rdi,[rip+0xc59a7b]        # 2e34123 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x343>
    0x21da6a8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da6ad: mov    DWORD PTR [rsp+0xc],eax
    0x21da6b1: lea    rsi,[rsp+0xc]
    0x21da6b6: mov    rdi,rbx
    0x21da6b9: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da6be: lea    r14,[rsp+0x10]
    0x21da6c3: mov    rdi,rax
    0x21da6c6: mov    rsi,r14
    0x21da6c9: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da6ce: mov    rdi,r14
    0x21da6d1: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da6d6: mov    rdx,QWORD PTR [rip+0x192da0b]        # 3b080e8 <GameCore::AI::VictorySupportFunctions::CanSeeSettleSpot(GameCore::Player::Instance const&, int, char const*)+0x192c8f8>
    0x21da6dd: lea    rdi,[rsp+0x10]
    0x21da6e2: xor    ecx,ecx
    0x21da6e4: mov    rsi,rbx
    0x21da6e7: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da6ec: lea    rdi,[rip+0xc59a3b]        # 2e3412e <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x34e>
    0x21da6f3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da6f8: mov    DWORD PTR [rsp+0xc],eax
    0x21da6fc: lea    rsi,[rsp+0xc]
    0x21da701: mov    rdi,rbx
    0x21da704: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da709: lea    r14,[rsp+0x10]
    0x21da70e: mov    rdi,rax
    0x21da711: mov    rsi,r14
    0x21da714: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da719: mov    rdi,r14
    0x21da71c: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da721: mov    rdx,QWORD PTR [rip+0x19411c8]        # 3b1b8f0 <GameCore::AI::VictorySupportFunctions::FewCities(GameCore::Player::Instance const&, int, char const*)+0x19400a0>
    0x21da728: lea    rdi,[rsp+0x10]
    0x21da72d: xor    ecx,ecx
    0x21da72f: mov    rsi,rbx
    0x21da732: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da737: lea    rdi,[rip+0xc59a00]        # 2e3413e <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x35e>
    0x21da73e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da743: mov    DWORD PTR [rsp+0xc],eax
    0x21da747: lea    rsi,[rsp+0xc]
    0x21da74c: mov    rdi,rbx
    0x21da74f: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da754: lea    r14,[rsp+0x10]
    0x21da759: mov    rdi,rax
    0x21da75c: mov    rsi,r14
    0x21da75f: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da764: mov    rdi,r14
    0x21da767: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da76c: mov    rdx,QWORD PTR [rip+0x193ddc5]        # 3b18538 <GameCore::AI::VictorySupportFunctions::FewCityUnderThreat(GameCore::Player::Instance const&, int, char const*)+0x193ccc8>
    0x21da773: lea    rdi,[rsp+0x10]
    0x21da778: xor    ecx,ecx
    0x21da77a: mov    rsi,rbx
    0x21da77d: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da782: lea    rdi,[rip+0xc599c2]        # 2e3414b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x36b>
    0x21da789: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da78e: mov    DWORD PTR [rsp+0xc],eax
    0x21da792: lea    rsi,[rsp+0xc]
    0x21da797: mov    rdi,rbx
    0x21da79a: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da79f: lea    r14,[rsp+0x10]
    0x21da7a4: mov    rdi,rax
    0x21da7a7: mov    rsi,r14
    0x21da7aa: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da7af: mov    rdi,r14
    0x21da7b2: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da7b7: mov    rdx,QWORD PTR [rip+0x1930e5a]        # 3b0b618 <GameCore::AI::VictorySupportFunctions::FewMajorWars(GameCore::Player::Instance const&, int, char const*)+0x192fcf8>
    0x21da7be: lea    rdi,[rsp+0x10]
    0x21da7c3: xor    ecx,ecx
    0x21da7c5: mov    rsi,rbx
    0x21da7c8: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da7cd: lea    rdi,[rip+0xc5998b]        # 2e3415f <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x37f>
    0x21da7d4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da7d9: mov    DWORD PTR [rsp+0xc],eax
    0x21da7dd: lea    rsi,[rsp+0xc]
    0x21da7e2: mov    rdi,rbx
    0x21da7e5: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da7ea: lea    r14,[rsp+0x10]
    0x21da7ef: mov    rdi,rax
    0x21da7f2: mov    rsi,r14
    0x21da7f5: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da7fa: mov    rdi,r14
    0x21da7fd: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da802: mov    rdx,QWORD PTR [rip+0x192d04f]        # 3b07858 <GameCore::AI::VictorySupportFunctions::IsInDarkAge(GameCore::Player::Instance const&, int, char const*)+0x192bf18>
    0x21da809: lea    rdi,[rsp+0x10]
    0x21da80e: xor    ecx,ecx
    0x21da810: mov    rsi,rbx
    0x21da813: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da818: lea    rdi,[rip+0xc5994f]        # 2e3416e <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x38e>
    0x21da81f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da824: mov    DWORD PTR [rsp+0xc],eax
    0x21da828: lea    rsi,[rsp+0xc]
    0x21da82d: mov    rdi,rbx
    0x21da830: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da835: lea    r14,[rsp+0x10]
    0x21da83a: mov    rdi,rax
    0x21da83d: mov    rsi,r14
    0x21da840: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da845: mov    rdi,r14
    0x21da848: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da84d: mov    rdx,QWORD PTR [rip+0x1932264]        # 3b0cab8 <GameCore::AI::VictorySupportFunctions::CallLuaFunction(GameCore::Player::Instance const&, int, char const*)+0x1931148>
    0x21da854: lea    rdi,[rsp+0x10]
    0x21da859: xor    ecx,ecx
    0x21da85b: mov    rsi,rbx
    0x21da85e: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da863: lea    rdi,[rip+0xc59913]        # 2e3417d <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x39d>
    0x21da86a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da86f: mov    DWORD PTR [rsp+0xc],eax
    0x21da873: lea    rsi,[rsp+0xc]
    0x21da878: mov    rdi,rbx
    0x21da87b: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da880: lea    r14,[rsp+0x10]
    0x21da885: mov    rdi,rax
    0x21da888: mov    rsi,r14
    0x21da88b: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da890: mov    rdi,r14
    0x21da893: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da898: mov    rdx,QWORD PTR [rip+0x193fd71]        # 3b1a610 <GameCore::AI::VictorySupportFunctions::IsOnIsland(GameCore::Player::Instance const&, int, char const*)+0x193ebc0>
    0x21da89f: lea    rdi,[rsp+0x10]
    0x21da8a4: xor    ecx,ecx
    0x21da8a6: mov    rsi,rbx
    0x21da8a9: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da8ae: lea    rdi,[rip+0xc598da]        # 2e3418f <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3af>
    0x21da8b5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da8ba: mov    DWORD PTR [rsp+0xc],eax
    0x21da8be: lea    rsi,[rsp+0xc]
    0x21da8c3: mov    rdi,rbx
    0x21da8c6: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da8cb: lea    r14,[rsp+0x10]
    0x21da8d0: mov    rdi,rax
    0x21da8d3: mov    rsi,r14
    0x21da8d6: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da8db: mov    rdi,r14
    0x21da8de: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da8e3: mov    rdx,QWORD PTR [rip+0x192f35e]        # 3b09c48 <GameCore::AI::VictorySupportFunctions::CannotFoundReligion(GameCore::Player::Instance const&, int, char const*)+0x192e1d8>
    0x21da8ea: lea    rdi,[rsp+0x10]
    0x21da8ef: xor    ecx,ecx
    0x21da8f1: mov    rsi,rbx
    0x21da8f4: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da8f9: lea    rdi,[rip+0xc5989c]        # 2e3419c <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3bc>
    0x21da900: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da905: mov    DWORD PTR [rsp+0xc],eax
    0x21da909: lea    rsi,[rsp+0xc]
    0x21da90e: mov    rdi,rbx
    0x21da911: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da916: lea    r14,[rsp+0x10]
    0x21da91b: mov    rdi,rax
    0x21da91e: mov    rsi,r14
    0x21da921: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da926: mov    rdi,r14
    0x21da929: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da92e: mov    rdx,QWORD PTR [rip+0x192fa6b]        # 3b0a3a0 <GameCore::AI::VictorySupportFunctions::HandicapBelow(GameCore::Player::Instance const&, int, char const*)+0x192e850>
    0x21da935: lea    rdi,[rsp+0x10]
    0x21da93a: xor    ecx,ecx
    0x21da93c: mov    rsi,rbx
    0x21da93f: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da944: lea    rdi,[rip+0xc59867]        # 2e341b2 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3d2>
    0x21da94b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da950: mov    DWORD PTR [rsp+0xc],eax
    0x21da954: lea    rsi,[rsp+0xc]
    0x21da959: mov    rdi,rbx
    0x21da95c: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da961: lea    r14,[rsp+0x10]
    0x21da966: mov    rdi,rax
    0x21da969: mov    rsi,r14
    0x21da96c: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da971: mov    rdi,r14
    0x21da974: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da979: mov    rdx,QWORD PTR [rip+0x19392a8]        # 3b13c28 <GameCore::AI::VictorySupportFunctions::ReligionDestroyed(GameCore::Player::Instance const&, int, char const*)+0x19380b8>
    0x21da980: lea    rdi,[rsp+0x10]
    0x21da985: xor    ecx,ecx
    0x21da987: mov    rsi,rbx
    0x21da98a: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da98f: lea    rdi,[rip+0xc59831]        # 2e341c7 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3e7>
    0x21da996: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da99b: mov    DWORD PTR [rsp+0xc],eax
    0x21da99f: lea    rsi,[rsp+0xc]
    0x21da9a4: mov    rdi,rbx
    0x21da9a7: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da9ac: lea    r14,[rsp+0x10]
    0x21da9b1: mov    rdi,rax
    0x21da9b4: mov    rsi,r14
    0x21da9b7: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da9bc: mov    rdi,r14
    0x21da9bf: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da9c4: mov    rdx,QWORD PTR [rip+0x193212d]        # 3b0caf8 <GameCore::AI::VictorySupportFunctions::IsNotMajorCiv(GameCore::Player::Instance const&, int, char const*)+0x1930e68>
    0x21da9cb: lea    rdi,[rsp+0x10]
    0x21da9d0: xor    ecx,ecx
    0x21da9d2: mov    rsi,rbx
    0x21da9d5: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da9da: lea    rdi,[rip+0xc597f9]        # 2e341da <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3fa>
    0x21da9e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da9e6: mov    DWORD PTR [rsp+0xc],eax
    0x21da9ea: lea    rsi,[rsp+0xc]
    0x21da9ef: mov    rdi,rbx
    0x21da9f2: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da9f7: lea    rbx,[rsp+0x10]
    0x21da9fc: mov    rdi,rax
    0x21da9ff: mov    rsi,rbx
    0x21daa02: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21daa07: mov    rdi,rbx
    0x21daa0a: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21daa0f: add    rsp,0x48
    0x21daa13: pop    rbx
    0x21daa14: pop    r14
    0x21daa16: ret
    0x21daa17: jmp    21daa4d
    0x21daa19: jmp    21daa4d
    0x21daa1b: jmp    21daa4d
    0x21daa1d: jmp    21daa4d
    0x21daa1f: jmp    21daa4d
    0x21daa21: jmp    21daa4d
    0x21daa23: jmp    21daa4d
    0x21daa25: jmp    21daa4d
    0x21daa27: jmp    21daa4d
    0x21daa29: jmp    21daa4d
    0x21daa2b: jmp    21daa4d
    0x21daa2d: jmp    21daa4d
    0x21daa2f: jmp    21daa4d
    0x21daa31: jmp    21daa4d
    0x21daa33: jmp    21daa4d
    0x21daa35: jmp    21daa4d
    0x21daa37: jmp    21daa4d
    0x21daa39: jmp    21daa4d
    0x21daa3b: jmp    21daa4d
    0x21daa3d: jmp    21daa4d
    0x21daa3f: jmp    21daa4d
    0x21daa41: jmp    21daa4d
    0x21daa43: jmp    21daa4d
    0x21daa45: jmp    21daa4d
    0x21daa47: jmp    21daa4d
    0x21daa49: jmp    21daa4d
    0x21daa4b: jmp    21daa4d
    0x21daa4d: mov    rbx,rax
    0x21daa50: lea    rdi,[rsp+0x10]
    0x21daa55: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21daa5a: mov    rdi,rbx
    0x21daa5d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21d9f10);
}

// XP2 pending 0x21daab0
bool VictorySupportFunctions::FoundedReligion(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21daab0: push   rax
    0x21daab1: mov    rdi,rsi
    0x21daab4: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21daab9: mov    rdi,rax
    0x21daabc: pop    rax
    0x21daabd: jmp    1e6bd90 <GameCore::Player::Religion::HasCreatedReligion() const@plt>
    */
    xp2::unimplemented(0x21daab0);
}

// XP2 pending 0x21daad0
bool VictorySupportFunctions::UnconvertedCities(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21daad0: push   rbp
    0x21daad1: push   r15
    0x21daad3: push   r14
    0x21daad5: push   rbx
    0x21daad6: push   rax
    0x21daad7: mov    r14d,edx
    0x21daada: mov    rdi,rsi
    0x21daadd: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21daae2: mov    rdi,rax
    0x21daae5: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21daaea: mov    rdi,rax
    0x21daaed: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21daaf2: mov    rbp,rax
    0x21daaf5: mov    rdi,rbp
    0x21daaf8: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21daafd: mov    rbx,rax
    0x21dab00: mov    rdi,rbp
    0x21dab03: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21dab08: mov    r15,rax
    0x21dab0b: xor    ebp,ebp
    0x21dab0d: cmp    rbx,r15
    0x21dab10: je     21dab3d
    0x21dab12: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21dab20: mov    rdi,rbx
    0x21dab23: call   1ea0be0 <GameCore::AI::CityKnowledge::GetReligion() const@plt>
    0x21dab28: xor    ecx,ecx
    0x21dab2a: test   eax,eax
    0x21dab2c: setle  cl
    0x21dab2f: add    ebp,ecx
    0x21dab31: add    rbx,0xe0
    0x21dab38: cmp    r15,rbx
    0x21dab3b: jne    21dab20
    0x21dab3d: cmp    ebp,r14d
    0x21dab40: setge  al
    0x21dab43: add    rsp,0x8
    0x21dab47: pop    rbx
    0x21dab48: pop    r14
    0x21dab4a: pop    r15
    0x21dab4c: pop    rbp
    0x21dab4d: ret
    */
    xp2::unimplemented(0x21daad0);
}

// XP2 pending 0x21dac90
bool VictorySupportFunctions::HasGreatWorks(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dac90: push   rbp
    0x21dac91: push   r15
    0x21dac93: push   r14
    0x21dac95: push   r13
    0x21dac97: push   r12
    0x21dac99: push   rbx
    0x21dac9a: push   rax
    0x21dac9b: mov    r14d,edx
    0x21dac9e: mov    r15,rsi
    0x21daca1: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x21daca6: mov    rdi,rax
    0x21daca9: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x21dacae: mov    rbx,rax
    0x21dacb1: mov    rdi,rbx
    0x21dacb4: call   1eb35b0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::begin() const@plt>
    0x21dacb9: mov    rbp,rax
    0x21dacbc: mov    rdi,rbx
    0x21dacbf: call   1f5c4f0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::end() const@plt>
    0x21dacc4: mov    r12,rax
    0x21dacc7: xor    ebx,ebx
    0x21dacc9: cmp    rbp,r12
    0x21daccc: je     21dacef
    0x21dacce: xchg   ax,ax
    0x21dacd0: mov    r13d,DWORD PTR [rbp+0x4]
    0x21dacd4: mov    rdi,r15
    0x21dacd7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dacdc: xor    ecx,ecx
    0x21dacde: cmp    r13d,eax
    0x21dace1: sete   cl
    0x21dace4: add    ebx,ecx
    0x21dace6: add    rbp,0x18
    0x21dacea: cmp    r12,rbp
    0x21daced: jne    21dacd0
    0x21dacef: cmp    ebx,r14d
    0x21dacf2: setge  al
    0x21dacf5: add    rsp,0x8
    0x21dacf9: pop    rbx
    0x21dacfa: pop    r12
    0x21dacfc: pop    r13
    0x21dacfe: pop    r14
    0x21dad00: pop    r15
    0x21dad02: pop    rbp
    0x21dad03: ret
    */
    xp2::unimplemented(0x21dac90);
}

// XP2 pending 0x21dad10
bool VictorySupportFunctions::TouristsTaken(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dad10: push   rbp
    0x21dad11: push   r15
    0x21dad13: push   r14
    0x21dad15: push   r13
    0x21dad17: push   r12
    0x21dad19: push   rbx
    0x21dad1a: push   rax
    0x21dad1b: mov    r14d,edx
    0x21dad1e: mov    r15,rsi
    0x21dad21: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21dad26: mov    rdi,rax
    0x21dad29: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21dad2e: mov    rbp,rax
    0x21dad31: mov    rdi,rbp
    0x21dad34: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21dad39: mov    rbx,rax
    0x21dad3c: mov    rdi,rbp
    0x21dad3f: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21dad44: mov    r12,rax
    0x21dad47: xor    r13d,r13d
    0x21dad4a: cmp    rbx,r12
    0x21dad4d: je     21dadbb
    0x21dad4f: nop
    0x21dad50: mov    rdi,QWORD PTR [rbx]
    0x21dad53: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dad58: mov    ebp,eax
    0x21dad5a: mov    rdi,r15
    0x21dad5d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dad62: cmp    ebp,eax
    0x21dad64: je     21dad7d
    0x21dad66: mov    rdi,QWORD PTR [rbx]
    0x21dad69: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21dad6e: mov    rdi,rax
    0x21dad71: call   1e03a10 <GameCore::Player::Culture::GetStaycationers() const@plt>
    0x21dad76: cmp    r13d,eax
    0x21dad79: cmovl  r13d,eax
    0x21dad7d: add    rbx,0x8
    0x21dad81: cmp    r12,rbx
    0x21dad84: jne    21dad50
    0x21dad86: test   r13d,r13d
    0x21dad89: jle    21dadb8
    0x21dad8b: mov    rdi,r15
    0x21dad8e: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21dad93: mov    rdi,rax
    0x21dad96: call   1e893e0 <GameCore::Player::Culture::GetTouristsTo() const@plt>
    0x21dad9b: imul   r13d,r14d
    0x21dad9f: cvtsi2ss xmm0,r13d
    0x21dada4: mulss  xmm0,DWORD PTR [rip+0xc22dd8]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21dadac: cvttss2si ecx,xmm0
    0x21dadb0: cmp    eax,ecx
    0x21dadb2: setge  r13b
    0x21dadb6: jmp    21dadbb
    0x21dadb8: xor    r13d,r13d
    0x21dadbb: mov    eax,r13d
    0x21dadbe: add    rsp,0x8
    0x21dadc2: pop    rbx
    0x21dadc3: pop    r12
    0x21dadc5: pop    r13
    0x21dadc7: pop    r14
    0x21dadc9: pop    r15
    0x21dadcb: pop    rbp
    0x21dadcc: ret
    */
    xp2::unimplemented(0x21dad10);
}

// XP2 pending 0x21dadd0
bool VictorySupportFunctions::HasTakenCapital(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dadd0: push   rbp
    0x21dadd1: push   r15
    0x21dadd3: push   r14
    0x21dadd5: push   r13
    0x21dadd7: push   r12
    0x21dadd9: push   rbx
    0x21dadda: sub    rsp,0x18
    0x21dadde: mov    r14d,edx
    0x21dade1: mov    r15,rsi
    0x21dade4: mov    rdi,r15
    0x21dade7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21dadec: mov    rbx,rax
    0x21dadef: mov    rdi,rbx
    0x21dadf2: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21dadf7: mov    QWORD PTR [rsp+0x10],rax
    0x21dadfc: mov    rdi,rbx
    0x21dadff: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21dae04: mov    QWORD PTR [rsp+0x8],rax
    0x21dae09: lea    rdi,[rsp+0x10]
    0x21dae0e: lea    rsi,[rsp+0x8]
    0x21dae13: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21dae18: xor    r13d,r13d
    0x21dae1b: test   al,al
    0x21dae1d: je     21dae7a
    0x21dae1f: xor    r13d,r13d
    0x21dae22: lea    rbp,[rsp+0x10]
    0x21dae27: lea    r12,[rsp+0x8]
    0x21dae2c: nop    DWORD PTR [rax+0x0]
    0x21dae30: mov    rdi,rbp
    0x21dae33: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21dae38: mov    rbx,rax
    0x21dae3b: mov    rdi,rbx
    0x21dae3e: call   1f0a7c0 <GameCore::City::Instance::IsOriginalCapital() const@plt>
    0x21dae43: test   al,al
    0x21dae45: je     21dae63
    0x21dae47: mov    rdi,rbx
    0x21dae4a: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x21dae4f: mov    ebx,eax
    0x21dae51: mov    rdi,r15
    0x21dae54: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dae59: xor    ecx,ecx
    0x21dae5b: cmp    ebx,eax
    0x21dae5d: setne  cl
    0x21dae60: add    r13d,ecx
    0x21dae63: mov    rdi,rbp
    0x21dae66: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21dae6b: mov    rdi,rbp
    0x21dae6e: mov    rsi,r12
    0x21dae71: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21dae76: test   al,al
    0x21dae78: jne    21dae30
    0x21dae7a: cmp    r13d,r14d
    0x21dae7d: setge  al
    0x21dae80: add    rsp,0x18
    0x21dae84: pop    rbx
    0x21dae85: pop    r12
    0x21dae87: pop    r13
    0x21dae89: pop    r14
    0x21dae8b: pop    r15
    0x21dae8d: pop    rbp
    0x21dae8e: ret
    */
    xp2::unimplemented(0x21dadd0);
}

// XP2 pending 0x21dae90
bool VictorySupportFunctions::HasOpponents(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dae90: push   rbp
    0x21dae91: push   r15
    0x21dae93: push   r14
    0x21dae95: push   r12
    0x21dae97: push   rbx
    0x21dae98: mov    r14d,edx
    0x21dae9b: mov    rdi,rsi
    0x21dae9e: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21daea3: mov    r12,rax
    0x21daea6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21daeab: mov    rdi,rax
    0x21daeae: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x21daeb3: mov    r15,rax
    0x21daeb6: mov    rdi,r15
    0x21daeb9: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21daebe: mov    rbp,rax
    0x21daec1: mov    rdi,r15
    0x21daec4: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21daec9: mov    r15,rax
    0x21daecc: xor    ebx,ebx
    0x21daece: cmp    rbp,r15
    0x21daed1: je     21daf1c
    0x21daed3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21daee0: mov    esi,DWORD PTR [rbp+0x0]
    0x21daee3: mov    rdi,r12
    0x21daee6: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x21daeeb: test   al,al
    0x21daeed: jne    21daf10
    0x21daeef: mov    esi,DWORD PTR [rbp+0x0]
    0x21daef2: mov    rdi,r12
    0x21daef5: call   1e083b0 <GameCore::Player::Diplomacy::HasBeenDenouncedBy(GameCore::PlayerTypes) const@plt>
    0x21daefa: test   al,al
    0x21daefc: jne    21daf10
    0x21daefe: mov    esi,DWORD PTR [rbp+0x0]
    0x21daf01: mov    rdi,r12
    0x21daf04: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21daf09: test   al,al
    0x21daf0b: je     21daf13
    0x21daf0d: nop    DWORD PTR [rax]
    0x21daf10: add    ebx,0x1
    0x21daf13: add    rbp,0x4
    0x21daf17: cmp    r15,rbp
    0x21daf1a: jne    21daee0
    0x21daf1c: cmp    ebx,r14d
    0x21daf1f: setge  al
    0x21daf22: pop    rbx
    0x21daf23: pop    r12
    0x21daf25: pop    r14
    0x21daf27: pop    r15
    0x21daf29: pop    rbp
    0x21daf2a: ret
    */
    xp2::unimplemented(0x21dae90);
}

// XP2 pending 0x21daf30
bool VictorySupportFunctions::AheadInMilitary(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21daf30: push   rbp
    0x21daf31: push   r15
    0x21daf33: push   r14
    0x21daf35: push   r12
    0x21daf37: push   rbx
    0x21daf38: mov    r12d,edx
    0x21daf3b: mov    rbp,rsi
    0x21daf3e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21daf43: mov    rdi,rax
    0x21daf46: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x21daf4b: mov    ebx,eax
    0x21daf4d: mov    rdi,rbp
    0x21daf50: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21daf55: mov    esi,0xffffffff
    0x21daf5a: mov    edx,0x1
    0x21daf5f: mov    rdi,rax
    0x21daf62: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x21daf67: mov    r14d,eax
    0x21daf6a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21daf6f: mov    rdi,rax
    0x21daf72: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21daf77: mov    r15,rax
    0x21daf7a: mov    rdi,r15
    0x21daf7d: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21daf82: mov    rbp,rax
    0x21daf85: mov    rdi,r15
    0x21daf88: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21daf8d: mov    r15,rax
    0x21daf90: cmp    rbp,r15
    0x21daf93: je     21daff1
    0x21daf95: cvtsi2ss xmm0,r12d
    0x21daf9a: mulss  xmm0,DWORD PTR [rip+0xc22be2]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21dafa2: cvtsi2ss xmm1,ebx
    0x21dafa6: mulss  xmm1,xmm0
    0x21dafaa: addss  xmm1,DWORD PTR [rip+0xc213a2]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21dafb2: cvttss2si r12d,xmm1
    0x21dafb7: nop    WORD PTR [rax+rax*1+0x0]
    0x21dafc0: mov    rdi,QWORD PTR [rbp+0x0]
    0x21dafc4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dafc9: mov    esi,0xffffffff
    0x21dafce: mov    edx,0x1
    0x21dafd3: mov    rdi,rax
    0x21dafd6: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x21dafdb: cmp    eax,r14d
    0x21dafde: jle    21dafe8
    0x21dafe0: add    ebx,0xffffffff
    0x21dafe3: cmp    ebx,r12d
    0x21dafe6: jle    21daff5
    0x21dafe8: add    rbp,0x8
    0x21dafec: cmp    r15,rbp
    0x21dafef: jne    21dafc0
    0x21daff1: xor    eax,eax
    0x21daff3: jmp    21daff7
    0x21daff5: mov    al,0x1
    0x21daff7: pop    rbx
    0x21daff8: pop    r12
    0x21daffa: pop    r14
    0x21daffc: pop    r15
    0x21daffe: pop    rbp
    0x21dafff: ret
    */
    xp2::unimplemented(0x21daf30);
}

// XP2 pending 0x21db000
bool VictorySupportFunctions::AheadInScore(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db000: push   rbp
    0x21db001: push   r15
    0x21db003: push   r14
    0x21db005: push   r12
    0x21db007: push   rbx
    0x21db008: mov    r12d,edx
    0x21db00b: mov    rbp,rsi
    0x21db00e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db013: mov    rdi,rax
    0x21db016: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x21db01b: mov    ebx,eax
    0x21db01d: mov    rdi,rbp
    0x21db020: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x21db025: mov    r14d,eax
    0x21db028: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db02d: mov    rdi,rax
    0x21db030: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21db035: mov    r15,rax
    0x21db038: mov    rdi,r15
    0x21db03b: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21db040: mov    rbp,rax
    0x21db043: mov    rdi,r15
    0x21db046: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21db04b: mov    r15,rax
    0x21db04e: cmp    rbp,r15
    0x21db051: je     21db09f
    0x21db053: cvtsi2ss xmm0,r12d
    0x21db058: mulss  xmm0,DWORD PTR [rip+0xc22b24]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21db060: cvtsi2ss xmm1,ebx
    0x21db064: mulss  xmm1,xmm0
    0x21db068: addss  xmm1,DWORD PTR [rip+0xc212e4]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21db070: cvttss2si r12d,xmm1
    0x21db075: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21db080: mov    rdi,QWORD PTR [rbp+0x0]
    0x21db084: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x21db089: cmp    eax,r14d
    0x21db08c: jle    21db096
    0x21db08e: add    ebx,0xffffffff
    0x21db091: cmp    ebx,r12d
    0x21db094: jle    21db0a3
    0x21db096: add    rbp,0x8
    0x21db09a: cmp    r15,rbp
    0x21db09d: jne    21db080
    0x21db09f: xor    eax,eax
    0x21db0a1: jmp    21db0a5
    0x21db0a3: mov    al,0x1
    0x21db0a5: pop    rbx
    0x21db0a6: pop    r12
    0x21db0a8: pop    r14
    0x21db0aa: pop    r15
    0x21db0ac: pop    rbp
    0x21db0ad: ret
    */
    xp2::unimplemented(0x21db000);
}

// XP2 pending 0x21db0b0
bool VictorySupportFunctions::LeadsNextPlaceInScore(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db0b0: push   rbp
    0x21db0b1: push   r15
    0x21db0b3: push   r14
    0x21db0b5: push   r12
    0x21db0b7: push   rbx
    0x21db0b8: mov    r14d,edx
    0x21db0bb: mov    rbx,rsi
    0x21db0be: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db0c3: mov    rdi,rax
    0x21db0c6: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x21db0cb: mov    rdi,rbx
    0x21db0ce: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x21db0d3: mov    r15d,eax
    0x21db0d6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db0db: mov    rdi,rax
    0x21db0de: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21db0e3: mov    rbp,rax
    0x21db0e6: mov    rdi,rbp
    0x21db0e9: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21db0ee: mov    rbx,rax
    0x21db0f1: mov    rdi,rbp
    0x21db0f4: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21db0f9: mov    r12,rax
    0x21db0fc: mov    ebp,0xffffffff
    0x21db101: cmp    rbx,r12
    0x21db104: je     21db134
    0x21db106: cs nop WORD PTR [rax+rax*1+0x0]
    0x21db110: mov    rdi,QWORD PTR [rbx]
    0x21db113: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x21db118: cmp    eax,r15d
    0x21db11b: jge    21db12b
    0x21db11d: cmp    eax,ebp
    0x21db11f: mov    ecx,ebp
    0x21db121: cmovge ecx,eax
    0x21db124: test   ebp,ebp
    0x21db126: cmovs  ecx,eax
    0x21db129: mov    ebp,ecx
    0x21db12b: add    rbx,0x8
    0x21db12f: cmp    r12,rbx
    0x21db132: jne    21db110
    0x21db134: add    ebp,r14d
    0x21db137: cmp    ebp,r15d
    0x21db13a: setl   al
    0x21db13d: pop    rbx
    0x21db13e: pop    r12
    0x21db140: pop    r14
    0x21db142: pop    r15
    0x21db144: pop    rbp
    0x21db145: ret
    */
    xp2::unimplemented(0x21db0b0);
}

// XP2 pending 0x21db390
bool VictorySupportFunctions::HasScientificWonder(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db390: push   rbp
    0x21db391: push   r15
    0x21db393: push   r14
    0x21db395: push   r13
    0x21db397: push   r12
    0x21db399: push   rbx
    0x21db39a: sub    rsp,0x28
    0x21db39e: mov    DWORD PTR [rsp+0xc],edx
    0x21db3a2: mov    QWORD PTR [rsp+0x10],rsi
    0x21db3a7: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x21db3ac: mov    rbx,rax
    0x21db3af: mov    rdi,rbx
    0x21db3b2: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x21db3b7: mov    rbp,rax
    0x21db3ba: mov    rdi,rbx
    0x21db3bd: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x21db3c2: mov    r14,rax
    0x21db3c5: xor    r12d,r12d
    0x21db3c8: cmp    rbp,r14
    0x21db3cb: je     21db506
    0x21db3d1: lea    r15,[rsp+0x20]
    0x21db3d6: mov    QWORD PTR [rsp],r14
    0x21db3da: jmp    21db490
    0x21db3df: mov    rdi,QWORD PTR [rsp+0x10]
    0x21db3e4: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21db3e9: mov    rbx,rax
    0x21db3ec: mov    rdi,rbx
    0x21db3ef: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21db3f4: mov    QWORD PTR [rsp+0x20],rax
    0x21db3f9: mov    rdi,rbx
    0x21db3fc: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21db401: mov    QWORD PTR [rsp+0x18],rax
    0x21db406: mov    r15,r13
    0x21db409: mov    rdi,r15
    0x21db40c: lea    r13,[rsp+0x18]
    0x21db411: mov    rsi,r13
    0x21db414: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21db419: test   al,al
    0x21db41b: je     21db480
    0x21db41d: mov    r14,QWORD PTR [rsp]
    0x21db421: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21db430: mov    rdi,r15
    0x21db433: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21db438: mov    rdi,rax
    0x21db43b: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x21db440: mov    rbx,rax
    0x21db443: mov    rdi,QWORD PTR [rbp+0x0]
    0x21db447: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x21db44c: mov    rdi,rbx
    0x21db44f: mov    esi,eax
    0x21db451: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x21db456: movzx  eax,al
    0x21db459: add    r12d,eax
    0x21db45c: test   al,al
    0x21db45e: jne    21db4fd
    0x21db464: mov    rdi,r15
    0x21db467: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21db46c: mov    rdi,r15
    0x21db46f: mov    rsi,r13
    0x21db472: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21db477: test   al,al
    0x21db479: jne    21db430
    0x21db47b: jmp    21db4fd
    0x21db480: mov    r14,QWORD PTR [rsp]
    0x21db484: jmp    21db4fd
    0x21db486: cs nop WORD PTR [rax+rax*1+0x0]
    0x21db490: mov    rdi,QWORD PTR [rbp+0x0]
    0x21db494: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x21db499: test   al,al
    0x21db49b: je     21db4fd
    0x21db49d: mov    r13,r15
    0x21db4a0: mov    rdi,QWORD PTR [rbp+0x0]
    0x21db4a4: call   1e83100 <GameCore::Definition::Building::GetYieldChanges() const@plt>
    0x21db4a9: mov    rbx,rax
    0x21db4ac: mov    rdi,rbx
    0x21db4af: call   1f35f60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::begin() const@plt>
    0x21db4b4: mov    r14,rax
    0x21db4b7: mov    rdi,rbx
    0x21db4ba: call   1f0b770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::end() const@plt>
    0x21db4bf: mov    r15,rax
    0x21db4c2: cmp    r14,r15
    0x21db4c5: je     21db4f6
    0x21db4c7: mov    rbx,QWORD PTR [rip+0x193857a]        # 3b13a48 <GameCore::YIELD_SCIENCE-0xf3ebc>
    0x21db4ce: xchg   ax,ax
    0x21db4d0: mov    rdi,QWORD PTR [r14]
    0x21db4d3: test   rdi,rdi
    0x21db4d6: je     21db4ed
    0x21db4d8: call   1f9e8d0 <GameCore::Definition::Building_YieldChange::GetYieldReference() const@plt>
    0x21db4dd: mov    rdi,rax
    0x21db4e0: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21db4e5: cmp    eax,DWORD PTR [rbx]
    0x21db4e7: je     21db3df
    0x21db4ed: add    r14,0x8
    0x21db4f1: cmp    r15,r14
    0x21db4f4: jne    21db4d0
    0x21db4f6: mov    r14,QWORD PTR [rsp]
    0x21db4fa: mov    r15,r13
    0x21db4fd: add    rbp,0x8
    0x21db501: cmp    rbp,r14
    0x21db504: jne    21db490
    0x21db506: cmp    r12d,DWORD PTR [rsp+0xc]
    0x21db50b: setge  al
    0x21db50e: add    rsp,0x28
    0x21db512: pop    rbx
    0x21db513: pop    r12
    0x21db515: pop    r13
    0x21db517: pop    r14
    0x21db519: pop    r15
    0x21db51b: pop    rbp
    0x21db51c: ret
    */
    xp2::unimplemented(0x21db390);
}

// XP2 pending 0x21db520
bool VictorySupportFunctions::HasTechLead(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db520: push   rbp
    0x21db521: push   r15
    0x21db523: push   r14
    0x21db525: push   r13
    0x21db527: push   r12
    0x21db529: push   rbx
    0x21db52a: push   rax
    0x21db52b: mov    r12d,edx
    0x21db52e: mov    rbx,rsi
    0x21db531: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db536: mov    rdi,rax
    0x21db539: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x21db53e: mov    r13d,eax
    0x21db541: mov    rdi,rbx
    0x21db544: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21db549: mov    rdi,rax
    0x21db54c: call   1f0d930 <GameCore::Player::Stats::GetNumTechsResearched() const@plt>
    0x21db551: mov    r15d,eax
    0x21db554: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db559: mov    rdi,rax
    0x21db55c: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21db561: mov    rbx,rax
    0x21db564: mov    rdi,rbx
    0x21db567: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21db56c: mov    rbp,rax
    0x21db56f: mov    rdi,rbx
    0x21db572: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21db577: mov    r14,rax
    0x21db57a: mov    al,0x1
    0x21db57c: cmp    rbp,r14
    0x21db57f: je     21db5dd
    0x21db581: cvtsi2ss xmm0,r12d
    0x21db586: mulss  xmm0,DWORD PTR [rip+0xc225f6]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21db58e: cvtsi2ss xmm1,r13d
    0x21db593: mulss  xmm1,xmm0
    0x21db597: addss  xmm1,DWORD PTR [rip+0xc20db5]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21db59f: cvttss2si r12d,xmm1
    0x21db5a4: xor    ebx,ebx
    0x21db5a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21db5b0: mov    rdi,QWORD PTR [rbp+0x0]
    0x21db5b4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21db5b9: mov    rdi,rax
    0x21db5bc: call   1f0d930 <GameCore::Player::Stats::GetNumTechsResearched() const@plt>
    0x21db5c1: cmp    eax,r15d
    0x21db5c4: jle    21db5ce
    0x21db5c6: cmp    ebx,r12d
    0x21db5c9: jge    21db5db
    0x21db5cb: add    ebx,0x1
    0x21db5ce: add    rbp,0x8
    0x21db5d2: cmp    r14,rbp
    0x21db5d5: jne    21db5b0
    0x21db5d7: mov    al,0x1
    0x21db5d9: jmp    21db5dd
    0x21db5db: xor    eax,eax
    0x21db5dd: add    rsp,0x8
    0x21db5e1: pop    rbx
    0x21db5e2: pop    r12
    0x21db5e4: pop    r13
    0x21db5e6: pop    r14
    0x21db5e8: pop    r15
    0x21db5ea: pop    rbp
    0x21db5eb: ret
    */
    xp2::unimplemented(0x21db520);
}

// XP2 pending 0x21db5f0
bool VictorySupportFunctions::FinishedSpaceProject(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db5f0: push   rbp
    0x21db5f1: push   r15
    0x21db5f3: push   r14
    0x21db5f5: push   r12
    0x21db5f7: push   rbx
    0x21db5f8: mov    r14d,edx
    0x21db5fb: mov    rdi,rsi
    0x21db5fe: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21db603: mov    r15,rax
    0x21db606: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x21db60b: mov    rbx,rax
    0x21db60e: mov    rdi,rbx
    0x21db611: call   1e14930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin() const@plt>
    0x21db616: mov    rbp,rax
    0x21db619: mov    rdi,rbx
    0x21db61c: call   1e2c7e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end() const@plt>
    0x21db621: mov    r12,rax
    0x21db624: xor    ebx,ebx
    0x21db626: cmp    rbp,r12
    0x21db629: je     21db662
    0x21db62b: nop    DWORD PTR [rax+rax*1+0x0]
    0x21db630: mov    rdi,QWORD PTR [rbp+0x0]
    0x21db634: call   1e84ee0 <GameCore::Definition::Project::IsSpaceRace() const@plt>
    0x21db639: test   al,al
    0x21db63b: je     21db659
    0x21db63d: mov    rdi,QWORD PTR [rbp+0x0]
    0x21db641: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x21db646: mov    rdi,r15
    0x21db649: mov    esi,eax
    0x21db64b: call   1f46820 <GameCore::Player::Stats::GetNumProjectsAdvanced(GameCore::ProjectTypes) const@plt>
    0x21db650: xor    ecx,ecx
    0x21db652: test   eax,eax
    0x21db654: setg   cl
    0x21db657: add    ebx,ecx
    0x21db659: add    rbp,0x8
    0x21db65d: cmp    r12,rbp
    0x21db660: jne    21db630
    0x21db662: cmp    ebx,r14d
    0x21db665: setge  al
    0x21db668: pop    rbx
    0x21db669: pop    r12
    0x21db66b: pop    r14
    0x21db66d: pop    r15
    0x21db66f: pop    rbp
    0x21db670: ret
    */
    xp2::unimplemented(0x21db5f0);
}

// XP2 pending 0x21db680
bool VictorySupportFunctions::BehindInMilitary(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db680: push   rbp
    0x21db681: push   r15
    0x21db683: push   r14
    0x21db685: push   r13
    0x21db687: push   r12
    0x21db689: push   rbx
    0x21db68a: push   rax
    0x21db68b: mov    r15d,edx
    0x21db68e: mov    rbx,rsi
    0x21db691: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db696: mov    rdi,rax
    0x21db699: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x21db69e: mov    r12d,eax
    0x21db6a1: mov    rdi,rbx
    0x21db6a4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21db6a9: mov    ebp,0x1
    0x21db6ae: mov    esi,0xffffffff
    0x21db6b3: mov    edx,0x1
    0x21db6b8: mov    rdi,rax
    0x21db6bb: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x21db6c0: mov    r14d,eax
    0x21db6c3: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db6c8: mov    rdi,rax
    0x21db6cb: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21db6d0: mov    r13,rax
    0x21db6d3: mov    rdi,r13
    0x21db6d6: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21db6db: mov    rbx,rax
    0x21db6de: mov    rdi,r13
    0x21db6e1: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21db6e6: mov    r13,rax
    0x21db6e9: cmp    rbx,r13
    0x21db6ec: je     21db750
    0x21db6ee: cvtsi2ss xmm0,r15d
    0x21db6f3: mulss  xmm0,DWORD PTR [rip+0xc2f6e1]        # 2e0addc <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x3c>
    0x21db6fb: addss  xmm0,DWORD PTR [rip+0xc1f569]        # 2dfac6c <_fini+0xc98>
    0x21db703: cvtsi2ss xmm1,r12d
    0x21db708: mulss  xmm1,xmm0
    0x21db70c: addss  xmm1,DWORD PTR [rip+0xc20c40]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21db714: cvttss2si r15d,xmm1
    0x21db719: nop    DWORD PTR [rax+0x0]
    0x21db720: mov    rdi,QWORD PTR [rbx]
    0x21db723: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21db728: mov    esi,0xffffffff
    0x21db72d: mov    edx,0x1
    0x21db732: mov    rdi,rax
    0x21db735: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x21db73a: cmp    eax,r14d
    0x21db73d: jle    21db747
    0x21db73f: add    ebp,0x1
    0x21db742: cmp    ebp,r15d
    0x21db745: jge    21db754
    0x21db747: add    rbx,0x8
    0x21db74b: cmp    r13,rbx
    0x21db74e: jne    21db720
    0x21db750: xor    eax,eax
    0x21db752: jmp    21db756
    0x21db754: mov    al,0x1
    0x21db756: add    rsp,0x8
    0x21db75a: pop    rbx
    0x21db75b: pop    r12
    0x21db75d: pop    r13
    0x21db75f: pop    r14
    0x21db761: pop    r15
    0x21db763: pop    rbp
    0x21db764: ret
    */
    xp2::unimplemented(0x21db680);
}

// XP2 pending 0x21db770
bool VictorySupportFunctions::HasAgenda(const GameCore::Player::Instance & player, int threshold, const char * agendaName) {
    /* XP2 assembly
    0x21db770: push   rbp
    0x21db771: push   r14
    0x21db773: push   rbx
    0x21db774: mov    rbp,rcx
    0x21db777: mov    rbx,rsi
    0x21db77a: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x21db77f: mov    rdi,rax
    0x21db782: mov    rsi,rbp
    0x21db785: call   1f12580 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::Find(char const*) const@plt>
    0x21db78a: test   rax,rax
    0x21db78d: je     21db79b
    0x21db78f: mov    rdi,rax
    0x21db792: call   1f7d1e0 <GameCore::Definition::Agenda::GetCollectionIndex() const@plt>
    0x21db797: mov    ebp,eax
    0x21db799: jmp    21db7a0
    0x21db79b: mov    ebp,0xffffffff
    0x21db7a0: mov    rdi,rbx
    0x21db7a3: call   1edb750 <GameCore::Player::Instance::GetAgendas() const@plt>
    0x21db7a8: mov    r14,rax
    0x21db7ab: mov    rdi,r14
    0x21db7ae: call   1f84c00 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21db7b3: mov    rbx,rax
    0x21db7b6: mov    rdi,r14
    0x21db7b9: call   1ea9110 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21db7be: cmp    rbx,rax
    0x21db7c1: je     21db7dd
    0x21db7c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21db7d0: cmp    DWORD PTR [rbx],ebp
    0x21db7d2: je     21db7dd
    0x21db7d4: add    rbx,0x4
    0x21db7d8: cmp    rax,rbx
    0x21db7db: jne    21db7d0
    0x21db7dd: mov    rdi,r14
    0x21db7e0: call   1ea9110 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21db7e5: cmp    rbx,rax
    0x21db7e8: setne  al
    0x21db7eb: pop    rbx
    0x21db7ec: pop    r14
    0x21db7ee: pop    rbp
    0x21db7ef: ret
    */
    xp2::unimplemented(0x21db770);
}

// XP2 pending 0x21db7f0
bool VictorySupportFunctions::CanSeeSettleSpot(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db7f0: push   rbp
    0x21db7f1: push   r15
    0x21db7f3: push   r14
    0x21db7f5: push   rbx
    0x21db7f6: sub    rsp,0x18
    0x21db7fa: mov    r15d,edx
    0x21db7fd: mov    rbx,rsi
    0x21db800: lea    r14,[rsp+0x10]
    0x21db805: mov    rdi,r14
    0x21db808: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21db80d: mov    rdi,rbx
    0x21db810: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x21db815: mov    rbx,rax
    0x21db818: lea    rbp,[rsp+0x8]
    0x21db81d: mov    rdi,rbp
    0x21db820: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21db825: mov    rdi,rbx
    0x21db828: mov    rsi,r14
    0x21db82b: mov    rdx,rbp
    0x21db82e: call   1e7dbc0 <GameCore::AI::GrandStrategic::GetBestSettleLocation(GameCore::PlotCoord&, GameCore::PlotCoord) const@plt>
    0x21db833: cmp    eax,r15d
    0x21db836: setge  al
    0x21db839: add    rsp,0x18
    0x21db83d: pop    rbx
    0x21db83e: pop    r14
    0x21db840: pop    r15
    0x21db842: pop    rbp
    0x21db843: ret
    */
    xp2::unimplemented(0x21db7f0);
}

// XP2 pending 0x21db850
bool VictorySupportFunctions::FewCities(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db850: push   rbx
    0x21db851: mov    ebx,edx
    0x21db853: mov    rdi,rsi
    0x21db856: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21db85b: mov    rdi,rax
    0x21db85e: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x21db863: cmp    eax,ebx
    0x21db865: setle  al
    0x21db868: pop    rbx
    0x21db869: ret
    */
    xp2::unimplemented(0x21db850);
}

// XP2 pending 0x21db870
bool VictorySupportFunctions::FewCityUnderThreat(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db870: push   rbp
    0x21db871: push   r15
    0x21db873: push   r14
    0x21db875: push   rbx
    0x21db876: sub    rsp,0x18
    0x21db87a: mov    r14d,edx
    0x21db87d: mov    rdi,rsi
    0x21db880: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21db885: mov    rbx,rax
    0x21db888: mov    rdi,rbx
    0x21db88b: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21db890: mov    QWORD PTR [rsp+0x10],rax
    0x21db895: mov    rdi,rbx
    0x21db898: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21db89d: mov    QWORD PTR [rsp+0x8],rax
    0x21db8a2: lea    rdi,[rsp+0x10]
    0x21db8a7: lea    rsi,[rsp+0x8]
    0x21db8ac: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21db8b1: test   al,al
    0x21db8b3: je     21db90b
    0x21db8b5: xor    ebp,ebp
    0x21db8b7: lea    rbx,[rsp+0x10]
    0x21db8bc: lea    r15,[rsp+0x8]
    0x21db8c1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21db8d0: mov    rdi,rbx
    0x21db8d3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21db8d8: mov    rdi,rax
    0x21db8db: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21db8e0: mov    rdi,rax
    0x21db8e3: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x21db8e8: test   al,al
    0x21db8ea: je     21db8f4
    0x21db8ec: cmp    ebp,r14d
    0x21db8ef: jge    21db918
    0x21db8f1: add    ebp,0x1
    0x21db8f4: mov    rdi,rbx
    0x21db8f7: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21db8fc: mov    rdi,rbx
    0x21db8ff: mov    rsi,r15
    0x21db902: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21db907: test   al,al
    0x21db909: jne    21db8d0
    0x21db90b: mov    al,0x1
    0x21db90d: add    rsp,0x18
    0x21db911: pop    rbx
    0x21db912: pop    r14
    0x21db914: pop    r15
    0x21db916: pop    rbp
    0x21db917: ret
    0x21db918: xor    eax,eax
    0x21db91a: jmp    21db90d
    */
    xp2::unimplemented(0x21db870);
}

// XP2 pending 0x21db920
bool VictorySupportFunctions::FewMajorWars(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db920: push   rbx
    0x21db921: mov    ebx,edx
    0x21db923: mov    rdi,rsi
    0x21db926: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21db92b: mov    rdi,rax
    0x21db92e: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x21db933: cmp    eax,ebx
    0x21db935: setle  al
    0x21db938: pop    rbx
    0x21db939: ret
    */
    xp2::unimplemented(0x21db920);
}

// XP2 pending 0x21db940
bool VictorySupportFunctions::IsInDarkAge(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db940: push   r14
    0x21db942: push   rbx
    0x21db943: push   rax
    0x21db944: mov    rbx,rsi
    0x21db947: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x21db94c: mov    r14,rax
    0x21db94f: mov    rdi,rbx
    0x21db952: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21db957: mov    rdi,r14
    0x21db95a: mov    esi,eax
    0x21db95c: add    rsp,0x8
    0x21db960: pop    rbx
    0x21db961: pop    r14
    0x21db963: jmp    1efa460 <GameCore::Game::Eras::HasDarkAge(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x21db940);
}

// XP2 pending 0x21db970
bool VictorySupportFunctions::CallLuaFunction(const GameCore::Player::Instance & player, int threshold, const char * functionName) {
    /* XP2 assembly
    0x21db970: push   rbp
    0x21db971: push   r15
    0x21db973: push   r14
    0x21db975: push   r13
    0x21db977: push   r12
    0x21db979: push   rbx
    0x21db97a: sub    rsp,0x18
    0x21db97e: mov    r12,rcx
    0x21db981: mov    r15d,edx
    0x21db984: mov    rbp,rsi
    0x21db987: test   r12,r12
    0x21db98a: je     21dba18
    0x21db990: lea    rbx,[rsp+0x10]
    0x21db995: mov    rdi,rbx
    0x21db998: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x21db99d: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x21db9a2: mov    r14,rax
    0x21db9a5: mov    rdi,rbx
    0x21db9a8: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x21db9ad: mov    rbx,rax
    0x21db9b0: mov    rax,QWORD PTR [rbx]
    0x21db9b3: mov    r13,QWORD PTR [rax+0x20]
    0x21db9b7: mov    rdi,rbp
    0x21db9ba: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21db9bf: mov    rdi,rbx
    0x21db9c2: mov    esi,eax
    0x21db9c4: call   r13
    0x21db9c7: lea    rdi,[rsp+0x10]
    0x21db9cc: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x21db9d1: mov    rcx,QWORD PTR [rax]
    0x21db9d4: mov    rdi,rax
    0x21db9d7: mov    esi,r15d
    0x21db9da: call   QWORD PTR [rcx+0x20]
    0x21db9dd: mov    BYTE PTR [rsp+0xf],0x0
    0x21db9e2: lea    rdi,[rsp+0x10]
    0x21db9e7: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x21db9ec: lea    rcx,[rsp+0xf]
    0x21db9f1: mov    rdi,r14
    0x21db9f4: mov    rsi,r12
    0x21db9f7: mov    rdx,rax
    0x21db9fa: call   1e970e0 <GameCore::Lua::Utility::CallHook(GameCore::Interfaces::IScriptSystem1*, char const*, GameCore::Interfaces::IScriptSystemArgs1*, bool&)@plt>
    0x21db9ff: mov    ebp,eax
    0x21dba01: cmp    BYTE PTR [rsp+0xf],0x0
    0x21dba06: setne  bl
    0x21dba09: lea    rdi,[rsp+0x10]
    0x21dba0e: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x21dba13: test   bpl,bpl
    0x21dba16: jne    21dba1a
    0x21dba18: xor    ebx,ebx
    0x21dba1a: mov    eax,ebx
    0x21dba1c: add    rsp,0x18
    0x21dba20: pop    rbx
    0x21dba21: pop    r12
    0x21dba23: pop    r13
    0x21dba25: pop    r14
    0x21dba27: pop    r15
    0x21dba29: pop    rbp
    0x21dba2a: ret
    0x21dba2b: jmp    21dba2d
    0x21dba2d: mov    rbx,rax
    0x21dba30: lea    rdi,[rsp+0x10]
    0x21dba35: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x21dba3a: mov    rdi,rbx
    0x21dba3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21db970);
}

// XP2 pending 0x21dba50
bool VictorySupportFunctions::IsOnIsland(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dba50: push   rax
    0x21dba51: mov    rdi,rsi
    0x21dba54: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x21dba59: mov    rdi,rax
    0x21dba5c: pop    rax
    0x21dba5d: jmp    1f05f00 <GameCore::AI::GrandStrategic::IsOnIsland() const@plt>
    */
    xp2::unimplemented(0x21dba50);
}

// XP2 pending 0x21dba70
bool VictorySupportFunctions::CannotFoundReligion(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dba70: push   rbp
    0x21dba71: push   r15
    0x21dba73: push   r14
    0x21dba75: push   r12
    0x21dba77: push   rbx
    0x21dba78: mov    r14,rsi
    0x21dba7b: mov    rdi,r14
    0x21dba7e: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21dba83: mov    rdi,rax
    0x21dba86: call   1e6bd90 <GameCore::Player::Religion::HasCreatedReligion() const@plt>
    0x21dba8b: test   al,al
    0x21dba8d: je     21dba97
    0x21dba8f: xor    r15d,r15d
    0x21dba92: jmp    21dbb3c
    0x21dba97: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x21dba9c: mov    rbp,rax
    0x21dba9f: mov    rdi,rbp
    0x21dbaa2: call   1e21bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() const@plt>
    0x21dbaa7: mov    rbx,rax
    0x21dbaaa: mov    rdi,rbp
    0x21dbaad: call   1e37620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() const@plt>
    0x21dbab2: mov    rbp,rax
    0x21dbab5: mov    r15b,0x1
    0x21dbab8: cmp    rbx,rbp
    0x21dbabb: je     21dbb3c
    0x21dbabd: mov    r12,QWORD PTR [rip+0x192c8cc]        # 3b08390 <GameCore::PSEUDOYIELD_GPP_PROPHET-0xf8354>
    0x21dbac4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21dbad0: mov    rdi,QWORD PTR [rbx]
    0x21dbad3: call   1e81aa0 <GameCore::Definition::GreatPersonClass::GetPseudoYieldReference() const@plt>
    0x21dbad8: test   rax,rax
    0x21dbadb: je     21dbaf3
    0x21dbadd: mov    rdi,QWORD PTR [rbx]
    0x21dbae0: call   1e81aa0 <GameCore::Definition::GreatPersonClass::GetPseudoYieldReference() const@plt>
    0x21dbae5: mov    rdi,rax
    0x21dbae8: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21dbaed: cmp    eax,DWORD PTR [r12]
    0x21dbaf1: je     21dbafe
    0x21dbaf3: add    rbx,0x8
    0x21dbaf7: cmp    rbp,rbx
    0x21dbafa: jne    21dbad0
    0x21dbafc: jmp    21dbb3c
    0x21dbafe: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x21dbb03: mov    rbp,rax
    0x21dbb06: mov    rdi,QWORD PTR [rbx]
    0x21dbb09: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x21dbb0e: mov    ebx,eax
    0x21dbb10: mov    rdi,rbp
    0x21dbb13: mov    esi,ebx
    0x21dbb15: call   1fb9128 <GameCore::Game::GreatPeople::IsClassAvailable(GameCore::GreatPersonClassTypes) const@plt>
    0x21dbb1a: test   al,al
    0x21dbb1c: jne    21dba8f
    0x21dbb22: mov    rdi,r14
    0x21dbb25: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dbb2a: mov    rdi,rbp
    0x21dbb2d: mov    esi,ebx
    0x21dbb2f: mov    edx,eax
    0x21dbb31: call   1e88440 <GameCore::Game::GreatPeople::CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes, GameCore::PlayerTypes) const@plt>
    0x21dbb36: test   eax,eax
    0x21dbb38: sete   r15b
    0x21dbb3c: mov    eax,r15d
    0x21dbb3f: pop    rbx
    0x21dbb40: pop    r12
    0x21dbb42: pop    r14
    0x21dbb44: pop    r15
    0x21dbb46: pop    rbp
    0x21dbb47: ret
    */
    xp2::unimplemented(0x21dba70);
}

// XP2 pending 0x21dbb50
bool VictorySupportFunctions::HandicapBelow(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dbb50: push   rbx
    0x21dbb51: mov    ebx,edx
    0x21dbb53: mov    rdi,rsi
    0x21dbb56: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21dbb5b: cmp    eax,ebx
    0x21dbb5d: setle  al
    0x21dbb60: pop    rbx
    0x21dbb61: ret
    */
    xp2::unimplemented(0x21dbb50);
}

// XP2 pending 0x21dbb70
bool VictorySupportFunctions::ReligionDestroyed(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dbb70: push   rbp
    0x21dbb71: push   r15
    0x21dbb73: push   r14
    0x21dbb75: push   r13
    0x21dbb77: push   r12
    0x21dbb79: push   rbx
    0x21dbb7a: sub    rsp,0x18
    0x21dbb7e: mov    rbx,rsi
    0x21dbb81: mov    rdi,rbx
    0x21dbb84: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21dbb89: mov    rdi,rax
    0x21dbb8c: call   1e6bd90 <GameCore::Player::Religion::HasCreatedReligion() const@plt>
    0x21dbb91: test   al,al
    0x21dbb93: je     21dbc6c
    0x21dbb99: mov    rdi,rbx
    0x21dbb9c: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21dbba1: mov    rdi,rax
    0x21dbba4: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x21dbba9: mov    ebx,eax
    0x21dbbab: cmp    ebx,0xffffffff
    0x21dbbae: je     21dbc6c
    0x21dbbb4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21dbbb9: mov    rdi,rax
    0x21dbbbc: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x21dbbc1: mov    rbp,rax
    0x21dbbc4: mov    rdi,rbp
    0x21dbbc7: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21dbbcc: mov    r12,rax
    0x21dbbcf: mov    rdi,rbp
    0x21dbbd2: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21dbbd7: mov    r14b,0x1
    0x21dbbda: mov    QWORD PTR [rsp],rax
    0x21dbbde: cmp    r12,rax
    0x21dbbe1: je     21dbc6f
    0x21dbbe7: lea    rbp,[rsp+0x10]
    0x21dbbec: lea    r13,[rsp+0x8]
    0x21dbbf1: mov    rdi,QWORD PTR [r12]
    0x21dbbf5: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21dbbfa: mov    r15,rax
    0x21dbbfd: mov    rdi,r15
    0x21dbc00: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21dbc05: mov    QWORD PTR [rsp+0x10],rax
    0x21dbc0a: mov    rdi,r15
    0x21dbc0d: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21dbc12: mov    QWORD PTR [rsp+0x8],rax
    0x21dbc17: jmp    21dbc28
    0x21dbc19: nop    DWORD PTR [rax+0x0]
    0x21dbc20: mov    rdi,rbp
    0x21dbc23: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21dbc28: mov    rdi,rbp
    0x21dbc2b: mov    rsi,r13
    0x21dbc2e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21dbc33: test   al,al
    0x21dbc35: je     21dbc60
    0x21dbc37: mov    rdi,rbp
    0x21dbc3a: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21dbc3f: mov    rdi,rax
    0x21dbc42: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x21dbc47: mov    rdi,rax
    0x21dbc4a: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x21dbc4f: cmp    eax,ebx
    0x21dbc51: jne    21dbc20
    0x21dbc53: jmp    21dbc6c
    0x21dbc55: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21dbc60: add    r12,0x8
    0x21dbc64: cmp    r12,QWORD PTR [rsp]
    0x21dbc68: jne    21dbbf1
    0x21dbc6a: jmp    21dbc6f
    0x21dbc6c: xor    r14d,r14d
    0x21dbc6f: mov    eax,r14d
    0x21dbc72: add    rsp,0x18
    0x21dbc76: pop    rbx
    0x21dbc77: pop    r12
    0x21dbc79: pop    r13
    0x21dbc7b: pop    r14
    0x21dbc7d: pop    r15
    0x21dbc7f: pop    rbp
    0x21dbc80: ret
    */
    xp2::unimplemented(0x21dbb70);
}

// XP2 pending 0x21dbc90
bool VictorySupportFunctions::IsNotMajorCiv(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dbc90: push   rax
    0x21dbc91: mov    rdi,rsi
    0x21dbc94: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x21dbc99: xor    al,0x1
    0x21dbc9b: pop    rcx
    0x21dbc9c: ret
    */
    xp2::unimplemented(0x21dbc90);
}

// XP2 pending 0x21dbca0
void VictorySupportFunctions::Uninitialize() {
    /* XP2 assembly
    0x21dbca0: jmp    1f48550 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::clear()@plt>
    */
    xp2::unimplemented(0x21dbca0);
}

// XP2 pending 0x21dbcb0
bool VictorySupportFunctions::GoodYieldCity(const GameCore::Player::Instance & player, int threshold, GameCore::YieldTypes yield) {
    /* XP2 assembly
    0x21dbcb0: push   rbp
    0x21dbcb1: push   r15
    0x21dbcb3: push   r14
    0x21dbcb5: push   r13
    0x21dbcb7: push   r12
    0x21dbcb9: push   rbx
    0x21dbcba: sub    rsp,0x28
    0x21dbcbe: mov    r14d,ecx
    0x21dbcc1: mov    r15d,edx
    0x21dbcc4: mov    rdi,rsi
    0x21dbcc7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21dbccc: mov    rdi,rax
    0x21dbccf: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21dbcd4: mov    rbx,rax
    0x21dbcd7: mov    rdi,rbx
    0x21dbcda: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x21dbcdf: mov    QWORD PTR [rsp+0x10],rax
    0x21dbce4: mov    rdi,rbx
    0x21dbce7: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x21dbcec: mov    QWORD PTR [rsp+0x8],rax
    0x21dbcf1: lea    rdi,[rsp+0x10]
    0x21dbcf6: lea    rsi,[rsp+0x8]
    0x21dbcfb: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21dbd00: test   al,al
    0x21dbd02: je     21dbd71
    0x21dbd04: lea    rbx,[rsp+0x10]
    0x21dbd09: lea    r12,[rsp+0x20]
    0x21dbd0e: lea    rbp,[rsp+0x18]
    0x21dbd13: lea    r13,[rsp+0x8]
    0x21dbd18: nop    DWORD PTR [rax+rax*1+0x0]
    0x21dbd20: mov    rdi,rbx
    0x21dbd23: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21dbd28: mov    rdi,rax
    0x21dbd2b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21dbd30: xor    ecx,ecx
    0x21dbd32: mov    rdi,r12
    0x21dbd35: mov    rsi,rax
    0x21dbd38: mov    edx,r14d
    0x21dbd3b: call   1eee2d0 <GameCore::AI::CityBuild::YieldAdvantage(GameCore::YieldTypes, bool) const@plt>
    0x21dbd40: mov    rdi,rbp
    0x21dbd43: mov    esi,r15d
    0x21dbd46: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21dbd4b: mov    rdi,r12
    0x21dbd4e: mov    rsi,rbp
    0x21dbd51: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x21dbd56: test   al,al
    0x21dbd58: jne    21dbd75
    0x21dbd5a: mov    rdi,rbx
    0x21dbd5d: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21dbd62: mov    rdi,rbx
    0x21dbd65: mov    rsi,r13
    0x21dbd68: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21dbd6d: test   al,al
    0x21dbd6f: jne    21dbd20
    0x21dbd71: xor    eax,eax
    0x21dbd73: jmp    21dbd77
    0x21dbd75: mov    al,0x1
    0x21dbd77: add    rsp,0x28
    0x21dbd7b: pop    rbx
    0x21dbd7c: pop    r12
    0x21dbd7e: pop    r13
    0x21dbd80: pop    r14
    0x21dbd82: pop    r15
    0x21dbd84: pop    rbp
    0x21dbd85: ret
    */
    xp2::unimplemented(0x21dbcb0);
}

// XP2 pending 0x21dbd90
bool VictorySupportFunctions::GoodYieldEmpire(const GameCore::Player::Instance & player, int threshold, GameCore::YieldTypes yield) {
    /* XP2 assembly
    0x21dbd90: push   rbp
    0x21dbd91: push   r15
    0x21dbd93: push   r14
    0x21dbd95: push   r13
    0x21dbd97: push   r12
    0x21dbd99: push   rbx
    0x21dbd9a: sub    rsp,0x28
    0x21dbd9e: mov    ebx,ecx
    0x21dbda0: mov    DWORD PTR [rsp+0x8],edx
    0x21dbda4: mov    rbp,rsi
    0x21dbda7: mov    rdi,rbp
    0x21dbdaa: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dbdaf: mov    rdi,rsp
    0x21dbdb2: mov    ecx,0x1
    0x21dbdb7: mov    rsi,rax
    0x21dbdba: mov    DWORD PTR [rsp+0xc],ebx
    0x21dbdbe: mov    edx,ebx
    0x21dbdc0: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x21dbdc5: mov    QWORD PTR [rsp+0x18],rbp
    0x21dbdca: mov    rdi,rbp
    0x21dbdcd: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21dbdd2: mov    QWORD PTR [rsp+0x10],rax
    0x21dbdd7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21dbddc: mov    rdi,rax
    0x21dbddf: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21dbde4: mov    rbx,rax
    0x21dbde7: mov    rdi,rbx
    0x21dbdea: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21dbdef: mov    rbp,rax
    0x21dbdf2: mov    rdi,rbx
    0x21dbdf5: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21dbdfa: mov    r13,rax
    0x21dbdfd: cmp    rbp,r13
    0x21dbe00: je     21dbe9f
    0x21dbe06: xor    r14d,r14d
    0x21dbe09: xor    r12d,r12d
    0x21dbe0c: nop    DWORD PTR [rax+0x0]
    0x21dbe10: mov    rdi,QWORD PTR [rbp+0x0]
    0x21dbe14: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dbe19: mov    r15d,eax
    0x21dbe1c: mov    rdi,QWORD PTR [rsp+0x18]
    0x21dbe21: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dbe26: cmp    r15d,eax
    0x21dbe29: jne    21dbe40
    0x21dbe2b: add    r14d,0x1
    0x21dbe2f: add    r12d,0x1
    0x21dbe33: jmp    21dbe90
    0x21dbe35: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21dbe40: mov    rdi,QWORD PTR [rbp+0x0]
    0x21dbe44: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dbe49: mov    rdi,QWORD PTR [rsp+0x10]
    0x21dbe4e: mov    esi,eax
    0x21dbe50: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x21dbe55: test   al,al
    0x21dbe57: je     21dbe90
    0x21dbe59: add    r12d,0x1
    0x21dbe5d: mov    rdi,QWORD PTR [rbp+0x0]
    0x21dbe61: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dbe66: mov    ecx,0x1
    0x21dbe6b: lea    rbx,[rsp+0x20]
    0x21dbe70: mov    rdi,rbx
    0x21dbe73: mov    rsi,rax
    0x21dbe76: mov    edx,DWORD PTR [rsp+0xc]
    0x21dbe7a: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x21dbe7f: mov    rdi,rbx
    0x21dbe82: mov    rsi,rsp
    0x21dbe85: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x21dbe8a: movzx  eax,al
    0x21dbe8d: add    r14d,eax
    0x21dbe90: add    rbp,0x8
    0x21dbe94: cmp    r13,rbp
    0x21dbe97: jne    21dbe10
    0x21dbe9d: jmp    21dbea5
    0x21dbe9f: xor    r12d,r12d
    0x21dbea2: xor    r14d,r14d
    0x21dbea5: imul   r12d,DWORD PTR [rsp+0x8]
    0x21dbeab: movsxd rax,r12d
    0x21dbeae: imul   rax,rax,0x51eb851f
    0x21dbeb5: mov    rcx,rax
    0x21dbeb8: shr    rcx,0x3f
    0x21dbebc: sar    rax,0x25
    0x21dbec0: add    eax,ecx
    0x21dbec2: cmp    r14d,eax
    0x21dbec5: setge  al
    0x21dbec8: add    rsp,0x28
    0x21dbecc: pop    rbx
    0x21dbecd: pop    r12
    0x21dbecf: pop    r13
    0x21dbed1: pop    r14
    0x21dbed3: pop    r15
    0x21dbed5: pop    rbp
    0x21dbed6: ret
    */
    xp2::unimplemented(0x21dbd90);
}

// XP2 pending 0x21dbee0
bool VictorySupportFunctions::HasGreatPerson(const GameCore::Player::Instance & player, int threshold, const GameCore::Definition::GreatPersonClass * gpType) {
    /* XP2 assembly
    0x21dbee0: push   rbp
    0x21dbee1: push   r15
    0x21dbee3: push   r14
    0x21dbee5: push   rbx
    0x21dbee6: push   rax
    0x21dbee7: mov    r14d,edx
    0x21dbeea: mov    rbx,rsi
    0x21dbeed: test   rcx,rcx
    0x21dbef0: je     21dbf22
    0x21dbef2: mov    rdi,rcx
    0x21dbef5: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x21dbefa: mov    r15d,eax
    0x21dbefd: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x21dbf02: mov    rbp,rax
    0x21dbf05: mov    rdi,rbx
    0x21dbf08: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dbf0d: mov    rdi,rbp
    0x21dbf10: mov    esi,r15d
    0x21dbf13: mov    edx,eax
    0x21dbf15: call   1e88440 <GameCore::Game::GreatPeople::CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes, GameCore::PlayerTypes) const@plt>
    0x21dbf1a: cmp    eax,r14d
    0x21dbf1d: setge  al
    0x21dbf20: jmp    21dbf24
    0x21dbf22: xor    eax,eax
    0x21dbf24: add    rsp,0x8
    0x21dbf28: pop    rbx
    0x21dbf29: pop    r14
    0x21dbf2b: pop    r15
    0x21dbf2d: pop    rbp
    0x21dbf2e: ret
    */
    xp2::unimplemented(0x21dbee0);
}

// XP2 pending 0x21dbf30
bool VictorySupportFunctions::IsInEra(const GameCore::Player::Instance & player, int, unsigned int eraHash) {
    /* XP2 assembly
    0x21dbf30: push   rbp
    0x21dbf31: push   r15
    0x21dbf33: push   r14
    0x21dbf35: push   rbx
    0x21dbf36: push   rax
    0x21dbf37: mov    ebx,ecx
    0x21dbf39: mov    r14,rsi
    0x21dbf3c: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x21dbf41: mov    rdi,rax
    0x21dbf44: mov    esi,ebx
    0x21dbf46: call   1f08c60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::Find(unsigned int) const@plt>
    0x21dbf4b: mov    rbx,rax
    0x21dbf4e: test   rbx,rbx
    0x21dbf51: je     21dbf94
    0x21dbf53: mov    rdi,r14
    0x21dbf56: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x21dbf5b: cmp    eax,0xffffffff
    0x21dbf5e: je     21dbf94
    0x21dbf60: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x21dbf65: mov    r15,rax
    0x21dbf68: mov    rdi,r14
    0x21dbf6b: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x21dbf70: mov    rdi,r15
    0x21dbf73: mov    esi,eax
    0x21dbf75: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x21dbf7a: mov    rdi,rax
    0x21dbf7d: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x21dbf82: mov    ebp,eax
    0x21dbf84: mov    rdi,rbx
    0x21dbf87: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x21dbf8c: mov    ecx,eax
    0x21dbf8e: mov    al,0x1
    0x21dbf90: cmp    ebp,ecx
    0x21dbf92: jge    21dbf96
    0x21dbf94: xor    eax,eax
    0x21dbf96: add    rsp,0x8
    0x21dbf9a: pop    rbx
    0x21dbf9b: pop    r14
    0x21dbf9d: pop    r15
    0x21dbf9f: pop    rbp
    0x21dbfa0: ret
    */
    xp2::unimplemented(0x21dbf30);
}

// XP2 pending 0x21dbfb0
bool VictorySupportFunctions::HasDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dbfb0: push   rbp
    0x21dbfb1: push   rbx
    0x21dbfb2: push   rax
    0x21dbfb3: mov    ebp,edx
    0x21dbfb5: mov    rdi,rsi
    0x21dbfb8: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dbfbd: mov    rdi,rax
    0x21dbfc0: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dbfc5: mov    rbx,rsp
    0x21dbfc8: mov    rdi,rbx
    0x21dbfcb: mov    rsi,rax
    0x21dbfce: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dbfd3: mov    rdi,rbx
    0x21dbfd6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dbfdb: cmp    eax,ebp
    0x21dbfdd: setge  al
    0x21dbfe0: add    rsp,0x8
    0x21dbfe4: pop    rbx
    0x21dbfe5: pop    rbp
    0x21dbfe6: ret
    */
    xp2::unimplemented(0x21dbfb0);
}

// XP2 pending 0x21dbff0
bool VictorySupportFunctions::LeadsDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dbff0: push   rbp
    0x21dbff1: push   r15
    0x21dbff3: push   r14
    0x21dbff5: push   r13
    0x21dbff7: push   r12
    0x21dbff9: push   rbx
    0x21dbffa: sub    rsp,0x28
    0x21dbffe: mov    DWORD PTR [rsp+0x8],edx
    0x21dc002: mov    QWORD PTR [rsp+0x10],rsi
    0x21dc007: mov    rdi,rsi
    0x21dc00a: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dc00f: mov    rdi,rax
    0x21dc012: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dc017: lea    rbx,[rsp+0x20]
    0x21dc01c: mov    rdi,rbx
    0x21dc01f: mov    rsi,rax
    0x21dc022: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dc027: mov    rdi,rbx
    0x21dc02a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dc02f: mov    DWORD PTR [rsp+0xc],eax
    0x21dc033: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21dc038: mov    rdi,rax
    0x21dc03b: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21dc040: mov    rbx,rax
    0x21dc043: mov    rdi,rbx
    0x21dc046: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21dc04b: mov    rbp,rax
    0x21dc04e: mov    rdi,rbx
    0x21dc051: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21dc056: mov    r12,rax
    0x21dc059: mov    r13d,0x1
    0x21dc05f: cmp    rbp,r12
    0x21dc062: je     21dc0cb
    0x21dc064: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21dc070: mov    r14,QWORD PTR [rbp+0x0]
    0x21dc074: mov    rdi,r14
    0x21dc077: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dc07c: mov    r15d,eax
    0x21dc07f: mov    rdi,QWORD PTR [rsp+0x10]
    0x21dc084: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dc089: cmp    r15d,eax
    0x21dc08c: je     21dc0c2
    0x21dc08e: mov    rdi,r14
    0x21dc091: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dc096: mov    rdi,rax
    0x21dc099: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dc09e: lea    rbx,[rsp+0x18]
    0x21dc0a3: mov    rdi,rbx
    0x21dc0a6: mov    rsi,rax
    0x21dc0a9: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dc0ae: mov    rdi,rbx
    0x21dc0b1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dc0b6: xor    ecx,ecx
    0x21dc0b8: cmp    eax,DWORD PTR [rsp+0xc]
    0x21dc0bc: setg   cl
    0x21dc0bf: add    r13d,ecx
    0x21dc0c2: add    rbp,0x8
    0x21dc0c6: cmp    r12,rbp
    0x21dc0c9: jne    21dc070
    0x21dc0cb: cmp    r13d,DWORD PTR [rsp+0x8]
    0x21dc0d0: setl   al
    0x21dc0d3: add    rsp,0x28
    0x21dc0d7: pop    rbx
    0x21dc0d8: pop    r12
    0x21dc0da: pop    r13
    0x21dc0dc: pop    r14
    0x21dc0de: pop    r15
    0x21dc0e0: pop    rbp
    0x21dc0e1: ret
    */
    xp2::unimplemented(0x21dbff0);
}

// XP2 pending 0x21dc0f0
bool VictorySupportFunctions::PercentDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dc0f0: push   rbp
    0x21dc0f1: push   r14
    0x21dc0f3: push   rbx
    0x21dc0f4: sub    rsp,0x10
    0x21dc0f8: mov    r14d,edx
    0x21dc0fb: mov    rbx,rsi
    0x21dc0fe: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x21dc103: mov    rdi,rax
    0x21dc106: call   1e364d0 <GameCore::Game::Instance::GetParameters()@plt>
    0x21dc10b: mov    rdi,rax
    0x21dc10e: call   1f3d8b0 <GameCore::Game::GlobalParameters::DIPLOMATIC_VICTORY_POINTS_REQUIRED() const@plt>
    0x21dc113: mov    ebp,eax
    0x21dc115: mov    rdi,rbx
    0x21dc118: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dc11d: mov    rdi,rax
    0x21dc120: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dc125: lea    rbx,[rsp+0x8]
    0x21dc12a: mov    rdi,rbx
    0x21dc12d: mov    rsi,rax
    0x21dc130: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dc135: mov    rdi,rbx
    0x21dc138: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dc13d: imul   eax,eax,0x64
    0x21dc140: imul   ebp,r14d
    0x21dc144: cmp    eax,ebp
    0x21dc146: setge  al
    0x21dc149: add    rsp,0x10
    0x21dc14d: pop    rbx
    0x21dc14e: pop    r14
    0x21dc150: pop    rbp
    0x21dc151: ret
    */
    xp2::unimplemented(0x21dc0f0);
}

} // namespace xp2::GameCore::AI
