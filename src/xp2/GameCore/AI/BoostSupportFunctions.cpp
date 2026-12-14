#include "xp2/GameCore/AI/BoostSupportFunctions.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fc98e0
void BoostSupportFunctions::SetUpFunctions(xp2::Type<"Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1, 0> >"> & boosts) {
    /* XP2 assembly
    0x1fc98e0: push   r15
    0x1fc98e2: push   r14
    0x1fc98e4: push   rbx
    0x1fc98e5: mov    r15,rsi
    0x1fc98e8: mov    r14,rdi
    0x1fc98eb: mov    rdi,r15
    0x1fc98ee: call   1e39ba0 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fc98f3: mov    rbx,rax
    0x1fc98f6: mov    rdi,r15
    0x1fc98f9: call   1ee1340 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fc98fe: mov    r15,rax
    0x1fc9901: cmp    rbx,r15
    0x1fc9904: je     1fc9936
    0x1fc9906: sub    r15,rbx
    0x1fc9909: add    rbx,0x10
    0x1fc990d: nop    DWORD PTR [rax]
    0x1fc9910: cmp    DWORD PTR [rbx],0x0
    0x1fc9913: je     1fc992c
    0x1fc9915: mov    rdi,r14
    0x1fc9918: mov    rsi,rbx
    0x1fc991b: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fc9920: lea    rdi,[rbx+0x10]
    0x1fc9924: mov    rsi,rax
    0x1fc9927: call   1f2a180 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)> const&)@plt>
    0x1fc992c: add    rbx,0x50
    0x1fc9930: add    r15,0xffffffffffffffb0
    0x1fc9934: jne    1fc9910
    0x1fc9936: pop    rbx
    0x1fc9937: pop    r14
    0x1fc9939: pop    r15
    0x1fc993b: ret
    */
    xp2::unimplemented(0x1fc98e0);
}

// XP2 pending 0x1fca5c0
BoostSupportFunctions::BoostSupportFunctions() {
    /* XP2 assembly
    0x1fca5c0: push   r14
    0x1fca5c2: push   rbx
    0x1fca5c3: push   rax
    0x1fca5c4: mov    rbx,rdi
    0x1fca5c7: lea    rsi,[rip+0xe306b6]        # 2dfac84 <_fini+0xcb0>
    0x1fca5ce: mov    r14,rsp
    0x1fca5d1: mov    rdi,r14
    0x1fca5d4: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x1fca5d9: mov    rdi,rbx
    0x1fca5dc: mov    rsi,r14
    0x1fca5df: call   1e71720 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::hash_map(eastl::allocator const&)@plt>
    0x1fca5e4: add    rsp,0x8
    0x1fca5e8: pop    rbx
    0x1fca5e9: pop    r14
    0x1fca5eb: ret
    */
    xp2::unimplemented(0x1fca5c0);
}

