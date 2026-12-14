#include "xp2/GameCore/Cache/Diplomacy/Deal/Manager.hpp"

namespace xp2::GameCore::Cache::Diplomacy::Deal {

// XP2 pending 0x27228f0
void Manager::Initialize() {
    /* XP2 assembly
    0x27228f0: ret
    */
    xp2::unimplemented(0x27228f0);
}

// XP2 pending 0x2722900
void Manager::Uninitialize() {
    /* XP2 assembly
    0x2722900: ret
    */
    xp2::unimplemented(0x2722900);
}

// XP2 pending 0x2722910
const GameCore::Cache::Diplomacy::Deal::DealArray & Manager::GetPlayerDeals(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2722910: jmp    1f62d20 <GameCore::Diplomacy::Deal::Manager::GetPlayerDeals(GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x2722910);
}

// XP2 pending 0x2722950
GameCore::Cache::Diplomacy::Deal::DealRef Manager::CreateDeal(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer) {
    /* XP2 assembly
    0x2722950: push   rbx
    0x2722951: mov    rbx,rdi
    0x2722954: call   1e70480 <GameCore::Diplomacy::Deal::Manager::CreateDeal(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2722959: mov    rax,rbx
    0x272295c: pop    rbx
    0x272295d: ret
    */
    xp2::unimplemented(0x2722950);
}

// XP2 pending 0x2722960
GameCore::Cache::Diplomacy::Deal::ItemRef Manager::CreateDealItem(GameCore::Diplomacy::Deal::Item::Types eType) {
    /* XP2 assembly
    0x2722960: push   rbx
    0x2722961: mov    rbx,rdi
    0x2722964: call   1f60800 <GameCore::Diplomacy::Deal::Manager::CreateDealItem(GameCore::Diplomacy::Deal::Item::Types)@plt>
    0x2722969: mov    rax,rbx
    0x272296c: pop    rbx
    0x272296d: ret
    */
    xp2::unimplemented(0x2722960);
}

// XP2 pending 0x2722970
void Manager::GetPossibleDealItems(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::Deal::Item::Types eType, GameCore::Cache::Diplomacy::Deal::ItemArray & kItems) {
    /* XP2 assembly
    0x2722970: ret
    */
    xp2::unimplemented(0x2722970);
}

// XP2 pending 0x2722990
bool Manager::ViewPendingDeal(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer) {
    /* XP2 assembly
    0x2722990: push   rbp
    0x2722991: push   r15
    0x2722993: push   r14
    0x2722995: push   r13
    0x2722997: push   r12
    0x2722999: push   rbx
    0x272299a: sub    rsp,0x58
    0x272299e: mov    r14d,esi
    0x27229a1: mov    r13d,edi
    0x27229a4: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27229a9: mov    rdi,rax
    0x27229ac: mov    esi,r14d
    0x27229af: call   1fb93d0 <GameCore::Cache::Player::Manager::IsAlive(GameCore::PlayerTypes) const@plt>
    0x27229b4: test   al,al
    0x27229b6: je     2722cdb
    0x27229bc: call   1f85f10 <GameCore::Reporting::Notification::Manager::Get()@plt>
    0x27229c1: mov    rcx,QWORD PTR [rax]
    0x27229c4: mov    rdi,rax
    0x27229c7: mov    esi,r14d
    0x27229ca: call   QWORD PTR [rcx+0xa8]
    0x27229d0: mov    rdi,rax
    0x27229d3: call   1ef0a10 <GameCore::Reporting::Notification::PlayerNotifications::GetList() const@plt>
    0x27229d8: mov    rbx,rax
    0x27229db: mov    rdi,rbx
    0x27229de: call   1facb50 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27229e3: mov    QWORD PTR [rsp+0x18],rax
    0x27229e8: mov    rdi,rbx
    0x27229eb: call   1ec9820 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27229f0: mov    QWORD PTR [rsp+0x8],rax
    0x27229f5: lea    rdi,[rsp+0x18]
    0x27229fa: lea    rsi,[rsp+0x8]
    0x27229ff: call   1f3a6b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&)@plt>
    0x2722a04: test   al,al
    0x2722a06: je     2722b7b
    0x2722a0c: lea    rbx,[rsp+0x18]
    0x2722a11: lea    rbp,[rsp+0x10]
    0x2722a16: lea    r15,[rsp+0x8]
    0x2722a1b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2722a20: mov    rdi,rbx
    0x2722a23: call   1e5dd30 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>::operator*() const@plt>
    0x2722a28: mov    r12,QWORD PTR [rax]
    0x2722a2b: mov    rdi,r12
    0x2722a2e: call   1fb8a40 <GameCore::Reporting::Notification::Instance::GetType() const@plt>
    0x2722a33: cmp    eax,0xe661da67
    0x2722a38: jne    2722b60
    0x2722a3e: mov    rax,QWORD PTR [r12]
    0x2722a42: mov    rdi,r12
    0x2722a45: call   QWORD PTR [rax+0x28]
    0x2722a48: test   al,al
    0x2722a4a: jne    2722b60
    0x2722a50: mov    rdi,r12
    0x2722a53: call   1fb8d00 <GameCore::Reporting::Notification::Instance::IsDismissed() const@plt>
    0x2722a58: test   al,al
    0x2722a5a: jne    2722b60
    0x2722a60: mov    rdi,r12
    0x2722a63: call   1e29590 <GameCore::Reporting::Notification::DiplomacySession::GetOtherPlayer() const@plt>
    0x2722a68: cmp    eax,r13d
    0x2722a6b: jne    2722b60
    0x2722a71: mov    rdi,rbp
    0x2722a74: mov    rsi,r12
    0x2722a77: call   1e1cb70 <GameCore::Reporting::Notification::DiplomacySession::CreateStatement() const@plt>
    0x2722a7c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2722a81: test   rdi,rdi
    0x2722a84: je     2722b60
    0x2722a8a: mov    rax,QWORD PTR [rdi]
    0x2722a8d: call   QWORD PTR [rax+0x50]
    0x2722a90: cmp    eax,0x84e9dc8a
    0x2722a95: jne    2722b37
    0x2722a9b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2722aa0: mov    rax,QWORD PTR [rdi]
    0x2722aa3: call   QWORD PTR [rax+0x58]
    0x2722aa6: xor    r12d,r12d
    0x2722aa9: test   al,al
    0x2722aab: je     2722b3a
    0x2722ab1: mov    rdi,QWORD PTR [rsp+0x10]
    0x2722ab6: call   1ea1d20 <GameCore::Diplomacy::Statement::MakeDeal::GetDealData() const@plt>
    0x2722abb: mov    rcx,QWORD PTR [rax]
    0x2722abe: mov    QWORD PTR [rsp+0x20],rax
    0x2722ac3: mov    rdi,rax
    0x2722ac6: call   QWORD PTR [rcx+0x1e0]
    0x2722acc: test   eax,eax
    0x2722ace: je     2722b3a
    0x2722ad0: lea    r12,[rsp+0x28]
    0x2722ad5: mov    rdi,r12
    0x2722ad8: call   1e68ce0 <GameCore::Diplomacy::Deal::Instance::Instance()@plt>
    0x2722add: mov    rdi,r12
    0x2722ae0: mov    rsi,QWORD PTR [rsp+0x20]
    0x2722ae5: call   1f89e70 <GameCore::Diplomacy::Deal::Instance::FromVariants(Data::TypedVariantVectorMap const&)@plt>
    0x2722aea: mov    rdi,QWORD PTR [rsp+0x10]
    0x2722aef: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x2722af4: mov    rcx,r12
    0x2722af7: mov    r12d,eax
    0x2722afa: xor    edi,edi
    0x2722afc: mov    esi,r13d
    0x2722aff: mov    edx,r14d
    0x2722b02: call   1e058c0 <GameCore::Diplomacy::Deal::Manager::SetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x2722b07: cmp    r12d,0x5
    0x2722b0b: mov    edx,0x84e9dc8a
    0x2722b10: mov    eax,0x134ca13e
    0x2722b15: cmove  edx,eax
    0x2722b18: xor    ecx,ecx
    0x2722b1a: mov    edi,r13d
    0x2722b1d: mov    esi,r14d
    0x2722b20: call   1f5d780 <GameCore::Diplomacy::Manager::RequestSession(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, Data::TypedVariantVectorMap const*)@plt>
    0x2722b25: lea    rdi,[rsp+0x28]
    0x2722b2a: call   1fb3a30 <GameCore::Diplomacy::Deal::Instance::~Instance()@plt>
    0x2722b2f: mov    r12d,0x1
    0x2722b35: jmp    2722b3a
    0x2722b37: xor    r12d,r12d
    0x2722b3a: mov    rdi,QWORD PTR [rsp+0x10]
    0x2722b3f: mov    QWORD PTR [rsp+0x10],0x0
    0x2722b48: test   rdi,rdi
    0x2722b4b: je     2722b53
    0x2722b4d: mov    rax,QWORD PTR [rdi]
    0x2722b50: call   QWORD PTR [rax+0x8]
    0x2722b53: test   r12d,r12d
    0x2722b56: jne    2722cec
    0x2722b5c: nop    DWORD PTR [rax+0x0]
    0x2722b60: mov    rdi,rbx
    0x2722b63: call   1e5eed0 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>::operator++()@plt>
    0x2722b68: mov    rdi,rbx
    0x2722b6b: mov    rsi,r15
    0x2722b6e: call   1f3a6b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&)@plt>
    0x2722b73: test   al,al
    0x2722b75: jne    2722a20
    0x2722b7b: call   1f85f10 <GameCore::Reporting::Notification::Manager::Get()@plt>
    0x2722b80: mov    rcx,QWORD PTR [rax]
    0x2722b83: mov    rdi,rax
    0x2722b86: mov    esi,r13d
    0x2722b89: call   QWORD PTR [rcx+0xa8]
    0x2722b8f: mov    rdi,rax
    0x2722b92: call   1ef0a10 <GameCore::Reporting::Notification::PlayerNotifications::GetList() const@plt>
    0x2722b97: mov    rbx,rax
    0x2722b9a: mov    rdi,rbx
    0x2722b9d: call   1facb50 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2722ba2: mov    QWORD PTR [rsp+0x28],rax
    0x2722ba7: mov    rdi,rbx
    0x2722baa: call   1ec9820 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2722baf: mov    QWORD PTR [rsp+0x18],rax
    0x2722bb4: lea    rdi,[rsp+0x28]
    0x2722bb9: lea    rsi,[rsp+0x18]
    0x2722bbe: call   1f3a6b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&)@plt>
    0x2722bc3: test   al,al
    0x2722bc5: je     2722cdb
    0x2722bcb: lea    rbx,[rsp+0x28]
    0x2722bd0: lea    r12,[rsp+0x8]
    0x2722bd5: lea    r13,[rsp+0x18]
    0x2722bda: nop    WORD PTR [rax+rax*1+0x0]
    0x2722be0: mov    rdi,rbx
    0x2722be3: call   1e5dd30 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>::operator*() const@plt>
    0x2722be8: mov    rbp,QWORD PTR [rax]
    0x2722beb: mov    rdi,rbp
    0x2722bee: call   1fb8a40 <GameCore::Reporting::Notification::Instance::GetType() const@plt>
    0x2722bf3: cmp    eax,0xe661da67
    0x2722bf8: jne    2722cc0
    0x2722bfe: mov    rax,QWORD PTR [rbp+0x0]
    0x2722c02: mov    rdi,rbp
    0x2722c05: call   QWORD PTR [rax+0x28]
    0x2722c08: test   al,al
    0x2722c0a: jne    2722cc0
    0x2722c10: mov    rdi,rbp
    0x2722c13: call   1fb8d00 <GameCore::Reporting::Notification::Instance::IsDismissed() const@plt>
    0x2722c18: test   al,al
    0x2722c1a: jne    2722cc0
    0x2722c20: mov    rdi,rbp
    0x2722c23: call   1e29590 <GameCore::Reporting::Notification::DiplomacySession::GetOtherPlayer() const@plt>
    0x2722c28: cmp    eax,r14d
    0x2722c2b: jne    2722cc0
    0x2722c31: mov    rdi,r12
    0x2722c34: mov    rsi,rbp
    0x2722c37: call   1e1cb70 <GameCore::Reporting::Notification::DiplomacySession::CreateStatement() const@plt>
    0x2722c3c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2722c41: test   rdi,rdi
    0x2722c44: je     2722cc0
    0x2722c46: mov    rax,QWORD PTR [rdi]
    0x2722c49: call   QWORD PTR [rax+0x50]
    0x2722c4c: xor    r15d,r15d
    0x2722c4f: cmp    eax,0x84e9dc8a
    0x2722c54: jne    2722c9b
    0x2722c56: mov    rdi,QWORD PTR [rsp+0x8]
    0x2722c5b: mov    rax,QWORD PTR [rdi]
    0x2722c5e: call   QWORD PTR [rax+0x58]
    0x2722c61: test   al,al
    0x2722c63: je     2722c9b
    0x2722c65: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2722c6a: mov    r15,rax
    0x2722c6d: mov    rax,QWORD PTR [r15]
    0x2722c70: mov    r12,QWORD PTR [rax+0x88]
    0x2722c77: lea    rdi,[rsp+0x10]
    0x2722c7c: mov    rsi,rbp
    0x2722c7f: mov    rbp,rdi
    0x2722c82: call   1e413a0 <GameCore::Reporting::Notification::Instance::GetID() const@plt>
    0x2722c87: mov    rdi,r15
    0x2722c8a: mov    rsi,rbp
    0x2722c8d: call   r12
    0x2722c90: mov    r15d,0x1
    0x2722c96: lea    r12,[rsp+0x8]
    0x2722c9b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2722ca0: mov    QWORD PTR [rsp+0x8],0x0
    0x2722ca9: test   rdi,rdi
    0x2722cac: je     2722cb4
    0x2722cae: mov    rax,QWORD PTR [rdi]
    0x2722cb1: call   QWORD PTR [rax+0x8]
    0x2722cb4: test   r15d,r15d
    0x2722cb7: jne    2722cec
    0x2722cb9: nop    DWORD PTR [rax+0x0]
    0x2722cc0: mov    rdi,rbx
    0x2722cc3: call   1e5eed0 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>::operator++()@plt>
    0x2722cc8: mov    rdi,rbx
    0x2722ccb: mov    rsi,r13
    0x2722cce: call   1f3a6b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&)@plt>
    0x2722cd3: test   al,al
    0x2722cd5: jne    2722be0
    0x2722cdb: xor    eax,eax
    0x2722cdd: add    rsp,0x58
    0x2722ce1: pop    rbx
    0x2722ce2: pop    r12
    0x2722ce4: pop    r13
    0x2722ce6: pop    r14
    0x2722ce8: pop    r15
    0x2722cea: pop    rbp
    0x2722ceb: ret
    0x2722cec: mov    al,0x1
    0x2722cee: jmp    2722cdd
    0x2722cf0: jmp    2722cf6
    0x2722cf2: jmp    2722d07
    0x2722cf4: jmp    2722d07
    0x2722cf6: mov    rbx,rax
    0x2722cf9: lea    rdi,[rsp+0x28]
    0x2722cfe: call   1fb3a30 <GameCore::Diplomacy::Deal::Instance::~Instance()@plt>
    0x2722d03: jmp    2722d0a
    0x2722d05: jmp    2722d2b
    0x2722d07: mov    rbx,rax
    0x2722d0a: mov    rdi,QWORD PTR [rsp+0x10]
    0x2722d0f: mov    QWORD PTR [rsp+0x10],0x0
    0x2722d18: test   rdi,rdi
    0x2722d1b: je     2722d23
    0x2722d1d: mov    rax,QWORD PTR [rdi]
    0x2722d20: call   QWORD PTR [rax+0x8]
    0x2722d23: mov    rdi,rbx
    0x2722d26: call   1f76d40 <_Unwind_Resume@plt>
    0x2722d2b: mov    rbx,rax
    0x2722d2e: mov    rdi,QWORD PTR [rsp+0x8]
    0x2722d33: mov    QWORD PTR [rsp+0x8],0x0
    0x2722d3c: test   rdi,rdi
    0x2722d3f: je     2722d23
    0x2722d41: jmp    2722d1d
    */
    xp2::unimplemented(0x2722990);
}

} // namespace xp2::GameCore::Cache::Diplomacy::Deal
