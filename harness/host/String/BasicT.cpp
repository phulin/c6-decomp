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

} // namespace String
