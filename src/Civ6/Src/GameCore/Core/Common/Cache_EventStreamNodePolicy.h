#pragma once

#include <EASTL/allocator.h>
#include <EASTL/functional.h>

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

using KeyType = uint;

#include "CivTech/SDKSources/EASTL/EASTL/vector_map.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"

namespace GameCore::Cache {

template<class T, int BLOCK_SIZE>
class KeyedBlockContainer {
    using KeyType = uint;
    using THIS_TYPE = KeyedBlockContainer;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, T *, eastl::less<unsigned int>, eastl::allocator>;
    using ITERABLE_ALLOCATOR = ::Types::CustomIterableBlockAllocator<T, BLOCK_SIZE + 8, ::Platform::StaticHeapAllocator<51, 1005375309>, 8>;
public:
    static const uint INVALID_KEY = 4294967295;
protected:
    ITERABLE_ALLOCATOR m_kAllocator;
    XREF_CONTAINER m_kXRef;
    KeyType m_kNextKey;
    uint m_uiMaxAllocated;
public:
    // XP2 declaration 0x2706d00
    // XP2 declaration 0x270c500
    // XP2 declaration 0x270ecc0
    // XP2 declaration 0x2710af0
    // XP2 declaration 0x27177d0
    // XP2 declaration 0x27263c0
    // XP2 declaration 0x2728f30
    // XP2 declaration 0x2728fb0
    // XP2 declaration 0x273da50
    // XP2 declaration 0x273dad0
    // XP2 declaration 0x273db50
    // XP2 declaration 0x273dbd0
    // XP2 declaration 0x273dc50
    // XP2 declaration 0x273dcd0
    // XP2 declaration 0x2748b90
    // XP2 declaration 0x274d680
    // XP2 declaration 0x274f3e0
    // XP2 declaration 0x274f460
    // XP2 declaration 0x2753330
    // XP2 declaration 0x27533b0
    // XP2 declaration 0x27593e0
    // XP2 declaration 0x275c680
    // XP2 declaration 0x275fdd0
    // XP2 declaration 0x275fe50
    // XP2 declaration 0x2765610
    // XP2 declaration 0x2768800
    // XP2 declaration 0x276b590
    // XP2 declaration 0x27bd430
    // XP2 declaration 0x27bd4b0
    // XP2 declaration 0x27bd530
    // XP2 declaration 0x27bd5b0
    // XP2 declaration 0x27c4f60
    // XP2 declaration 0x27c6af0
    // XP2 declaration 0x27cc750
    // XP2 declaration 0x27cfaa0
    // XP2 declaration 0x27d2bb0
    // XP2 declaration 0x27d2c30
    // XP2 declaration 0x27d2cb0
    // XP2 declaration 0x27d9300
    // XP2 declaration 0x27db310
    // XP2 declaration 0x27dce50
    // XP2 declaration 0x27decb0
    // XP2 declaration 0x27e08d0
    // XP2 declaration 0x27e64d0
    // XP2 declaration 0x27e8db0
    // XP2 declaration 0x27eada0
    // XP2 declaration 0x27ed6b0
    // XP2 declaration 0x27ef3b0
    // XP2 declaration 0x27f1a80
    // XP2 declaration 0x27f6690
    // XP2 declaration 0x27fb5a0
    // XP2 declaration 0x27fd180
    // XP2 declaration 0x27ff9f0
    // XP2 declaration 0x2801a40
    // XP2 declaration 0x2803850
    // XP2 declaration 0x2808520
    // XP2 declaration 0x2809ff0
    // XP2 declaration 0x2815b90
    KeyedBlockContainer();
    void Reserve(uint);
    KeyType Alloc(const T &);
    // XP2 declaration 0x27264d0
    // XP2 declaration 0x27290f0
    // XP2 declaration 0x2729160
    // XP2 declaration 0x273df60
    // XP2 declaration 0x273dfe0
    // XP2 declaration 0x273e050
    // XP2 declaration 0x273e0e0
    // XP2 declaration 0x273e160
    // XP2 declaration 0x273e1d0
    // XP2 declaration 0x27bd790
    // XP2 declaration 0x27bd810
    // XP2 declaration 0x27bd8f0
    // XP2 declaration 0x27bd950
    // XP2 declaration 0x27c5070
    // XP2 declaration 0x27c6cc0
    // XP2 declaration 0x27cfba0
    // XP2 declaration 0x27d2e80
    // XP2 declaration 0x27d2f10
    // XP2 declaration 0x27d2f70
    // XP2 declaration 0x27d9400
    // XP2 declaration 0x27dcf50
    // XP2 declaration 0x27e09d0
    // XP2 declaration 0x27eaea0
    // XP2 declaration 0x27ef470
    // XP2 declaration 0x27f6790
    // XP2 declaration 0x27ffb20
    // XP2 declaration 0x2815c80
    KeyType Alloc(T && x);
    // XP2 declaration 0x2706e20
    // XP2 declaration 0x270c5f0
    // XP2 declaration 0x270edb0
    // XP2 declaration 0x2710be0
    // XP2 declaration 0x27178c0
    // XP2 declaration 0x2748c80
    // XP2 declaration 0x274d770
    // XP2 declaration 0x274f5a0
    // XP2 declaration 0x274f610
    // XP2 declaration 0x27534f0
    // XP2 declaration 0x2753560
    // XP2 declaration 0x27594d0
    // XP2 declaration 0x275c770
    // XP2 declaration 0x275ff90
    // XP2 declaration 0x2760000
    // XP2 declaration 0x2765700
    // XP2 declaration 0x27688f0
    // XP2 declaration 0x276b680
    // XP2 declaration 0x27cc840
    // XP2 declaration 0x27db3c0
    // XP2 declaration 0x27deda0
    // XP2 declaration 0x27e65c0
    // XP2 declaration 0x27e8ea0
    // XP2 declaration 0x27ed7a0
    // XP2 declaration 0x27f1b70
    // XP2 declaration 0x27fb690
    // XP2 declaration 0x27fd270
    // XP2 declaration 0x2801b30
    // XP2 declaration 0x2803940
    // XP2 declaration 0x2808610
    // XP2 declaration 0x280a0e0
    KeyType Alloc();
    // XP2 declaration 0x2706e90
    // XP2 declaration 0x270c660
    // XP2 declaration 0x270ee20
    // XP2 declaration 0x2710c50
    // XP2 declaration 0x2717940
    // XP2 declaration 0x2726550
    // XP2 declaration 0x27291e0
    // XP2 declaration 0x2729240
    // XP2 declaration 0x273e250
    // XP2 declaration 0x273e2c0
    // XP2 declaration 0x273e320
    // XP2 declaration 0x273e380
    // XP2 declaration 0x273e3e0
    // XP2 declaration 0x273e440
    // XP2 declaration 0x2748cf0
    // XP2 declaration 0x274d7e0
    // XP2 declaration 0x274f680
    // XP2 declaration 0x274f6c0
    // XP2 declaration 0x27535d0
    // XP2 declaration 0x2753620
    // XP2 declaration 0x2759540
    // XP2 declaration 0x275c7e0
    // XP2 declaration 0x2760070
    // XP2 declaration 0x27600c0
    // XP2 declaration 0x2765770
    // XP2 declaration 0x2768960
    // XP2 declaration 0x276b6f0
    // XP2 declaration 0x27bd9b0
    // XP2 declaration 0x27bda10
    // XP2 declaration 0x27bda70
    // XP2 declaration 0x27bdaf0
    // XP2 declaration 0x27c50d0
    // XP2 declaration 0x27c6d60
    // XP2 declaration 0x27cc8b0
    // XP2 declaration 0x27cfc20
    // XP2 declaration 0x27d2fd0
    // XP2 declaration 0x27d3030
    // XP2 declaration 0x27d3090
    // XP2 declaration 0x27d9480
    // XP2 declaration 0x27db470
    // XP2 declaration 0x27dcfd0
    // XP2 declaration 0x27dee10
    // XP2 declaration 0x27e0a30
    // XP2 declaration 0x27e6630
    // XP2 declaration 0x27e8f10
    // XP2 declaration 0x27eaf20
    // XP2 declaration 0x27ed810
    // XP2 declaration 0x27ef530
    // XP2 declaration 0x27f1be0
    // XP2 declaration 0x27f6810
    // XP2 declaration 0x27fb700
    // XP2 declaration 0x27fd2e0
    // XP2 declaration 0x27ffbb0
    // XP2 declaration 0x2801ba0
    // XP2 declaration 0x28039b0
    // XP2 declaration 0x2808680
    // XP2 declaration 0x280a150
    // XP2 declaration 0x2815cf0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x2706de0
    // XP2 declaration 0x270c5b0
    // XP2 declaration 0x270ed70
    // XP2 declaration 0x2710ba0
    // XP2 declaration 0x2717880
    // XP2 declaration 0x2726470
    // XP2 declaration 0x2729070
    // XP2 declaration 0x27290b0
    // XP2 declaration 0x273ddd0
    // XP2 declaration 0x273de10
    // XP2 declaration 0x273de50
    // XP2 declaration 0x273de90
    // XP2 declaration 0x273ded0
    // XP2 declaration 0x273df10
    // XP2 declaration 0x2748c40
    // XP2 declaration 0x274d730
    // XP2 declaration 0x274f520
    // XP2 declaration 0x274f560
    // XP2 declaration 0x2753470
    // XP2 declaration 0x27534b0
    // XP2 declaration 0x2759490
    // XP2 declaration 0x275c730
    // XP2 declaration 0x275ff10
    // XP2 declaration 0x275ff50
    // XP2 declaration 0x27656c0
    // XP2 declaration 0x27688b0
    // XP2 declaration 0x276b640
    // XP2 declaration 0x27bd690
    // XP2 declaration 0x27bd6d0
    // XP2 declaration 0x27bd710
    // XP2 declaration 0x27bd750
    // XP2 declaration 0x27c5010
    // XP2 declaration 0x27c6ba0
    // XP2 declaration 0x27cc800
    // XP2 declaration 0x27cfb50
    // XP2 declaration 0x27d2d80
    // XP2 declaration 0x27d2dc0
    // XP2 declaration 0x27d2e00
    // XP2 declaration 0x27d93b0
    // XP2 declaration 0x27db430
    // XP2 declaration 0x27dcf00
    // XP2 declaration 0x27ded60
    // XP2 declaration 0x27e0980
    // XP2 declaration 0x27e6580
    // XP2 declaration 0x27e8e60
    // XP2 declaration 0x27eae50
    // XP2 declaration 0x27ed760
    // XP2 declaration 0x27ef4f0
    // XP2 declaration 0x27f1b30
    // XP2 declaration 0x27f6740
    // XP2 declaration 0x27fb650
    // XP2 declaration 0x27fd230
    // XP2 declaration 0x27ffaa0
    // XP2 declaration 0x2801af0
    // XP2 declaration 0x2803900
    // XP2 declaration 0x28085d0
    // XP2 declaration 0x280a0a0
    // XP2 declaration 0x2815c40
    uint size() const;
    // XP2 declaration 0x2706df0
    // XP2 declaration 0x270c5c0
    // XP2 declaration 0x270ed80
    // XP2 declaration 0x2710bb0
    // XP2 declaration 0x2717890
    // XP2 declaration 0x2726480
    // XP2 declaration 0x2729080
    // XP2 declaration 0x27290c0
    // XP2 declaration 0x273dde0
    // XP2 declaration 0x273de20
    // XP2 declaration 0x273de60
    // XP2 declaration 0x273dea0
    // XP2 declaration 0x273dee0
    // XP2 declaration 0x273df20
    // XP2 declaration 0x2748c50
    // XP2 declaration 0x274d740
    // XP2 declaration 0x274f530
    // XP2 declaration 0x274f570
    // XP2 declaration 0x2753480
    // XP2 declaration 0x27534c0
    // XP2 declaration 0x27594a0
    // XP2 declaration 0x275c740
    // XP2 declaration 0x275ff20
    // XP2 declaration 0x275ff60
    // XP2 declaration 0x27656d0
    // XP2 declaration 0x27688c0
    // XP2 declaration 0x276b650
    // XP2 declaration 0x27bd6a0
    // XP2 declaration 0x27bd6e0
    // XP2 declaration 0x27bd720
    // XP2 declaration 0x27bd760
    // XP2 declaration 0x27c5020
    // XP2 declaration 0x27c6bb0
    // XP2 declaration 0x27cc810
    // XP2 declaration 0x27cfb60
    // XP2 declaration 0x27d2d90
    // XP2 declaration 0x27d2dd0
    // XP2 declaration 0x27d2e10
    // XP2 declaration 0x27d93c0
    // XP2 declaration 0x27db440
    // XP2 declaration 0x27dcf10
    // XP2 declaration 0x27ded70
    // XP2 declaration 0x27e0990
    // XP2 declaration 0x27e6590
    // XP2 declaration 0x27e8e70
    // XP2 declaration 0x27eae60
    // XP2 declaration 0x27ed770
    // XP2 declaration 0x27ef500
    // XP2 declaration 0x27f1b40
    // XP2 declaration 0x27f6750
    // XP2 declaration 0x27fb660
    // XP2 declaration 0x27fd240
    // XP2 declaration 0x27ffab0
    // XP2 declaration 0x2801b00
    // XP2 declaration 0x2803910
    // XP2 declaration 0x28085e0
    // XP2 declaration 0x280a0b0
    // XP2 declaration 0x2815c50
    uint capacity() const;
    // XP2 declaration 0x2706f20
    // XP2 declaration 0x270c6f0
    // XP2 declaration 0x270eeb0
    // XP2 declaration 0x2710ce0
    // XP2 declaration 0x27179d0
    // XP2 declaration 0x2726610
    // XP2 declaration 0x2729350
    // XP2 declaration 0x27293e0
    // XP2 declaration 0x273e680
    // XP2 declaration 0x273e710
    // XP2 declaration 0x273f020
    // XP2 declaration 0x273fa20
    // XP2 declaration 0x2740420
    // XP2 declaration 0x2740e00
    // XP2 declaration 0x2748d90
    // XP2 declaration 0x274d880
    // XP2 declaration 0x274f7a0
    // XP2 declaration 0x274f830
    // XP2 declaration 0x2753700
    // XP2 declaration 0x2753790
    // XP2 declaration 0x27595e0
    // XP2 declaration 0x275c880
    // XP2 declaration 0x27601a0
    // XP2 declaration 0x2760230
    // XP2 declaration 0x2765810
    // XP2 declaration 0x2768a00
    // XP2 declaration 0x276b790
    // XP2 declaration 0x27bdc90
    // XP2 declaration 0x27bdd20
    // XP2 declaration 0x27bddb0
    // XP2 declaration 0x27be420
    // XP2 declaration 0x27c5190
    // XP2 declaration 0x27c6e60
    // XP2 declaration 0x27cc940
    // XP2 declaration 0x27cfcd0
    // XP2 declaration 0x27d31e0
    // XP2 declaration 0x27d3270
    // XP2 declaration 0x27d3300
    // XP2 declaration 0x27d9530
    // XP2 declaration 0x27db500
    // XP2 declaration 0x27dd080
    // XP2 declaration 0x27deea0
    // XP2 declaration 0x27e0ae0
    // XP2 declaration 0x27e66c0
    // XP2 declaration 0x27e8fa0
    // XP2 declaration 0x27eafd0
    // XP2 declaration 0x27ed8a0
    // XP2 declaration 0x27ef5e0
    // XP2 declaration 0x27f1c70
    // XP2 declaration 0x27f68c0
    // XP2 declaration 0x27fb790
    // XP2 declaration 0x27fd370
    // XP2 declaration 0x27ffc60
    // XP2 declaration 0x2801c30
    // XP2 declaration 0x2803a40
    // XP2 declaration 0x2808710
    // XP2 declaration 0x280a1e0
    // XP2 declaration 0x2815db0
    void clear();
    // XP2 declaration 0x2706da0
    // XP2 declaration 0x270c5a0
    // XP2 declaration 0x270ed60
    // XP2 declaration 0x2710b90
    // XP2 declaration 0x2717870
    // XP2 declaration 0x2726460
    // XP2 declaration 0x2729050
    // XP2 declaration 0x2729060
    // XP2 declaration 0x273dd70
    // XP2 declaration 0x273dd80
    // XP2 declaration 0x273dd90
    // XP2 declaration 0x273dda0
    // XP2 declaration 0x273ddb0
    // XP2 declaration 0x273ddc0
    // XP2 declaration 0x2748c30
    // XP2 declaration 0x274d720
    // XP2 declaration 0x274f500
    // XP2 declaration 0x274f510
    // XP2 declaration 0x2753450
    // XP2 declaration 0x2753460
    // XP2 declaration 0x2759480
    // XP2 declaration 0x275c720
    // XP2 declaration 0x275fef0
    // XP2 declaration 0x275ff00
    // XP2 declaration 0x27656b0
    // XP2 declaration 0x27688a0
    // XP2 declaration 0x276b630
    // XP2 declaration 0x27bd650
    // XP2 declaration 0x27bd660
    // XP2 declaration 0x27bd670
    // XP2 declaration 0x27bd680
    // XP2 declaration 0x27c5000
    // XP2 declaration 0x27c6b90
    // XP2 declaration 0x27cc7f0
    // XP2 declaration 0x27cfb40
    // XP2 declaration 0x27d2d50
    // XP2 declaration 0x27d2d60
    // XP2 declaration 0x27d2d70
    // XP2 declaration 0x27d93a0
    // XP2 declaration 0x27db3b0
    // XP2 declaration 0x27dcef0
    // XP2 declaration 0x27ded50
    // XP2 declaration 0x27e0970
    // XP2 declaration 0x27e6570
    // XP2 declaration 0x27e8e50
    // XP2 declaration 0x27eae40
    // XP2 declaration 0x27ed750
    // XP2 declaration 0x27ef450
    // XP2 declaration 0x27f1b20
    // XP2 declaration 0x27f6730
    // XP2 declaration 0x27fb640
    // XP2 declaration 0x27fd220
    // XP2 declaration 0x27ffa90
    // XP2 declaration 0x2801ae0
    // XP2 declaration 0x28038f0
    // XP2 declaration 0x28085c0
    // XP2 declaration 0x280a090
    // XP2 declaration 0x2815c30
    void destroy();
    uint EntrySize() const;
    // XP2 declaration 0x2706e00
    // XP2 declaration 0x270c5d0
    // XP2 declaration 0x270ed90
    // XP2 declaration 0x2710bc0
    // XP2 declaration 0x27178a0
    // XP2 declaration 0x2726490
    // XP2 declaration 0x2729090
    // XP2 declaration 0x27290d0
    // XP2 declaration 0x273ddf0
    // XP2 declaration 0x273de30
    // XP2 declaration 0x273de70
    // XP2 declaration 0x273deb0
    // XP2 declaration 0x273def0
    // XP2 declaration 0x273df30
    // XP2 declaration 0x2748c60
    // XP2 declaration 0x274d750
    // XP2 declaration 0x274f540
    // XP2 declaration 0x274f580
    // XP2 declaration 0x2753490
    // XP2 declaration 0x27534d0
    // XP2 declaration 0x27594b0
    // XP2 declaration 0x275c750
    // XP2 declaration 0x275ff30
    // XP2 declaration 0x275ff70
    // XP2 declaration 0x27656e0
    // XP2 declaration 0x27688d0
    // XP2 declaration 0x276b660
    // XP2 declaration 0x27bd6b0
    // XP2 declaration 0x27bd6f0
    // XP2 declaration 0x27bd730
    // XP2 declaration 0x27bd770
    // XP2 declaration 0x27c5030
    // XP2 declaration 0x27c6bc0
    // XP2 declaration 0x27cc820
    // XP2 declaration 0x27cfb70
    // XP2 declaration 0x27d2da0
    // XP2 declaration 0x27d2de0
    // XP2 declaration 0x27d2e20
    // XP2 declaration 0x27d93d0
    // XP2 declaration 0x27db450
    // XP2 declaration 0x27dcf20
    // XP2 declaration 0x27ded80
    // XP2 declaration 0x27e09a0
    // XP2 declaration 0x27e65a0
    // XP2 declaration 0x27e8e80
    // XP2 declaration 0x27eae70
    // XP2 declaration 0x27ed780
    // XP2 declaration 0x27ef510
    // XP2 declaration 0x27f1b50
    // XP2 declaration 0x27f6760
    // XP2 declaration 0x27fb670
    // XP2 declaration 0x27fd250
    // XP2 declaration 0x27ffac0
    // XP2 declaration 0x2801b10
    // XP2 declaration 0x2803920
    // XP2 declaration 0x28085f0
    // XP2 declaration 0x280a0c0
    // XP2 declaration 0x2815c60
    uint entry_size() const;
    uint MaxAllocated() const;
    // XP2 declaration 0x2706e10
    // XP2 declaration 0x270c5e0
    // XP2 declaration 0x270eda0
    // XP2 declaration 0x2710bd0
    // XP2 declaration 0x27178b0
    // XP2 declaration 0x27264a0
    // XP2 declaration 0x27290a0
    // XP2 declaration 0x27290e0
    // XP2 declaration 0x273de00
    // XP2 declaration 0x273de40
    // XP2 declaration 0x273de80
    // XP2 declaration 0x273dec0
    // XP2 declaration 0x273df00
    // XP2 declaration 0x273df40
    // XP2 declaration 0x2748c70
    // XP2 declaration 0x274d760
    // XP2 declaration 0x274f550
    // XP2 declaration 0x274f590
    // XP2 declaration 0x27534a0
    // XP2 declaration 0x27534e0
    // XP2 declaration 0x27594c0
    // XP2 declaration 0x275c760
    // XP2 declaration 0x275ff40
    // XP2 declaration 0x275ff80
    // XP2 declaration 0x27656f0
    // XP2 declaration 0x27688e0
    // XP2 declaration 0x276b670
    // XP2 declaration 0x27bd6c0
    // XP2 declaration 0x27bd700
    // XP2 declaration 0x27bd740
    // XP2 declaration 0x27bd780
    // XP2 declaration 0x27c5040
    // XP2 declaration 0x27c6bd0
    // XP2 declaration 0x27cc830
    // XP2 declaration 0x27cfb80
    // XP2 declaration 0x27d2db0
    // XP2 declaration 0x27d2df0
    // XP2 declaration 0x27d2e30
    // XP2 declaration 0x27d93e0
    // XP2 declaration 0x27db460
    // XP2 declaration 0x27dcf30
    // XP2 declaration 0x27ded90
    // XP2 declaration 0x27e09b0
    // XP2 declaration 0x27e65b0
    // XP2 declaration 0x27e8e90
    // XP2 declaration 0x27eae80
    // XP2 declaration 0x27ed790
    // XP2 declaration 0x27ef520
    // XP2 declaration 0x27f1b60
    // XP2 declaration 0x27f6770
    // XP2 declaration 0x27fb680
    // XP2 declaration 0x27fd260
    // XP2 declaration 0x27ffad0
    // XP2 declaration 0x2801b20
    // XP2 declaration 0x2803930
    // XP2 declaration 0x2808600
    // XP2 declaration 0x280a0d0
    // XP2 declaration 0x2815c70
    uint max_allocated() const;
    // XP2 declaration 0x2707c40
    // XP2 declaration 0x270d2f0
    // XP2 declaration 0x270fab0
    // XP2 declaration 0x27118e0
    // XP2 declaration 0x2718f50
    // XP2 declaration 0x2727850
    // XP2 declaration 0x272bb70
    // XP2 declaration 0x272bd40
    // XP2 declaration 0x2744d20
    // XP2 declaration 0x2744ef0
    // XP2 declaration 0x27450c0
    // XP2 declaration 0x2745240
    // XP2 declaration 0x27453c0
    // XP2 declaration 0x2745520
    // XP2 declaration 0x2749980
    // XP2 declaration 0x274e480
    // XP2 declaration 0x2750f70
    // XP2 declaration 0x2751180
    // XP2 declaration 0x2754ec0
    // XP2 declaration 0x2755090
    // XP2 declaration 0x275a1e0
    // XP2 declaration 0x275d480
    // XP2 declaration 0x2761980
    // XP2 declaration 0x2761b90
    // XP2 declaration 0x2766410
    // XP2 declaration 0x2769600
    // XP2 declaration 0x276c390
    // XP2 declaration 0x27c13b0
    // XP2 declaration 0x27c1580
    // XP2 declaration 0x27c1770
    // XP2 declaration 0x27c1940
    // XP2 declaration 0x27c5e30
    // XP2 declaration 0x27c8730
    // XP2 declaration 0x27cd560
    // XP2 declaration 0x27d0b20
    // XP2 declaration 0x27d5e30
    // XP2 declaration 0x27d6020
    // XP2 declaration 0x27d61f0
    // XP2 declaration 0x27da500
    // XP2 declaration 0x27dc100
    // XP2 declaration 0x27ddd00
    // XP2 declaration 0x27dfaa0
    // XP2 declaration 0x27e17f0
    // XP2 declaration 0x27e7310
    // XP2 declaration 0x27e9ba0
    // XP2 declaration 0x27ebd20
    // XP2 declaration 0x27ee4c0
    // XP2 declaration 0x27f0280
    // XP2 declaration 0x27f2900
    // XP2 declaration 0x27f7540
    // XP2 declaration 0x27fc390
    // XP2 declaration 0x27fdf60
    // XP2 declaration 0x2800b80
    // XP2 declaration 0x2802830
    // XP2 declaration 0x2804640
    // XP2 declaration 0x2809310
    // XP2 declaration 0x280ade0
    // XP2 declaration 0x28169a0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2707c20
    // XP2 declaration 0x270d2d0
    // XP2 declaration 0x270fa90
    // XP2 declaration 0x27118c0
    // XP2 declaration 0x2718f30
    // XP2 declaration 0x2727830
    // XP2 declaration 0x272bb50
    // XP2 declaration 0x272bd20
    // XP2 declaration 0x2744d00
    // XP2 declaration 0x2744ed0
    // XP2 declaration 0x27450a0
    // XP2 declaration 0x2745220
    // XP2 declaration 0x27453a0
    // XP2 declaration 0x2745500
    // XP2 declaration 0x2749960
    // XP2 declaration 0x274e460
    // XP2 declaration 0x2750f50
    // XP2 declaration 0x2751160
    // XP2 declaration 0x2754ea0
    // XP2 declaration 0x2755070
    // XP2 declaration 0x275a1c0
    // XP2 declaration 0x275d460
    // XP2 declaration 0x2761960
    // XP2 declaration 0x2761b70
    // XP2 declaration 0x27663f0
    // XP2 declaration 0x27695e0
    // XP2 declaration 0x276c370
    // XP2 declaration 0x27c1390
    // XP2 declaration 0x27c1560
    // XP2 declaration 0x27c1750
    // XP2 declaration 0x27c1920
    // XP2 declaration 0x27c5e10
    // XP2 declaration 0x27c8710
    // XP2 declaration 0x27cd540
    // XP2 declaration 0x27d0b00
    // XP2 declaration 0x27d5e10
    // XP2 declaration 0x27d6000
    // XP2 declaration 0x27d61d0
    // XP2 declaration 0x27da4e0
    // XP2 declaration 0x27dc0e0
    // XP2 declaration 0x27ddce0
    // XP2 declaration 0x27dfa80
    // XP2 declaration 0x27e17d0
    // XP2 declaration 0x27e72f0
    // XP2 declaration 0x27e9b80
    // XP2 declaration 0x27ebd00
    // XP2 declaration 0x27ee4a0
    // XP2 declaration 0x27f0260
    // XP2 declaration 0x27f28e0
    // XP2 declaration 0x27f7520
    // XP2 declaration 0x27fc370
    // XP2 declaration 0x27fdf40
    // XP2 declaration 0x2800b60
    // XP2 declaration 0x2802810
    // XP2 declaration 0x2804620
    // XP2 declaration 0x28092f0
    // XP2 declaration 0x280adc0
    // XP2 declaration 0x2816980
    void Free(KeyType key);
    const T * Find(KeyType) const;
    T * Find(KeyType);
    void operator=(const THIS_TYPE &);
    // XP2 declaration 0x2706e70
    // XP2 declaration 0x270c640
    // XP2 declaration 0x270ee00
    // XP2 declaration 0x2710c30
    // XP2 declaration 0x2717910
    // XP2 declaration 0x2726590
    // XP2 declaration 0x2729220
    // XP2 declaration 0x2729280
    // XP2 declaration 0x273e290
    // XP2 declaration 0x273e300
    // XP2 declaration 0x273e360
    // XP2 declaration 0x273e3c0
    // XP2 declaration 0x273e420
    // XP2 declaration 0x273e480
    // XP2 declaration 0x2748cd0
    // XP2 declaration 0x274d7c0
    // XP2 declaration 0x274f5f0
    // XP2 declaration 0x274f660
    // XP2 declaration 0x2753540
    // XP2 declaration 0x27535b0
    // XP2 declaration 0x2759520
    // XP2 declaration 0x275c7c0
    // XP2 declaration 0x275ffe0
    // XP2 declaration 0x2760050
    // XP2 declaration 0x2765750
    // XP2 declaration 0x2768940
    // XP2 declaration 0x276b6d0
    // XP2 declaration 0x27bd9f0
    // XP2 declaration 0x27bda50
    // XP2 declaration 0x27bdab0
    // XP2 declaration 0x27bdb30
    // XP2 declaration 0x27c5110
    // XP2 declaration 0x27c6da0
    // XP2 declaration 0x27cc890
    // XP2 declaration 0x27cfc60
    // XP2 declaration 0x27d3010
    // XP2 declaration 0x27d3070
    // XP2 declaration 0x27d30d0
    // XP2 declaration 0x27d94c0
    // XP2 declaration 0x27db410
    // XP2 declaration 0x27dd010
    // XP2 declaration 0x27dedf0
    // XP2 declaration 0x27e0a70
    // XP2 declaration 0x27e6610
    // XP2 declaration 0x27e8ef0
    // XP2 declaration 0x27eaf60
    // XP2 declaration 0x27ed7f0
    // XP2 declaration 0x27ef570
    // XP2 declaration 0x27f1bc0
    // XP2 declaration 0x27f6850
    // XP2 declaration 0x27fb6e0
    // XP2 declaration 0x27fd2c0
    // XP2 declaration 0x27ffbf0
    // XP2 declaration 0x2801b80
    // XP2 declaration 0x2803990
    // XP2 declaration 0x2808660
    // XP2 declaration 0x280a130
    // XP2 declaration 0x2815d30
    T & operator[](KeyType key);
    const T & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2707c80
    // XP2 declaration 0x270d330
    // XP2 declaration 0x270faf0
    // XP2 declaration 0x2711920
    // XP2 declaration 0x2718f90
    // XP2 declaration 0x2727890
    // XP2 declaration 0x272bbb0
    // XP2 declaration 0x272bd80
    // XP2 declaration 0x2744d60
    // XP2 declaration 0x2744f30
    // XP2 declaration 0x2745100
    // XP2 declaration 0x2745280
    // XP2 declaration 0x2745400
    // XP2 declaration 0x2745560
    // XP2 declaration 0x27499c0
    // XP2 declaration 0x274e4c0
    // XP2 declaration 0x2750fb0
    // XP2 declaration 0x27511c0
    // XP2 declaration 0x2754f00
    // XP2 declaration 0x27550d0
    // XP2 declaration 0x275a220
    // XP2 declaration 0x275d4c0
    // XP2 declaration 0x27619c0
    // XP2 declaration 0x2761bd0
    // XP2 declaration 0x2766450
    // XP2 declaration 0x2769640
    // XP2 declaration 0x276c3d0
    // XP2 declaration 0x27c13f0
    // XP2 declaration 0x27c15c0
    // XP2 declaration 0x27c17b0
    // XP2 declaration 0x27c1980
    // XP2 declaration 0x27c5e70
    // XP2 declaration 0x27c8770
    // XP2 declaration 0x27cd5a0
    // XP2 declaration 0x27d0b60
    // XP2 declaration 0x27d5e70
    // XP2 declaration 0x27d6060
    // XP2 declaration 0x27d6230
    // XP2 declaration 0x27da540
    // XP2 declaration 0x27dc140
    // XP2 declaration 0x27ddd40
    // XP2 declaration 0x27dfae0
    // XP2 declaration 0x27e1830
    // XP2 declaration 0x27e7350
    // XP2 declaration 0x27e9be0
    // XP2 declaration 0x27ebd60
    // XP2 declaration 0x27ee500
    // XP2 declaration 0x27f02c0
    // XP2 declaration 0x27f2940
    // XP2 declaration 0x27f7580
    // XP2 declaration 0x27fc3d0
    // XP2 declaration 0x27fdfa0
    // XP2 declaration 0x2800bc0
    // XP2 declaration 0x2802870
    // XP2 declaration 0x2804680
    // XP2 declaration 0x2809350
    // XP2 declaration 0x280ae20
    // XP2 declaration 0x28169e0
    T * FindAndRemove(KeyType key);
    // XP2 declaration 0x27072a0
    // XP2 declaration 0x270c980
    // XP2 declaration 0x270f140
    // XP2 declaration 0x2710f70
    // XP2 declaration 0x2717c70
    // XP2 declaration 0x2726970
    // XP2 declaration 0x2729ae0
    // XP2 declaration 0x272a290
    // XP2 declaration 0x2741a00
    // XP2 declaration 0x27421b0
    // XP2 declaration 0x27429d0
    // XP2 declaration 0x2743010
    // XP2 declaration 0x2743640
    // XP2 declaration 0x2743bd0
    // XP2 declaration 0x2749020
    // XP2 declaration 0x274db10
    // XP2 declaration 0x274fc60
    // XP2 declaration 0x2750470
    // XP2 declaration 0x2753bc0
    // XP2 declaration 0x27543c0
    // XP2 declaration 0x2759870
    // XP2 declaration 0x275cb10
    // XP2 declaration 0x2760660
    // XP2 declaration 0x2760e70
    // XP2 declaration 0x2765aa0
    // XP2 declaration 0x2768c90
    // XP2 declaration 0x276ba20
    // XP2 declaration 0x27bef80
    // XP2 declaration 0x27bf730
    // XP2 declaration 0x27bff10
    // XP2 declaration 0x27c06b0
    // XP2 declaration 0x27c5430
    // XP2 declaration 0x27c74d0
    // XP2 declaration 0x27ccbd0
    // XP2 declaration 0x27cff70
    // XP2 declaration 0x27d3a70
    // XP2 declaration 0x27d4960
    // XP2 declaration 0x27d5100
    // XP2 declaration 0x27d97d0
    // XP2 declaration 0x27db750
    // XP2 declaration 0x27dd320
    // XP2 declaration 0x27df130
    // XP2 declaration 0x27e0d80
    // XP2 declaration 0x27e6950
    // XP2 declaration 0x27e9230
    // XP2 declaration 0x27eb270
    // XP2 declaration 0x27edb30
    // XP2 declaration 0x27ef840
    // XP2 declaration 0x27f1f00
    // XP2 declaration 0x27f6b60
    // XP2 declaration 0x27fba20
    // XP2 declaration 0x27fd600
    // XP2 declaration 0x27fff70
    // XP2 declaration 0x2801ec0
    // XP2 declaration 0x2803cd0
    // XP2 declaration 0x28089a0
    // XP2 declaration 0x280a470
    // XP2 declaration 0x2816050
    void UpdateMaxAllocated();
public:
    ~KeyedBlockContainer();
};

template<class T>
struct BlockAllocatorEventStreamNodePolicy {
    T data;
    BlockAllocatorEventStreamNodePolicy * pNext;
    bool bDeleted;
    // XP2 declaration 0x2707320
    // XP2 declaration 0x270ca00
    // XP2 declaration 0x270f1c0
    // XP2 declaration 0x2710ff0
    // XP2 declaration 0x2717cf0
    // XP2 declaration 0x27490a0
    // XP2 declaration 0x274db90
    // XP2 declaration 0x274fce0
    // XP2 declaration 0x27504f0
    // XP2 declaration 0x2753c40
    // XP2 declaration 0x2754440
    // XP2 declaration 0x27598f0
    // XP2 declaration 0x275cb90
    // XP2 declaration 0x27606e0
    // XP2 declaration 0x2760ef0
    // XP2 declaration 0x2765b20
    // XP2 declaration 0x2768d10
    // XP2 declaration 0x276baa0
    // XP2 declaration 0x27ccc50
    // XP2 declaration 0x27db7d0
    // XP2 declaration 0x27df1b0
    // XP2 declaration 0x27e69d0
    // XP2 declaration 0x27e92b0
    // XP2 declaration 0x27edbb0
    // XP2 declaration 0x27f1f80
    // XP2 declaration 0x27fbaa0
    // XP2 declaration 0x27fd680
    // XP2 declaration 0x2801f40
    // XP2 declaration 0x2803d50
    // XP2 declaration 0x2808a20
    // XP2 declaration 0x280a4f0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2726520
    // XP2 declaration 0x2729140
    // XP2 declaration 0x27291b0
    // XP2 declaration 0x273dfb0
    // XP2 declaration 0x273e030
    // XP2 declaration 0x273e0a0
    // XP2 declaration 0x273e130
    // XP2 declaration 0x273e1b0
    // XP2 declaration 0x273e220
    // XP2 declaration 0x27bd7e0
    // XP2 declaration 0x27bd940
    // XP2 declaration 0x27c50c0
    // XP2 declaration 0x27c6d10
    // XP2 declaration 0x27cfbf0
    // XP2 declaration 0x27d2ed0
    // XP2 declaration 0x27d2f60
    // XP2 declaration 0x27d2fc0
    // XP2 declaration 0x27d9450
    // XP2 declaration 0x27dcfa0
    // XP2 declaration 0x27e0a20
    // XP2 declaration 0x27eaef0
    // XP2 declaration 0x27ef4c0
    // XP2 declaration 0x27f67e0
    // XP2 declaration 0x27ffb70
    // XP2 declaration 0x2815cd0
    BlockAllocatorEventStreamNodePolicy(const T & x);
    // XP2 declaration 0x27bd860
    // XP2 declaration 0x27bd9a0
    BlockAllocatorEventStreamNodePolicy(T && x);
    // XP2 declaration 0x2707f70
    // XP2 declaration 0x270d730
    // XP2 declaration 0x270fde0
    // XP2 declaration 0x2711c10
    // XP2 declaration 0x27192d0
    // XP2 declaration 0x2727b60
    // XP2 declaration 0x272c030
    // XP2 declaration 0x272c710
    // XP2 declaration 0x273f200
    // XP2 declaration 0x273fc00
    // XP2 declaration 0x27405e0
    // XP2 declaration 0x2740fe0
    // XP2 declaration 0x27457a0
    // XP2 declaration 0x2745e60
    // XP2 declaration 0x2749c50
    // XP2 declaration 0x274e7b0
    // XP2 declaration 0x2751470
    // XP2 declaration 0x2751b30
    // XP2 declaration 0x2755360
    // XP2 declaration 0x2755a20
    // XP2 declaration 0x275a510
    // XP2 declaration 0x275d7b0
    // XP2 declaration 0x2761ec0
    // XP2 declaration 0x27625a0
    // XP2 declaration 0x2766740
    // XP2 declaration 0x2769930
    // XP2 declaration 0x276c6c0
    // XP2 declaration 0x27be5e0
    // XP2 declaration 0x27c1ba0
    // XP2 declaration 0x27c2280
    // XP2 declaration 0x27c2940
    // XP2 declaration 0x27c6100
    // XP2 declaration 0x27c8a40
    // XP2 declaration 0x27cd8a0
    // XP2 declaration 0x27d0e30
    // XP2 declaration 0x27d64e0
    // XP2 declaration 0x27d6ba0
    // XP2 declaration 0x27d7260
    // XP2 declaration 0x27da810
    // XP2 declaration 0x27dc430
    // XP2 declaration 0x27de010
    // XP2 declaration 0x27dfdd0
    // XP2 declaration 0x27e1ac0
    // XP2 declaration 0x27e7640
    // XP2 declaration 0x27e9ed0
    // XP2 declaration 0x27ec030
    // XP2 declaration 0x27ee800
    // XP2 declaration 0x27f0590
    // XP2 declaration 0x27f2c40
    // XP2 declaration 0x27f7850
    // XP2 declaration 0x27fc6c0
    // XP2 declaration 0x27fe230
    // XP2 declaration 0x2800e90
    // XP2 declaration 0x2802b60
    // XP2 declaration 0x2804970
    // XP2 declaration 0x28095e0
    // XP2 declaration 0x280b0b0
    // XP2 declaration 0x2816c70
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2707390
    // XP2 declaration 0x270ca70
    // XP2 declaration 0x270f230
    // XP2 declaration 0x2711060
    // XP2 declaration 0x2717d60
    // XP2 declaration 0x2726a80
    // XP2 declaration 0x2729bc0
    // XP2 declaration 0x272a3a0
    // XP2 declaration 0x273f210
    // XP2 declaration 0x273fc10
    // XP2 declaration 0x27405f0
    // XP2 declaration 0x2740ff0
    // XP2 declaration 0x2741ae0
    // XP2 declaration 0x27422c0
    // XP2 declaration 0x2749110
    // XP2 declaration 0x274dc00
    // XP2 declaration 0x274fd50
    // XP2 declaration 0x2750560
    // XP2 declaration 0x2753cb0
    // XP2 declaration 0x27544b0
    // XP2 declaration 0x2759960
    // XP2 declaration 0x275cc00
    // XP2 declaration 0x2760750
    // XP2 declaration 0x2760f60
    // XP2 declaration 0x2765b90
    // XP2 declaration 0x2768d80
    // XP2 declaration 0x276bb10
    // XP2 declaration 0x27be5f0
    // XP2 declaration 0x27bf060
    // XP2 declaration 0x27bf840
    // XP2 declaration 0x27bfff0
    // XP2 declaration 0x27c5540
    // XP2 declaration 0x27c75f0
    // XP2 declaration 0x27cccc0
    // XP2 declaration 0x27d0090
    // XP2 declaration 0x27d3b90
    // XP2 declaration 0x27d4a40
    // XP2 declaration 0x27d51e0
    // XP2 declaration 0x27d98e0
    // XP2 declaration 0x27db840
    // XP2 declaration 0x27dd430
    // XP2 declaration 0x27df220
    // XP2 declaration 0x27e0ea0
    // XP2 declaration 0x27e6a40
    // XP2 declaration 0x27e9320
    // XP2 declaration 0x27eb390
    // XP2 declaration 0x27edc20
    // XP2 declaration 0x27ef950
    // XP2 declaration 0x27f1ff0
    // XP2 declaration 0x27f6c70
    // XP2 declaration 0x27fbb10
    // XP2 declaration 0x27fd6f0
    // XP2 declaration 0x2800090
    // XP2 declaration 0x2801fb0
    // XP2 declaration 0x2803dc0
    // XP2 declaration 0x2808a90
    // XP2 declaration 0x280a560
    // XP2 declaration 0x2816130
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2707380
    // XP2 declaration 0x270ca60
    // XP2 declaration 0x270f220
    // XP2 declaration 0x2711050
    // XP2 declaration 0x2717d50
    // XP2 declaration 0x2726a70
    // XP2 declaration 0x2729bb0
    // XP2 declaration 0x272a390
    // XP2 declaration 0x2741ad0
    // XP2 declaration 0x27422b0
    // XP2 declaration 0x2742ac0
    // XP2 declaration 0x2743100
    // XP2 declaration 0x2743700
    // XP2 declaration 0x2743cc0
    // XP2 declaration 0x2749100
    // XP2 declaration 0x274dbf0
    // XP2 declaration 0x274fd40
    // XP2 declaration 0x2750550
    // XP2 declaration 0x2753ca0
    // XP2 declaration 0x27544a0
    // XP2 declaration 0x2759950
    // XP2 declaration 0x275cbf0
    // XP2 declaration 0x2760740
    // XP2 declaration 0x2760f50
    // XP2 declaration 0x2765b80
    // XP2 declaration 0x2768d70
    // XP2 declaration 0x276bb00
    // XP2 declaration 0x27bf050
    // XP2 declaration 0x27bf830
    // XP2 declaration 0x27bffe0
    // XP2 declaration 0x27c0770
    // XP2 declaration 0x27c5530
    // XP2 declaration 0x27c75e0
    // XP2 declaration 0x27cccb0
    // XP2 declaration 0x27d0080
    // XP2 declaration 0x27d3b80
    // XP2 declaration 0x27d4a30
    // XP2 declaration 0x27d51d0
    // XP2 declaration 0x27d98d0
    // XP2 declaration 0x27db830
    // XP2 declaration 0x27dd420
    // XP2 declaration 0x27df210
    // XP2 declaration 0x27e0e90
    // XP2 declaration 0x27e6a30
    // XP2 declaration 0x27e9310
    // XP2 declaration 0x27eb380
    // XP2 declaration 0x27edc10
    // XP2 declaration 0x27ef940
    // XP2 declaration 0x27f1fe0
    // XP2 declaration 0x27f6c60
    // XP2 declaration 0x27fbb00
    // XP2 declaration 0x27fd6e0
    // XP2 declaration 0x2800080
    // XP2 declaration 0x2801fa0
    // XP2 declaration 0x2803db0
    // XP2 declaration 0x2808a80
    // XP2 declaration 0x280a550
    // XP2 declaration 0x2816120
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2707410
    // XP2 declaration 0x270caf0
    // XP2 declaration 0x270f2b0
    // XP2 declaration 0x27110e0
    // XP2 declaration 0x2717de0
    // XP2 declaration 0x2726b00
    // XP2 declaration 0x2729c40
    // XP2 declaration 0x272a420
    // XP2 declaration 0x2741b60
    // XP2 declaration 0x2742340
    // XP2 declaration 0x2742b40
    // XP2 declaration 0x2743180
    // XP2 declaration 0x2743780
    // XP2 declaration 0x2743d40
    // XP2 declaration 0x2749190
    // XP2 declaration 0x274dc80
    // XP2 declaration 0x274fdd0
    // XP2 declaration 0x27505e0
    // XP2 declaration 0x2753d30
    // XP2 declaration 0x2754530
    // XP2 declaration 0x27599e0
    // XP2 declaration 0x275cc80
    // XP2 declaration 0x27607d0
    // XP2 declaration 0x2760fe0
    // XP2 declaration 0x2765c10
    // XP2 declaration 0x2768e00
    // XP2 declaration 0x276bb90
    // XP2 declaration 0x27bf0e0
    // XP2 declaration 0x27bf8c0
    // XP2 declaration 0x27c0070
    // XP2 declaration 0x27c07f0
    // XP2 declaration 0x27c55c0
    // XP2 declaration 0x27c7670
    // XP2 declaration 0x27ccd40
    // XP2 declaration 0x27d0110
    // XP2 declaration 0x27d3c10
    // XP2 declaration 0x27d4ac0
    // XP2 declaration 0x27d5260
    // XP2 declaration 0x27d9960
    // XP2 declaration 0x27db8c0
    // XP2 declaration 0x27dd4b0
    // XP2 declaration 0x27df2a0
    // XP2 declaration 0x27e0f20
    // XP2 declaration 0x27e6ac0
    // XP2 declaration 0x27e93a0
    // XP2 declaration 0x27eb410
    // XP2 declaration 0x27edca0
    // XP2 declaration 0x27ef9d0
    // XP2 declaration 0x27f2070
    // XP2 declaration 0x27f6cf0
    // XP2 declaration 0x27fbb90
    // XP2 declaration 0x27fd770
    // XP2 declaration 0x2800110
    // XP2 declaration 0x2802030
    // XP2 declaration 0x2803e40
    // XP2 declaration 0x2808b10
    // XP2 declaration 0x280a5e0
    // XP2 declaration 0x28161b0
    BlockAllocatorEventStreamNodePolicy * ALLOC_GetNext() const;
    // XP2 declaration 0x2707450
    // XP2 declaration 0x270cb00
    // XP2 declaration 0x270f2c0
    // XP2 declaration 0x27110f0
    // XP2 declaration 0x2717df0
    // XP2 declaration 0x2726b10
    // XP2 declaration 0x2729c50
    // XP2 declaration 0x272a430
    // XP2 declaration 0x273f220
    // XP2 declaration 0x273fc20
    // XP2 declaration 0x2740600
    // XP2 declaration 0x2741000
    // XP2 declaration 0x2741b70
    // XP2 declaration 0x2742350
    // XP2 declaration 0x27491a0
    // XP2 declaration 0x274dc90
    // XP2 declaration 0x274fde0
    // XP2 declaration 0x27505f0
    // XP2 declaration 0x2753d40
    // XP2 declaration 0x2754540
    // XP2 declaration 0x27599f0
    // XP2 declaration 0x275cc90
    // XP2 declaration 0x27607e0
    // XP2 declaration 0x2760ff0
    // XP2 declaration 0x2765c20
    // XP2 declaration 0x2768e10
    // XP2 declaration 0x276bba0
    // XP2 declaration 0x27be600
    // XP2 declaration 0x27bf0f0
    // XP2 declaration 0x27bf8d0
    // XP2 declaration 0x27c0080
    // XP2 declaration 0x27c55d0
    // XP2 declaration 0x27c7680
    // XP2 declaration 0x27ccd50
    // XP2 declaration 0x27d0120
    // XP2 declaration 0x27d3c20
    // XP2 declaration 0x27d4ad0
    // XP2 declaration 0x27d5270
    // XP2 declaration 0x27d9970
    // XP2 declaration 0x27db8d0
    // XP2 declaration 0x27dd4c0
    // XP2 declaration 0x27df2b0
    // XP2 declaration 0x27e0f30
    // XP2 declaration 0x27e6ad0
    // XP2 declaration 0x27e93b0
    // XP2 declaration 0x27eb420
    // XP2 declaration 0x27edcb0
    // XP2 declaration 0x27ef9e0
    // XP2 declaration 0x27f2080
    // XP2 declaration 0x27f6d00
    // XP2 declaration 0x27fbba0
    // XP2 declaration 0x27fd780
    // XP2 declaration 0x2800120
    // XP2 declaration 0x2802040
    // XP2 declaration 0x2803e50
    // XP2 declaration 0x2808b20
    // XP2 declaration 0x280a5f0
    // XP2 declaration 0x28161c0
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy * pElement);
};

} // namespace GameCore::Cache

