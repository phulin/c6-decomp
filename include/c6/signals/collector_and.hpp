#pragma once

#if 0 // XP2 scaffold
// GameCore::Message::CollectorAnd<bool>
namespace GameCore::Message {
struct CollectorAnd<bool> {
public:
    /* template argument TResult = bool */
    using CollectorResult = bool;
    // No separate body
    CollectorAnd();
    // No separate body
    bool operator()(bool);
    // No separate body
    CollectorResult Result();
private:
    CollectorResult m_result;  // offset 0x0
};
}
#endif // XP2 scaffold