// XP2 pending 0x1fca5f0
void BoostSupportFunctions::Initialize() {
    /* XP2 assembly
    0x1fca5f0: push   rbx
    0x1fca5f1: sub    rsp,0x10
    0x1fca5f5: mov    rbx,rdi
    0x1fca5f8: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca5fd: lea    rdi,[rip+0xe3068f]        # 2dfac93 <_fini+0xcbf>
    0x1fca604: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca609: mov    DWORD PTR [rsp+0x4],eax
    0x1fca60d: lea    rsi,[rsp+0x4]
    0x1fca612: mov    rdi,rbx
    0x1fca615: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca61a: lea    rsi,[rsp+0x8]
    0x1fca61f: mov    rdi,rax
    0x1fca622: call   1fca7b0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_5, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_5&&)>
    0x1fca627: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca62c: lea    rdi,[rip+0xe3066b]        # 2dfac9e <_fini+0xcca>
    0x1fca633: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca638: mov    DWORD PTR [rsp+0x4],eax
    0x1fca63c: lea    rsi,[rsp+0x4]
    0x1fca641: mov    rdi,rbx
    0x1fca644: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca649: lea    rsi,[rsp+0x8]
    0x1fca64e: mov    rdi,rax
    0x1fca651: call   1fca7f0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_6, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_6&&)>
    0x1fca656: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca65b: lea    rdi,[rip+0xe30644]        # 2dfaca6 <_fini+0xcd2>
    0x1fca662: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca667: mov    DWORD PTR [rsp+0x4],eax
    0x1fca66b: lea    rsi,[rsp+0x4]
    0x1fca670: mov    rdi,rbx
    0x1fca673: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca678: lea    rsi,[rsp+0x8]
    0x1fca67d: mov    rdi,rax
    0x1fca680: call   1fca830 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_7, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_7&&)>
    0x1fca685: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca68a: lea    rdi,[rip+0xe3061e]        # 2dfacaf <_fini+0xcdb>
    0x1fca691: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca696: mov    DWORD PTR [rsp+0x4],eax
    0x1fca69a: lea    rsi,[rsp+0x4]
    0x1fca69f: mov    rdi,rbx
    0x1fca6a2: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca6a7: lea    rsi,[rsp+0x8]
    0x1fca6ac: mov    rdi,rax
    0x1fca6af: call   1fca870 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_8, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_8&&)>
    0x1fca6b4: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca6b9: lea    rdi,[rip+0xe305fd]        # 2dfacbd <_fini+0xce9>
    0x1fca6c0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca6c5: mov    DWORD PTR [rsp+0x4],eax
    0x1fca6c9: lea    rsi,[rsp+0x4]
    0x1fca6ce: mov    rdi,rbx
    0x1fca6d1: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca6d6: lea    rsi,[rsp+0x8]
    0x1fca6db: mov    rdi,rax
    0x1fca6de: call   1fca8b0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_9, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_9&&)>
    0x1fca6e3: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca6e8: lea    rdi,[rip+0xe305df]        # 2dfacce <_fini+0xcfa>
    0x1fca6ef: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca6f4: mov    DWORD PTR [rsp+0x4],eax
    0x1fca6f8: lea    rsi,[rsp+0x4]
    0x1fca6fd: mov    rdi,rbx
    0x1fca700: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca705: lea    rsi,[rsp+0x8]
    0x1fca70a: mov    rdi,rax
    0x1fca70d: call   1fca8f0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_10, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_10&&)>
    0x1fca712: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca717: lea    rdi,[rip+0xe305c0]        # 2dfacde <_fini+0xd0a>
    0x1fca71e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca723: mov    DWORD PTR [rsp+0x4],eax
    0x1fca727: lea    rsi,[rsp+0x4]
    0x1fca72c: mov    rdi,rbx
    0x1fca72f: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca734: lea    rsi,[rsp+0x8]
    0x1fca739: mov    rdi,rax
    0x1fca73c: call   1fca930 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_11, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_11&&)>
    0x1fca741: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca746: lea    rdi,[rip+0xe305a5]        # 2dfacf2 <_fini+0xd1e>
    0x1fca74d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca752: mov    DWORD PTR [rsp+0x4],eax
    0x1fca756: lea    rsi,[rsp+0x4]
    0x1fca75b: mov    rdi,rbx
    0x1fca75e: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca763: lea    rsi,[rsp+0x8]
    0x1fca768: mov    rdi,rax
    0x1fca76b: call   1fca970 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_12, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_12&&)>
    0x1fca770: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca775: lea    rdi,[rip+0xe30589]        # 2dfad05 <_fini+0xd31>
    0x1fca77c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca781: mov    DWORD PTR [rsp+0x4],eax
    0x1fca785: lea    rsi,[rsp+0x4]
    0x1fca78a: mov    rdi,rbx
    0x1fca78d: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca792: lea    rsi,[rsp+0x8]
    0x1fca797: mov    rdi,rax
    0x1fca79a: call   1fca9b0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_13, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_13&&)>
    0x1fca79f: add    rsp,0x10
    0x1fca7a3: pop    rbx
    0x1fca7a4: ret
    */
    xp2::unimplemented(0x1fca5f0);
}

// XP2 pending 0x1fca9f0
void BoostSupportFunctions::Uninitialize() {
    /* XP2 assembly
    0x1fca9f0: jmp    1fae9d0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::clear()@plt>
    */
    xp2::unimplemented(0x1fca9f0);
}