#include <utility>

namespace GameCore::Cache {

// Linux XP2 template KeyedBlockContainer.constructor
template<class T, int N>
KeyedBlockContainer<T, N>::KeyedBlockContainer()
    : m_kAllocator({}), m_kNextKey(0), m_uiMaxAllocated(0) {}

// Linux XP2 template KeyedBlockContainer.destructor
template<class T, int N>
KeyedBlockContainer<T, N>::~KeyedBlockContainer() = default;

// Linux XP2 template KeyedBlockContainer.Alloc
template<class T, int N>
uint KeyedBlockContainer<T, N>::Alloc() {
    KeyType key = INVALID_KEY;
    T* slot = m_kAllocator.Alloc();
    if (slot) {
        m_kXRef[m_kNextKey] = slot;
        key = m_kNextKey++;
        UpdateMaxAllocated();
    }
    return key;
}

// Linux XP2 template KeyedBlockContainer.AllocMove
template<class T, int N>
uint KeyedBlockContainer<T, N>::Alloc(T&& x) {
    KeyType key = INVALID_KEY;
    T* slot = m_kAllocator.Alloc(std::move(x));
    if (slot) {
        m_kXRef[m_kNextKey] = slot;
        key = m_kNextKey++;
        UpdateMaxAllocated();
    }
    return key;
}

// Linux XP2 template KeyedBlockContainer.is_element_valid
template<class T, int N>
bool KeyedBlockContainer<T, N>::is_element_valid(KeyType key) const {
    return m_kXRef.find(key) != m_kXRef.end();
}

// Linux XP2 template KeyedBlockContainer.size
template<class T, int N>
uint KeyedBlockContainer<T, N>::size() const {
    return m_kAllocator.size();
}

// Linux XP2 template KeyedBlockContainer.capacity
template<class T, int N>
uint KeyedBlockContainer<T, N>::capacity() const {
    return m_kAllocator.Capacity();
}

// Linux XP2 template KeyedBlockContainer.clear
template<class T, int N>
void KeyedBlockContainer<T, N>::clear() {
    m_kAllocator.Clear();
    m_kXRef.clear();
    m_kXRef = XREF_CONTAINER();
    m_kNextKey = 0;
    m_uiMaxAllocated = 0;
}

// Linux XP2 template KeyedBlockContainer.destroy
template<class T, int N>
void KeyedBlockContainer<T, N>::destroy() {
    clear();
}

// Linux XP2 template KeyedBlockContainer.entry_size
template<class T, int N>
uint KeyedBlockContainer<T, N>::entry_size() const {
    return sizeof(T);
}

// Linux XP2 template KeyedBlockContainer.max_allocated
template<class T, int N>
uint KeyedBlockContainer<T, N>::max_allocated() const {
    return m_uiMaxAllocated;
}

// Linux XP2 template KeyedBlockContainer.max_reserve
template<class T, int N>
void KeyedBlockContainer<T, N>::max_reserve(uint limit) {
    if (size()) return;
    if (limit) (void)capacity();
    else destroy();
}

// Linux XP2 template KeyedBlockContainer.Free
template<class T, int N>
void KeyedBlockContainer<T, N>::Free(KeyType key) {
    if (auto* slot = FindAndRemove(key)) m_kAllocator.Free(slot);
}

// Linux XP2 template KeyedBlockContainer.index
template<class T, int N>
T& KeyedBlockContainer<T, N>::operator[](KeyType key) {
    return *m_kXRef.find(key)->second;
}

// Linux XP2 template KeyedBlockContainer.FindAndRemove
template<class T, int N>
T* KeyedBlockContainer<T, N>::FindAndRemove(KeyType key) {
    auto found = m_kXRef.find(key);
    if (found != m_kXRef.end()) {
        T* slot = found->second;
        m_kXRef.erase(found);
        return slot;
    }
    return nullptr;
}

// Linux XP2 template KeyedBlockContainer.UpdateMaxAllocated
template<class T, int N>
void KeyedBlockContainer<T, N>::UpdateMaxAllocated() {
    const auto count = size();
    if (count > m_uiMaxAllocated) m_uiMaxAllocated = count;
}

} // namespace GameCore::Cache

