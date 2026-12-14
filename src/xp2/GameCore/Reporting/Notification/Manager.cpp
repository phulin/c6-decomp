#include "xp2/GameCore/Reporting/Notification/Manager.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2ed70
Manager::Manager() {
    /* XP2 assembly
    0x2d2ed70: push   r14
    0x2d2ed72: push   rbx
    0x2d2ed73: push   rax
    0x2d2ed74: mov    rbx,rdi
    0x2d2ed77: call   1f9d0c0 <GameCore::Game::Component::IInstance::IInstance()@plt>
    0x2d2ed7c: mov    rax,QWORD PTR [rip+0xde0985]        # 3b0f708 <vtable for GameCore::Reporting::Notification::Manager+0x19418>
    0x2d2ed83: add    rax,0x10
    0x2d2ed87: mov    QWORD PTR [rbx],rax
    0x2d2ed8a: lea    rdi,[rbx+0x18]
    0x2d2ed8e: call   1e66060 <eastl::fixed_vector<std::__1::unique_ptr<GameCore::Reporting::Notification::PlayerNotifications, std::__1::default_delete<GameCore::Reporting::Notification::PlayerNotifications> >, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x2d2ed93: add    rsp,0x8
    0x2d2ed97: pop    rbx
    0x2d2ed98: pop    r14
    0x2d2ed9a: ret
    0x2d2ed9b: mov    r14,rax
    0x2d2ed9e: mov    rdi,rbx
    0x2d2eda1: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x2d2eda6: mov    rdi,r14
    0x2d2eda9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d2ed70);
}

// XP2 pending 0x2d2edb0
// XP2 pending 0x2d2ede0
Manager::~Manager() {
    /* XP2 assembly
    0x2d2edb0: push   rbx
    0x2d2edb1: mov    rbx,rdi
    0x2d2edb4: mov    rax,QWORD PTR [rip+0xde094d]        # 3b0f708 <vtable for GameCore::Reporting::Notification::Manager+0x19418>
    0x2d2edbb: add    rax,0x10
    0x2d2edbf: mov    QWORD PTR [rbx],rax
    0x2d2edc2: lea    rdi,[rbx+0x18]
    0x2d2edc6: call   1fae920 <eastl::vector<std::__1::unique_ptr<GameCore::Reporting::Notification::PlayerNotifications, std::__1::default_delete<GameCore::Reporting::Notification::PlayerNotifications> >, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2d2edcb: mov    rdi,rbx
    0x2d2edce: pop    rbx
    0x2d2edcf: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2d2ede0: push   rbx
    0x2d2ede1: mov    rbx,rdi
    0x2d2ede4: call   1ee62f0 <GameCore::Reporting::Notification::Manager::~Manager()@plt>
    0x2d2ede9: mov    rdi,rbx
    0x2d2edec: pop    rbx
    0x2d2eded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2edb0);
}

// XP2 pending 0x2d2ef30
void Manager::Reset() {
    /* XP2 assembly
    0x2d2ef30: ret
    */
    xp2::unimplemented(0x2d2ef30);
}

// XP2 pending 0x2d2ef60
void Manager::RegisterNotifications() {
    /* XP2 assembly
    0x2d2ef60: jmp    1f22720 <GameCore::Reporting::Notification::Instance::RegisterDefault()@plt>
    */
    xp2::unimplemented(0x2d2ef60);
}

// XP2 pending 0x2d2f650
bool Manager::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2d2f650: push   r14
    0x2d2f652: push   rbx
    0x2d2f653: push   rax
    0x2d2f654: mov    rbx,rdi
    0x2d2f657: cmp    esi,0x1
    0x2d2f65a: jne    2d2f677
    0x2d2f65c: mov    rax,QWORD PTR [rbx]
    0x2d2f65f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2d2f663: mov    r14,QWORD PTR [rax+0xe0]
    0x2d2f66a: call   1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    0x2d2f66f: mov    rdi,rbx
    0x2d2f672: mov    esi,eax
    0x2d2f674: call   r14
    0x2d2f677: mov    al,0x1
    0x2d2f679: add    rsp,0x8
    0x2d2f67d: pop    rbx
    0x2d2f67e: pop    r14
    0x2d2f680: ret
    */
    xp2::unimplemented(0x2d2f650);
}

// XP2 pending 0x2d2f690
void Manager::RestoreVisualState(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d2f690: push   r14
    0x2d2f692: push   rbx
    0x2d2f693: push   rax
    0x2d2f694: mov    ebx,esi
    0x2d2f696: mov    r14,rdi
    0x2d2f699: cmp    ebx,0xffffffff
    0x2d2f69c: je     2d2f6eb
    0x2d2f69e: mov    rdi,r14
    0x2d2f6a1: mov    esi,ebx
    0x2d2f6a3: call   1e6ecd0 <GameCore::Reporting::Notification::Manager::EditPlayerNotifications(GameCore::PlayerTypes)@plt>
    0x2d2f6a8: mov    rdi,rax
    0x2d2f6ab: call   1efdaa0 <GameCore::Reporting::Notification::PlayerNotifications::RestoreVisualState()@plt>
    0x2d2f6b0: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2d2f6b5: mov    rdi,rax
    0x2d2f6b8: call   1e0f3d0 <GameCore::Configuration::Game::Instance::IsPlayByCloud() const@plt>
    0x2d2f6bd: test   al,al
    0x2d2f6bf: je     2d2f6eb
    0x2d2f6c1: mov    rdi,QWORD PTR [r14+0x8]
    0x2d2f6c5: test   rdi,rdi
    0x2d2f6c8: je     2d2f6eb
    0x2d2f6ca: call   1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    0x2d2f6cf: cmp    eax,ebx
    0x2d2f6d1: jne    2d2f6eb
    0x2d2f6d3: mov    rax,QWORD PTR [r14]
    0x2d2f6d6: mov    rax,QWORD PTR [rax+0x118]
    0x2d2f6dd: mov    rdi,r14
    0x2d2f6e0: mov    esi,ebx
    0x2d2f6e2: add    rsp,0x8
    0x2d2f6e6: pop    rbx
    0x2d2f6e7: pop    r14
    0x2d2f6e9: jmp    rax
    0x2d2f6eb: add    rsp,0x8
    0x2d2f6ef: pop    rbx
    0x2d2f6f0: pop    r14
    0x2d2f6f2: ret
    */
    xp2::unimplemented(0x2d2f690);
}

