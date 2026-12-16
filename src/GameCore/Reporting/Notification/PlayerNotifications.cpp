#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "Serialization/Stream.hpp"
#include "Serialization/MessageStream.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2fa80
void PlayerNotifications::Construct() {
    /* XP2 assembly
    0x2d2fa80: add    rdi,0x8
    0x2d2fa84: jmp    1e2d200 <eastl::fixed_list<GameCore::Reporting::Notification::Instance*, 32ul, true, eastl::allocator>::fixed_list()@plt>
    */
    ::xp2::unimplemented(0x2d2fa80);
}

// XP2 pending 0x2d2fe90
void PlayerNotifications::Destruct() {
    /* XP2 assembly
    0x2d2fe90: add    rdi,0x8
    0x2d2fe94: jmp    1f07720 <eastl::ListBase<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::~ListBase()@plt>
    */
    ::xp2::unimplemented(0x2d2fe90);
}

// XP2 pending 0x2d312b0
void PlayerNotifications::RestoreVisualState() {
    /* XP2 assembly
    0x2d312b0: push   r15
    0x2d312b2: push   r14
    0x2d312b4: push   r12
    0x2d312b6: push   rbx
    0x2d312b7: sub    rsp,0x28
    0x2d312bb: mov    r14,rdi
    0x2d312be: lea    rdi,[rsp+0x20]
    0x2d312c3: mov    esi,0xb93df1b5
    0x2d312c8: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d312cd: mov    rdi,QWORD PTR [rsp+0x20]
    0x2d312d2: call   1ef19d0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type)@plt>
    0x2d312d7: add    r14,0x8
    0x2d312db: lea    r15,[rsp+0x18]
    0x2d312e0: mov    rdi,r15
    0x2d312e3: mov    rsi,r14
    0x2d312e6: call   1e2e4f0 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::begin()@plt>
    0x2d312eb: lea    rbx,[rsp+0x10]
    0x2d312f0: mov    rdi,rbx
    0x2d312f3: mov    rsi,r14
    0x2d312f6: call   1edb300 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::end()@plt>
    0x2d312fb: mov    rdi,r15
    0x2d312fe: mov    rsi,rbx
    0x2d31301: call   1f4c1b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&> const&)@plt>
    0x2d31306: test   al,al
    0x2d31308: je     2d31383
    0x2d3130a: lea    rbx,[rsp+0x18]
    0x2d3130f: lea    r15,[rsp+0x10]
    0x2d31314: lea    r12,[rsp+0x8]
    0x2d31319: nop    DWORD PTR [rax+0x0]
    0x2d31320: mov    rdi,rbx
    0x2d31323: call   1ea37f0 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&>::operator*() const@plt>
    0x2d31328: mov    rdi,QWORD PTR [rax]
    0x2d3132b: call   1fb8d00 <GameCore::Reporting::Notification::Instance::IsDismissed() const@plt>
    0x2d31330: test   al,al
    0x2d31332: jne    2d31361
    0x2d31334: mov    esi,0xf26f3acf
    0x2d31339: mov    rdi,r12
    0x2d3133c: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d31341: mov    rdi,rbx
    0x2d31344: call   1ea37f0 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&>::operator*() const@plt>
    0x2d31349: mov    rsi,QWORD PTR [rax]
    0x2d3134c: mov    rdi,r15
    0x2d3134f: call   1e413a0 <GameCore::Reporting::Notification::Instance::GetID() const@plt>
    0x2d31354: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d31359: mov    rsi,r15
    0x2d3135c: call   1eaf290 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&)@plt>
    0x2d31361: mov    rdi,rbx
    0x2d31364: call   1eca170 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&>::operator++()@plt>
    0x2d31369: mov    rdi,r15
    0x2d3136c: mov    rsi,r14
    0x2d3136f: call   1edb300 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::end()@plt>
    0x2d31374: mov    rdi,rbx
    0x2d31377: mov    rsi,r15
    0x2d3137a: call   1f4c1b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&> const&)@plt>
    0x2d3137f: test   al,al
    0x2d31381: jne    2d31320
    0x2d31383: add    rsp,0x28
    0x2d31387: pop    rbx
    0x2d31388: pop    r12
    0x2d3138a: pop    r14
    0x2d3138c: pop    r15
    0x2d3138e: ret
    */
    ::xp2::unimplemented(0x2d312b0);
}

} // namespace GameCore::Reporting::Notification

namespace Serialization {

// Linux XP2 RVA 0x2d305c0
OStream& operator<<(OStream& out, const GameCore::Reporting::Notification::PlayerNotifications& player) {
    using Simulation::MessageStream::Write;
    Write(out.bytes, 1);
    Write(out.bytes, GameCore::PlayerTypes(player.owner));
    Write(out.bytes, player.next_id);
    Write(out.bytes, static_cast<int>(player.records.size()));
    for (const auto& notice : player.records) {
        Write(out.bytes, static_cast<unsigned>(notice.GetType()));
        notice.Write(out);
    }
    return out;
}

// Linux XP2 RVA 0x2d306c0
IStream& operator>>(IStream& in, GameCore::Reporting::Notification::PlayerNotifications& player) {
    using Simulation::MessageStream::Read;
    player.Uninitialize();
    int version;
    Read(in.bytes, version);
    if (version != 1) throw std::runtime_error("unsupported player notifications version");
    Read(in.bytes, player.owner);
    Read(in.bytes, player.next_id);
    unsigned count;
    Read(in.bytes, count);
    while (count--) {
        unsigned type;
        Read(in.bytes, type);
        // The enclosing manager supplies the per-game equivalent of Manager::Edit().
        if (!in.notifications) throw std::logic_error("missing notification factory");
        Simulation::AutoDecision definition{Simulation::DecisionType(type), 0, false};
        if (GameCore::Context::Globals::GetContext()) {
            if (const auto* repo = GameCore::Context::Globals::GetDefinitions()) {
                if (const auto* row = repo->GetNotificationDefinitions().Find(type))
                    definition.group = row->GetGroupTypeHash();
            }
        }
        auto notice = in.notifications->Create(definition, {}, {}, {.automatic = false});
        if (!notice) throw std::logic_error("notification creation failed");
        notice->Read(in);
        player.records.push_back(std::move(*notice));
    }
    return in;
}

} // namespace Serialization
