#include "String/BasicT.inl"

namespace String {

template int Base<ASCII>::Compare(const char*) const;
template int Base<UTF8>::Compare(const char*) const;
template BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::~BasicT();

} // namespace String
