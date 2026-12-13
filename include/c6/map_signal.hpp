#pragma once

#include <cstdint>
#include <functional>
#include <list>
#include <memory>

namespace c6::map { struct Instance; }

namespace c6::initialization {

struct MessageHandle;
struct SignalReceiver {
    virtual bool Unsubscribe(MessageHandle&) = 0;
};

// The signal must outlive its outstanding handles.
struct MessageHandle {
    std::uint64_t id;
    SignalReceiver* signal;

    MessageHandle();
    MessageHandle(std::uint64_t, SignalReceiver*);
    ~MessageHandle();
    MessageHandle(MessageHandle&&) noexcept;
    MessageHandle& operator=(MessageHandle&&) noexcept;
    bool Unsubscribe();
    std::uint64_t clear();

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Message::Handle
public:
    // XP2 declaration 0x200d9c0
    size_t get() const;
#endif // XP2 scaffold
};

struct MapInitializedSignal final : SignalReceiver {
    using Callback = std::function<void(map::Instance*)>;
    [[nodiscard]] MessageHandle Subscribe(Callback);
    bool Unsubscribe(MessageHandle&) override;
    void Dispatch(map::Instance*);

    std::uint32_t count = 0;
private:
    // Stable addresses serve as handle IDs. A pending dispatch pins the current link.
    struct Link { std::shared_ptr<Callback> callback; };
    std::list<Link> links;
    std::uint32_t dispatches = 0;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
private:
    // XP2 declaration 0x268ea20
    void EnsureRing();
public:
    // XP2 declaration 0x268e970
    ProtoSignal(const c6::initialization::MapInitializedSignal::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c0e0
    ~ProtoSignal();
    // No separate body
    uint GetSubscriptionCount();
#endif // XP2 scaffold
};

} // namespace c6::initialization