// XP2 pending 0x1fcaa00
bool BoostSupportFunctions::HasScout(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcaa00: push   rbp
    0x1fcaa01: push   r15
    0x1fcaa03: push   r14
    0x1fcaa05: push   r12
    0x1fcaa07: push   rbx
    0x1fcaa08: sub    rsp,0x10
    0x1fcaa0c: mov    rbx,rdx
    0x1fcaa0f: mov    rdi,rbx
    0x1fcaa12: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcaa17: mov    rdi,rax
    0x1fcaa1a: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x1fcaa1f: mov    r14b,0x1
    0x1fcaa22: test   eax,eax
    0x1fcaa24: je     1fcab08
    0x1fcaa2a: mov    edi,0x6f961899
    0x1fcaa2f: call   1ee7a10 <GameCore::Types::GetIndex(GameCore::UnitTypes)@plt>
    0x1fcaa34: mov    ebp,eax
    0x1fcaa36: cmp    ebp,0xffffffff
    0x1fcaa39: je     1fcab05
    0x1fcaa3f: mov    rdi,rbx
    0x1fcaa42: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x1fcaa47: mov    rdi,rax
    0x1fcaa4a: mov    esi,ebp
    0x1fcaa4c: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x1fcaa51: test   eax,eax
    0x1fcaa53: jg     1fcab08
    0x1fcaa59: mov    rdi,rbx
    0x1fcaa5c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcaa61: mov    rdi,rax
    0x1fcaa64: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x1fcaa69: mov    QWORD PTR [rsp+0x8],rax
    0x1fcaa6e: mov    rdi,rbx
    0x1fcaa71: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcaa76: mov    rdi,rax
    0x1fcaa79: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcaa7e: mov    QWORD PTR [rsp],rax
    0x1fcaa82: lea    rdi,[rsp+0x8]
    0x1fcaa87: mov    rsi,rsp
    0x1fcaa8a: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcaa8f: test   al,al
    0x1fcaa91: je     1fcab05
    0x1fcaa93: lea    r15,[rsp+0x8]
    0x1fcaa98: mov    r12,rsp
    0x1fcaa9b: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fcaaa0: mov    rdi,r15
    0x1fcaaa3: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcaaa8: mov    rdi,rax
    0x1fcaaab: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcaab0: mov    rdi,rax
    0x1fcaab3: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x1fcaab8: cmp    eax,ebp
    0x1fcaaba: je     1fcab08
    0x1fcaabc: mov    rdi,r15
    0x1fcaabf: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcaac4: mov    rdi,rax
    0x1fcaac7: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcaacc: mov    rdi,rax
    0x1fcaacf: mov    esi,ebp
    0x1fcaad1: call   1f6e7b0 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes) const@plt>
    0x1fcaad6: test   al,al
    0x1fcaad8: jne    1fcab08
    0x1fcaada: mov    rdi,r15
    0x1fcaadd: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x1fcaae2: mov    rdi,rbx
    0x1fcaae5: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcaaea: mov    rdi,rax
    0x1fcaaed: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcaaf2: mov    QWORD PTR [rsp],rax
    0x1fcaaf6: mov    rdi,r15
    0x1fcaaf9: mov    rsi,r12
    0x1fcaafc: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcab01: test   al,al
    0x1fcab03: jne    1fcaaa0
    0x1fcab05: xor    r14d,r14d
    0x1fcab08: mov    eax,r14d
    0x1fcab0b: add    rsp,0x10
    0x1fcab0f: pop    rbx
    0x1fcab10: pop    r12
    0x1fcab12: pop    r14
    0x1fcab14: pop    r15
    0x1fcab16: pop    rbp
    0x1fcab17: ret
    */
    xp2::unimplemented(0x1fcaa00);
}

// XP2 pending 0x1fcab20
bool BoostSupportFunctions::HasTradeRoute(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcab20: push   rbp
    0x1fcab21: push   rbx
    0x1fcab22: push   rax
    0x1fcab23: mov    rbx,rdx
    0x1fcab26: mov    rdi,rbx
    0x1fcab29: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x1fcab2e: mov    rdi,rax
    0x1fcab31: call   1fb8fe8 <GameCore::Player::Trade::CountOutgoingRoutes() const@plt>
    0x1fcab36: mov    ebp,eax
    0x1fcab38: mov    rdi,rbx
    0x1fcab3b: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x1fcab40: mov    rdi,rax
    0x1fcab43: call   1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x1fcab48: cmp    ebp,eax
    0x1fcab4a: setl   al
    0x1fcab4d: add    rsp,0x8
    0x1fcab51: pop    rbx
    0x1fcab52: pop    rbp
    0x1fcab53: ret
    */
    xp2::unimplemented(0x1fcab20);
}

