#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/String/Common/String_Encoding.h"
#include "CivTech/Libs/String/Common/String_Encoding.h"

namespace String::Translator::Details {

template<bool bIsSameEncoding>
struct TranslatorHelper {
    // XP2 declaration 0x2795370
    // XP2 declaration 0x2795440
    // XP2 declaration 0x28eac60
    // XP2 declaration 0x28eacd0
    // XP2 declaration 0x28ead30
    // XP2 declaration 0x29ff4f0
    template<::String::Encoding OtherEncoding, ::String::Encoding SourceEncoding>
    static ::Platform::ConvertStringResult Translate(typename ::String::EncodingTraits<OtherEncoding>::CharacterType * szTo, size_t uiBufferCharCount, const typename ::String::EncodingTraits<SourceEncoding>::CharacterType * szFrom, size_t uiFromLength, size_t * puiConvertedStrLen);
    // XP2 declaration 0x2d73900
    template<::String::Encoding OtherEncoding, ::String::Encoding SourceEncoding>
    static size_t GetRequiredCharCount(const typename ::String::EncodingTraits<SourceEncoding>::CharacterType * szFrom, size_t uiFromLength);
};

} // namespace String::Translator::Details
