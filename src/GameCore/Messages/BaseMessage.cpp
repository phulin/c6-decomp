#include "GameCore/Messages/BaseMessage.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"

namespace Platform {
int snprintf(char * buffer, size_t size, const char * format, ...);
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d20ec0
void BaseMessage::PutInBuffer(::Serialization::OStream & kStream) const {
    kStream << m_msgHash;
    PutInBufferBody(kStream);
}

// Linux XP2 RVA 0x2d20ef0
void BaseMessage::SetFromBuffer(::Serialization::IStream & kStream) {
    uint hash;
    kStream >> hash;
    SetFromBufferBody(kStream);
}

// Linux XP2 RVA 0x2d20f20
void BaseMessage::DebugPrint(char * szAddendum, size_t lenAddendum) const {
    const int count = Platform::snprintf(szAddendum, lenAddendum, "%s: ", m_msgName);
    if (count > 0 && count < static_cast<int>(lenAddendum)) {
        DebugPrintBody(szAddendum + count, lenAddendum - count);
    }
}

// Linux XP2 RVA 0x2d25040
uint BaseMessage::GetHash() {
    return m_msgHash;
}

} // namespace GameCore::Messages
