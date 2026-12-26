#include "String/BasicT.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Details/BasicStringHeader.hpp"
#include "String/Translator.inl"

namespace String {

template<class A, Encoding E>
template<Encoding Other>
Platform::ConvertStringResult BasicT<A, E>::TranslateFrom(const typename EncodingTraits<Other>::CharacterType* text, size_t length) {
    const std::size_t size = GetRequiredCharCount<E, Other>(text, length);
    Reserve(size - 1);
    std::size_t converted;
    const Platform::ConvertStringResult result =
        Translate<E, Other>(const_cast<CharType*>(static_cast<const CharType*>(this->m_sz)), size, text, length, &converted);
    reinterpret_cast<uint32*>(const_cast<CharType*>(*this->m_sz.ReferencePtr()))[-1] = static_cast<uint32>(converted);
    return result;
}

template<class A, Encoding E>
template<Encoding Other>
Platform::ConvertStringResult BasicT<A, E>::TranslateFrom(const typename EncodingTraits<Other>::CharacterType* text) {
    return TranslateFrom<Other>(text, CharacterCount(text));
}

using Utf8String = BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>;
// Linux Civ6 VA 0x2f6a2a0
template Platform::ConvertStringResult Utf8String::TranslateFrom<WIDE_CHAR>(const wchar_t*);
// Linux Civ6 VA 0x2f6a310
template Platform::ConvertStringResult Utf8String::TranslateFrom<WIDE_CHAR>(const wchar_t*, size_t);

} // namespace String