// XP2 pending 0x1fcab60
bool BoostSupportFunctions::HasAnyUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcab60: push   rbp
    0x1fcab61: push   r15
    0x1fcab63: push   r14
    0x1fcab65: push   r13
    0x1fcab67: push   r12
    0x1fcab69: push   rbx
    0x1fcab6a: sub    rsp,0x18
    0x1fcab6e: mov    r14,rdx
    0x1fcab71: mov    rbx,rsi
    0x1fcab74: mov    rdi,r14
    0x1fcab77: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcab7c: mov    rdi,rax
    0x1fcab7f: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x1fcab84: test   eax,eax
    0x1fcab86: je     1fcacce
    0x1fcab8c: mov    rdi,rbx
    0x1fcab8f: call   1e965c0 <GameCore::Definition::Boost::GetUnit1Reference() const@plt>
    0x1fcab94: mov    rdi,rax
    0x1fcab97: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x1fcab9c: mov    ebx,eax
    0x1fcab9e: mov    rdi,r14
    0x1fcaba1: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x1fcaba6: mov    rdi,rax
    0x1fcaba9: mov    esi,ebx
    0x1fcabab: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x1fcabb0: mov    r15d,eax
    0x1fcabb3: mov    rdi,r14
    0x1fcabb6: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcabbb: mov    rdi,rax
    0x1fcabbe: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x1fcabc3: mov    QWORD PTR [rsp+0x10],rax
    0x1fcabc8: mov    rdi,r14
    0x1fcabcb: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcabd0: mov    rdi,rax
    0x1fcabd3: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcabd8: mov    QWORD PTR [rsp+0x8],rax
    0x1fcabdd: lea    rdi,[rsp+0x10]
    0x1fcabe2: lea    rsi,[rsp+0x8]
    0x1fcabe7: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcabec: xor    r13d,r13d
    0x1fcabef: test   al,al
    0x1fcabf1: je     1fcacbd
    0x1fcabf7: lea    rbp,[rsp+0x10]
    0x1fcabfc: lea    r12,[rsp+0x8]
    0x1fcac01: jmp    1fcac50
    0x1fcac03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fcac10: test   r13b,0x1
    0x1fcac14: jne    1fcac91
    0x1fcac16: mov    rdi,rbp
    0x1fcac19: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcac1e: mov    rdi,rax
    0x1fcac21: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcac26: mov    DWORD PTR [rsp],0x0
    0x1fcac2d: xor    edx,edx
    0x1fcac2f: xor    ecx,ecx
    0x1fcac31: xor    r8d,r8d
    0x1fcac34: xor    r9d,r9d
    0x1fcac37: mov    rdi,rax
    0x1fcac3a: mov    esi,ebx
    0x1fcac3c: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x1fcac41: mov    cl,0x1
    0x1fcac43: test   al,al
    0x1fcac45: jne    1fcac4a
    0x1fcac47: mov    ecx,r13d
    0x1fcac4a: mov    r13d,ecx
    0x1fcac4d: jmp    1fcac91
    0x1fcac4f: nop
    0x1fcac50: mov    rdi,rbp
    0x1fcac53: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcac58: mov    rdi,rax
    0x1fcac5b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcac60: mov    rdi,rax
    0x1fcac63: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x1fcac68: cmp    eax,ebx
    0x1fcac6a: je     1fcac8a
    0x1fcac6c: mov    rdi,rbp
    0x1fcac6f: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcac74: mov    rdi,rax
    0x1fcac77: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcac7c: mov    rdi,rax
    0x1fcac7f: mov    esi,ebx
    0x1fcac81: call   1f6e7b0 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes) const@plt>
    0x1fcac86: test   al,al
    0x1fcac88: je     1fcac10
    0x1fcac8a: add    r15d,0x1
    0x1fcac8e: mov    r13b,0x1
    0x1fcac91: mov    rdi,rbp
    0x1fcac94: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x1fcac99: mov    rdi,r14
    0x1fcac9c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcaca1: mov    rdi,rax
    0x1fcaca4: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcaca9: mov    QWORD PTR [rsp+0x8],rax
    0x1fcacae: mov    rdi,rbp
    0x1fcacb1: mov    rsi,r12
    0x1fcacb4: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcacb9: test   al,al
    0x1fcacbb: jne    1fcac50
    0x1fcacbd: test   r13b,0x1
    0x1fcacc1: sete   cl
    0x1fcacc4: test   r15d,r15d
    0x1fcacc7: setg   al
    0x1fcacca: or     al,cl
    0x1fcaccc: jmp    1fcacd0
    0x1fcacce: mov    al,0x1
    0x1fcacd0: add    rsp,0x18
    0x1fcacd4: pop    rbx
    0x1fcacd5: pop    r12
    0x1fcacd7: pop    r13
    0x1fcacd9: pop    r14
    0x1fcacdb: pop    r15
    0x1fcacdd: pop    rbp
    0x1fcacde: ret
    */
    xp2::unimplemented(0x1fcab60);
}

