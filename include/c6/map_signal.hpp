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
};

} // namespace c6::initialization
