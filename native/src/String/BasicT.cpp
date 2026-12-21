#include "String/BasicT.inl"

namespace String {

template const char* const Base<ASCII>::EmptyString;
template const char* const Base<UTF8>::EmptyString;
template bool Base<ASCII>::IsEmpty() const;
template bool Base<UTF8>::IsEmpty() const;
template int Base<ASCII>::Compare(const char*) const;
template int Base<UTF8>::Compare(const char*) const;
template BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::~BasicT();

} // namespace String
