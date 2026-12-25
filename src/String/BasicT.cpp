#include "String/BasicT.inl"
#include "String/Buffer.inl"

namespace String {

// Linux Civ6 VA 0x53d2900 (ASCII), 0x53d2910 (UTF8)
template<Encoding E>
const typename Base<E>::CharType* const Base<E>::EmptyString = &Terminator;

template const char* const Base<ASCII>::EmptyString;
template const char* const Base<UTF8>::EmptyString;
template bool Base<ASCII>::IsEmpty() const;
template bool Base<UTF8>::IsEmpty() const;
template int Base<ASCII>::Compare(const char*) const;
template int Base<UTF8>::Compare(const char*) const;

// Provide complete-object symbols to callers that only see declarations.
using AsciiString = BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>;
using Utf8String = BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>;
template AsciiString::BasicT();
template AsciiString::BasicT(const AsciiString&);
template AsciiString::BasicT(AsciiString&&);
template AsciiString::BasicT(const char*);
template AsciiString::~BasicT();
template Utf8String::BasicT();
template Utf8String::BasicT(const Utf8String&);
template Utf8String::BasicT(Utf8String&&);
template Utf8String::BasicT(const char*);
template Utf8String::~BasicT();

// Linux XP2 RVA 0x20b42f0
template void AsciiString::Append(const AsciiString&);
// Linux XP2 RVA 0x2cfc430
template void AsciiString::Append(const Buffer<128, ASCII>&);

} // namespace String
