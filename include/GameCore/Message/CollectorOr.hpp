#pragma once

namespace GameCore::Message {

template<class R> class CollectorOr;

template<> class CollectorOr<bool> {
public:
    using CollectorResult = bool;

    // Linux XP2 RVA 0x2026e30
    CollectorOr() : m_result(false) {}
    // Linux XP2 RVA 0x2026e40
    CollectorResult Result() { return m_result; }
    // Linux XP2 RVA 0x2026e70
    bool operator()(bool r) {
        m_result |= r;
        return true;
    }

private:
    CollectorResult m_result;
};

} // namespace GameCore::Message
