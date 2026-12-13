#pragma once

#if 0 // XP2 scaffold
// GameCore::UTF8TextReader
namespace GameCore {
class UTF8TextReader {
public:
    // XP2 declaration 0x2d737c0
    ~UTF8TextReader();
    // No separate body
    UTF8TextReader();
    // XP2 declaration 0x2d32630
    UTF8TextReader(Platform::Allocator & kAllocator);
    // XP2 declaration 0x2d32670
    bool Open(const Types::IOPath * szFilename);
    // No separate body
    size_t GetSizeInBytes() const;
    // XP2 declaration 0x2d32890
    void Close();
    // No separate body
    bool IsOpen() const;
    // XP2 declaration 0x2d327c0
    char * GetText();
private:
    Platform::HeapAllocator<19, 0> m_kDefaultAllocator;  // offset 0x0
    Platform::MemoryBuffer m_kMemoryBuffer;  // offset 0x8
    size_t m_nFileSize;  // offset 0x28
    bool m_bIsOpen;  // offset 0x30
};
}
#endif // XP2 scaffold