// XP2 pending 0x1fcace0
bool BoostSupportFunctions::HasUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcace0: push   rbp
    0x1fcace1: push   r15
    0x1fcace3: push   r14
    0x1fcace5: push   r13
    0x1fcace7: push   r12
    0x1fcace9: push   rbx
    0x1fcacea: sub    rsp,0x28
    0x1fcacee: mov    r15,rdx
    0x1fcacf1: mov    rbx,rsi
    0x1fcacf4: mov    rdi,r15
    0x1fcacf7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcacfc: mov    rdi,rax
    0x1fcacff: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x1fcad04: test   eax,eax
    0x1fcad06: je     1fcad33
    0x1fcad08: mov    rdi,rbx
    0x1fcad0b: call   1e965c0 <GameCore::Definition::Boost::GetUnit1Reference() const@plt>
    0x1fcad10: mov    rdi,rax
    0x1fcad13: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x1fcad18: mov    r12d,eax
    0x1fcad1b: mov    rdi,rbx
    0x1fcad1e: call   1f1ccd0 <GameCore::Definition::Boost::GetNumItems() const@plt>
    0x1fcad23: test   eax,eax
    0x1fcad25: jle    1fcad3a
    0x1fcad27: mov    rdi,rbx
    0x1fcad2a: call   1f1ccd0 <GameCore::Definition::Boost::GetNumItems() const@plt>
    0x1fcad2f: mov    ebp,eax
    0x1fcad31: jmp    1fcad3f
    0x1fcad33: mov    al,0x1
    0x1fcad35: jmp    1fcae73
    0x1fcad3a: mov    ebp,0x1
    0x1fcad3f: mov    rdi,r15
    0x1fcad42: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x1fcad47: mov    rdi,rax
    0x1fcad4a: mov    esi,r12d
    0x1fcad4d: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x1fcad52: mov    ebx,eax
    0x1fcad54: mov    rdi,r15
    0x1fcad57: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcad5c: mov    rdi,rax
    0x1fcad5f: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x1fcad64: mov    QWORD PTR [rsp+0x20],rax
    0x1fcad69: mov    rdi,r15
    0x1fcad6c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcad71: mov    rdi,rax
    0x1fcad74: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcad79: mov    QWORD PTR [rsp+0x10],rax
    0x1fcad7e: lea    rdi,[rsp+0x20]
    0x1fcad83: lea    rsi,[rsp+0x10]
    0x1fcad88: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcad8d: test   al,al
    0x1fcad8f: mov    DWORD PTR [rsp+0x1c],ebp
    0x1fcad93: je     1fcae60
    0x1fcad99: xor    r14d,r14d
    0x1fcad9c: lea    rbp,[rsp+0x20]
    0x1fcada1: lea    r13,[rsp+0x10]
    0x1fcada6: jmp    1fcadf0
    0x1fcada8: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fcadb0: test   r14b,0x1
    0x1fcadb4: jne    1fcae32
    0x1fcadb6: mov    rdi,rbp
    0x1fcadb9: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcadbe: mov    rdi,rax
    0x1fcadc1: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcadc6: mov    DWORD PTR [rsp],0x0
    0x1fcadcd: xor    edx,edx
    0x1fcadcf: xor    ecx,ecx
    0x1fcadd1: xor    r8d,r8d
    0x1fcadd4: xor    r9d,r9d
    0x1fcadd7: mov    rdi,rax
    0x1fcadda: mov    esi,r12d
    0x1fcaddd: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x1fcade2: mov    cl,0x1
    0x1fcade4: test   al,al
    0x1fcade6: jne    1fcadeb
    0x1fcade8: mov    ecx,r14d
    0x1fcadeb: mov    r14d,ecx
    0x1fcadee: jmp    1fcae32
    0x1fcadf0: mov    rdi,rbp
    0x1fcadf3: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcadf8: mov    rdi,rax
    0x1fcadfb: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcae00: mov    rdi,rax
    0x1fcae03: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x1fcae08: cmp    eax,r12d
    0x1fcae0b: je     1fcae2c
    0x1fcae0d: mov    rdi,rbp
    0x1fcae10: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcae15: mov    rdi,rax
    0x1fcae18: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcae1d: mov    rdi,rax
    0x1fcae20: mov    esi,r12d
    0x1fcae23: call   1f6e7b0 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes) const@plt>
    0x1fcae28: test   al,al
    0x1fcae2a: je     1fcadb0
    0x1fcae2c: add    ebx,0x1
    0x1fcae2f: mov    r14b,0x1
    0x1fcae32: mov    rdi,rbp
    0x1fcae35: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x1fcae3a: mov    rdi,r15
    0x1fcae3d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcae42: mov    rdi,rax
    0x1fcae45: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcae4a: mov    QWORD PTR [rsp+0x10],rax
    0x1fcae4f: mov    rdi,rbp
    0x1fcae52: mov    rsi,r13
    0x1fcae55: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcae5a: test   al,al
    0x1fcae5c: jne    1fcadf0
    0x1fcae5e: jmp    1fcae63
    0x1fcae60: xor    r14d,r14d
    0x1fcae63: test   r14b,0x1
    0x1fcae67: sete   cl
    0x1fcae6a: cmp    ebx,DWORD PTR [rsp+0x1c]
    0x1fcae6e: setge  al
    0x1fcae71: or     al,cl
    0x1fcae73: add    rsp,0x28
    0x1fcae77: pop    rbx
    0x1fcae78: pop    r12
    0x1fcae7a: pop    r13
    0x1fcae7c: pop    r14
    0x1fcae7e: pop    r15
    0x1fcae80: pop    rbp
    0x1fcae81: ret
    */
    xp2::unimplemented(0x1fcace0);
}

