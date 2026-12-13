#pragma once

#if 0 // XP2 scaffold
// GameCore::Message::CollectorOr<bool>
namespace GameCore::Message {
struct CollectorOr<bool> {
public:
    /* template argument TResult = bool */
    using CollectorResult = bool;
    // XP2 declaration 0x2026e30
    CollectorOr();
    // XP2 declaration 0x2026e70
    bool operator()(bool r);
    // XP2 declaration 0x2026e40
    CollectorResult Result();
private:
    CollectorResult m_result;  // offset 0x0
};
}
#endif // XP2 scaffold
