#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/IDType.hpp"
#include "uint.hpp"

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
        ::Serialization::OStream&, const RecycledIDContainer&);
    friend ::Serialization::IStream& ::Serialization::operator>> <>(
        ::Serialization::IStream&, RecycledIDContainer&);
public:
    class const_iterator;
private:
    struct BlockEntry;
    struct BlockHeader;
public:
    class iterator;
private:
    enum Bits { IndexBitsMask = 65535, IDCycleBits = IndexBitsTotal, InvalidID = -1, };
    using BlockArray = eastl::vector<RecycledIDContainer::BlockHeader *, eastl::allocator>;
public:
    class const_iterator {
    protected:
        const RecycledIDContainer::BlockEntry * m_pkBlock;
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
        const_iterator(const RecycledIDContainer::BlockEntry * pkBlock);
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
        RecycledIDContainer::const_iterator & operator=(const RecycledIDContainer::const_iterator & rhs);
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
        bool operator!=(const RecycledIDContainer::const_iterator & rhs);
        // XP2 declaration 0x21d5cb0
        bool operator==(const RecycledIDContainer::const_iterator & rhs);
        // XP2 declaration 0x20e0740
        // XP2 declaration 0x24236b0
        // XP2 declaration 0x2428080
        // XP2 declaration 0x2ae46f0
        const RecycledIDContainer::const_iterator operator++(int notused);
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
        RecycledIDContainer::const_iterator & operator++();
        // XP2 declaration 0x2c0d7f0
        // XP2 declaration 0x2c8f5f0
        // XP2 declaration 0x2c914b0
        const RecycledIDContainer::BlockEntry * data() const;
    };
private:
    struct BlockEntry {
        struct Link;
        T * m_pObject;
        struct Link {
            RecycledIDContainer::BlockEntry * m_pPrev;
            RecycledIDContainer::BlockEntry * m_pNext;
        };
        union {
            RecycledIDContainer::BlockEntry::Link m_kLink;
            uint m_uiPrev;
        };
    };
    struct BlockHeader {
        RecycledIDContainer::BlockEntry m_aEntries[InstancesPerBlock];
    };
public:
    class iterator {
    protected:
        RecycledIDContainer::BlockEntry * m_pkBlock;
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
        iterator(RecycledIDContainer::BlockEntry * pkBlock);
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
        RecycledIDContainer::iterator & operator=(const RecycledIDContainer::iterator & rhs);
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
        bool operator!=(const RecycledIDContainer::iterator & rhs);
        bool operator==(const RecycledIDContainer::iterator &);
        // XP2 declaration 0x2a17b40
        // XP2 declaration 0x2ae46d0
        // XP2 declaration 0x2ba1830
        const RecycledIDContainer::iterator operator++(int notused);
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
        RecycledIDContainer::iterator & operator++();
        // XP2 declaration 0x2026ed0
        // XP2 declaration 0x2bac8f0
        // XP2 declaration 0x2c8d7a0
        // XP2 declaration 0x2c8f5a0
        RecycledIDContainer::BlockEntry * data() const;
    };
protected:
    RecycledIDContainer::BlockArray m_kBlocks;
    uint m_uiCount;
    uint m_uiLastIndex;
    uint m_uiCurrentIDBits;
    uint m_uiHeadFreeEntry;
    uint m_uiTailFreeEntry;
    RecycledIDContainer::BlockEntry * m_pHeadAllocatedEntry;
    RecycledIDContainer::BlockEntry * m_pTailAllocatedEntry;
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
    RecycledIDContainer::BlockEntry & GetBlockEntry(GameCore::IDType id);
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
    RecycledIDContainer::BlockEntry * Remove(GameCore::IDType id);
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
    uint GetIndex(const RecycledIDContainer::BlockEntry * pkEntry);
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
    RecycledIDContainer::iterator Remove(RecycledIDContainer::iterator & itr);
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
    RecycledIDContainer::iterator Begin();
    // XP2 declaration 0x1fd0570
    // XP2 declaration 0x1fe70b0
    // XP2 declaration 0x20a9110
    // XP2 declaration 0x214ea80
    // XP2 declaration 0x26e5630
    // XP2 declaration 0x2cedc90
    // XP2 declaration 0x2d07190
    // XP2 declaration 0x2d0a2b0
    // XP2 declaration 0x2d1f9a0
    RecycledIDContainer::iterator begin();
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
    RecycledIDContainer::const_iterator Begin() const;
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
    RecycledIDContainer::const_iterator begin() const;
    // XP2 declaration 0x294d2f0
    RecycledIDContainer::const_iterator cbegin() const;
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
    RecycledIDContainer::iterator End();
    // XP2 declaration 0x1fd0580
    // XP2 declaration 0x1fe70f0
    // XP2 declaration 0x20a9150
    // XP2 declaration 0x214ea90
    // XP2 declaration 0x26e5640
    // XP2 declaration 0x2cedca0
    // XP2 declaration 0x2d071a0
    // XP2 declaration 0x2d0a2c0
    // XP2 declaration 0x2d1f9b0
    RecycledIDContainer::iterator end();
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
    RecycledIDContainer::const_iterator End() const;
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
    RecycledIDContainer::const_iterator end() const;
    RecycledIDContainer::const_iterator cend() const;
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
