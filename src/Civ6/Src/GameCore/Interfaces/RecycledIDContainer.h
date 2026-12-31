#pragma once

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include <cstdint>
#include <EASTL/vector.h>

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

template<class T, unsigned N, unsigned Bits> class RecycledIDContainer;
namespace Serialization {
template<class T, unsigned N, unsigned Bits>
OStream& operator<<(OStream&, const RecycledIDContainer<T, N, Bits>&);
template<class T, unsigned N, unsigned Bits>
IStream& operator>>(IStream&, RecycledIDContainer<T, N, Bits>&);
}

template<class T, unsigned int InstancesPerBlock, unsigned int IndexBitsTotal>
class RecycledIDContainer {
    friend ::Serialization::OStream& ::Serialization::operator<< <>(
        ::Serialization::OStream&, const RecycledIDContainer<T, InstancesPerBlock, IndexBitsTotal>&);
    friend ::Serialization::IStream& ::Serialization::operator>> <>(
        ::Serialization::IStream&, RecycledIDContainer<T, InstancesPerBlock, IndexBitsTotal>&);
public:
    class const_iterator;
private:
    struct BlockEntry;
    struct BlockHeader;
public:
    class iterator;
private:
    enum Bits { IndexBitsMask = 65535, IDCycleBits = IndexBitsTotal, InvalidID = -1, };
    void LinkEntry(BlockEntry* entry, uint index);
    using BlockArray = eastl::vector<BlockHeader *, eastl::allocator>;
public:
    class const_iterator {
    protected:
        const BlockEntry * m_pkBlock;
    public:
        // XP2 declaration 0x2a5ccf0
        // XP2 declaration 0x2bab1a0
        const_iterator();
        // XP2 declaration 0x1fcda70
        // XP2 declaration 0x1fd2ab0
        // XP2 declaration 0x2021b50
        // XP2 declaration 0x20944e0
        // XP2 declaration 0x20a13d0
        // XP2 declaration 0x211e120
        // XP2 declaration 0x21299e0
        // XP2 declaration 0x2cee6e0
        // XP2 declaration 0x2cf0770
        // XP2 declaration 0x2d09530
        // XP2 declaration 0x2d20030
        const_iterator(const BlockEntry * pkBlock);
        // XP2 declaration 0x1fd0a00
        // XP2 declaration 0x1fe2890
        // XP2 declaration 0x2036bd0
        // XP2 declaration 0x208e9b0
        // XP2 declaration 0x20a11e0
        // XP2 declaration 0x211e0c0
        // XP2 declaration 0x2127a60
        // XP2 declaration 0x2ced680
        // XP2 declaration 0x2cefa90
        // XP2 declaration 0x2d06450
        // XP2 declaration 0x2d1f430
        const T & operator*() const;
        // XP2 declaration 0x1fcd0c0
        // XP2 declaration 0x2021480
        // XP2 declaration 0x21d5cc0
        // XP2 declaration 0x2ae46e0
        // XP2 declaration 0x2ced6a0
        const T * operator->() const;
        // XP2 declaration 0x2a5cd00
        // XP2 declaration 0x2bab1b0
        const_iterator & operator=(const const_iterator & rhs);
        // XP2 declaration 0x1fcd0a0
        // XP2 declaration 0x1fd09f0
        // XP2 declaration 0x2021460
        // XP2 declaration 0x208e9a0
        // XP2 declaration 0x20a11d0
        // XP2 declaration 0x211e0b0
        // XP2 declaration 0x2127a50
        // XP2 declaration 0x2ced650
        // XP2 declaration 0x2cefa80
        // XP2 declaration 0x2d06440
        // XP2 declaration 0x2d1f400
        bool operator!=(const const_iterator & rhs);
        // XP2 declaration 0x21d5cb0
        bool operator==(const const_iterator & rhs);
        // XP2 declaration 0x20e0740
        // XP2 declaration 0x24236b0
        // XP2 declaration 0x2428080
        // XP2 declaration 0x2ae46f0
        const const_iterator operator++(int notused);
        // XP2 declaration 0x1fcd0e0
        // XP2 declaration 0x1fd0a30
        // XP2 declaration 0x20214a0
        // XP2 declaration 0x208ea00
        // XP2 declaration 0x20a1280
        // XP2 declaration 0x211e0e0
        // XP2 declaration 0x2127bb0
        // XP2 declaration 0x2ced690
        // XP2 declaration 0x2cefae0
        // XP2 declaration 0x2d064c0
        // XP2 declaration 0x2d1f440
        const_iterator & operator++();
        // XP2 declaration 0x2c0d7f0
        // XP2 declaration 0x2c8f5f0
        // XP2 declaration 0x2c914b0
        const BlockEntry * data() const;
    };
private:
    struct BlockEntry {
        struct Link;
        T * m_pObject;
        struct Link {
            BlockEntry * m_pPrev;
            BlockEntry * m_pNext;
        };
        union {
            Link m_kLink;
            uint m_uiPrev;
        };
    };
    struct BlockHeader {
        BlockEntry m_aEntries[InstancesPerBlock];
    };
public:
    class iterator {
    protected:
        BlockEntry * m_pkBlock;
    public:
        // XP2 declaration 0x2a17a80
        // XP2 declaration 0x2ba1810
        iterator();
        // XP2 declaration 0x1fd2170
        // XP2 declaration 0x1fe70e0
        // XP2 declaration 0x2026810
        // XP2 declaration 0x20a9140
        // XP2 declaration 0x2159500
        // XP2 declaration 0x26e82a0
        // XP2 declaration 0x2ae4a80
        // XP2 declaration 0x2b10820
        // XP2 declaration 0x2ba18b0
        // XP2 declaration 0x2cee760
        // XP2 declaration 0x2d07220
        // XP2 declaration 0x2d09800
        // XP2 declaration 0x2d20570
        iterator(BlockEntry * pkBlock);
        // XP2 declaration 0x1fd05a0
        // XP2 declaration 0x1fe4dd0
        // XP2 declaration 0x20a8cf0
        // XP2 declaration 0x214eab0
        // XP2 declaration 0x26e5660
        // XP2 declaration 0x2b0d560
        // XP2 declaration 0x2ba1870
        // XP2 declaration 0x2c8f620
        // XP2 declaration 0x2cedcc0
        // XP2 declaration 0x2d064a0
        // XP2 declaration 0x2d071c0
        // XP2 declaration 0x2d1f9d0
        T & operator*();
        // XP2 declaration 0x2020a30
        // XP2 declaration 0x2020c40
        // XP2 declaration 0x20a8d30
        // XP2 declaration 0x214f110
        // XP2 declaration 0x2ae46c0
        // XP2 declaration 0x2b0d530
        T * operator->();
        // XP2 declaration 0x2020e70
        // XP2 declaration 0x2a17a90
        // XP2 declaration 0x2ba1820
        iterator & operator=(const iterator & rhs);
        // XP2 declaration 0x1fd0590
        // XP2 declaration 0x1fe4dc0
        // XP2 declaration 0x2020d90
        // XP2 declaration 0x20a8ce0
        // XP2 declaration 0x214eaa0
        // XP2 declaration 0x26e5650
        // XP2 declaration 0x2ae4690
        // XP2 declaration 0x2b0d500
        // XP2 declaration 0x2ba1860
        // XP2 declaration 0x2cedcb0
        // XP2 declaration 0x2d06490
        // XP2 declaration 0x2d071b0
        // XP2 declaration 0x2d1f9c0
        bool operator!=(const iterator & rhs);
        bool operator==(const iterator &);
        // XP2 declaration 0x2a17b40
        // XP2 declaration 0x2ae46d0
        // XP2 declaration 0x2ba1830
        const iterator operator++(int notused);
        // XP2 declaration 0x1fd05b0
        // XP2 declaration 0x1fe4ea0
        // XP2 declaration 0x2020de0
        // XP2 declaration 0x20a8d00
        // XP2 declaration 0x214eac0
        // XP2 declaration 0x26e5670
        // XP2 declaration 0x2aee3f0
        // XP2 declaration 0x2b0d550
        // XP2 declaration 0x2ba1880
        // XP2 declaration 0x2cedcd0
        // XP2 declaration 0x2d064b0
        // XP2 declaration 0x2d071f0
        // XP2 declaration 0x2d1f9e0
        iterator & operator++();
        // XP2 declaration 0x2026ed0
        // XP2 declaration 0x2bac8f0
        // XP2 declaration 0x2c8d7a0
        // XP2 declaration 0x2c8f5a0
        BlockEntry * data() const;
    };
protected:
    BlockArray m_kBlocks;
    uint m_uiCount;
    uint m_uiLastIndex;
    uint m_uiCurrentIDBits;
    uint m_uiHeadFreeEntry;
    uint m_uiTailFreeEntry;
    BlockEntry * m_pHeadAllocatedEntry;
    BlockEntry * m_pTailAllocatedEntry;
public:
    // XP2 declaration 0x1fd0130
    // XP2 declaration 0x201fb80
    // XP2 declaration 0x214e210
    // XP2 declaration 0x26e5540
    // XP2 declaration 0x2a42b50
    // XP2 declaration 0x2a5bf10
    // XP2 declaration 0x2ae3580
    // XP2 declaration 0x2b05230
    // XP2 declaration 0x2b0d180
    // XP2 declaration 0x2ba9800
    // XP2 declaration 0x2ced5d0
    // XP2 declaration 0x2cef9d0
    // XP2 declaration 0x2d0a1f0
    // XP2 declaration 0x2d0a220
    // XP2 declaration 0x2d1f380
    RecycledIDContainer();
    // XP2 declaration 0x1fd0160
    // XP2 declaration 0x201fd90
    // XP2 declaration 0x214e820
    // XP2 declaration 0x26e5600
    // XP2 declaration 0x2a42b80
    // XP2 declaration 0x2a497c0
    // XP2 declaration 0x2a5c370
    // XP2 declaration 0x2ae3aa0
    // XP2 declaration 0x2b05260
    // XP2 declaration 0x2b0d380
    // XP2 declaration 0x2baa140
    // XP2 declaration 0x2ced600
    // XP2 declaration 0x2d0a250
    // XP2 declaration 0x2d0a280
    // XP2 declaration 0x2d1f3b0
    ~RecycledIDContainer();
    // XP2 declaration 0x1fd0870
    // XP2 declaration 0x2020c50
    // XP2 declaration 0x214eb40
    // XP2 declaration 0x26e5990
    // XP2 declaration 0x2a5cc90
    // XP2 declaration 0x2ae4290
    // XP2 declaration 0x2b05830
    // XP2 declaration 0x2baa650
    // XP2 declaration 0x2ced7f0
    // XP2 declaration 0x2cefb00
    // XP2 declaration 0x2d0a320
    // XP2 declaration 0x2d0a5e0
    // XP2 declaration 0x2d1f500
    T * Find(GameCore::IDType id) const;
    // XP2 declaration 0x1fd29f0
    // XP2 declaration 0x2026de0
    // XP2 declaration 0x20bcfe0
    // XP2 declaration 0x20bd040
    // XP2 declaration 0x20bd0c0
    // XP2 declaration 0x214ff70
    // XP2 declaration 0x26e8950
    // XP2 declaration 0x2a42ff0
    // XP2 declaration 0x2b059a0
    // XP2 declaration 0x2b0ddd0
    // XP2 declaration 0x2cee700
    // XP2 declaration 0x2cf07b0
    // XP2 declaration 0x2d0ac20
    // XP2 declaration 0x2d0ad80
    // XP2 declaration 0x2d20510
    T * GetAtIndex(int uiIndex) const;
    // XP2 declaration 0x1fd29e0
    // XP2 declaration 0x2026dd0
    // XP2 declaration 0x20bcfd0
    // XP2 declaration 0x20bd030
    // XP2 declaration 0x20bd0b0
    // XP2 declaration 0x214ff60
    // XP2 declaration 0x26e8940
    // XP2 declaration 0x2a44230
    // XP2 declaration 0x2b05990
    // XP2 declaration 0x2b0ddc0
    // XP2 declaration 0x2cee6f0
    // XP2 declaration 0x2cf07a0
    // XP2 declaration 0x2d0ac10
    // XP2 declaration 0x2d0ad70
    // XP2 declaration 0x2d20500
    int GetLastIndex() const;
    // XP2 declaration 0x1fd2640
    // XP2 declaration 0x2026a30
    // XP2 declaration 0x2150ac0
    // XP2 declaration 0x26e85a0
    // XP2 declaration 0x2a441f0
    // XP2 declaration 0x2a5d4e0
    // XP2 declaration 0x2ae4c30
    // XP2 declaration 0x2b05ab0
    // XP2 declaration 0x2b0e110
    // XP2 declaration 0x2babe40
    // XP2 declaration 0x2cee170
    // XP2 declaration 0x2cf0280
    // XP2 declaration 0x2d0b050
    // XP2 declaration 0x2d0b430
    // XP2 declaration 0x2d20160
    BlockEntry & GetBlockEntry(GameCore::IDType id);
    // XP2 declaration 0x1fd0710
    // XP2 declaration 0x2020ab0
    // XP2 declaration 0x214ebd0
    // XP2 declaration 0x26e5700
    // XP2 declaration 0x2a43080
    // XP2 declaration 0x2a5c640
    // XP2 declaration 0x2ae3db0
    // XP2 declaration 0x2b053a0
    // XP2 declaration 0x2b0d610
    // XP2 declaration 0x2baa4f0
    // XP2 declaration 0x2ced850
    // XP2 declaration 0x2cefb60
    // XP2 declaration 0x2d0a380
    // XP2 declaration 0x2d0a640
    // XP2 declaration 0x2d1f560
    GameCore::IDType Add(T ** ppkObject);
    void Validate();
    // XP2 declaration 0x1fd0e50
    // XP2 declaration 0x2027df0
    // XP2 declaration 0x214f3e0
    // XP2 declaration 0x26e59f0
    // XP2 declaration 0x2a42da0
    // XP2 declaration 0x2a5c950
    // XP2 declaration 0x2ae3f60
    // XP2 declaration 0x2b05500
    // XP2 declaration 0x2b0dee0
    // XP2 declaration 0x2baa6b0
    // XP2 declaration 0x2cedf40
    // XP2 declaration 0x2cf0040
    // XP2 declaration 0x2d0ae30
    // XP2 declaration 0x2d0b200
    // XP2 declaration 0x2d20aa0
    T * AddAt(GameCore::IDType nID);
    // XP2 declaration 0x1fd08d0
    // XP2 declaration 0x2020910
    // XP2 declaration 0x214ed50
    // XP2 declaration 0x26e5870
    // XP2 declaration 0x2a43200
    // XP2 declaration 0x2a5cb90
    // XP2 declaration 0x2ae4190
    // XP2 declaration 0x2b05730
    // XP2 declaration 0x2baa8e0
    // XP2 declaration 0x2ced9b0
    // XP2 declaration 0x2cefce0
    // XP2 declaration 0x2d0a4e0
    // XP2 declaration 0x2d0a7a0
    // XP2 declaration 0x2d1f6c0
    BlockEntry * Remove(GameCore::IDType id);
    // XP2 declaration 0x1fd0190
    // XP2 declaration 0x201fe90
    // XP2 declaration 0x214e920
    // XP2 declaration 0x26e82d0
    // XP2 declaration 0x2a42c90
    // XP2 declaration 0x2a49870
    // XP2 declaration 0x2a5c400
    // XP2 declaration 0x2ae3b30
    // XP2 declaration 0x2b05290
    // XP2 declaration 0x2b0d3b0
    // XP2 declaration 0x2baa170
    // XP2 declaration 0x2cedce0
    // XP2 declaration 0x2d0a8a0
    // XP2 declaration 0x2d0a9b0
    // XP2 declaration 0x2d1fa40
    void Clear();
    // XP2 declaration 0x2026ee0
    // XP2 declaration 0x2bac900
    uint GetIndex(const BlockEntry * pkEntry);
    // XP2 declaration 0x1fd10e0
    // XP2 declaration 0x2023e00
    // XP2 declaration 0x2150a00
    // XP2 declaration 0x26e5680
    // XP2 declaration 0x2a43b90
    // XP2 declaration 0x2a497f0
    // XP2 declaration 0x2a5d420
    // XP2 declaration 0x2ae4b70
    // XP2 declaration 0x2b059f0
    // XP2 declaration 0x2b0de20
    // XP2 declaration 0x2babd80
    // XP2 declaration 0x2cede80
    // XP2 declaration 0x2d0add0
    // XP2 declaration 0x2d0b140
    // XP2 declaration 0x2d1ff30
    void Destroy();
    // XP2 declaration 0x1fcda40
    // XP2 declaration 0x1fd2ba0
    // XP2 declaration 0x1fe71c0
    // XP2 declaration 0x2020900
    // XP2 declaration 0x21299b0
    // XP2 declaration 0x214fe70
    // XP2 declaration 0x243c250
    // XP2 declaration 0x26e9150
    // XP2 declaration 0x2907bd0
    // XP2 declaration 0x2a44280
    // XP2 declaration 0x2b058a0
    // XP2 declaration 0x2cc5b30
    // XP2 declaration 0x2ccef70
    // XP2 declaration 0x2cefaf0
    // XP2 declaration 0x2d0ac80
    uint Size() const;
    // XP2 declaration 0x1fd2b30
    // XP2 declaration 0x2027d80
    // XP2 declaration 0x214fe60
    // XP2 declaration 0x26e8a00
    // XP2 declaration 0x2a43c90
    // XP2 declaration 0x2a5d340
    // XP2 declaration 0x2ae4a90
    // XP2 declaration 0x2b05890
    // XP2 declaration 0x2b0dcd0
    // XP2 declaration 0x2bab610
    // XP2 declaration 0x2ceddf0
    // XP2 declaration 0x2ceffc0
    // XP2 declaration 0x2d0ab20
    // XP2 declaration 0x2d0ac70
    // XP2 declaration 0x2d20a30
    uint Capacity() const;
    // XP2 declaration 0x1fd2c20
    // XP2 declaration 0x2028070
    // XP2 declaration 0x214fef0
    // XP2 declaration 0x26e91d0
    // XP2 declaration 0x2a44300
    // XP2 declaration 0x2a5d3c0
    // XP2 declaration 0x2ae4b10
    // XP2 declaration 0x2b05920
    // XP2 declaration 0x2b0dd50
    // XP2 declaration 0x2bab690
    // XP2 declaration 0x2cede00
    // XP2 declaration 0x2ceffd0
    // XP2 declaration 0x2d0aba0
    // XP2 declaration 0x2d0ad00
    // XP2 declaration 0x2d20db0
    uint FreeSize() const;
    // XP2 declaration 0x1fd2b40
    // XP2 declaration 0x2027d90
    // XP2 declaration 0x2150a60
    // XP2 declaration 0x26e89a0
    // XP2 declaration 0x2a42c30
    // XP2 declaration 0x2a5d480
    // XP2 declaration 0x2ae4bd0
    // XP2 declaration 0x2b05a50
    // XP2 declaration 0x2b0de80
    // XP2 declaration 0x2babde0
    // XP2 declaration 0x2cedee0
    // XP2 declaration 0x2cefa00
    // XP2 declaration 0x2d0aac0
    // XP2 declaration 0x2d0b1a0
    // XP2 declaration 0x2d20a40
    void Reserve(uint uiCount);
    // XP2 declaration 0x1fd24e0
    // XP2 declaration 0x20268e0
    // XP2 declaration 0x2150b30
    // XP2 declaration 0x26e8440
    // XP2 declaration 0x2a43ca0
    // XP2 declaration 0x2a5d560
    // XP2 declaration 0x2ae4cb0
    // XP2 declaration 0x2b05b30
    // XP2 declaration 0x2b0e190
    // XP2 declaration 0x2babec0
    // XP2 declaration 0x2cee1f0
    // XP2 declaration 0x2cf02f0
    // XP2 declaration 0x2d0b4b0
    // XP2 declaration 0x2d0ba80
    // XP2 declaration 0x2d20060
    void AddBlock();
    // XP2 declaration 0x2020e10
    // XP2 declaration 0x2ba9780
    iterator Remove(iterator & itr);
    // XP2 declaration 0x1fd2150
    // XP2 declaration 0x1fe70c0
    // XP2 declaration 0x2020a10
    // XP2 declaration 0x20a9120
    // XP2 declaration 0x21594e0
    // XP2 declaration 0x26e8280
    // XP2 declaration 0x2ae4670
    // XP2 declaration 0x2b0d4e0
    // XP2 declaration 0x2ba18c0
    // XP2 declaration 0x2cee740
    // XP2 declaration 0x2d07200
    // XP2 declaration 0x2d097e0
    // XP2 declaration 0x2d20550
    iterator Begin();
    // XP2 declaration 0x1fd0570
    // XP2 declaration 0x1fe70b0
    // XP2 declaration 0x20a9110
    // XP2 declaration 0x214ea80
    // XP2 declaration 0x26e5630
    // XP2 declaration 0x2cedc90
    // XP2 declaration 0x2d07190
    // XP2 declaration 0x2d0a2b0
    // XP2 declaration 0x2d1f9a0
    iterator begin();
    // XP2 declaration 0x1fcda50
    // XP2 declaration 0x1fd2a90
    // XP2 declaration 0x2021b30
    // XP2 declaration 0x20944c0
    // XP2 declaration 0x20a13b0
    // XP2 declaration 0x211e100
    // XP2 declaration 0x21299c0
    // XP2 declaration 0x2ced630
    // XP2 declaration 0x2cf0750
    // XP2 declaration 0x2d09510
    // XP2 declaration 0x2d1f3e0
    const_iterator Begin() const;
    // XP2 declaration 0x1fd09d0
    // XP2 declaration 0x1fe6cc0
    // XP2 declaration 0x203bcc0
    // XP2 declaration 0x208e980
    // XP2 declaration 0x20a13a0
    // XP2 declaration 0x211e0f0
    // XP2 declaration 0x2ced6b0
    // XP2 declaration 0x2cefa60
    // XP2 declaration 0x2d06420
    // XP2 declaration 0x2d0a2d0
    // XP2 declaration 0x2d1f450
    const_iterator begin() const;
    // XP2 declaration 0x294d2f0
    const_iterator cbegin() const;
    // XP2 declaration 0x1fd2180
    // XP2 declaration 0x1fe7100
    // XP2 declaration 0x2020da0
    // XP2 declaration 0x20a9160
    // XP2 declaration 0x2159510
    // XP2 declaration 0x26e82b0
    // XP2 declaration 0x2ae46a0
    // XP2 declaration 0x2b0d510
    // XP2 declaration 0x2ba1890
    // XP2 declaration 0x2cee770
    // XP2 declaration 0x2d07230
    // XP2 declaration 0x2d09810
    // XP2 declaration 0x2d20580
    iterator End();
    // XP2 declaration 0x1fd0580
    // XP2 declaration 0x1fe70f0
    // XP2 declaration 0x20a9150
    // XP2 declaration 0x214ea90
    // XP2 declaration 0x26e5640
    // XP2 declaration 0x2cedca0
    // XP2 declaration 0x2d071a0
    // XP2 declaration 0x2d0a2c0
    // XP2 declaration 0x2d1f9b0
    iterator end();
    // XP2 declaration 0x1fcda80
    // XP2 declaration 0x1fd2ac0
    // XP2 declaration 0x2021b60
    // XP2 declaration 0x20944f0
    // XP2 declaration 0x20a13f0
    // XP2 declaration 0x211e140
    // XP2 declaration 0x21299f0
    // XP2 declaration 0x2ced660
    // XP2 declaration 0x2cf0780
    // XP2 declaration 0x2d09540
    // XP2 declaration 0x2d1f410
    const_iterator End() const;
    // XP2 declaration 0x1fd09e0
    // XP2 declaration 0x1fe6cd0
    // XP2 declaration 0x203bcd0
    // XP2 declaration 0x208e990
    // XP2 declaration 0x20a13e0
    // XP2 declaration 0x211e130
    // XP2 declaration 0x2ced6c0
    // XP2 declaration 0x2cefa70
    // XP2 declaration 0x2d06430
    // XP2 declaration 0x2d0a2e0
    // XP2 declaration 0x2d1f460
    const_iterator end() const;
    const_iterator cend() const;
    // XP2 declaration 0x2cedaf0
    // XP2 declaration 0x2cefe20
    // XP2 declaration 0x2d1f800
    T * BeginIndex(int * pIterIdx);
    // XP2 declaration 0x1fd25e0
    // XP2 declaration 0x20269d0
    // XP2 declaration 0x21595e0
    // XP2 declaration 0x26e8540
    // XP2 declaration 0x2a44190
    // XP2 declaration 0x2a64a00
    // XP2 declaration 0x2aede50
    // XP2 declaration 0x2b06030
    // XP2 declaration 0x2b0e600
    // XP2 declaration 0x2bb8e80
    // XP2 declaration 0x2cedbe0
    // XP2 declaration 0x2ceff10
    // XP2 declaration 0x2d0b0e0
    // XP2 declaration 0x2d0b920
    // XP2 declaration 0x2d1f8f0
    T * NextIndex(int * pIterIdx);
    // XP2 declaration 0x2cedb00
    // XP2 declaration 0x2cefe30
    // XP2 declaration 0x2d1f810
    T * EndIndex(int * pIterIdx);
    // XP2 declaration 0x2cedc40
    // XP2 declaration 0x2ceff70
    // XP2 declaration 0x2d1f950
    T * PrevIndex(int * pIterIdx);
    // XP2 declaration 0x1fd2bb0
    // XP2 declaration 0x2028000
    // XP2 declaration 0x214fe80
    // XP2 declaration 0x26e9160
    // XP2 declaration 0x2a44290
    // XP2 declaration 0x2a5d350
    // XP2 declaration 0x2ae4aa0
    // XP2 declaration 0x2b058b0
    // XP2 declaration 0x2b0dce0
    // XP2 declaration 0x2bab620
    // XP2 declaration 0x2cedab0
    // XP2 declaration 0x2cefde0
    // XP2 declaration 0x2d0ab30
    // XP2 declaration 0x2d0ac90
    // XP2 declaration 0x2d1f7c0
    const T * BeginIndex(int * pIterIdx) const;
    // XP2 declaration 0x1fd2bc0
    // XP2 declaration 0x2028010
    // XP2 declaration 0x214fe90
    // XP2 declaration 0x26e9170
    // XP2 declaration 0x2a442a0
    // XP2 declaration 0x2a5d360
    // XP2 declaration 0x2ae4ab0
    // XP2 declaration 0x2b058c0
    // XP2 declaration 0x2b0dcf0
    // XP2 declaration 0x2bab630
    // XP2 declaration 0x2cedb30
    // XP2 declaration 0x2cefe60
    // XP2 declaration 0x2d0ab40
    // XP2 declaration 0x2d0aca0
    // XP2 declaration 0x2d1f840
    const T * NextIndex(int * pIterIdx) const;
    // XP2 declaration 0x2cedac0
    // XP2 declaration 0x2cefdf0
    // XP2 declaration 0x2d1f7d0
    const T * EndIndex(int * pIterIdx) const;
    // XP2 declaration 0x2cedb90
    // XP2 declaration 0x2cefec0
    // XP2 declaration 0x2d1f8a0
    const T * PrevIndex(int * pIterIdx) const;
    // XP2 declaration 0x1fd2c40
    // XP2 declaration 0x2028090
    // XP2 declaration 0x214ff10
    // XP2 declaration 0x26e91f0
    // XP2 declaration 0x2a44320
    // XP2 declaration 0x2a5d3e0
    // XP2 declaration 0x2ae4b30
    // XP2 declaration 0x2b05940
    // XP2 declaration 0x2b0dd70
    // XP2 declaration 0x2bab6b0
    // XP2 declaration 0x2cede20
    // XP2 declaration 0x2cefff0
    // XP2 declaration 0x2d0abc0
    // XP2 declaration 0x2d0ad20
    // XP2 declaration 0x2d20dd0
    uint BeginFreeEntryIndex() const;
    // XP2 declaration 0x1fd2c50
    // XP2 declaration 0x20280a0
    // XP2 declaration 0x214ff20
    // XP2 declaration 0x26e9200
    // XP2 declaration 0x2a44330
    // XP2 declaration 0x2a5d3f0
    // XP2 declaration 0x2ae4b40
    // XP2 declaration 0x2b05950
    // XP2 declaration 0x2b0dd80
    // XP2 declaration 0x2bab6c0
    // XP2 declaration 0x2cede30
    // XP2 declaration 0x2cf0000
    // XP2 declaration 0x2d0abd0
    // XP2 declaration 0x2d0ad30
    // XP2 declaration 0x2d20de0
    uint NextFreeEntryIndex(uint uiFromIndex) const;
};