// XP2 pending 0x1fcae90
bool BoostSupportFunctions::NoTechFor(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcae90: push   r14
    0x1fcae92: push   rbx
    0x1fcae93: push   rax
    0x1fcae94: mov    r14,rdx
    0x1fcae97: mov    rbx,rsi
    0x1fcae9a: mov    rdi,rbx
    0x1fcae9d: call   1ea42c0 <GameCore::Definition::Boost::GetBuildingReference() const@plt>
    0x1fcaea2: test   rax,rax
    0x1fcaea5: je     1fcaecf
    0x1fcaea7: mov    rdi,rbx
    0x1fcaeaa: call   1ea42c0 <GameCore::Definition::Boost::GetBuildingReference() const@plt>
    0x1fcaeaf: mov    rdi,rax
    0x1fcaeb2: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fcaeb7: mov    ebx,eax
    0x1fcaeb9: mov    rdi,r14
    0x1fcaebc: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x1fcaec1: mov    rdi,rax
    0x1fcaec4: mov    esi,ebx
    0x1fcaec6: call   1eff7a0 <GameCore::Player::Techs::HasTechFor(GameCore::BuildingTypes) const@plt>
    0x1fcaecb: xor    al,0x1
    0x1fcaecd: jmp    1fcaed1
    0x1fcaecf: mov    al,0x1
    0x1fcaed1: add    rsp,0x8
    0x1fcaed5: pop    rbx
    0x1fcaed6: pop    r14
    0x1fcaed8: ret
    */
    xp2::unimplemented(0x1fcae90);
}

// XP2 pending 0x1fcaee0
bool BoostSupportFunctions::CannotDeployUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcaee0: push   rbp
    0x1fcaee1: push   r15
    0x1fcaee3: push   r14
    0x1fcaee5: push   rbx
    0x1fcaee6: sub    rsp,0x18
    0x1fcaeea: mov    rbx,rdx
    0x1fcaeed: mov    rdi,rsi
    0x1fcaef0: call   1e965c0 <GameCore::Definition::Boost::GetUnit1Reference() const@plt>
    0x1fcaef5: mov    rdi,rax
    0x1fcaef8: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x1fcaefd: mov    ebp,eax
    0x1fcaeff: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fcaf04: mov    rdi,rax
    0x1fcaf07: mov    esi,ebp
    0x1fcaf09: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x1fcaf0e: mov    rdi,rax
    0x1fcaf11: call   1f32ae0 <GameCore::Definition::Unit::GetDomain() const@plt>
    0x1fcaf16: lea    rsi,[rip+0xe2fdf2]        # 2dfad0f <_fini+0xd3b>
    0x1fcaf1d: mov    rdi,rax
    0x1fcaf20: call   1fb52f0 <strcmp@plt>
    0x1fcaf25: mov    r14b,0x1
    0x1fcaf28: test   eax,eax
    0x1fcaf2a: jne    1fcafd0
    0x1fcaf30: mov    rdi,rbx
    0x1fcaf33: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcaf38: mov    rdi,rax
    0x1fcaf3b: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x1fcaf40: mov    QWORD PTR [rsp+0x10],rax
    0x1fcaf45: mov    rdi,rbx
    0x1fcaf48: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcaf4d: mov    rdi,rax
    0x1fcaf50: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcaf55: mov    QWORD PTR [rsp+0x8],rax
    0x1fcaf5a: lea    rdi,[rsp+0x10]
    0x1fcaf5f: lea    rsi,[rsp+0x8]
    0x1fcaf64: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcaf69: test   al,al
    0x1fcaf6b: je     1fcafcd
    0x1fcaf6d: lea    rbp,[rsp+0x10]
    0x1fcaf72: lea    r15,[rsp+0x8]
    0x1fcaf77: nop    WORD PTR [rax+rax*1+0x0]
    0x1fcaf80: mov    rdi,rbp
    0x1fcaf83: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcaf88: mov    rdi,rax
    0x1fcaf8b: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x1fcaf90: mov    esi,0xffffffff
    0x1fcaf95: mov    rdi,rax
    0x1fcaf98: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x1fcaf9d: test   al,al
    0x1fcaf9f: jne    1fcafd0
    0x1fcafa1: mov    rdi,rbp
    0x1fcafa4: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x1fcafa9: mov    rdi,rbx
    0x1fcafac: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcafb1: mov    rdi,rax
    0x1fcafb4: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcafb9: mov    QWORD PTR [rsp+0x8],rax
    0x1fcafbe: mov    rdi,rbp
    0x1fcafc1: mov    rsi,r15
    0x1fcafc4: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcafc9: test   al,al
    0x1fcafcb: jne    1fcaf80
    0x1fcafcd: xor    r14d,r14d
    0x1fcafd0: mov    eax,r14d
    0x1fcafd3: add    rsp,0x18
    0x1fcafd7: pop    rbx
    0x1fcafd8: pop    r14
    0x1fcafda: pop    r15
    0x1fcafdc: pop    rbp
    0x1fcafdd: ret
    */
    xp2::unimplemented(0x1fcaee0);
}

