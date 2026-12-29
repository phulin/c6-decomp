#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Reflection { struct ReflectionEntry; }
namespace GameCore::Reflection { struct ReflectionFieldEntry; }

#include "CivTech/Libs/Types/Types_FastDelegate.h"

namespace GameCore::Reflection {

using ReflectionFieldWriter = fastdelegate::FastDelegate4<GameCore::Reflection::ReflectionEntry *, GameCore::Reflection::ReflectionFieldEntry *, void *, void *, void>;

} // namespace GameCore::Reflection

namespace GameCore::Reflection { struct ReflectionEntry; }

namespace GameCore::Reflection {

using ReflectionSourceLookup = fastdelegate::FastDelegate3<GameCore::Reflection::ReflectionEntry *, int, int, void *>;

} // namespace GameCore::Reflection

namespace Reflection { class Field; }

namespace GameCore::Reflection {

struct ReflectionFieldEntry {
    const ::Reflection::Field * m_pkField;
    GameCore::Reflection::ReflectionFieldWriter m_kWriter;
    ReflectionFieldEntry(const ::Reflection::Field *, GameCore::Reflection::ReflectionFieldWriter);
};

} // namespace GameCore::Reflection

namespace GameCore::Reflection { class ReflectionWriterType; }
namespace Reflection { struct TypeInfo; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Reflection {

struct ReflectionEntry {
    using FieldDataBindings = eastl::vector<GameCore::Reflection::ReflectionFieldEntry, eastl::allocator>;
    uint m_id;
    const ::Reflection::TypeInfo * m_pkReflectionType;
    void * m_pkBuffer;
    GameCore::Reflection::ReflectionWriterType * m_pkWriterType;
    GameCore::Reflection::ReflectionEntry::FieldDataBindings m_aFieldBindings;
    ReflectionEntry();
    ReflectionEntry(uint);
};

} // namespace GameCore::Reflection

namespace GameCore::Reflection { struct ReflectionEntry; }

namespace GameCore::Reflection {

using ReflectionEntryList = eastl::vector<GameCore::Reflection::ReflectionEntry, eastl::allocator>;

} // namespace GameCore::Reflection

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Reflection {

struct ReflectionGroup {
    GameCore::Reflection::GroupTypes m_id;
    GameCore::Reflection::ReflectionEntryList m_kReflectionEntries;
    ReflectionGroup();
    ReflectionGroup(GameCore::Reflection::GroupTypes);
};

} // namespace GameCore::Reflection

namespace GameCore::Reflection { struct ReflectionGroup; }

namespace GameCore::Reflection {

using ReflectionGroupList = eastl::list<GameCore::Reflection::ReflectionGroup, eastl::allocator>;

} // namespace GameCore::Reflection

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"

namespace GameCore::Reflection {

class ReflectionWriterType {
    struct FieldWriterEntry;
    using FieldWriterMap = ::String::PaletteMap<GameCore::Reflection::ReflectionWriterType::FieldWriterEntry, ::String::PaletteAllocator<128, ::Platform::StaticHeapAllocator<5, 0> > >;
    struct FieldWriterEntry {
        GameCore::Reflection::ReflectionFieldWriter m_kWriter;
    };
    GameCore::Reflection::ReflectionWriterType::FieldWriterMap m_kWriters;
    GameCore::Reflection::ReflectionSourceLookup m_kSourceLookup;
public:
    GameCore::Reflection::ReflectionFieldWriter GetFieldWriter(const char *);
    void AddFieldWriter(const char *, GameCore::Reflection::ReflectionFieldWriter);
    void SetSourceLookup(GameCore::Reflection::ReflectionSourceLookup);
    GameCore::Reflection::ReflectionSourceLookup GetSourceLookup();
};

} // namespace GameCore::Reflection

namespace GameCore::Reflection { class ReflectionWriterType; }

namespace GameCore::Reflection {

class ReflectionWriterManager {
    using WriterMap = ::String::PaletteMap<GameCore::Reflection::ReflectionWriterType, ::String::PaletteAllocator<128, ::Platform::StaticHeapAllocator<5, 0> > >;
public:
    GameCore::Reflection::ReflectionWriterManager::WriterMap m_kWriters;
    GameCore::Reflection::ReflectionWriterType * GetWriter(const char *);
    GameCore::Reflection::ReflectionWriterType & AddWriter(const char *);
};

} // namespace GameCore::Reflection