// Linux XP2 RVA 0x2a5d3c0
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::FreeSize() const { return Capacity() - Size(); }

// Linux XP2 RVA 0x2a5d3e0
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::BeginFreeEntryIndex() const { return m_uiHeadFreeEntry; }

// Linux XP2 RVA 0x2a5d3f0
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::NextFreeEntryIndex(uint i) const {
    if (i != InvalidID) {
        const uint block = i / N;
        const uint offset = i - block * N;
        return m_kBlocks[block]->m_aEntries[offset].m_uiPrev;
    }
    return InvalidID;
}

static const unsigned RecycledIDContainerVersion_Current = 0x10001;

namespace Serialization {

// Linux XP2 RVA 0x2021970
// Linux XP2 RVA 0x2a5b840
// Linux XP2 RVA 0x2ae3000
// Linux XP2 RVA 0x2b04f20
// Linux XP2 RVA 0x2b0cd30
// Linux XP2 RVA 0x2ba8f30
template<class T, unsigned N, unsigned Bits>
OStream& operator<<(OStream& stream, const RecycledIDContainer<T, N, Bits>& entries) {
    stream << RecycledIDContainerVersion_Current;
    stream << Bits;
    stream << entries.Capacity();
    const uint count = entries.Size();
    stream << count;
    int index = 0;
    const T* object = entries.BeginIndex(&index);
    for (uint i = 0; i < count; ++i) {
        stream << index - 1;
        stream << *object;
        object = entries.NextIndex(&index);
    }

    stream << entries.m_uiCurrentIDBits;
    const uint freeCount = entries.FreeSize();
    stream << freeCount;
    stream << entries.m_uiHeadFreeEntry;
    stream << entries.m_uiTailFreeEntry;
    index = 0;
    uint next = entries.BeginFreeEntryIndex();
    for (uint i = 0; i < freeCount; ++i) {
        stream << next;
        next = entries.NextFreeEntryIndex(next);
    }
    return stream;
}

// Linux XP2 RVA 0x2021720
// Linux XP2 RVA 0x2a5baa0
// Linux XP2 RVA 0x2ae3240
// Linux XP2 RVA 0x2b050a0
// Linux XP2 RVA 0x2b0cf40
// Linux XP2 RVA 0x2ba9220
template<class T, unsigned N, unsigned Bits>
IStream& operator>>(IStream& stream, RecycledIDContainer<T, N, Bits>& entries) {
    uint version;
    uint count = 0;
    stream >> version;
    if (version >= 0x10000) {
        uint indexBits;
        stream >> indexBits;
        if (version >= 0x10001) {
            uint capacity;
            stream >> capacity;
            if (entries.Capacity() != capacity) {
                entries.Destroy();
                entries.Reserve(capacity);
            }
        }
        stream >> count;
    } else {
        // The original unversioned format starts with the object count.
        count = version;
    }
    for (uint i = 0; i < count; ++i) {
        int index;
        stream >> index;
        stream >> *entries.AddAt(index);
    }

    if (version >= 0x10000) stream >> entries.m_uiCurrentIDBits;
    if (version >= 0x10001) {
        uint freeCount;
        stream >> freeCount;
        stream >> entries.m_uiHeadFreeEntry;
        stream >> entries.m_uiTailFreeEntry;
        using Container = RecycledIDContainer<T, N, Bits>;
        uint i = 0;
        uint previous = Container::InvalidID;
        for (; i < freeCount; ++i) {
            uint index;
            stream >> index;
            if (previous != Container::InvalidID) {
                auto& entry = entries.GetBlockEntry(previous);
                entry.m_uiPrev = index;
            }
            previous = index;
        }
        if (previous != Container::InvalidID) entries.GetBlockEntry(previous).m_uiPrev = Container::InvalidID;
    }
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include <new>

// Linux XP2 template RecycledIDContainer.RecycledIDContainer
template<class T, unsigned N, unsigned B>
RecycledIDContainer<T, N, B>::RecycledIDContainer()
    : m_uiCount(0), m_uiLastIndex(0), m_uiCurrentIDBits(0),
      m_uiHeadFreeEntry(InvalidID), m_uiTailFreeEntry(InvalidID),
      m_pHeadAllocatedEntry(nullptr), m_pTailAllocatedEntry(nullptr) {}

// Linux XP2 template RecycledIDContainer.~RecycledIDContainer
template<class T, unsigned N, unsigned B>
RecycledIDContainer<T, N, B>::~RecycledIDContainer() { Destroy(); }

// Linux XP2 template RecycledIDContainer.Capacity
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::Capacity() const { return m_kBlocks.size() * N; }

// Linux XP2 RVA 0x1fcda40
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::Size() const { return m_uiCount; }

// Linux XP2 RVA 0x20bcfd0
template<class T, unsigned N, unsigned B>
int RecycledIDContainer<T, N, B>::GetLastIndex() const { return m_uiLastIndex; }

// Linux XP2 RVA 0x2a5cc90
// Linux XP2 RVA 0x2ae4290
// Linux XP2 RVA 0x2baa650
// Linux XP2 RVA 0x2d1f500
template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::Find(GameCore::IDType id) const {
    if (id != InvalidID) {
        const uint i = id & IndexBitsMask;
        const uint block = i / N;
        if (block < m_kBlocks.size()) {
            const uint offset = i - block * N;
            return m_kBlocks[block]->m_aEntries[offset].m_pObject;
        }
    }
    return nullptr;
}

// Linux XP2 template RecycledIDContainer.GetAtIndex
template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::GetAtIndex(int index) const {
    const uint i = index;
    const uint block = i / N;
    if (block < m_kBlocks.size()) {
        const int offset = i - block * N;
        return m_kBlocks[block]->m_aEntries[offset].m_pObject;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d20160
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::BlockEntry& RecycledIDContainer<T, N, B>::GetBlockEntry(GameCore::IDType id) {
    const uint i = id & IndexBitsMask;
    const uint block = i / N;
    const uint offset = i - block * N;
    return m_kBlocks[block]->m_aEntries[offset];
}

// Linux XP2 RVA 0x2a5d350
template<class T, unsigned N, unsigned B>
const T* RecycledIDContainer<T, N, B>::BeginIndex(int* i) const {
    *i = 0;
    return NextIndex(i);
}

// Linux XP2 RVA 0x2a5d360
template<class T, unsigned N, unsigned B>
const T* RecycledIDContainer<T, N, B>::NextIndex(int* i) const {
    for (; *i < GetLastIndex() + 1; ++*i) {
        auto* object = GetAtIndex(*i);
        if (object) {
            ++*i;
            return object;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d1f800
template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::BeginIndex(int* i) {
    *i = 0;
    return NextIndex(i);
}

// Linux XP2 RVA 0x2d1f8f0
template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::NextIndex(int* i) {
    for (; *i < GetLastIndex() + 1; ++*i) {
        auto* object = GetAtIndex(*i);
        if (object) {
            ++*i;
            return object;
        }
    }
    return nullptr;
}

template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::EndIndex(int* index) {
    *index = GetLastIndex();
    return PrevIndex(index);
}

template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::PrevIndex(int* index) {
    return const_cast<T*>(static_cast<const RecycledIDContainer&>(*this).PrevIndex(index));
}

// Linux XP2 RVA 0x2cedac0
template<class T, unsigned N, unsigned B>
const T* RecycledIDContainer<T, N, B>::EndIndex(int* i) const {
    *i = GetLastIndex();
    return PrevIndex(i);
}

// Linux XP2 RVA 0x2cedb90
template<class T, unsigned N, unsigned B>
const T* RecycledIDContainer<T, N, B>::PrevIndex(int* i) const {
    while (*i >= 0) {
        auto* object = GetAtIndex(*i);
        --*i;
        if (object) return object;
    }
    return nullptr;
}

// Linux XP2 template RecycledIDContainer.Reserve
template<class T, unsigned N, unsigned B>
void RecycledIDContainer<T, N, B>::Reserve(uint count) {
    if (count <= Capacity()) return;
    const uint missing = count - Capacity();
    uint blocks = missing / N;
    if (blocks * N < missing) ++blocks;
    while (blocks--) AddBlock();
}

// Linux XP2 template RecycledIDContainer.AddBlock
template<class T, unsigned N, unsigned B>
void RecycledIDContainer<T, N, B>::AddBlock() {
    const uint first = m_kBlocks.size() * N;
    if (first >= IndexBitsMask + 1) return;
    // The payload array directly follows the header in the same allocation.
    void* data = Platform::Malloc(sizeof(BlockHeader) + sizeof(T) * N,
        C6_SOURCE_FILE(R"(Civ6\Src\GameCore\Interfaces\RecycledIDContainer.h)", "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"), 740, 1, 0);
    auto* block = static_cast<BlockHeader*>(data);
    if (!block) return;
    ::new (block) BlockHeader;
    m_kBlocks.push_back(block);
    if (m_uiTailFreeEntry != InvalidID) {
        const uint tail = m_uiTailFreeEntry;
        const uint tailBlock = tail / N;
        const uint offset = tail - tailBlock * N;
        m_kBlocks[tailBlock]->m_aEntries[offset].m_uiPrev = first;
    } else if (m_uiHeadFreeEntry == InvalidID) {
        m_uiHeadFreeEntry = first;
    }
    for (uint i = 0; i < N - 1; ++i) {
        auto& entry = block->m_aEntries[i];
        entry.m_pObject = nullptr;
        entry.m_uiPrev = first + i + 1;
    }
    auto& last = block->m_aEntries[N - 1];
    last.m_pObject = nullptr;
    last.m_uiPrev = InvalidID;
    m_uiTailFreeEntry = first + N - 1;
}

template<class T, unsigned N, unsigned B>
__forceinline void RecycledIDContainer<T, N, B>::LinkEntry(BlockEntry* entry, uint index) {
    if (m_pTailAllocatedEntry) {
        for (int i = index + 1; i < GetLastIndex() + 1; ++i) {
            if (GetAtIndex(i)) {
                auto& next = GetBlockEntry(i);
                entry->m_kLink.m_pPrev = next.m_kLink.m_pPrev;
                next.m_kLink.m_pPrev = entry;
                entry->m_kLink.m_pNext = &next;
                if (!entry->m_kLink.m_pPrev) m_pHeadAllocatedEntry = entry;
                else entry->m_kLink.m_pPrev->m_kLink.m_pNext = entry;
                return;
            }
        }
        m_pTailAllocatedEntry->m_kLink.m_pNext = entry;
        entry->m_kLink.m_pPrev = m_pTailAllocatedEntry;
        entry->m_kLink.m_pNext = nullptr;
        m_pTailAllocatedEntry = entry;
    } else {
        m_pHeadAllocatedEntry = entry;
        m_pTailAllocatedEntry = entry;
        entry->m_kLink.m_pPrev = nullptr;
        entry->m_kLink.m_pNext = nullptr;
    }
}

// Linux XP2 template RecycledIDContainer.AddAt
template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::AddAt(GameCore::IDType id) {
    const uint requested = id & IndexBitsMask;
    Reserve(requested + 1);
    uint blockIndex = requested / N;
    uint offset = requested - blockIndex * N;
    auto* block = m_kBlocks[blockIndex];
    auto* entry = &block->m_aEntries[offset];
    if (entry->m_pObject) return entry->m_pObject;

    uint prev = InvalidID;
    uint index = m_uiHeadFreeEntry;
    while (requested != index) {
        blockIndex = index / N;
        offset = index - blockIndex * N;
        block = m_kBlocks[blockIndex];
        entry = &block->m_aEntries[offset];
        prev = index;
        index = entry->m_uiPrev;
    }
    blockIndex = index / N;
    offset = index - blockIndex * N;
    block = m_kBlocks[blockIndex];
    entry = &block->m_aEntries[offset];
    if (index == m_uiHeadFreeEntry) {
        if (m_uiHeadFreeEntry == m_uiTailFreeEntry) m_uiHeadFreeEntry = m_uiTailFreeEntry = InvalidID;
        else m_uiHeadFreeEntry = entry->m_uiPrev;
    } else {
        const uint prevBlockIndex = prev / N;
        const uint prevOffset = prev - prevBlockIndex * N;
        auto* prevBlock = m_kBlocks[prevBlockIndex];
        prevBlock->m_aEntries[prevOffset].m_uiPrev = entry->m_uiPrev;
        if (index == m_uiTailFreeEntry) m_uiTailFreeEntry = prev;
    }
    auto* storage = reinterpret_cast<unsigned char*>(block + 1);
    T* object = reinterpret_cast<T*>(storage + sizeof(T) * offset);
    entry->m_pObject = object;

    LinkEntry(entry, index);

    ::new (object) T();
    ++m_uiCount;
    if (index > m_uiLastIndex) m_uiLastIndex = index;
    return object;
}

// Linux XP2 template RecycledIDContainer.Add
template<class T, unsigned N, unsigned B>
GameCore::IDType RecycledIDContainer<T, N, B>::Add(T** out) {
    if (m_uiHeadFreeEntry == InvalidID) AddBlock();
    const uint index = m_uiHeadFreeEntry;
    if (index != InvalidID) {
    const uint blockIndex = index / N;
    const uint offset = index - blockIndex * N;
    auto* block = m_kBlocks[blockIndex];
    auto* storage = reinterpret_cast<unsigned char*>(block + 1);
    T* object = reinterpret_cast<T*>(storage + sizeof(T) * offset);
    auto& entry = block->m_aEntries[offset];
    entry.m_pObject = object;
    m_uiHeadFreeEntry = entry.m_uiPrev;
    if (m_uiHeadFreeEntry == InvalidID) m_uiTailFreeEntry = InvalidID;

    LinkEntry(&entry, index);

    ::new (object) T();
    ++m_uiCount;
    if (out) *out = object;
    if (index > m_uiLastIndex) m_uiLastIndex = index;
    m_uiCurrentIDBits += 1u << B;
    return m_uiCurrentIDBits | index;
    }
    return InvalidID;
}

// Linux XP2 template RecycledIDContainer.Remove
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::BlockEntry* RecycledIDContainer<T, N, B>::Remove(GameCore::IDType id) {
    BlockEntry* next = nullptr;
    const uint index = id & IndexBitsMask;
    const uint blockIndex = index / N;
    if (blockIndex < m_kBlocks.size()) {
    const uint offset = index - blockIndex * N;
    auto* block = m_kBlocks[blockIndex];
    auto& entry = block->m_aEntries[offset];
    if (entry.m_pObject) {
    entry.m_pObject->~T();
    entry.m_pObject = nullptr;

    if (&entry == m_pTailAllocatedEntry) {
        if (entry.m_kLink.m_pPrev) {
            entry.m_kLink.m_pPrev->m_kLink.m_pNext = nullptr;
            m_pTailAllocatedEntry = entry.m_kLink.m_pPrev;
        } else {
            m_pTailAllocatedEntry = nullptr;
            m_pHeadAllocatedEntry = nullptr;
        }
    } else if (&entry == m_pHeadAllocatedEntry) {
        next = entry.m_kLink.m_pNext;
        entry.m_kLink.m_pNext->m_kLink.m_pPrev = nullptr;
        m_pHeadAllocatedEntry = entry.m_kLink.m_pNext;
    } else {
        next = entry.m_kLink.m_pNext;
        entry.m_kLink.m_pPrev->m_kLink.m_pNext = entry.m_kLink.m_pNext;
        entry.m_kLink.m_pNext->m_kLink.m_pPrev = entry.m_kLink.m_pPrev;
    }
    entry.m_uiPrev = m_uiHeadFreeEntry;
    m_uiHeadFreeEntry = index;
    if (m_uiTailFreeEntry == InvalidID) m_uiTailFreeEntry = index;
    --m_uiCount;
    }
    }
    return next;
}

// Linux XP2 template RecycledIDContainer.Clear
template<class T, unsigned N, unsigned B>
void RecycledIDContainer<T, N, B>::Clear() {
    if (m_kBlocks.size()) {
        m_uiHeadFreeEntry = 0;
        uint index = 0;
        for (auto it = m_kBlocks.begin(); it != m_kBlocks.end(); index += N, ++it) {
            for (uint i = 0; i < N; ++i) {
                auto& entry = (*it)->m_aEntries[i];
                if (entry.m_pObject) {
                    entry.m_pObject->~T();
                    entry.m_pObject = nullptr;
                }
                entry.m_uiPrev = index + i + 1;
            }
        }
        m_uiTailFreeEntry = index - 1;
        m_kBlocks.back()->m_aEntries[N - 1].m_uiPrev = InvalidID;
    } else {
        m_uiHeadFreeEntry = InvalidID;
        m_uiTailFreeEntry = InvalidID;
    }
    m_uiCount = 0;
    m_uiLastIndex = 0;
    m_uiCurrentIDBits = 0;
    m_pHeadAllocatedEntry = nullptr;
    m_pTailAllocatedEntry = nullptr;
}

// Linux XP2 template RecycledIDContainer.Destroy
template<class T, unsigned N, unsigned B>
void RecycledIDContainer<T, N, B>::Destroy() {
    Clear();
    for (auto it = m_kBlocks.begin(); it != m_kBlocks.end(); ++it) Platform::Free(*it);
    m_kBlocks.clear();
    m_uiHeadFreeEntry = m_uiTailFreeEntry = InvalidID;
}

// Linux XP2 RVA 0x2bac900
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::GetIndex(const BlockEntry* entry) {
    if (m_kBlocks.size() > 0) {
        uint first = 0;
        for (auto it = m_kBlocks.begin(); it != m_kBlocks.end(); ++it) {
            const auto* start = (*it)->m_aEntries;
            if (entry >= start && entry < start + N) {
                const uint offset = reinterpret_cast<uintptr_t>(entry) - reinterpret_cast<uintptr_t>(start);
                return first + offset / sizeof(BlockEntry);
            }
            first += N;
        }
    }
    return InvalidID;
}

// Linux XP2 RVA 0x2ba9780
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator RecycledIDContainer<T, N, B>::Remove(iterator& it) {
    if (it.data()) return iterator(Remove(GetIndex(it.data())));
    return iterator(nullptr);
}

// Linux XP2 RVA 0x2ba1810
template<class T, unsigned N, unsigned B>
RecycledIDContainer<T, N, B>::iterator::iterator() {}

// Linux XP2 RVA 0x2d20570
template<class T, unsigned N, unsigned B>
RecycledIDContainer<T, N, B>::iterator::iterator(BlockEntry* entry) : m_pkBlock(entry) {}

// Linux XP2 RVA 0x2d1f9d0
template<class T, unsigned N, unsigned B>
T& RecycledIDContainer<T, N, B>::iterator::operator*() { return *m_pkBlock->m_pObject; }

// Linux XP2 RVA 0x2b0d530
template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::iterator::operator->() { return m_pkBlock->m_pObject; }

// Linux XP2 RVA 0x2ba1820
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator& RecycledIDContainer<T, N, B>::iterator::operator=(const iterator&) = default;

// Linux XP2 RVA 0x2d1f9c0
template<class T, unsigned N, unsigned B>
bool RecycledIDContainer<T, N, B>::iterator::operator!=(const iterator& rhs) {
    return m_pkBlock != rhs.m_pkBlock;
}

template<class T, unsigned N, unsigned B>
bool RecycledIDContainer<T, N, B>::iterator::operator==(const iterator& rhs) {
    return m_pkBlock == rhs.m_pkBlock;
}

// Linux XP2 RVA 0x2ba1830
template<class T, unsigned N, unsigned B>
const typename RecycledIDContainer<T, N, B>::iterator RecycledIDContainer<T, N, B>::iterator::operator++(int) {
    auto old = *this;
    ++*this;
    return old;
}

// Linux XP2 RVA 0x2d1f9e0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator& RecycledIDContainer<T, N, B>::iterator::operator++() {
    m_pkBlock = m_pkBlock->m_kLink.m_pNext;
    return *this;
}

// Linux XP2 RVA 0x2c8f5a0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::BlockEntry* RecycledIDContainer<T, N, B>::iterator::data() const { return m_pkBlock; }

// Linux XP2 RVA 0x2d20550
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator RecycledIDContainer<T, N, B>::Begin() {
    return iterator(m_pHeadAllocatedEntry);
}

// Linux XP2 RVA 0x2d20580
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator RecycledIDContainer<T, N, B>::End() { return iterator(nullptr); }

// Linux XP2 RVA 0x2d1f9a0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator RecycledIDContainer<T, N, B>::begin() { return Begin(); }

// Linux XP2 RVA 0x2d1f9b0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator RecycledIDContainer<T, N, B>::end() { return End(); }

// Linux XP2 RVA 0x2bab1a0
template<class T, unsigned N, unsigned B>
RecycledIDContainer<T, N, B>::const_iterator::const_iterator() {}

// Linux XP2 RVA 0x2d20030
template<class T, unsigned N, unsigned B>
RecycledIDContainer<T, N, B>::const_iterator::const_iterator(const BlockEntry* entry) : m_pkBlock(entry) {}

// Linux XP2 RVA 0x2d1f430
template<class T, unsigned N, unsigned B>
const T& RecycledIDContainer<T, N, B>::const_iterator::operator*() const { return *m_pkBlock->m_pObject; }

// Linux XP2 RVA 0x2ced6a0
template<class T, unsigned N, unsigned B>
const T* RecycledIDContainer<T, N, B>::const_iterator::operator->() const { return m_pkBlock->m_pObject; }

// Linux XP2 RVA 0x2bab1b0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator& RecycledIDContainer<T, N, B>::const_iterator::operator=(const const_iterator&) = default;

// Linux XP2 RVA 0x2d1f400
template<class T, unsigned N, unsigned B>
bool RecycledIDContainer<T, N, B>::const_iterator::operator!=(const const_iterator& rhs) {
    return m_pkBlock != rhs.m_pkBlock;
}

// Linux XP2 RVA 0x21d5cb0
template<class T, unsigned N, unsigned B>
bool RecycledIDContainer<T, N, B>::const_iterator::operator==(const const_iterator& rhs) {
    return m_pkBlock == rhs.m_pkBlock;
}

// Linux XP2 RVA 0x2ae46f0
template<class T, unsigned N, unsigned B>
const typename RecycledIDContainer<T, N, B>::const_iterator RecycledIDContainer<T, N, B>::const_iterator::operator++(int) {
    auto old = *this;
    ++*this;
    return old;
}

// Linux XP2 RVA 0x2d1f440
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator& RecycledIDContainer<T, N, B>::const_iterator::operator++() {
    m_pkBlock = m_pkBlock->m_kLink.m_pNext;
    return *this;
}

// Linux XP2 RVA 0x2c914b0
template<class T, unsigned N, unsigned B>
const typename RecycledIDContainer<T, N, B>::BlockEntry* RecycledIDContainer<T, N, B>::const_iterator::data() const { return m_pkBlock; }

// Linux XP2 RVA 0x2d09510
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator RecycledIDContainer<T, N, B>::Begin() const {
    return const_iterator(m_pHeadAllocatedEntry);
}

// Linux XP2 RVA 0x2d09540
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator RecycledIDContainer<T, N, B>::End() const { return const_iterator(nullptr); }

// Linux XP2 RVA 0x2d0a2d0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator RecycledIDContainer<T, N, B>::begin() const { return Begin(); }

// Linux XP2 RVA 0x294d2f0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator RecycledIDContainer<T, N, B>::cbegin() const { return Begin(); }

// Linux XP2 RVA 0x2d0a2e0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator RecycledIDContainer<T, N, B>::end() const { return End(); }
