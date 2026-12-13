#pragma once

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorDefault<void>
namespace GameCore::Message::SignalBase {
struct CollectorDefault<void> {
public:
    /* template argument Result = void */
    using CollectorResult = void;
    // XP2 declaration 0x2027060
    void Result();
    // XP2 declaration 0x2027090
    bool operator()();
};
}
#endif // XP2 scaffold
