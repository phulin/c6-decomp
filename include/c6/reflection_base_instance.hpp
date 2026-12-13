#pragma once

#if 0 // XP2 scaffold
// GameCore::Reflection::ReflectionEntry
namespace GameCore::Reflection {
struct ReflectionEntry {
public:
    // XP2 declaration 0x290dd80
    ~ReflectionEntry();
    uint m_id;  // offset 0x0
    const Reflection::TypeInfo * m_pkReflectionType;  // offset 0x8
    void * m_pkBuffer;  // offset 0x10
    GameCore::Reflection::ReflectionWriterType * m_pkWriterType;  // offset 0x18
    using FieldDataBindings = eastl::vector<GameCore::Reflection::ReflectionFieldEntry, eastl::allocator>;
    GameCore::Reflection::ReflectionEntry::FieldDataBindings m_aFieldBindings;  // offset 0x20
    // No separate body
    ReflectionEntry();
    // No separate body
    ReflectionEntry(uint);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reflection::ReflectionFieldEntry
namespace GameCore::Reflection {
struct ReflectionFieldEntry {
public:
    const Reflection::Field * m_pkField;  // offset 0x0
    GameCore::Reflection::ReflectionFieldWriter m_kWriter;  // offset 0x8
    // No separate body
    ReflectionFieldEntry(const Reflection::Field *, GameCore::Reflection::ReflectionFieldWriter);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reflection::ReflectionGroup
namespace GameCore::Reflection {
struct ReflectionGroup {
public:
    // XP2 declaration 0x290dcf0
    ~ReflectionGroup();
    GameCore::Reflection::GroupTypes m_id;  // offset 0x0
    GameCore::Reflection::ReflectionEntryList m_kReflectionEntries;  // offset 0x8
    // No separate body
    ReflectionGroup();
    // No separate body
    ReflectionGroup(GameCore::Reflection::GroupTypes);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reflection::ReflectionWriterManager
namespace GameCore::Reflection {
class ReflectionWriterManager {
public:
    // XP2 declaration 0x290d850
    ReflectionWriterManager();
    // XP2 declaration 0x290d860
    ~ReflectionWriterManager();
    // No separate body
    GameCore::Reflection::ReflectionWriterType * GetWriter(const char *);
    // No separate body
    GameCore::Reflection::ReflectionWriterType & AddWriter(const char *);
private:
    using WriterMap = String::PaletteMap<GameCore::Reflection::ReflectionWriterType, String::PaletteAllocator<128, Platform::StaticHeapAllocator<5, 0> > >;
public:
    GameCore::Reflection::ReflectionWriterManager::WriterMap m_kWriters;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reflection::ReflectionWriterType
namespace GameCore::Reflection {
class ReflectionWriterType {
public:
    // No separate body
    GameCore::Reflection::ReflectionFieldWriter GetFieldWriter(const char *);
    // No separate body
    void AddFieldWriter(const char *, GameCore::Reflection::ReflectionFieldWriter);
    // No separate body
    void SetSourceLookup(GameCore::Reflection::ReflectionSourceLookup);
    // No separate body
    GameCore::Reflection::ReflectionSourceLookup GetSourceLookup();
private:
    struct FieldWriterEntry;
    using FieldWriterMap = String::PaletteMap<GameCore::Reflection::ReflectionWriterType::FieldWriterEntry, String::PaletteAllocator<128, Platform::StaticHeapAllocator<5, 0> > >;
    GameCore::Reflection::ReflectionWriterType::FieldWriterMap m_kWriters;  // offset 0x0
    GameCore::Reflection::ReflectionSourceLookup m_kSourceLookup;  // offset 0xcc0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reflection::ReflectionWriterType::FieldWriterEntry
namespace GameCore::Reflection {
struct ReflectionWriterType::FieldWriterEntry {
public:
    GameCore::Reflection::ReflectionFieldWriter m_kWriter;  // offset 0x0
};
}
#endif // XP2 scaffold
