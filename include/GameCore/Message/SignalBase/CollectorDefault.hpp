#pragma once

namespace GameCore::Message::SignalBase {

template<class R> class CollectorDefault;

template<> class CollectorDefault<void> {
public:
    using CollectorResult = void;

    // Linux XP2 RVA 0x2027060
    void Result() {}
    // Linux XP2 RVA 0x2027090
    bool operator()() { return true; }
};

} // namespace GameCore::Message::SignalBase