// XP2 pending 0x1fcafe0
bool BoostSupportFunctions::NoCampKnowledge(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcafe0: push   rax
    0x1fcafe1: mov    rdi,rdx
    0x1fcafe4: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x1fcafe9: mov    rdi,rax
    0x1fcafec: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x1fcaff1: mov    rdi,rax
    0x1fcaff4: call   1e731e0 <GameCore::AI::CivKnowledge::NumKnownCamps() const@plt>
    0x1fcaff9: test   eax,eax
    0x1fcaffb: sete   al
    0x1fcaffe: pop    rcx
    0x1fcafff: ret
    */
    xp2::unimplemented(0x1fcafe0);
}

// XP2 pending 0x1fcb000
bool BoostSupportFunctions::NoResourceToImprove(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcb000: push   rbp
    0x1fcb001: push   r15
    0x1fcb003: push   r14
    0x1fcb005: push   r13
    0x1fcb007: push   r12
    0x1fcb009: push   rbx
    0x1fcb00a: sub    rsp,0x18
    0x1fcb00e: mov    rbx,rdx
    0x1fcb011: mov    r14,rsi
    0x1fcb014: mov    rdi,r14
    0x1fcb017: call   1e3f2c0 <GameCore::Definition::Boost::GetImprovementReference() const@plt>
    0x1fcb01c: mov    rdi,rax
    0x1fcb01f: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x1fcb024: mov    r15d,eax
    0x1fcb027: mov    QWORD PTR [rsp+0x10],rbx
    0x1fcb02c: mov    rdi,rbx
    0x1fcb02f: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcb034: mov    r12,rax
    0x1fcb037: mov    rdi,r12
    0x1fcb03a: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x1fcb03f: mov    QWORD PTR [rsp+0x8],rax
    0x1fcb044: mov    rdi,r12
    0x1fcb047: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcb04c: mov    QWORD PTR [rsp],rax
    0x1fcb050: lea    rdi,[rsp+0x8]
    0x1fcb055: mov    rsi,rsp
    0x1fcb058: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcb05d: test   al,al
    0x1fcb05f: je     1fcb0fc
    0x1fcb065: lea    rbp,[rsp+0x8]
    0x1fcb06a: nop    WORD PTR [rax+rax*1+0x0]
    0x1fcb070: mov    rdi,rbp
    0x1fcb073: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcb078: mov    rdi,rax
    0x1fcb07b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x1fcb080: mov    rbx,rax
    0x1fcb083: mov    rdi,r14
    0x1fcb086: call   1f98310 <GameCore::Definition::Boost::IsRequiresResource() const@plt>
    0x1fcb08b: movzx  ecx,al
    0x1fcb08e: mov    edx,0xffffffff
    0x1fcb093: mov    rdi,rbx
    0x1fcb096: mov    esi,r15d
    0x1fcb099: call   1e57a60 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::ImprovementTypes, GameCore::ResourceTypes, bool) const@plt>
    0x1fcb09e: mov    r13,rax
    0x1fcb0a1: test   r13,r13
    0x1fcb0a4: je     1fcb0d5
    0x1fcb0a6: mov    rdi,r14
    0x1fcb0a9: call   1f98310 <GameCore::Definition::Boost::IsRequiresResource() const@plt>
    0x1fcb0ae: test   al,al
    0x1fcb0b0: je     1fcb100
    0x1fcb0b2: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fcb0b7: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x1fcb0bc: mov    rbx,rax
    0x1fcb0bf: mov    rdi,r13
    0x1fcb0c2: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x1fcb0c7: mov    rdi,rbx
    0x1fcb0ca: mov    esi,eax
    0x1fcb0cc: call   1e305a0 <GameCore::Player::Resources::IsResourceVisible(GameCore::ResourceTypes) const@plt>
    0x1fcb0d1: test   al,al
    0x1fcb0d3: jne    1fcb100
    0x1fcb0d5: mov    rdi,rbp
    0x1fcb0d8: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x1fcb0dd: mov    rdi,r12
    0x1fcb0e0: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcb0e5: mov    QWORD PTR [rsp],rax
    0x1fcb0e9: mov    rdi,rbp
    0x1fcb0ec: mov    rsi,rsp
    0x1fcb0ef: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcb0f4: test   al,al
    0x1fcb0f6: jne    1fcb070
    0x1fcb0fc: mov    al,0x1
    0x1fcb0fe: jmp    1fcb102
    0x1fcb100: xor    eax,eax
    0x1fcb102: add    rsp,0x18
    0x1fcb106: pop    rbx
    0x1fcb107: pop    r12
    0x1fcb109: pop    r13
    0x1fcb10b: pop    r14
    0x1fcb10d: pop    r15
    0x1fcb10f: pop    rbp
    0x1fcb110: ret
    */
    xp2::unimplemented(0x1fcb000);
}