#include <utility>

namespace GameCore::Cache {

// Linux XP2 template CacheNode.default
template<class T>
BlockAllocatorEventStreamNodePolicy<T>::BlockAllocatorEventStreamNodePolicy() {}

// Linux XP2 template CacheNode.copyData
template<class T>
BlockAllocatorEventStreamNodePolicy<T>::BlockAllocatorEventStreamNodePolicy(const T& x)
    : data(x) {}

// Linux XP2 template CacheNode.moveData
template<class T>
BlockAllocatorEventStreamNodePolicy<T>::BlockAllocatorEventStreamNodePolicy(T&& x)
    : data(std::move(x)) {}

// Linux XP2 template CacheNode.move
// Implicit member of the generated class.

// Linux XP2 template CacheNode.destructor
// Implicit member of the generated class.

// Linux XP2 template CacheNode.ALLOC_GetDeleted
template<class T>
bool BlockAllocatorEventStreamNodePolicy<T>::ALLOC_GetDeleted() const {
    return bDeleted;
}

// Linux XP2 template CacheNode.ALLOC_SetDeleted
template<class T>
void BlockAllocatorEventStreamNodePolicy<T>::ALLOC_SetDeleted(bool deleted) {
    bDeleted = deleted;
}

// Linux XP2 template CacheNode.ALLOC_GetNext
template<class T>
BlockAllocatorEventStreamNodePolicy<T>* BlockAllocatorEventStreamNodePolicy<T>::ALLOC_GetNext() const {
    return pNext;
}

// Linux XP2 template CacheNode.ALLOC_SetNext
template<class T>
void BlockAllocatorEventStreamNodePolicy<T>::ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy* next) {
    pNext = next;
}

// Linux XP2 template CacheNode.ALLOC_InitializeBlockElement
template<class T>
void BlockAllocatorEventStreamNodePolicy<T>::ALLOC_InitializeBlockElement() {
    bDeleted = true;
}

} // namespace GameCore::Cache
