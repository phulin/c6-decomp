#include "xp2/GameEffects/CombatProposals.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x23ca3a0
CombatProposals::~CombatProposals() {
    /* XP2 assembly
    0x23ca3a0: push   r15
    0x23ca3a2: push   r14
    0x23ca3a4: push   r13
    0x23ca3a6: push   r12
    0x23ca3a8: push   rbx
    0x23ca3a9: mov    rbx,rdi
    0x23ca3ac: lea    r14,[rbx+0x58]
    0x23ca3b0: mov    rdi,r14
    0x23ca3b3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23ca3b8: lea    r15,[rbx+0x68]
    0x23ca3bc: mov    rdi,r15
    0x23ca3bf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23ca3c4: lea    r12,[rbx+0x28]
    0x23ca3c8: mov    rdi,r12
    0x23ca3cb: call   1f24f40 <std::__1::__tree<std::__1::__value_type<GameCore::PlayerTypes, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > >, std::__1::__map_value_compare<GameCore::PlayerTypes, std::__1::__value_type<GameCore::PlayerTypes, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > >, std::__1::less<GameCore::PlayerTypes>, true>, std::__1::allocator<std::__1::__value_type<GameCore::PlayerTypes, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > > > >::clear()@plt>
    0x23ca3d0: lea    r13,[rbx+0x40]
    0x23ca3d4: mov    rdi,r13
    0x23ca3d7: call   1e31c90 <std::__1::__tree<std::__1::__value_type<GameCore::Player::ComponentID, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > >, std::__1::__map_value_compare<GameCore::Player::ComponentID, std::__1::__value_type<GameCore::Player::ComponentID, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > >, std::__1::less<GameCore::Player::ComponentID>, true>, std::__1::allocator<std::__1::__value_type<GameCore::Player::ComponentID, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > > > >::clear()@plt>
    0x23ca3dc: lea    rdi,[rbx+0x90]
    0x23ca3e3: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23ca3e8: lea    rdi,[rbx+0x78]
    0x23ca3ec: call   1ecc800 <std::__1::__vector_base<unsigned int, std::__1::allocator<unsigned int> >::~__vector_base()@plt>
    0x23ca3f1: mov    rdi,r15
    0x23ca3f4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23ca3f9: mov    rdi,r14
    0x23ca3fc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23ca401: mov    rdi,r13
    0x23ca404: call   1f914b0 <std::__1::map<GameCore::Player::ComponentID, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::less<GameCore::Player::ComponentID>, std::__1::allocator<std::__1::pair<GameCore::Player::ComponentID const, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > > > >::~map()@plt>
    0x23ca409: mov    rdi,r12
    0x23ca40c: call   1f20e70 <std::__1::map<GameCore::PlayerTypes, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::less<GameCore::PlayerTypes>, std::__1::allocator<std::__1::pair<GameCore::PlayerTypes const, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > > > >::~map()@plt>
    0x23ca411: add    rbx,0x10
    0x23ca415: mov    rdi,rbx
    0x23ca418: pop    rbx
    0x23ca419: pop    r12
    0x23ca41b: pop    r13
    0x23ca41d: pop    r14
    0x23ca41f: pop    r15
    0x23ca421: jmp    1e962d0 <GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x23ca426: mov    r15,rax
    0x23ca429: lea    rdi,[rbx+0x90]
    0x23ca430: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23ca435: lea    rdi,[rbx+0x78]
    0x23ca439: call   1ecc800 <std::__1::__vector_base<unsigned int, std::__1::allocator<unsigned int> >::~__vector_base()@plt>
    0x23ca43e: lea    rdi,[rbx+0x68]
    0x23ca442: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23ca447: mov    rdi,r14
    0x23ca44a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23ca44f: lea    rdi,[rbx+0x40]
    0x23ca453: call   1f914b0 <std::__1::map<GameCore::Player::ComponentID, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::less<GameCore::Player::ComponentID>, std::__1::allocator<std::__1::pair<GameCore::Player::ComponentID const, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > > > >::~map()@plt>
    0x23ca458: lea    rdi,[rbx+0x28]
    0x23ca45c: call   1f20e70 <std::__1::map<GameCore::PlayerTypes, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::less<GameCore::PlayerTypes>, std::__1::allocator<std::__1::pair<GameCore::PlayerTypes const, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > > > >::~map()@plt>
    0x23ca461: add    rbx,0x10
    0x23ca465: mov    rdi,rbx
    0x23ca468: call   1e962d0 <GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x23ca46d: mov    rdi,r15
    0x23ca470: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x23ca3a0);
}

} // namespace xp2::GameEffects