// XP2 pending 0x1fcb120
bool BoostSupportFunctions::NoSpecificResource(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcb120: push   rbp
    0x1fcb121: push   r15
    0x1fcb123: push   r14
    0x1fcb125: push   r12
    0x1fcb127: push   rbx
    0x1fcb128: sub    rsp,0x10
    0x1fcb12c: mov    rbx,rdx
    0x1fcb12f: mov    rbp,rsi
    0x1fcb132: mov    rdi,rbp
    0x1fcb135: call   1e73310 <GameCore::Definition::Boost::GetResourceReference() const@plt>
    0x1fcb13a: mov    rdi,rax
    0x1fcb13d: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x1fcb142: mov    r14d,eax
    0x1fcb145: mov    rdi,rbp
    0x1fcb148: call   1e3f2c0 <GameCore::Definition::Boost::GetImprovementReference() const@plt>
    0x1fcb14d: mov    rdi,rax
    0x1fcb150: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x1fcb155: mov    r15d,eax
    0x1fcb158: mov    rdi,rbx
    0x1fcb15b: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcb160: mov    rbx,rax
    0x1fcb163: mov    rdi,rbx
    0x1fcb166: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x1fcb16b: mov    QWORD PTR [rsp+0x8],rax
    0x1fcb170: mov    rdi,rbx
    0x1fcb173: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcb178: mov    QWORD PTR [rsp],rax
    0x1fcb17c: lea    rdi,[rsp+0x8]
    0x1fcb181: mov    rsi,rsp
    0x1fcb184: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcb189: test   al,al
    0x1fcb18b: je     1fcb1e8
    0x1fcb18d: lea    rbp,[rsp+0x8]
    0x1fcb192: mov    r12,rsp
    0x1fcb195: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fcb1a0: mov    rdi,rbp
    0x1fcb1a3: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcb1a8: mov    rdi,rax
    0x1fcb1ab: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x1fcb1b0: xor    ecx,ecx
    0x1fcb1b2: mov    rdi,rax
    0x1fcb1b5: mov    esi,r15d
    0x1fcb1b8: mov    edx,r14d
    0x1fcb1bb: call   1e57a60 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::ImprovementTypes, GameCore::ResourceTypes, bool) const@plt>
    0x1fcb1c0: test   rax,rax
    0x1fcb1c3: jne    1fcb1ec
    0x1fcb1c5: mov    rdi,rbp
    0x1fcb1c8: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x1fcb1cd: mov    rdi,rbx
    0x1fcb1d0: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcb1d5: mov    QWORD PTR [rsp],rax
    0x1fcb1d9: mov    rdi,rbp
    0x1fcb1dc: mov    rsi,r12
    0x1fcb1df: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcb1e4: test   al,al
    0x1fcb1e6: jne    1fcb1a0
    0x1fcb1e8: mov    al,0x1
    0x1fcb1ea: jmp    1fcb1ee
    0x1fcb1ec: xor    eax,eax
    0x1fcb1ee: add    rsp,0x10
    0x1fcb1f2: pop    rbx
    0x1fcb1f3: pop    r12
    0x1fcb1f5: pop    r14
    0x1fcb1f7: pop    r15
    0x1fcb1f9: pop    rbp
    0x1fcb1fa: ret
    */
    xp2::unimplemented(0x1fcb120);
}

// XP2 pending 0x21018f0
BoostSupportFunctions::~BoostSupportFunctions() {
    /* XP2 assembly
    0x21018f0: jmp    1e39940 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    */
    xp2::unimplemented(0x21018f0);
}

} // namespace xp2::GameCore::AI
