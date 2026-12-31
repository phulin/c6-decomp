#include "CivTech/Libs/String/Common/String_Tokenizer.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

namespace String {

// Linux Civ6 VA 0x3c850aa
void Tokenizer::SetString(const char* text, size_t length) {
    const size_t size = length + 1;
    if (m_bOwnsStringBuffer) {
        if (size > m_uiBufferSize) {
            Platform::FreeAligned(m_acBuffer);
            m_acBuffer = static_cast<char*>(Platform::MallocAligned(
                size, 16,
                C6_SOURCE_FILE("CivTech\\Libs\\Platform\\Common\\Platform_Allocators.h",
                               "CivTech/Libs/Platform/Common/Platform_Allocators.h"),
                159, 5, 0));
            m_uiBufferSize = static_cast<uint32>(size);
        }
    } else {
        m_acBuffer = static_cast<char*>(Platform::MallocAligned(
            size, 16,
            C6_SOURCE_FILE("CivTech\\Libs\\Platform\\Common\\Platform_Allocators.h",
                           "CivTech/Libs/Platform/Common/Platform_Allocators.h"),
            159, 5, 0));
        m_uiBufferSize = static_cast<uint32>(size);
    }
    Platform::memcpy(m_acBuffer, text, length);
    m_acBuffer[length] = 0;
    m_uiBufferLength = static_cast<uint32>(length);
    m_bOwnsStringBuffer = true;
}

} // namespace String
