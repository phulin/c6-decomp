#pragma once

#include "Libraries.hpp"

#include "byte.hpp"
#include "uint.hpp"
#include "uint64.hpp"

namespace String {

template<unsigned int TBinSize, class TBaseAlloc>
class PaletteAllocator {
    class Bin;
    struct Allocation;
public:
    using BaseAllocator = TBaseAlloc;
private:
    enum  { MinBinSize = 32, };
    enum  { BaseAlignment = 16, };
    enum  { BinSize = TBinSize, };
    class Bin {
    public:
        PaletteAllocator::Bin * pNext;
    private:
        uint uiAlignment;
        uint uiCurrentOffset;
        byte Mem[TBinSize];
    public:
        // XP2 declaration 0x2724d40
        Bin(uint uiAlign);
        // XP2 declaration 0x2724d10
        uint GetAlignment() const;
        // XP2 declaration 0x2724d20
        uint64 GetBytesRemaining() const;
        // XP2 declaration 0x2724d30
        void * Alloc(const uint uiBytes);
    };
    struct Allocation {
        PaletteAllocator::Allocation * pNext;
        // XP2 declaration 0x2724d90
        void * GetAlloc();
    };
    PaletteAllocator::Bin * m_pBins;
    PaletteAllocator::Allocation * m_pAllocs;
    PaletteAllocator::BaseAllocator m_BaseAllocator;
public:
    // XP2 declaration 0x27240d0
    // XP2 declaration 0x290da20
    PaletteAllocator();
    PaletteAllocator(const PaletteAllocator::BaseAllocator &);
    // XP2 declaration 0x27240e0
    // XP2 declaration 0x290da40
    ~PaletteAllocator();
    // XP2 declaration 0x2724270
    void * Alloc(const uint uiBytes, uint uiAlign);
    // XP2 declaration 0x2724130
    // XP2 declaration 0x290dbb0
    void Release();
private:
    // XP2 declaration 0x2724cd0
    void * AllocBlock(const uint uiBytes);
    PaletteAllocator(const PaletteAllocator &);
    const PaletteAllocator & operator=(const PaletteAllocator &);
};

} // namespace String
