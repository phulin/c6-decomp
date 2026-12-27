#if AU < 2
#include "Data/VariantType.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/PaletteAllocator.inl"
#endif
#if AU < 3
#include "auto/Data/VariantType.inl"
#include "auto/GameCore/Definition/PropertyManagerAccessor.inl"
#endif
