#include "xp2/GameEffects/Requirements/Victory/functions.hpp"

namespace xp2::GameEffects::Requirements::Victory {

// XP2 pending 0x2392830
unsigned int CalcTeamPointsSum(const GameCore::Player::List * teamMembers, xp2::Type<"GameEffects::Requirements::Victory::GetScoreFunction"> getScoreFunc) {
    /* XP2 assembly
    0x2392830: push   r15
    0x2392832: push   r14
    0x2392834: push   rbx
    0x2392835: sub    rsp,0x20
    0x2392839: mov    r15,rsi
    0x239283c: mov    r14,rdi
    0x239283f: mov    DWORD PTR [rsp+0xc],0x0
    0x2392847: test   r14,r14
    0x239284a: je     2392894
    0x239284c: mov    rdi,r14
    0x239284f: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2392854: mov    rbx,rax
    0x2392857: mov    rdi,r14
    0x239285a: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x239285f: lea    rcx,[rsp+0xc]
    0x2392864: mov    QWORD PTR [rsp+0x10],rcx
    0x2392869: mov    r14,rax
    0x239286c: mov    QWORD PTR [rsp+0x18],r15
    0x2392871: cmp    rbx,r14
    0x2392874: je     2392894
    0x2392876: lea    r15,[rsp+0x10]
    0x239287b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2392880: mov    rsi,QWORD PTR [rbx]
    0x2392883: mov    rdi,r15
    0x2392886: call   240a120 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)::$_321::operator()(GameCore::Player::Instance*) const>
    0x239288b: add    rbx,0x8
    0x239288f: cmp    r14,rbx
    0x2392892: jne    2392880
    0x2392894: mov    eax,DWORD PTR [rsp+0xc]
    0x2392898: add    rsp,0x20
    0x239289c: pop    rbx
    0x239289d: pop    r14
    0x239289f: pop    r15
    0x23928a1: ret
    */
    xp2::unimplemented(0x2392830);
}

// XP2 pending 0x2392900
void AddStatusIcon(const char * statusName, GameCore::TeamTypes subTeamID, GameEffects::LocalizedString & str, const GameCore::Player::TeamMap & teamsMap, xp2::Type<"GameEffects::Requirements::Victory::GetScoreFunction"> scoringFunction) {
    /* XP2 assembly
    0x2392900: push   rbp
    0x2392901: push   r15
    0x2392903: push   r14
    0x2392905: push   rbx
    0x2392906: sub    rsp,0x58
    0x239290a: mov    rbp,rcx
    0x239290d: mov    rbx,rdx
    0x2392910: mov    r15d,esi
    0x2392913: mov    r14,rdi
    0x2392916: xorps  xmm0,xmm0
    0x2392919: movaps XMMWORD PTR [rsp],xmm0
    0x239291d: mov    QWORD PTR [rsp+0x10],0x0
    0x2392926: lea    rdi,[rsp+0x20]
    0x239292b: mov    rsi,r8
    0x239292e: call   1f773f0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function(std::__1::function<unsigned int (GameCore::Player::Instance*)> const&)@plt>
    0x2392933: mov    rdi,rsp
    0x2392936: lea    rdx,[rsp+0x20]
    0x239293b: mov    rsi,rbp
    0x239293e: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392943: lea    rdi,[rsp+0x20]
    0x2392948: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x239294d: mov    rdi,rsp
    0x2392950: call   1f20890 <GameEffects::Requirements::Victory::FilterByHighestScore(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&)@plt>
    0x2392955: mov    rdi,rsp
    0x2392958: mov    esi,r15d
    0x239295b: call   1e47300 <GameEffects::Requirements::Victory::ContainsTeam(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)@plt>
    0x2392960: xor    edi,edi
    0x2392962: test   al,al
    0x2392964: je     239297c
    0x2392966: mov    rax,QWORD PTR [rsp+0x8]
    0x239296b: sub    rax,QWORD PTR [rsp]
    0x239296f: xor    edi,edi
    0x2392971: cmp    rax,0x10
    0x2392975: sete   dil
    0x2392979: add    edi,0x1
    0x239297c: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x2392981: mov    rdi,rbx
    0x2392984: mov    rsi,rax
    0x2392987: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x239298c: mov    rdi,rbx
    0x239298f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2392994: mov    rdi,rbx
    0x2392997: mov    esi,eax
    0x2392999: mov    rdx,r14
    0x239299c: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23929a1: mov    rdi,rsp
    0x23929a4: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x23929a9: add    rsp,0x58
    0x23929ad: pop    rbx
    0x23929ae: pop    r14
    0x23929b0: pop    r15
    0x23929b2: pop    rbp
    0x23929b3: ret
    0x23929b4: mov    rbx,rax
    0x23929b7: lea    rdi,[rsp+0x20]
    0x23929bc: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23929c1: jmp    23929c8
    0x23929c3: jmp    23929c5
    0x23929c5: mov    rbx,rax
    0x23929c8: mov    rdi,rsp
    0x23929cb: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x23929d0: mov    rdi,rbx
    0x23929d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2392900);
}

// XP2 pending 0x23929e0
void CalculatePoints(xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_points, const GameCore::Player::TeamMap & teamsMap, xp2::Type<"GameEffects::Requirements::Victory::GetScoreFunction"> scoringFunction) {
    /* XP2 assembly
    0x23929e0: push   rbp
    0x23929e1: push   r15
    0x23929e3: push   r14
    0x23929e5: push   r13
    0x23929e7: push   r12
    0x23929e9: push   rbx
    0x23929ea: sub    rsp,0x78
    0x23929ee: mov    r15,rdx
    0x23929f1: mov    r12,rsi
    0x23929f4: mov    rbx,rdi
    0x23929f7: xorps  xmm0,xmm0
    0x23929fa: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23929ff: mov    QWORD PTR [rsp+0x20],0x0
    0x2392a08: mov    rdi,r12
    0x2392a0b: call   1ef8f40 <eastl::hashtable<GameCore::TeamTypes, eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> > >, eastl::equal_to<GameCore::TeamTypes>, eastl::hash<GameCore::TeamTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::size() const@plt>
    0x2392a10: mov    esi,eax
    0x2392a12: lea    rdi,[rsp+0x10]
    0x2392a17: call   1f88300 <std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::reserve(unsigned long)@plt>
    0x2392a1c: mov    QWORD PTR [rsp+0x28],rbx
    0x2392a21: mov    rdi,r12
    0x2392a24: call   1eeead0 <eastl::hashtable<GameCore::TeamTypes, eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> > >, eastl::equal_to<GameCore::TeamTypes>, eastl::hash<GameCore::TeamTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::begin() const@plt>
    0x2392a29: mov    QWORD PTR [rsp+0x30],rax
    0x2392a2e: mov    QWORD PTR [rsp+0x38],rdx
    0x2392a33: lea    rbx,[rsp+0x30]
    0x2392a38: lea    rbp,[rsp+0x40]
    0x2392a3d: nop    DWORD PTR [rax]
    0x2392a40: mov    rdi,r12
    0x2392a43: call   1f0acb0 <eastl::hashtable<GameCore::TeamTypes, eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> > >, eastl::equal_to<GameCore::TeamTypes>, eastl::hash<GameCore::TeamTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end() const@plt>
    0x2392a48: mov    QWORD PTR [rsp],rax
    0x2392a4c: mov    QWORD PTR [rsp+0x8],rdx
    0x2392a51: mov    rdi,rbx
    0x2392a54: mov    rsi,rsp
    0x2392a57: call   1e936b0 <bool eastl::operator!=<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false>(eastl::hashtable_iterator_base<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false> const&)@plt>
    0x2392a5c: test   al,al
    0x2392a5e: je     2392ada
    0x2392a60: mov    rdi,rbx
    0x2392a63: call   1e44370 <eastl::hashtable_iterator<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, true, false>::operator->() const@plt>
    0x2392a68: mov    r14,rax
    0x2392a6b: mov    rdi,rbp
    0x2392a6e: mov    rsi,r15
    0x2392a71: call   1f773f0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function(std::__1::function<unsigned int (GameCore::Player::Instance*)> const&)@plt>
    0x2392a76: add    r14,0x8
    0x2392a7a: mov    rdi,r14
    0x2392a7d: mov    rsi,rbp
    0x2392a80: call   1f35690 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392a85: mov    r13d,eax
    0x2392a88: mov    rdi,rbp
    0x2392a8b: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392a90: mov    QWORD PTR [rsp],r14
    0x2392a94: mov    DWORD PTR [rsp+0x8],r13d
    0x2392a99: mov    rax,QWORD PTR [rsp+0x18]
    0x2392a9e: cmp    rax,QWORD PTR [rsp+0x20]
    0x2392aa3: jae    2392ac0
    0x2392aa5: movups xmm0,XMMWORD PTR [rsp]
    0x2392aa9: movups XMMWORD PTR [rax],xmm0
    0x2392aac: add    QWORD PTR [rsp+0x18],0x10
    0x2392ab2: jmp    2392acd
    0x2392ab4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2392ac0: lea    rdi,[rsp+0x10]
    0x2392ac5: mov    rsi,rsp
    0x2392ac8: call   1e81a20 <void std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::__push_back_slow_path<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> >(std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>&&)@plt>
    0x2392acd: mov    rdi,rbx
    0x2392ad0: call   1e33a10 <eastl::hashtable_iterator<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, true, false>::operator++()@plt>
    0x2392ad5: jmp    2392a40
    0x2392ada: lea    rsi,[rsp+0x10]
    0x2392adf: mov    rdi,QWORD PTR [rsp+0x28]
    0x2392ae4: call   1e8d260 <GameEffects::Requirements::Victory::AwardPoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&)@plt>
    0x2392ae9: lea    rdi,[rsp+0x10]
    0x2392aee: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x2392af3: add    rsp,0x78
    0x2392af7: pop    rbx
    0x2392af8: pop    r12
    0x2392afa: pop    r13
    0x2392afc: pop    r14
    0x2392afe: pop    r15
    0x2392b00: pop    rbp
    0x2392b01: ret
    0x2392b02: jmp    2392b1b
    0x2392b04: jmp    2392b1b
    0x2392b06: jmp    2392b1b
    0x2392b08: jmp    2392b1b
    0x2392b0a: mov    rbx,rax
    0x2392b0d: lea    rdi,[rsp+0x40]
    0x2392b12: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392b17: jmp    2392b1e
    0x2392b19: jmp    2392b1b
    0x2392b1b: mov    rbx,rax
    0x2392b1e: lea    rdi,[rsp+0x10]
    0x2392b23: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x2392b28: mov    rdi,rbx
    0x2392b2b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23929e0);
}

// XP2 pending 0x2392b30
int GetScoreForTeam(xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_scores, GameCore::TeamTypes teamId) {
    /* XP2 assembly
    0x2392b30: push   rbp
    0x2392b31: push   r15
    0x2392b33: push   r14
    0x2392b35: push   r12
    0x2392b37: push   rbx
    0x2392b38: mov    r15d,esi
    0x2392b3b: mov    r12,rdi
    0x2392b3e: mov    rbx,QWORD PTR [r12]
    0x2392b42: mov    r14d,0xffffffff
    0x2392b48: cmp    rbx,QWORD PTR [r12+0x8]
    0x2392b4d: jne    2392b6b
    0x2392b4f: jmp    2392b87
    0x2392b51: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2392b60: add    rbx,0x10
    0x2392b64: cmp    rbx,QWORD PTR [r12+0x8]
    0x2392b69: je     2392b87
    0x2392b6b: mov    rbp,QWORD PTR [rbx]
    0x2392b6e: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x2392b73: mov    rdi,rax
    0x2392b76: mov    rsi,rbp
    0x2392b79: call   1e98d00 <GameCore::Player::Manager::GetListTeamID(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*) const@plt>
    0x2392b7e: cmp    eax,r15d
    0x2392b81: jne    2392b60
    0x2392b83: mov    r14d,DWORD PTR [rbx+0x8]
    0x2392b87: mov    eax,r14d
    0x2392b8a: pop    rbx
    0x2392b8b: pop    r12
    0x2392b8d: pop    r14
    0x2392b8f: pop    r15
    0x2392b91: pop    rbp
    0x2392b92: ret
    */
    xp2::unimplemented(0x2392b30);
}

// XP2 pending 0x2392ba0
void FilterByHighestScore(xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_scores) {
    /* XP2 assembly
    0x2392ba0: push   r15
    0x2392ba2: push   r14
    0x2392ba4: push   r13
    0x2392ba6: push   r12
    0x2392ba8: push   rbx
    0x2392ba9: sub    rsp,0x10
    0x2392bad: mov    r14,rdi
    0x2392bb0: mov    rbx,QWORD PTR [r14]
    0x2392bb3: mov    r12,QWORD PTR [r14+0x8]
    0x2392bb7: mov    r15,rbx
    0x2392bba: cmp    rbx,r12
    0x2392bbd: je     2392c2a
    0x2392bbf: add    rbx,0x10
    0x2392bc3: cmp    rbx,r12
    0x2392bc6: je     2392c34
    0x2392bc8: mov    r13,r15
    0x2392bcb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2392bd0: mov    rdi,r13
    0x2392bd3: mov    rsi,rbx
    0x2392bd6: call   23f9050 <GameEffects::Requirements::Victory::FilterByHighestScore(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&)::$_319::operator()(std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> const&, std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> const&) const>
    0x2392bdb: mov    rcx,rbx
    0x2392bde: test   al,al
    0x2392be0: jne    2392be5
    0x2392be2: mov    rcx,r13
    0x2392be5: add    rbx,0x10
    0x2392be9: mov    r13,rcx
    0x2392bec: cmp    r12,rbx
    0x2392bef: jne    2392bd0
    0x2392bf1: cmp    r12,rcx
    0x2392bf4: je     2392c1c
    0x2392bf6: mov    eax,DWORD PTR [rcx+0x8]
    0x2392bf9: mov    DWORD PTR [rsp+0xc],eax
    0x2392bfd: lea    rdx,[rsp+0xc]
    0x2392c02: mov    rdi,r15
    0x2392c05: mov    rsi,r12
    0x2392c08: call   2398a70 <std::__1::__wrap_iter<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>*> std::__1::remove_if<std::__1::__wrap_iter<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>*>, GameEffects::Requirements::Victory::FilterByHighestScore(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&)::$_322>(std::__1::__wrap_iter<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>*>, std::__1::__wrap_iter<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>*>, GameEffects::Requirements::Victory::FilterByHighestScore(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&)::$_322)>
    0x2392c0d: mov    rdx,QWORD PTR [r14+0x8]
    0x2392c11: mov    rdi,r14
    0x2392c14: mov    rsi,rax
    0x2392c17: call   1e82ba0 <std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::erase(std::__1::__wrap_iter<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> const*>, std::__1::__wrap_iter<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> const*>)@plt>
    0x2392c1c: add    rsp,0x10
    0x2392c20: pop    rbx
    0x2392c21: pop    r12
    0x2392c23: pop    r13
    0x2392c25: pop    r14
    0x2392c27: pop    r15
    0x2392c29: ret
    0x2392c2a: mov    rcx,rbx
    0x2392c2d: cmp    r12,rcx
    0x2392c30: jne    2392bf6
    0x2392c32: jmp    2392c1c
    0x2392c34: mov    rcx,r15
    0x2392c37: cmp    r12,rcx
    0x2392c3a: jne    2392bf6
    0x2392c3c: jmp    2392c1c
    */
    xp2::unimplemented(0x2392ba0);
}

// XP2 pending 0x2392c40
bool ContainsTeam(xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_scores, GameCore::TeamTypes teamId) {
    /* XP2 assembly
    0x2392c40: push   r15
    0x2392c42: push   r14
    0x2392c44: push   rbx
    0x2392c45: sub    rsp,0x10
    0x2392c49: mov    rbx,QWORD PTR [rdi]
    0x2392c4c: mov    r15,QWORD PTR [rdi+0x8]
    0x2392c50: mov    DWORD PTR [rsp+0x8],esi
    0x2392c54: cmp    rbx,r15
    0x2392c57: je     2392c78
    0x2392c59: lea    r14,[rsp+0x8]
    0x2392c5e: xchg   ax,ax
    0x2392c60: mov    rdi,r14
    0x2392c63: mov    rsi,rbx
    0x2392c66: call   240a150 <GameEffects::Requirements::Victory::ContainsTeam(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)::$_323::operator()(std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> const&) const>
    0x2392c6b: test   al,al
    0x2392c6d: jne    2392c7c
    0x2392c6f: add    rbx,0x10
    0x2392c73: cmp    r15,rbx
    0x2392c76: jne    2392c60
    0x2392c78: xor    eax,eax
    0x2392c7a: jmp    2392c7e
    0x2392c7c: mov    al,0x1
    0x2392c7e: add    rsp,0x10
    0x2392c82: pop    rbx
    0x2392c83: pop    r14
    0x2392c85: pop    r15
    0x2392c87: ret
    */
    xp2::unimplemented(0x2392c40);
}

// XP2 pending 0x23930f0
void CalculatePoints(xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_points, const xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & teamsScoreList, xp2::Type<"GameEffects::Requirements::Victory::GetScoreFunction"> scoringFunction) {
    /* XP2 assembly
    0x23930f0: push   rbp
    0x23930f1: push   r15
    0x23930f3: push   r14
    0x23930f5: push   r13
    0x23930f7: push   r12
    0x23930f9: push   rbx
    0x23930fa: sub    rsp,0x68
    0x23930fe: mov    r15,rdx
    0x2393101: mov    r12,rsi
    0x2393104: mov    QWORD PTR [rsp+0x18],rdi
    0x2393109: xorps  xmm0,xmm0
    0x239310c: movaps XMMWORD PTR [rsp],xmm0
    0x2393110: mov    QWORD PTR [rsp+0x10],0x0
    0x2393119: mov    rsi,QWORD PTR [r12+0x8]
    0x239311e: sub    rsi,QWORD PTR [r12]
    0x2393122: sar    rsi,0x4
    0x2393126: mov    rdi,rsp
    0x2393129: call   1f88300 <std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::reserve(unsigned long)@plt>
    0x239312e: mov    rbp,QWORD PTR [r12]
    0x2393132: cmp    rbp,QWORD PTR [r12+0x8]
    0x2393137: je     23931a8
    0x2393139: lea    rbx,[rsp+0x30]
    0x239313e: xchg   ax,ax
    0x2393140: mov    r14,QWORD PTR [rbp+0x0]
    0x2393144: mov    rdi,rbx
    0x2393147: mov    rsi,r15
    0x239314a: call   1f773f0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function(std::__1::function<unsigned int (GameCore::Player::Instance*)> const&)@plt>
    0x239314f: mov    rdi,r14
    0x2393152: mov    rsi,rbx
    0x2393155: call   1f35690 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x239315a: mov    r13d,eax
    0x239315d: mov    rdi,rbx
    0x2393160: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2393165: mov    QWORD PTR [rsp+0x20],r14
    0x239316a: mov    DWORD PTR [rsp+0x28],r13d
    0x239316f: mov    rax,QWORD PTR [rsp+0x8]
    0x2393174: cmp    rax,QWORD PTR [rsp+0x10]
    0x2393179: jae    2393190
    0x239317b: movups xmm0,XMMWORD PTR [rsp+0x20]
    0x2393180: movups XMMWORD PTR [rax],xmm0
    0x2393183: add    QWORD PTR [rsp+0x8],0x10
    0x2393189: jmp    239319d
    0x239318b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2393190: mov    rdi,rsp
    0x2393193: lea    rsi,[rsp+0x20]
    0x2393198: call   1e81a20 <void std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::__push_back_slow_path<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> >(std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>&&)@plt>
    0x239319d: add    rbp,0x10
    0x23931a1: cmp    rbp,QWORD PTR [r12+0x8]
    0x23931a6: jne    2393140
    0x23931a8: mov    rsi,rsp
    0x23931ab: mov    rdi,QWORD PTR [rsp+0x18]
    0x23931b0: call   1e8d260 <GameEffects::Requirements::Victory::AwardPoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&)@plt>
    0x23931b5: mov    rdi,rsp
    0x23931b8: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x23931bd: add    rsp,0x68
    0x23931c1: pop    rbx
    0x23931c2: pop    r12
    0x23931c4: pop    r13
    0x23931c6: pop    r14
    0x23931c8: pop    r15
    0x23931ca: pop    rbp
    0x23931cb: ret
    0x23931cc: jmp    23931df
    0x23931ce: jmp    23931df
    0x23931d0: mov    rbx,rax
    0x23931d3: lea    rdi,[rsp+0x30]
    0x23931d8: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23931dd: jmp    23931e2
    0x23931df: mov    rbx,rax
    0x23931e2: mov    rdi,rsp
    0x23931e5: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x23931ea: mov    rdi,rbx
    0x23931ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23930f0);
}

// XP2 pending 0x2393210
GameCore::PlayerTypes FindLowestPlayerID(const GameCore::Player::List * teamMembers) {
    /* XP2 assembly
    0x2393210: push   r15
    0x2393212: push   r14
    0x2393214: push   rbx
    0x2393215: sub    rsp,0x10
    0x2393219: mov    r14,rdi
    0x239321c: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2393224: test   r14,r14
    0x2393227: je     2393274
    0x2393229: mov    rdi,r14
    0x239322c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2393231: mov    rbx,rax
    0x2393234: mov    rdi,r14
    0x2393237: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x239323c: mov    r14,rax
    0x239323f: lea    rax,[rsp+0x4]
    0x2393244: mov    QWORD PTR [rsp+0x8],rax
    0x2393249: cmp    rbx,r14
    0x239324c: je     2393274
    0x239324e: lea    r15,[rsp+0x8]
    0x2393253: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2393260: mov    rsi,QWORD PTR [rbx]
    0x2393263: mov    rdi,r15
    0x2393266: call   240aa70 <GameEffects::Requirements::Victory::FindLowestPlayerID(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*)::$_326::operator()(GameCore::Player::Instance const*) const>
    0x239326b: add    rbx,0x8
    0x239326f: cmp    r14,rbx
    0x2393272: jne    2393260
    0x2393274: mov    eax,DWORD PTR [rsp+0x4]
    0x2393278: add    rsp,0x10
    0x239327c: pop    rbx
    0x239327d: pop    r14
    0x239327f: pop    r15
    0x2393281: ret
    */
    xp2::unimplemented(0x2393210);
}

// XP2 pending 0x2394980
bool CheckTeamPointsSumLead(const GameEffects::ModifierObjectReference & context, const GameEffects::ModifierObjectReference & subject, int & subjectPoints, xp2::Type<"GameEffects::Requirements::Victory::TeamListPtrVec"> & tiedTeams, xp2::Type<"GameEffects::Requirements::Victory::GetScoreFunction"> getScoreFunc) {
    /* XP2 assembly
    0x2394980: push   rbp
    0x2394981: push   r15
    0x2394983: push   r14
    0x2394985: push   r13
    0x2394987: push   r12
    0x2394989: push   rbx
    0x239498a: sub    rsp,0x98
    0x2394991: mov    r12,r8
    0x2394994: mov    r15,rcx
    0x2394997: mov    QWORD PTR [rsp+0x10],rdx
    0x239499c: mov    r14,rsi
    0x239499f: mov    rdi,QWORD PTR [rdi]
    0x23949a2: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x23949a7: mov    rbx,rax
    0x23949aa: test   rbx,rbx
    0x23949ad: je     2394b4a
    0x23949b3: mov    rdi,QWORD PTR [r14]
    0x23949b6: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x23949bb: mov    rbp,rax
    0x23949be: test   rbp,rbp
    0x23949c1: jne    23949d7
    0x23949c3: mov    rdi,QWORD PTR [r14]
    0x23949c6: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x23949cb: mov    rbp,rax
    0x23949ce: test   rbp,rbp
    0x23949d1: je     2394b4a
    0x23949d7: mov    rax,QWORD PTR [rbx]
    0x23949da: mov    rdi,rbx
    0x23949dd: call   QWORD PTR [rax+0x8]
    0x23949e0: mov    r14,rax
    0x23949e3: test   r14,r14
    0x23949e6: je     2394b4a
    0x23949ec: mov    rbx,r15
    0x23949ef: mov    rax,QWORD PTR [rbp+0x0]
    0x23949f3: mov    rdi,rbp
    0x23949f6: call   QWORD PTR [rax+0x8]
    0x23949f9: mov    r13,rax
    0x23949fc: mov    rax,QWORD PTR [rbp+0x0]
    0x2394a00: mov    rdi,rbp
    0x2394a03: call   QWORD PTR [rax]
    0x2394a05: mov    r15d,eax
    0x2394a08: test   r13,r13
    0x2394a0b: je     2394b4a
    0x2394a11: mov    QWORD PTR [rsp+0x18],rbx
    0x2394a16: lea    rbp,[rsp+0x30]
    0x2394a1b: mov    rdi,rbp
    0x2394a1e: mov    rsi,r12
    0x2394a21: call   1f773f0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function(std::__1::function<unsigned int (GameCore::Player::Instance*)> const&)@plt>
    0x2394a26: mov    rdi,r13
    0x2394a29: mov    rsi,rbp
    0x2394a2c: call   1f35690 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2394a31: mov    rcx,QWORD PTR [rsp+0x10]
    0x2394a36: mov    DWORD PTR [rcx],eax
    0x2394a38: lea    rdi,[rsp+0x30]
    0x2394a3d: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2394a42: mov    rdi,r14
    0x2394a45: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2394a4a: mov    rdi,rax
    0x2394a4d: call   1ea7980 <GameCore::Player::Manager::GetTeamPlayersMap() const@plt>
    0x2394a52: mov    rbp,rax
    0x2394a55: mov    rdi,rbp
    0x2394a58: call   1eeead0 <eastl::hashtable<GameCore::TeamTypes, eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> > >, eastl::equal_to<GameCore::TeamTypes>, eastl::hash<GameCore::TeamTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::begin() const@plt>
    0x2394a5d: mov    QWORD PTR [rsp+0x20],rax
    0x2394a62: mov    QWORD PTR [rsp+0x28],rdx
    0x2394a67: mov    rdi,rbp
    0x2394a6a: call   1f0acb0 <eastl::hashtable<GameCore::TeamTypes, eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> > >, eastl::equal_to<GameCore::TeamTypes>, eastl::hash<GameCore::TeamTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end() const@plt>
    0x2394a6f: mov    QWORD PTR [rsp],rax
    0x2394a73: mov    QWORD PTR [rsp+0x8],rdx
    0x2394a78: lea    rdi,[rsp+0x20]
    0x2394a7d: mov    rsi,rsp
    0x2394a80: call   1e936b0 <bool eastl::operator!=<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false>(eastl::hashtable_iterator_base<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false> const&)@plt>
    0x2394a85: test   al,al
    0x2394a87: je     2394b46
    0x2394a8d: lea    rbx,[rsp+0x20]
    0x2394a92: mov    r13,rsp
    0x2394a95: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2394aa0: mov    rdi,rbx
    0x2394aa3: call   1e44370 <eastl::hashtable_iterator<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, true, false>::operator->() const@plt>
    0x2394aa8: cmp    DWORD PTR [rax],r15d
    0x2394aab: je     2394b1a
    0x2394aad: mov    r14,rbx
    0x2394ab0: mov    rdi,rbx
    0x2394ab3: call   1e44370 <eastl::hashtable_iterator<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, true, false>::operator->() const@plt>
    0x2394ab8: lea    rbx,[rax+0x8]
    0x2394abc: mov    rsi,r12
    0x2394abf: lea    r12,[rsp+0x60]
    0x2394ac4: mov    rdi,r12
    0x2394ac7: mov    r13,rsi
    0x2394aca: call   1f773f0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function(std::__1::function<unsigned int (GameCore::Player::Instance*)> const&)@plt>
    0x2394acf: mov    rdi,rbx
    0x2394ad2: mov    rbx,r12
    0x2394ad5: mov    rsi,rbx
    0x2394ad8: call   1f35690 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2394add: mov    r12d,eax
    0x2394ae0: mov    rdi,rbx
    0x2394ae3: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2394ae8: mov    rax,QWORD PTR [rsp+0x10]
    0x2394aed: cmp    r12d,DWORD PTR [rax]
    0x2394af0: jg     2394b4a
    0x2394af2: mov    r12,r13
    0x2394af5: mov    r13,rsp
    0x2394af8: mov    rbx,r14
    0x2394afb: jne    2394b1a
    0x2394afd: mov    rdi,rbx
    0x2394b00: call   1e44370 <eastl::hashtable_iterator<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, true, false>::operator->() const@plt>
    0x2394b05: add    rax,0x8
    0x2394b09: mov    QWORD PTR [rsp],rax
    0x2394b0d: mov    rdi,QWORD PTR [rsp+0x18]
    0x2394b12: mov    rsi,r13
    0x2394b15: call   1f0bcd0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::push_back(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*&&)@plt>
    0x2394b1a: mov    rdi,rbx
    0x2394b1d: call   1e33a10 <eastl::hashtable_iterator<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, true, false>::operator++()@plt>
    0x2394b22: mov    rdi,rbp
    0x2394b25: call   1f0acb0 <eastl::hashtable<GameCore::TeamTypes, eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> > >, eastl::equal_to<GameCore::TeamTypes>, eastl::hash<GameCore::TeamTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end() const@plt>
    0x2394b2a: mov    QWORD PTR [rsp],rax
    0x2394b2e: mov    QWORD PTR [rsp+0x8],rdx
    0x2394b33: mov    rdi,rbx
    0x2394b36: mov    rsi,r13
    0x2394b39: call   1e936b0 <bool eastl::operator!=<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false>(eastl::hashtable_iterator_base<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false> const&)@plt>
    0x2394b3e: test   al,al
    0x2394b40: jne    2394aa0
    0x2394b46: mov    al,0x1
    0x2394b48: jmp    2394b4c
    0x2394b4a: xor    eax,eax
    0x2394b4c: add    rsp,0x98
    0x2394b53: pop    rbx
    0x2394b54: pop    r12
    0x2394b56: pop    r13
    0x2394b58: pop    r14
    0x2394b5a: pop    r15
    0x2394b5c: pop    rbp
    0x2394b5d: ret
    0x2394b5e: mov    rbx,rax
    0x2394b61: lea    rdi,[rsp+0x30]
    0x2394b66: jmp    2394b70
    0x2394b68: mov    rbx,rax
    0x2394b6b: lea    rdi,[rsp+0x60]
    0x2394b70: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2394b75: mov    rdi,rbx
    0x2394b78: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2394980);
}

// XP2 pending 0x2394fa0
bool ScoreTieBreaker(xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_scores, GameCore::TeamTypes my_team) {
    /* XP2 assembly
    0x2394fa0: push   rbp
    0x2394fa1: push   r15
    0x2394fa3: push   r14
    0x2394fa5: push   r13
    0x2394fa7: push   r12
    0x2394fa9: push   rbx
    0x2394faa: sub    rsp,0x38
    0x2394fae: mov    ebx,esi
    0x2394fb0: mov    r15,rdi
    0x2394fb3: call   1e47300 <GameEffects::Requirements::Victory::ContainsTeam(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)@plt>
    0x2394fb8: test   al,al
    0x2394fba: je     23951f5
    0x2394fc0: mov    DWORD PTR [rsp+0x4],ebx
    0x2394fc4: mov    r12,QWORD PTR [r15]
    0x2394fc7: mov    r13,QWORD PTR [r15+0x8]
    0x2394fcb: cmp    r12,r13
    0x2394fce: jne    2394fee
    0x2394fd0: jmp    239503a
    0x2394fd2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2394fe0: mov    DWORD PTR [r12+0x8],ebp
    0x2394fe5: add    r12,0x10
    0x2394fe9: cmp    r12,r13
    0x2394fec: je     239503a
    0x2394fee: mov    r14,QWORD PTR [r12]
    0x2394ff2: xor    ebp,ebp
    0x2394ff4: test   r14,r14
    0x2394ff7: je     2394fe0
    0x2394ff9: mov    rdi,r14
    0x2394ffc: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2395001: mov    rbx,rax
    0x2395004: mov    rdi,r14
    0x2395007: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x239500c: mov    r14,rax
    0x239500f: cmp    rbx,r14
    0x2395012: je     2394fe0
    0x2395014: xor    ebp,ebp
    0x2395016: cs nop WORD PTR [rax+rax*1+0x0]
    0x2395020: mov    rdi,QWORD PTR [rbx]
    0x2395023: test   rdi,rdi
    0x2395026: je     239502f
    0x2395028: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x239502d: add    ebp,eax
    0x239502f: add    rbx,0x8
    0x2395033: cmp    r14,rbx
    0x2395036: jne    2395020
    0x2395038: jmp    2394fe0
    0x239503a: mov    rdi,r15
    0x239503d: call   1f20890 <GameEffects::Requirements::Victory::FilterByHighestScore(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&)@plt>
    0x2395042: mov    rdi,r15
    0x2395045: mov    esi,DWORD PTR [rsp+0x4]
    0x2395049: call   1e47300 <GameEffects::Requirements::Victory::ContainsTeam(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)@plt>
    0x239504e: test   al,al
    0x2395050: je     23951f5
    0x2395056: mov    rax,QWORD PTR [r15+0x8]
    0x239505a: sub    rax,QWORD PTR [r15]
    0x239505d: mov    bl,0x1
    0x239505f: cmp    rax,0x10
    0x2395063: je     23951f7
    0x2395069: call   1ea61b0 <GameCore::Definitions::GetScoringLineItemDefinitions()@plt>
    0x239506e: mov    rbx,rax
    0x2395071: mov    rdi,rbx
    0x2395074: call   1fb02f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::begin() const@plt>
    0x2395079: mov    rbp,rax
    0x239507c: mov    rdi,rbx
    0x239507f: call   1e7ad20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::end() const@plt>
    0x2395084: lea    rdi,[rsp+0x8]
    0x2395089: mov    rsi,rbp
    0x239508c: mov    rdx,rax
    0x239508f: call   1e57660 <std::__1::vector<GameCore::Definition::ScoringLineItem const*, std::__1::allocator<GameCore::Definition::ScoringLineItem const*> >::vector<std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem* const*> >(std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem* const*>, std::__1::enable_if<__is_forward_iterator<std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem* const*> >::value&&is_constructible<GameCore::Definition::ScoringLineItem const*, std::__1::iterator_traits<std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem* const*> >::reference>::value, std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem* const*> >::type)@plt>
    0x2395094: mov    rdi,QWORD PTR [rsp+0x8]
    0x2395099: mov    rsi,QWORD PTR [rsp+0x10]
    0x239509e: call   2398b00 <void ASL::StdLib::Sort::sort<std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem const**>, GameEffects::Requirements::Victory::ScoreTieBreaker(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)::$_324>(std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem const**>, std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem const**>, GameEffects::Requirements::Victory::ScoreTieBreaker(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)::$_324)>
    0x23950a3: mov    r12,QWORD PTR [rsp+0x8]
    0x23950a8: mov    rax,QWORD PTR [rsp+0x10]
    0x23950ad: mov    QWORD PTR [rsp+0x20],rax
    0x23950b2: cmp    r12,rax
    0x23950b5: je     239516f
    0x23950bb: mov    r13,QWORD PTR [r15]
    0x23950be: mov    rax,QWORD PTR [r15+0x8]
    0x23950c2: mov    QWORD PTR [rsp+0x28],rax
    0x23950c7: cmp    r13,rax
    0x23950ca: je     2395133
    0x23950cc: nop    DWORD PTR [rax+0x0]
    0x23950d0: mov    rbp,QWORD PTR [r13+0x0]
    0x23950d4: xor    r14d,r14d
    0x23950d7: test   rbp,rbp
    0x23950da: je     2395124
    0x23950dc: mov    rdi,rbp
    0x23950df: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23950e4: mov    rbx,rax
    0x23950e7: mov    rdi,rbp
    0x23950ea: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23950ef: mov    rbp,rax
    0x23950f2: cmp    rbx,rbp
    0x23950f5: je     2395124
    0x23950f7: xor    r14d,r14d
    0x23950fa: nop    WORD PTR [rax+rax*1+0x0]
    0x2395100: mov    rdi,QWORD PTR [rbx]
    0x2395103: test   rdi,rdi
    0x2395106: je     239511b
    0x2395108: call   1e9fc90 <GameCore::Player::Instance::GetScoring() const@plt>
    0x239510d: mov    rdi,rax
    0x2395110: mov    rsi,r12
    0x2395113: call   1e43de0 <GameCore::Player::Scoring::GetRawScore(GameCore::Definition::ScoringLineItem const* const&) const@plt>
    0x2395118: add    r14d,eax
    0x239511b: add    rbx,0x8
    0x239511f: cmp    rbp,rbx
    0x2395122: jne    2395100
    0x2395124: mov    DWORD PTR [r13+0x8],r14d
    0x2395128: add    r13,0x10
    0x239512c: cmp    r13,QWORD PTR [rsp+0x28]
    0x2395131: jne    23950d0
    0x2395133: mov    rdi,r15
    0x2395136: call   1f20890 <GameEffects::Requirements::Victory::FilterByHighestScore(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&)@plt>
    0x239513b: mov    esi,DWORD PTR [rsp+0x4]
    0x239513f: mov    rdi,r15
    0x2395142: call   1e47300 <GameEffects::Requirements::Victory::ContainsTeam(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)@plt>
    0x2395147: test   al,al
    0x2395149: je     2395208
    0x239514f: mov    rax,QWORD PTR [r15+0x8]
    0x2395153: sub    rax,QWORD PTR [r15]
    0x2395156: cmp    rax,0x10
    0x239515a: je     239520e
    0x2395160: add    r12,0x8
    0x2395164: cmp    r12,QWORD PTR [rsp+0x20]
    0x2395169: jne    23950bb
    0x239516f: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x2395174: mov    r12,rax
    0x2395177: mov    rcx,QWORD PTR [r15]
    0x239517a: mov    r14,QWORD PTR [r15+0x8]
    0x239517e: mov    QWORD PTR [rsp+0x30],r12
    0x2395183: cmp    rcx,r14
    0x2395186: je     23951c4
    0x2395188: mov    rbx,rcx
    0x239518b: add    rbx,0x10
    0x239518f: cmp    rbx,r14
    0x2395192: je     23951c4
    0x2395194: lea    r13,[rsp+0x30]
    0x2395199: mov    rbp,rcx
    0x239519c: nop    DWORD PTR [rax+0x0]
    0x23951a0: mov    rdi,r13
    0x23951a3: mov    rsi,rbx
    0x23951a6: mov    rdx,rbp
    0x23951a9: call   23f9060 <GameEffects::Requirements::Victory::ScoreTieBreaker(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)::$_320::operator()(std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> const&, std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> const&) const>
    0x23951ae: mov    rcx,rbx
    0x23951b1: test   al,al
    0x23951b3: jne    23951b8
    0x23951b5: mov    rcx,rbp
    0x23951b8: add    rbx,0x10
    0x23951bc: mov    rbp,rcx
    0x23951bf: cmp    r14,rbx
    0x23951c2: jne    23951a0
    0x23951c4: cmp    QWORD PTR [r15+0x8],rcx
    0x23951c8: je     23951e1
    0x23951ca: mov    rsi,QWORD PTR [rcx]
    0x23951cd: mov    rdi,r12
    0x23951d0: call   1e98d00 <GameCore::Player::Manager::GetListTeamID(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*) const@plt>
    0x23951d5: cmp    eax,DWORD PTR [rsp+0x4]
    0x23951d9: jne    23951e1
    0x23951db: mov    bl,0x1
    0x23951dd: xor    ebp,ebp
    0x23951df: jmp    23951e6
    0x23951e1: mov    bpl,0x1
    0x23951e4: mov    bl,0x1
    0x23951e6: lea    rdi,[rsp+0x8]
    0x23951eb: call   1e34f30 <std::__1::__vector_base<GameCore::Definition::ScoringLineItem const*, std::__1::allocator<GameCore::Definition::ScoringLineItem const*> >::~__vector_base()@plt>
    0x23951f0: test   bpl,bpl
    0x23951f3: je     23951f7
    0x23951f5: xor    ebx,ebx
    0x23951f7: mov    eax,ebx
    0x23951f9: add    rsp,0x38
    0x23951fd: pop    rbx
    0x23951fe: pop    r12
    0x2395200: pop    r13
    0x2395202: pop    r14
    0x2395204: pop    r15
    0x2395206: pop    rbp
    0x2395207: ret
    0x2395208: xor    ebp,ebp
    0x239520a: xor    ebx,ebx
    0x239520c: jmp    23951e6
    0x239520e: xor    ebp,ebp
    0x2395210: jmp    23951e4
    0x2395212: jmp    239521c
    0x2395214: jmp    239521c
    0x2395216: jmp    239521c
    0x2395218: jmp    239521c
    0x239521a: jmp    239521c
    0x239521c: mov    rbx,rax
    0x239521f: lea    rdi,[rsp+0x8]
    0x2395224: call   1e34f30 <std::__1::__vector_base<GameCore::Definition::ScoringLineItem const*, std::__1::allocator<GameCore::Definition::ScoringLineItem const*> >::~__vector_base()@plt>
    0x2395229: mov    rdi,rbx
    0x239522c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2394fa0);
}

// XP2 pending 0x2398b10
void AwardPoints(xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_points, xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_curScore) {
    /* XP2 assembly
    0x2398b10: push   r15
    0x2398b12: push   r14
    0x2398b14: push   r12
    0x2398b16: push   rbx
    0x2398b17: push   rax
    0x2398b18: mov    r14,rsi
    0x2398b1b: mov    r15,rdi
    0x2398b1e: mov    rdi,r14
    0x2398b21: call   1f20890 <GameEffects::Requirements::Victory::FilterByHighestScore(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&)@plt>
    0x2398b26: mov    rbx,QWORD PTR [r14]
    0x2398b29: mov    r12,QWORD PTR [r14+0x8]
    0x2398b2d: mov    QWORD PTR [rsp],r15
    0x2398b31: cmp    rbx,r12
    0x2398b34: je     2398b54
    0x2398b36: mov    r14,rsp
    0x2398b39: nop    DWORD PTR [rax+0x0]
    0x2398b40: mov    rdi,r14
    0x2398b43: mov    rsi,rbx
    0x2398b46: call   240a9c0 <GameEffects::Requirements::Victory::AwardPoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&)::$_325::operator()(std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>&) const>
    0x2398b4b: add    rbx,0x10
    0x2398b4f: cmp    r12,rbx
    0x2398b52: jne    2398b40
    0x2398b54: add    rsp,0x8
    0x2398b58: pop    rbx
    0x2398b59: pop    r12
    0x2398b5b: pop    r14
    0x2398b5d: pop    r15
    0x2398b5f: ret
    */
    xp2::unimplemented(0x2398b10);
}

} // namespace xp2::GameEffects::Requirements::Victory