// XP2 pending 0x2d2f820
bool Manager::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2d2f820: push   rbp
    0x2d2f821: push   r14
    0x2d2f823: push   rbx
    0x2d2f824: sub    rsp,0x10
    0x2d2f828: mov    rbx,rsi
    0x2d2f82b: mov    r14,rdi
    0x2d2f82e: lea    rsi,[rsp+0xc]
    0x2d2f833: mov    rdi,rbx
    0x2d2f836: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d2f83b: lea    rsi,[rsp+0x8]
    0x2d2f840: mov    rdi,rbx
    0x2d2f843: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d2f848: cmp    DWORD PTR [rsp+0x8],0x0
    0x2d2f84d: jle    2d2f883
    0x2d2f84f: xor    ebp,ebp
    0x2d2f851: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d2f860: mov    rdi,r14
    0x2d2f863: mov    esi,ebp
    0x2d2f865: call   1e6ecd0 <GameCore::Reporting::Notification::Manager::EditPlayerNotifications(GameCore::PlayerTypes)@plt>
    0x2d2f86a: mov    rdi,rbx
    0x2d2f86d: mov    rsi,rax
    0x2d2f870: call   1f531d0 <Serialization::operator>>(Serialization::IStream&, GameCore::Reporting::Notification::PlayerNotifications&)@plt>
    0x2d2f875: add    ebp,0x1
    0x2d2f878: cmp    ebp,0x3f
    0x2d2f87b: ja     2d2f883
    0x2d2f87d: cmp    ebp,DWORD PTR [rsp+0x8]
    0x2d2f881: jl     2d2f860
    0x2d2f883: mov    al,0x1
    0x2d2f885: add    rsp,0x10
    0x2d2f889: pop    rbx
    0x2d2f88a: pop    r14
    0x2d2f88c: pop    rbp
    0x2d2f88d: ret
    */
    xp2::unimplemented(0x2d2f820);
}

// XP2 pending 0x2d2f890
bool Manager::Write(Serialization::OStream & writeTo) {
    /* XP2 assembly
    0x2d2f890: push   rbp
    0x2d2f891: push   r14
    0x2d2f893: push   rbx
    0x2d2f894: sub    rsp,0x10
    0x2d2f898: mov    rbx,rsi
    0x2d2f89b: mov    r14,rdi
    0x2d2f89e: lea    rsi,[rip+0x25769b]        # 2f86f40 <GameCore::Reporting::Notification::CurrentVersion>
    0x2d2f8a5: mov    rdi,rbx
    0x2d2f8a8: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d2f8ad: mov    DWORD PTR [rsp+0xc],0x40
    0x2d2f8b5: lea    rsi,[rsp+0xc]
    0x2d2f8ba: mov    rdi,rbx
    0x2d2f8bd: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d2f8c2: xor    ebp,ebp
    0x2d2f8c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d2f8d0: mov    rdi,r14
    0x2d2f8d3: mov    esi,ebp
    0x2d2f8d5: call   1e6ecd0 <GameCore::Reporting::Notification::Manager::EditPlayerNotifications(GameCore::PlayerTypes)@plt>
    0x2d2f8da: mov    rdi,rbx
    0x2d2f8dd: mov    rsi,rax
    0x2d2f8e0: call   1e571f0 <Serialization::operator<<(Serialization::OStream&, GameCore::Reporting::Notification::PlayerNotifications const&)@plt>
    0x2d2f8e5: add    ebp,0x1
    0x2d2f8e8: cmp    ebp,0x40
    0x2d2f8eb: jne    2d2f8d0
    0x2d2f8ed: mov    al,0x1
    0x2d2f8ef: add    rsp,0x10
    0x2d2f8f3: pop    rbx
    0x2d2f8f4: pop    r14
    0x2d2f8f6: pop    rbp
    0x2d2f8f7: ret
    */
    xp2::unimplemented(0x2d2f890);
}

// XP2 pending 0x2d2f900
void Manager::RegisterParameters() {
    /* XP2 assembly
    0x2d2f900: push   rax
    0x2d2f901: lea    rdi,[rip+0x20008a]        # 2f2f992 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x72>
    0x2d2f908: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d2f90d: mov    edi,0xc4d568d1
    0x2d2f912: mov    esi,eax
    0x2d2f914: call   1f29c10 <GameCore::Utilities::RegisterAlias(unsigned int, unsigned int)@plt>
    0x2d2f919: lea    rdi,[rip+0x1df249]        # 2f0eb69 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x279>
    0x2d2f920: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d2f925: mov    edi,0xd0aca1c8
    0x2d2f92a: mov    esi,eax
    0x2d2f92c: pop    rax
    0x2d2f92d: jmp    1f29c10 <GameCore::Utilities::RegisterAlias(unsigned int, unsigned int)@plt>
    */
    xp2::unimplemented(0x2d2f900);
}

} // namespace xp2::GameCore::Reporting::Notification
