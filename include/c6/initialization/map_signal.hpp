#pragma once

#include "xp2/types.hpp"

#include <algorithm>
#include <utility>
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

public:
    // XP2 declaration 0x200d9c0
    size_t get() const;
};

template<class... Args>
struct ProtoSignal final : SignalReceiver {
    using Callback = std::function<void(Args...)>;

    // Linux XP2 RVA 0x2667740
    MessageHandle Subscribe(Callback callback) {
        ++count;
        auto& link = links.emplace_back(std::make_shared<Callback>(std::move(callback)));
        return {reinterpret_cast<std::uintptr_t>(&link), this};
    }

    // Linux XP2 RVA 0x268e9d0
    bool Unsubscribe(MessageHandle& handle) override {
        const auto id = handle.clear();
        if (!id) return false;
        auto it = std::ranges::find_if(links, [id](const auto& link) {
            return reinterpret_cast<std::uintptr_t>(&link) == id;
        });
        if (it == links.end() || !it->callback) return false;
        --count;
        it->callback.reset();
        if (!dispatches) links.erase(it);
        return true;
    }

    // Linux XP2 RVA 0x2a492b0
    void Dispatch(Args... args) {
        // Read the next link after each call. A subscription appended during a
        // callback can still receive this dispatch. Removed callbacks stay skipped.
        ++dispatches;
        struct DispatchScope {
            ProtoSignal& owner;
            ~DispatchScope() {
                if (!--owner.dispatches)
                    owner.links.remove_if([](const auto& link) { return !link.callback; });
            }
        } scope{*this};
        for (const auto& link : links)
            if (auto invoke = link.callback; invoke && *invoke) (*invoke)(args...);
    }

    std::uint32_t count = 0;
private:
    // Stable addresses serve as handle IDs. A pending dispatch pins the current link.
    struct Link { std::shared_ptr<Callback> callback; };
    std::list<Link> links;
    std::uint32_t dispatches = 0;

};

using MapInitializedSignal = ProtoSignal<map::Instance*>;

} // namespace c6::initialization
