#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"

namespace String {

// Linux Civ6 VA 0x53d2900 (ASCII), 0x53d2910 (UTF8)
template<Encoding E>
const typename Base<E>::CharType* const Base<E>::EmptyString = &Terminator;

template bool Base<ASCII>::IsEmpty() const;
template bool Base<UTF8>::IsEmpty() const;
template int Base<ASCII>::Compare(const char*) const;
template int Base<UTF8>::Compare(const char*) const;

// Provide complete-object symbols to callers that only see declarations.
using AsciiString = BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>;
using Utf8String = BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>;
template BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::BasicT();
template BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::BasicT(const BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>&);
template BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::BasicT(BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>&&);
template BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::BasicT(const char*);
template BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::~BasicT();
template BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>::BasicT();
template BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>::BasicT(const BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>&);
template BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>::BasicT(BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>&&);
template BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>::BasicT(const char*);
template BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>::~BasicT();

// Linux XP2 RVA 0x20b42f0
template void AsciiString::Append(const AsciiString&);
// Linux XP2 RVA 0x2cfc430
template void AsciiString::Append(const Buffer<128, ASCII>&);

} // namespace String
