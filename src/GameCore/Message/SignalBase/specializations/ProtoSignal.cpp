// XP2 GameCore::Message::SignalBase::ProtoSignal
// Original specialization sites, retained for comparison with the shared template.

// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Map::Instance*)>)
// src/c6/initialization/game_instance.cpp
// // Linux XP2 RVA 0x2667740
// MessageHandle MapInitializedSignal::Subscribe(Callback callback) {
//     ++count;
//     auto& link = links.emplace_back(std::make_shared<Callback>(std::move(callback)));
//     return {reinterpret_cast<std::uintptr_t>(&link), this};
// }

// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)
// src/c6/initialization/game_instance.cpp
// // Linux XP2 RVA 0x268e9d0
// bool MapInitializedSignal::Unsubscribe(MessageHandle& handle) {
//     const auto id = handle.clear();
//     if (!id) return false;
//     auto it = std::ranges::find_if(links, [id](const auto& link) {
//         return reinterpret_cast<std::uintptr_t>(&link) == id;
//     });
//     if (it == links.end() || !it->callback) return false;
//     --count;
//     it->callback.reset();
//     if (!dispatches) links.erase(it);
//     return true;
// }

// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Map::Instance*)
// src/c6/initialization/game_instance.cpp
// // Linux XP2 RVA 0x2a492b0
// void MapInitializedSignal::Dispatch(map::Instance* map) {
//     // Read the next link after each call. A subscription appended during a
//     // callback can still receive this dispatch. Removed callbacks stay skipped.
//     ++dispatches;
//     struct DispatchScope {
//         MapInitializedSignal& owner;
//         ~DispatchScope() {
//             if (!--owner.dispatches)
//                 owner.links.remove_if([](const auto& link) { return !link.callback; });
//         }
//     } scope{*this};
//     for (const auto& link : links)
//         if (auto invoke = link.callback; invoke && *invoke) (*invoke)(map);
// }
