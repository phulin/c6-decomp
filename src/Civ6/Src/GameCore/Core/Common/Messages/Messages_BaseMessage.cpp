#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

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

} // namespace GameCore::Messages
