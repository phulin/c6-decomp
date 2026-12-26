#include "String/BasicT.inl"

namespace String {

namespace Details {

// Linux Civ6 VA 0x3c78930
const char* GetUniversalEmptyBasicString() {
    static const struct {
        BasicStringHeader header;
        char text[8];
    } empty{};
    return empty.text;
}

} // namespace Details

// Linux Civ6 VA 0x3c78cea 0x3c79ac2 0x3c78e9e 0x3c78f64 0x3c78f98 0x3c79398 0x3c790ca 0x3c796fe
template class BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>;

using Utf8String = BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>;
// Linux Civ6 VA 0x3c7b796
template const bool Utf8String::operator==(const char*) const;
// Linux Civ6 VA 0x3c7b746
template const bool Utf8String::operator==(const Utf8String&) const;
// Linux Civ6 VA 0x3c7b7b0
template const bool Utf8String::operator!=(const char*) const;
// Linux Civ6 VA 0x3c7b9dc
template void Utf8String::Reserve(size_t);
// Linux Civ6 VA 0x3c7c3d4
template void Utf8String::Format(const char*, ...);

} // namespace String
