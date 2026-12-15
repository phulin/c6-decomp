#pragma once

#include <cstddef>
#include <cstdint>

namespace GameCore::Messages {

struct BaseMessage {
    BaseMessage(std::uint32_t msgHash, const char* msgName);
    virtual ~BaseMessage();
    [[nodiscard]] std::uint32_t GetHash();
    // XP2 declaration 0x2d20f20
    void DebugPrint(char* szAddendum, std::size_t lenAddendum) const;

    [[nodiscard]] virtual BaseMessage* CreateMessage() = 0;
    [[nodiscard]] virtual bool GetUnreadiesTurn() const = 0;

    const std::uint32_t hash;
    const char* name;
};

} // namespace GameCore::Messages
