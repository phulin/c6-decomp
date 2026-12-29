#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Messages {

class BaseMessage {
protected:
    const uint m_msgHash;
    const char * m_msgName;
public:
    BaseMessage();
    // XP2 declaration 0x2d21360
    BaseMessage(uint msgHash, const char * msgName);
    // XP2 declaration 0x203bd50
    // XP2 declaration 0x2d21450
    virtual ~BaseMessage() {}
    // XP2 declaration 0x2d25040
    uint GetHash();
    // XP2 declaration 0x2d20ec0
    void PutInBuffer(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d20ef0
    void SetFromBuffer(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d20f20
    void DebugPrint(char * szAddendum, size_t lenAddendum) const;
    virtual GameCore::Messages::BaseMessage * CreateMessage() = 0;
    virtual bool GetUnreadiesTurn() const = 0;
    virtual void Execute() const = 0;
protected:
    virtual void PutInBufferBody(::Serialization::OStream &) const = 0;
    virtual void SetFromBufferBody(::Serialization::IStream &) = 0;
    virtual void DebugPrintBody(char *, size_t) const = 0;
};

inline uint BaseMessage::GetHash() {
    return m_msgHash;
}
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d21360
inline BaseMessage::BaseMessage(uint hash, const char* name)
    : m_msgHash(hash), m_msgName(name) {}

} // namespace GameCore::Messages
