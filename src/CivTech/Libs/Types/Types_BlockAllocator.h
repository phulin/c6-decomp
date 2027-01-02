#pragma once

#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace Types {

template<class T, int BLOCK_BYTES, class mem_hook, int T_ALIGN>
struct CustomBlockAllocator {
    struct Node;
    using value_type = T;
    struct Node : public ::Types::StaticArray<T, (BLOCK_BYTES - 8) / sizeof(T)> {
        Node * pNextNode;
    };
protected:
    unsigned int m_nElements;
    unsigned int m_nCapacityInBlocks;
    Node * m_pHead;
    value_type * m_pEmptyListHead;
    mem_hook m_kMemHook;
public:
    static void TEMPFN_Invalid_BLOCK_BYTES();
protected:
    static void TEMPFN_Invalid_NodeSize();
    bool ValidatePointer(value_type *);
    // XP2 declaration 0x27073a0
    // XP2 declaration 0x270ca80
    // XP2 declaration 0x270f240
    // XP2 declaration 0x2711070
    // XP2 declaration 0x2717d70
    // XP2 declaration 0x2726a90
    // XP2 declaration 0x2729bd0
    // XP2 declaration 0x272a3b0
    // XP2 declaration 0x2741af0
    // XP2 declaration 0x27422d0
    // XP2 declaration 0x2742ad0
    // XP2 declaration 0x2743110
    // XP2 declaration 0x2743710
    // XP2 declaration 0x2743cd0
    // XP2 declaration 0x2749120
    // XP2 declaration 0x274dc10
    // XP2 declaration 0x274fd60
    // XP2 declaration 0x2750570
    // XP2 declaration 0x2753cc0
    // XP2 declaration 0x27544c0
    // XP2 declaration 0x2759970
    // XP2 declaration 0x275cc10
    // XP2 declaration 0x2760760
    // XP2 declaration 0x2760f70
    // XP2 declaration 0x2765ba0
    // XP2 declaration 0x2768d90
    // XP2 declaration 0x276bb20
    // XP2 declaration 0x27bf070
    // XP2 declaration 0x27bf850
    // XP2 declaration 0x27c0000
    // XP2 declaration 0x27c0780
    // XP2 declaration 0x27c5550
    // XP2 declaration 0x27c7600
    // XP2 declaration 0x27cccd0
    // XP2 declaration 0x27d00a0
    // XP2 declaration 0x27d3ba0
    // XP2 declaration 0x27d4a50
    // XP2 declaration 0x27d51f0
    // XP2 declaration 0x27d98f0
    // XP2 declaration 0x27db850
    // XP2 declaration 0x27dd440
    // XP2 declaration 0x27df230
    // XP2 declaration 0x27e0eb0
    // XP2 declaration 0x27e6a50
    // XP2 declaration 0x27e9330
    // XP2 declaration 0x27eb3a0
    // XP2 declaration 0x27edc30
    // XP2 declaration 0x27ef960
    // XP2 declaration 0x27f2000
    // XP2 declaration 0x27f6c80
    // XP2 declaration 0x27fbb20
    // XP2 declaration 0x27fd700
    // XP2 declaration 0x28000a0
    // XP2 declaration 0x2801fc0
    // XP2 declaration 0x2803dd0
    // XP2 declaration 0x2808aa0
    // XP2 declaration 0x280a570
    // XP2 declaration 0x2816140
    // XP2 declaration 0x2a4f320
    // XP2 declaration 0x2bfe4c0
    void AllocateNewBlock();
public:
    // XP2 declaration 0x2707150
    // XP2 declaration 0x270c890
    // XP2 declaration 0x270f050
    // XP2 declaration 0x2710e80
    // XP2 declaration 0x2717b80
    // XP2 declaration 0x2726870
    // XP2 declaration 0x2729920
    // XP2 declaration 0x27299b0
    // XP2 declaration 0x273ed00
    // XP2 declaration 0x273ed90
    // XP2 declaration 0x273ee20
    // XP2 declaration 0x273eeb0
    // XP2 declaration 0x273ef40
    // XP2 declaration 0x273efd0
    // XP2 declaration 0x2748f30
    // XP2 declaration 0x274da20
    // XP2 declaration 0x274faa0
    // XP2 declaration 0x274fb30
    // XP2 declaration 0x2753a00
    // XP2 declaration 0x2753a90
    // XP2 declaration 0x2759780
    // XP2 declaration 0x275ca20
    // XP2 declaration 0x27604a0
    // XP2 declaration 0x2760530
    // XP2 declaration 0x27659b0
    // XP2 declaration 0x2768ba0
    // XP2 declaration 0x276b930
    // XP2 declaration 0x27be220
    // XP2 declaration 0x27be2b0
    // XP2 declaration 0x27be340
    // XP2 declaration 0x27be3d0
    // XP2 declaration 0x27c5330
    // XP2 declaration 0x27c7170
    // XP2 declaration 0x27ccae0
    // XP2 declaration 0x27cfe70
    // XP2 declaration 0x27d37d0
    // XP2 declaration 0x27d3860
    // XP2 declaration 0x27d38f0
    // XP2 declaration 0x27d96d0
    // XP2 declaration 0x27db6a0
    // XP2 declaration 0x27dd220
    // XP2 declaration 0x27df040
    // XP2 declaration 0x27e0c80
    // XP2 declaration 0x27e6860
    // XP2 declaration 0x27e9140
    // XP2 declaration 0x27eb170
    // XP2 declaration 0x27eda40
    // XP2 declaration 0x27ef780
    // XP2 declaration 0x27f1e10
    // XP2 declaration 0x27f6a60
    // XP2 declaration 0x27fb930
    // XP2 declaration 0x27fd510
    // XP2 declaration 0x27ffe70
    // XP2 declaration 0x2801dd0
    // XP2 declaration 0x2803be0
    // XP2 declaration 0x28088b0
    // XP2 declaration 0x280a380
    // XP2 declaration 0x2815f50
    // XP2 declaration 0x2a4f440
    // XP2 declaration 0x2c03970
    CustomBlockAllocator(mem_hook kMemHook);
    void SetMemHook(mem_hook);
    // XP2 declaration 0x2707030
    // XP2 declaration 0x270c790
    // XP2 declaration 0x270ef50
    // XP2 declaration 0x2710d80
    // XP2 declaration 0x2717a80
    // XP2 declaration 0x27266b0
    // XP2 declaration 0x2729480
    // XP2 declaration 0x2729550
    // XP2 declaration 0x273e7b0
    // XP2 declaration 0x273e880
    // XP2 declaration 0x273e950
    // XP2 declaration 0x273ea20
    // XP2 declaration 0x273eaf0
    // XP2 declaration 0x273ebc0
    // XP2 declaration 0x2748e30
    // XP2 declaration 0x274d920
    // XP2 declaration 0x274f8d0
    // XP2 declaration 0x274f9a0
    // XP2 declaration 0x2753830
    // XP2 declaration 0x2753900
    // XP2 declaration 0x2759680
    // XP2 declaration 0x275c920
    // XP2 declaration 0x27602d0
    // XP2 declaration 0x27603a0
    // XP2 declaration 0x27658b0
    // XP2 declaration 0x2768aa0
    // XP2 declaration 0x276b830
    // XP2 declaration 0x27bde90
    // XP2 declaration 0x27bdf60
    // XP2 declaration 0x27be030
    // XP2 declaration 0x27be100
    // XP2 declaration 0x27c5230
    // XP2 declaration 0x27c6f00
    // XP2 declaration 0x27cc9e0
    // XP2 declaration 0x27cfd70
    // XP2 declaration 0x27d33b0
    // XP2 declaration 0x27d3480
    // XP2 declaration 0x27d3550
    // XP2 declaration 0x27d95d0
    // XP2 declaration 0x27db5a0
    // XP2 declaration 0x27dd120
    // XP2 declaration 0x27def40
    // XP2 declaration 0x27e0b80
    // XP2 declaration 0x27e6760
    // XP2 declaration 0x27e9040
    // XP2 declaration 0x27eb070
    // XP2 declaration 0x27ed940
    // XP2 declaration 0x27ef680
    // XP2 declaration 0x27f1d10
    // XP2 declaration 0x27f6960
    // XP2 declaration 0x27fb830
    // XP2 declaration 0x27fd410
    // XP2 declaration 0x27ffd30
    // XP2 declaration 0x2801cd0
    // XP2 declaration 0x2803ae0
    // XP2 declaration 0x28087b0
    // XP2 declaration 0x280a280
    // XP2 declaration 0x2815e50
    // XP2 declaration 0x2a4ef40
    // XP2 declaration 0x2bfd4e0
    ~CustomBlockAllocator();
    static unsigned int BlockSizeInBytes();
    // XP2 declaration 0x2707230
    // XP2 declaration 0x270c910
    // XP2 declaration 0x270f0d0
    // XP2 declaration 0x2710f00
    // XP2 declaration 0x2717c00
    // XP2 declaration 0x27268f0
    // XP2 declaration 0x2729a30
    // XP2 declaration 0x2729a70
    // XP2 declaration 0x2741830
    // XP2 declaration 0x2741870
    // XP2 declaration 0x27418b0
    // XP2 declaration 0x27418f0
    // XP2 declaration 0x2741930
    // XP2 declaration 0x2741970
    // XP2 declaration 0x2748fb0
    // XP2 declaration 0x274daa0
    // XP2 declaration 0x274fbb0
    // XP2 declaration 0x274fbf0
    // XP2 declaration 0x2753b10
    // XP2 declaration 0x2753b50
    // XP2 declaration 0x2759800
    // XP2 declaration 0x275caa0
    // XP2 declaration 0x27605b0
    // XP2 declaration 0x27605f0
    // XP2 declaration 0x2765a30
    // XP2 declaration 0x2768c20
    // XP2 declaration 0x276b9b0
    // XP2 declaration 0x27bee30
    // XP2 declaration 0x27bee70
    // XP2 declaration 0x27beeb0
    // XP2 declaration 0x27beef0
    // XP2 declaration 0x27c53b0
    // XP2 declaration 0x27c71f0
    // XP2 declaration 0x27ccb60
    // XP2 declaration 0x27cfef0
    // XP2 declaration 0x27d3970
    // XP2 declaration 0x27d39b0
    // XP2 declaration 0x27d39f0
    // XP2 declaration 0x27d9750
    // XP2 declaration 0x27dbf30
    // XP2 declaration 0x27dd2a0
    // XP2 declaration 0x27df0c0
    // XP2 declaration 0x27e0d00
    // XP2 declaration 0x27e68e0
    // XP2 declaration 0x27e91c0
    // XP2 declaration 0x27eb1f0
    // XP2 declaration 0x27edac0
    // XP2 declaration 0x27f0060
    // XP2 declaration 0x27f1e90
    // XP2 declaration 0x27f6ae0
    // XP2 declaration 0x27fb9b0
    // XP2 declaration 0x27fd590
    // XP2 declaration 0x27ffef0
    // XP2 declaration 0x2801e50
    // XP2 declaration 0x2803c60
    // XP2 declaration 0x2808930
    // XP2 declaration 0x280a400
    // XP2 declaration 0x2815fd0
    static unsigned int ElementsPerBlock();
    void Reserve(const uint);
    // XP2 declaration 0x2707220
    // XP2 declaration 0x270c900
    // XP2 declaration 0x270f0c0
    // XP2 declaration 0x2710ef0
    // XP2 declaration 0x2717bf0
    // XP2 declaration 0x27268e0
    // XP2 declaration 0x2729a20
    // XP2 declaration 0x2729a60
    // XP2 declaration 0x2741820
    // XP2 declaration 0x2741860
    // XP2 declaration 0x27418a0
    // XP2 declaration 0x27418e0
    // XP2 declaration 0x2741920
    // XP2 declaration 0x2741960
    // XP2 declaration 0x2748fa0
    // XP2 declaration 0x274da90
    // XP2 declaration 0x274fba0
    // XP2 declaration 0x274fbe0
    // XP2 declaration 0x2753b00
    // XP2 declaration 0x2753b40
    // XP2 declaration 0x27597f0
    // XP2 declaration 0x275ca90
    // XP2 declaration 0x27605a0
    // XP2 declaration 0x27605e0
    // XP2 declaration 0x2765a20
    // XP2 declaration 0x2768c10
    // XP2 declaration 0x276b9a0
    // XP2 declaration 0x27bee20
    // XP2 declaration 0x27bee60
    // XP2 declaration 0x27beea0
    // XP2 declaration 0x27beee0
    // XP2 declaration 0x27c53a0
    // XP2 declaration 0x27c71e0
    // XP2 declaration 0x27ccb50
    // XP2 declaration 0x27cfee0
    // XP2 declaration 0x27d3960
    // XP2 declaration 0x27d39a0
    // XP2 declaration 0x27d39e0
    // XP2 declaration 0x27d9740
    // XP2 declaration 0x27dbf20
    // XP2 declaration 0x27dd290
    // XP2 declaration 0x27df0b0
    // XP2 declaration 0x27e0cf0
    // XP2 declaration 0x27e68d0
    // XP2 declaration 0x27e91b0
    // XP2 declaration 0x27eb1e0
    // XP2 declaration 0x27edab0
    // XP2 declaration 0x27f0050
    // XP2 declaration 0x27f1e80
    // XP2 declaration 0x27f6ad0
    // XP2 declaration 0x27fb9a0
    // XP2 declaration 0x27fd580
    // XP2 declaration 0x27ffee0
    // XP2 declaration 0x2801e40
    // XP2 declaration 0x2803c50
    // XP2 declaration 0x2808920
    // XP2 declaration 0x280a3f0
    // XP2 declaration 0x2815fc0
    uint Capacity() const;
    value_type * Alloc(const value_type &);
    value_type * Alloc();
    // XP2 declaration 0x2707330
    // XP2 declaration 0x270ca10
    // XP2 declaration 0x270f1d0
    // XP2 declaration 0x2711000
    // XP2 declaration 0x2717d00
    // XP2 declaration 0x2726a20
    // XP2 declaration 0x2729b60
    // XP2 declaration 0x272a340
    // XP2 declaration 0x2741a80
    // XP2 declaration 0x2742260
    // XP2 declaration 0x2742a80
    // XP2 declaration 0x27430c0
    // XP2 declaration 0x27436c0
    // XP2 declaration 0x2743c80
    // XP2 declaration 0x27490b0
    // XP2 declaration 0x274dba0
    // XP2 declaration 0x274fcf0
    // XP2 declaration 0x2750500
    // XP2 declaration 0x2753c50
    // XP2 declaration 0x2754450
    // XP2 declaration 0x2759900
    // XP2 declaration 0x275cba0
    // XP2 declaration 0x27606f0
    // XP2 declaration 0x2760f00
    // XP2 declaration 0x2765b30
    // XP2 declaration 0x2768d20
    // XP2 declaration 0x276bab0
    // XP2 declaration 0x27bf000
    // XP2 declaration 0x27bf7e0
    // XP2 declaration 0x27bff90
    // XP2 declaration 0x27c0730
    // XP2 declaration 0x27c54e0
    // XP2 declaration 0x27c7590
    // XP2 declaration 0x27ccc60
    // XP2 declaration 0x27d0030
    // XP2 declaration 0x27d3b30
    // XP2 declaration 0x27d49e0
    // XP2 declaration 0x27d5180
    // XP2 declaration 0x27d9880
    // XP2 declaration 0x27db7e0
    // XP2 declaration 0x27dd3d0
    // XP2 declaration 0x27df1c0
    // XP2 declaration 0x27e0e40
    // XP2 declaration 0x27e69e0
    // XP2 declaration 0x27e92c0
    // XP2 declaration 0x27eb330
    // XP2 declaration 0x27edbc0
    // XP2 declaration 0x27ef8f0
    // XP2 declaration 0x27f1f90
    // XP2 declaration 0x27f6c10
    // XP2 declaration 0x27fbab0
    // XP2 declaration 0x27fd690
    // XP2 declaration 0x2800030
    // XP2 declaration 0x2801f50
    // XP2 declaration 0x2803d60
    // XP2 declaration 0x2808a30
    // XP2 declaration 0x280a500
    // XP2 declaration 0x28160d0
    // XP2 declaration 0x2a4f2d0
    // XP2 declaration 0x2bfe470
    value_type * AllocRaw();
    // XP2 declaration 0x2707db0
    // XP2 declaration 0x270d460
    // XP2 declaration 0x270fc20
    // XP2 declaration 0x2711a50
    // XP2 declaration 0x27190c0
    // XP2 declaration 0x27279c0
    // XP2 declaration 0x272bce0
    // XP2 declaration 0x272beb0
    // XP2 declaration 0x2744e90
    // XP2 declaration 0x2745060
    // XP2 declaration 0x27451c0
    // XP2 declaration 0x2745340
    // XP2 declaration 0x27454c0
    // XP2 declaration 0x2745620
    // XP2 declaration 0x2749af0
    // XP2 declaration 0x274e5f0
    // XP2 declaration 0x27510e0
    // XP2 declaration 0x27512f0
    // XP2 declaration 0x2755030
    // XP2 declaration 0x2755200
    // XP2 declaration 0x275a350
    // XP2 declaration 0x275d5f0
    // XP2 declaration 0x2761af0
    // XP2 declaration 0x2761d00
    // XP2 declaration 0x2766580
    // XP2 declaration 0x2769770
    // XP2 declaration 0x276c500
    // XP2 declaration 0x27c1520
    // XP2 declaration 0x27c16f0
    // XP2 declaration 0x27c18e0
    // XP2 declaration 0x27c1a40
    // XP2 declaration 0x27c5fa0
    // XP2 declaration 0x27c88a0
    // XP2 declaration 0x27cd6d0
    // XP2 declaration 0x27d0c90
    // XP2 declaration 0x27d5fa0
    // XP2 declaration 0x27d6190
    // XP2 declaration 0x27d6360
    // XP2 declaration 0x27da670
    // XP2 declaration 0x27dc270
    // XP2 declaration 0x27dde70
    // XP2 declaration 0x27dfc10
    // XP2 declaration 0x27e1960
    // XP2 declaration 0x27e7480
    // XP2 declaration 0x27e9d10
    // XP2 declaration 0x27ebe90
    // XP2 declaration 0x27ee630
    // XP2 declaration 0x27f03f0
    // XP2 declaration 0x27f2a70
    // XP2 declaration 0x27f76b0
    // XP2 declaration 0x27fc500
    // XP2 declaration 0x27fe0d0
    // XP2 declaration 0x2800cf0
    // XP2 declaration 0x28029a0
    // XP2 declaration 0x28047b0
    // XP2 declaration 0x2809480
    // XP2 declaration 0x280af50
    // XP2 declaration 0x2816b10
    void Free(value_type * pVal);
    // XP2 declaration 0x2707df0
    // XP2 declaration 0x270d4a0
    // XP2 declaration 0x270fc60
    // XP2 declaration 0x2711a90
    // XP2 declaration 0x2719100
    // XP2 declaration 0x27279f0
    // XP2 declaration 0x272bcf0
    // XP2 declaration 0x272bee0
    // XP2 declaration 0x2744ea0
    // XP2 declaration 0x2745070
    // XP2 declaration 0x27451f0
    // XP2 declaration 0x2745370
    // XP2 declaration 0x27454d0
    // XP2 declaration 0x2745650
    // XP2 declaration 0x2749b00
    // XP2 declaration 0x274e630
    // XP2 declaration 0x2751120
    // XP2 declaration 0x2751300
    // XP2 declaration 0x2755040
    // XP2 declaration 0x2755210
    // XP2 declaration 0x275a390
    // XP2 declaration 0x275d630
    // XP2 declaration 0x2761b30
    // XP2 declaration 0x2761d40
    // XP2 declaration 0x27665c0
    // XP2 declaration 0x27697b0
    // XP2 declaration 0x276c540
    // XP2 declaration 0x27c1530
    // XP2 declaration 0x27c1720
    // XP2 declaration 0x27c18f0
    // XP2 declaration 0x27c1a50
    // XP2 declaration 0x27c5fb0
    // XP2 declaration 0x27c88d0
    // XP2 declaration 0x27cd710
    // XP2 declaration 0x27d0cc0
    // XP2 declaration 0x27d5fd0
    // XP2 declaration 0x27d61a0
    // XP2 declaration 0x27d6370
    // XP2 declaration 0x27da6a0
    // XP2 declaration 0x27dc2b0
    // XP2 declaration 0x27ddea0
    // XP2 declaration 0x27dfc50
    // XP2 declaration 0x27e1970
    // XP2 declaration 0x27e74c0
    // XP2 declaration 0x27e9d50
    // XP2 declaration 0x27ebec0
    // XP2 declaration 0x27ee670
    // XP2 declaration 0x27f0420
    // XP2 declaration 0x27f2ab0
    // XP2 declaration 0x27f76e0
    // XP2 declaration 0x27fc540
    // XP2 declaration 0x27fe0e0
    // XP2 declaration 0x2800d20
    // XP2 declaration 0x28029e0
    // XP2 declaration 0x28047f0
    // XP2 declaration 0x2809490
    // XP2 declaration 0x280af60
    // XP2 declaration 0x2816b20
    // XP2 declaration 0x2a4f290
    // XP2 declaration 0x2c049f0
    void FreeRaw(value_type * pVal);
    // XP2 declaration 0x2707210
    // XP2 declaration 0x270c8f0
    // XP2 declaration 0x270f0b0
    // XP2 declaration 0x2710ee0
    // XP2 declaration 0x2717be0
    // XP2 declaration 0x27268d0
    // XP2 declaration 0x2729a10
    // XP2 declaration 0x2729a50
    // XP2 declaration 0x2741810
    // XP2 declaration 0x2741850
    // XP2 declaration 0x2741890
    // XP2 declaration 0x27418d0
    // XP2 declaration 0x2741910
    // XP2 declaration 0x2741950
    // XP2 declaration 0x2748f90
    // XP2 declaration 0x274da80
    // XP2 declaration 0x274fb90
    // XP2 declaration 0x274fbd0
    // XP2 declaration 0x2753af0
    // XP2 declaration 0x2753b30
    // XP2 declaration 0x27597e0
    // XP2 declaration 0x275ca80
    // XP2 declaration 0x2760590
    // XP2 declaration 0x27605d0
    // XP2 declaration 0x2765a10
    // XP2 declaration 0x2768c00
    // XP2 declaration 0x276b990
    // XP2 declaration 0x27bee10
    // XP2 declaration 0x27bee50
    // XP2 declaration 0x27bee90
    // XP2 declaration 0x27beed0
    // XP2 declaration 0x27c5390
    // XP2 declaration 0x27c71d0
    // XP2 declaration 0x27ccb40
    // XP2 declaration 0x27cfed0
    // XP2 declaration 0x27d3950
    // XP2 declaration 0x27d3990
    // XP2 declaration 0x27d39d0
    // XP2 declaration 0x27d9730
    // XP2 declaration 0x27dbf10
    // XP2 declaration 0x27dd280
    // XP2 declaration 0x27df0a0
    // XP2 declaration 0x27e0ce0
    // XP2 declaration 0x27e68c0
    // XP2 declaration 0x27e91a0
    // XP2 declaration 0x27eb1d0
    // XP2 declaration 0x27edaa0
    // XP2 declaration 0x27f0040
    // XP2 declaration 0x27f1e70
    // XP2 declaration 0x27f6ac0
    // XP2 declaration 0x27fb990
    // XP2 declaration 0x27fd570
    // XP2 declaration 0x27ffed0
    // XP2 declaration 0x2801e30
    // XP2 declaration 0x2803c40
    // XP2 declaration 0x2808910
    // XP2 declaration 0x280a3e0
    // XP2 declaration 0x2815fb0
    // XP2 declaration 0x2c050a0
    unsigned int size() const;
    // XP2 declaration 0x27070a0
    // XP2 declaration 0x270c800
    // XP2 declaration 0x270efc0
    // XP2 declaration 0x2710df0
    // XP2 declaration 0x2717af0
    // XP2 declaration 0x2726720
    // XP2 declaration 0x27294f0
    // XP2 declaration 0x27295c0
    // XP2 declaration 0x273e820
    // XP2 declaration 0x273e8f0
    // XP2 declaration 0x273e9c0
    // XP2 declaration 0x273ea90
    // XP2 declaration 0x273eb60
    // XP2 declaration 0x273ec30
    // XP2 declaration 0x2748ea0
    // XP2 declaration 0x274d990
    // XP2 declaration 0x274f940
    // XP2 declaration 0x274fa10
    // XP2 declaration 0x27538a0
    // XP2 declaration 0x2753970
    // XP2 declaration 0x27596f0
    // XP2 declaration 0x275c990
    // XP2 declaration 0x2760340
    // XP2 declaration 0x2760410
    // XP2 declaration 0x2765920
    // XP2 declaration 0x2768b10
    // XP2 declaration 0x276b8a0
    // XP2 declaration 0x27bdf00
    // XP2 declaration 0x27bdfd0
    // XP2 declaration 0x27be0a0
    // XP2 declaration 0x27be170
    // XP2 declaration 0x27c52a0
    // XP2 declaration 0x27c6f70
    // XP2 declaration 0x27cca50
    // XP2 declaration 0x27cfde0
    // XP2 declaration 0x27d3420
    // XP2 declaration 0x27d34f0
    // XP2 declaration 0x27d35c0
    // XP2 declaration 0x27d9640
    // XP2 declaration 0x27db610
    // XP2 declaration 0x27dd190
    // XP2 declaration 0x27defb0
    // XP2 declaration 0x27e0bf0
    // XP2 declaration 0x27e67d0
    // XP2 declaration 0x27e90b0
    // XP2 declaration 0x27eb0e0
    // XP2 declaration 0x27ed9b0
    // XP2 declaration 0x27ef6f0
    // XP2 declaration 0x27f1d80
    // XP2 declaration 0x27f69d0
    // XP2 declaration 0x27fb8a0
    // XP2 declaration 0x27fd480
    // XP2 declaration 0x27ffda0
    // XP2 declaration 0x2801d40
    // XP2 declaration 0x2803b50
    // XP2 declaration 0x2808820
    // XP2 declaration 0x280a2f0
    // XP2 declaration 0x2815ec0
    // XP2 declaration 0x2a4f480
    // XP2 declaration 0x2c039d0
    void Clear();
};

template<class T>
struct DefaultBlockAllocatorElement {
    using this_type = DefaultBlockAllocatorElement;
private:
    union {
        char aPayload[sizeof(T)];
        this_type * m_pNextElement;
    };
public:
    // XP2 declaration 0x2a4f310
    // XP2 declaration 0x2bfe4b0
    T * GetVal();
    const T * GetVal() const;
    // XP2 declaration 0x2a4f390
    // XP2 declaration 0x2bfe530
    this_type * ALLOC_GetNext() const;
    // XP2 declaration 0x2a4f2c0
    // XP2 declaration 0x2bfe550
    void ALLOC_SetNext(this_type * pElement);
};

template<class T, int BLOCK_BYTES, class mem_hook, int T_ALIGN>
class BlockAllocator : protected ::Types::CustomBlockAllocator<::Types::DefaultBlockAllocatorElement<T>, BLOCK_BYTES, mem_hook, T_ALIGN> {
    using value_type = T;
    using element_type = ::Types::DefaultBlockAllocatorElement<T>;
public:
    static unsigned int BlockSizeInBytes();
    static unsigned int ElementsPerBlock();
    // XP2 declaration 0x2a4ef00
    // XP2 declaration 0x2bfd430
    BlockAllocator(mem_hook kMemHook);
    void SetMemHook(mem_hook);
    ~BlockAllocator();
    value_type * Alloc(const value_type &);
    // XP2 declaration 0x2a4ecc0
    // XP2 declaration 0x2bfcc20
    value_type * Alloc();
    value_type * AllocRaw();
    // XP2 declaration 0x2a4ec90
    // XP2 declaration 0x2bfdb60
    void Free(value_type * pVal);
    void FreeRaw(value_type *);
    void Delete(value_type *);
    // XP2 declaration 0x2bfde60
    unsigned int size() const;
    void Clear();
};

template<class T, int BLOCK_BYTES, class mem_hook, int T_ALIGN>
class CustomIterableBlockAllocator : public ::Types::CustomBlockAllocator<T, BLOCK_BYTES, mem_hook, T_ALIGN> {
    template<class> class iterator_mixin;
    class iterator_base;
    class const_iterator_base;
    using value_type = T;
    using Node = typename ::Types::CustomBlockAllocator<T, BLOCK_BYTES, mem_hook, T_ALIGN>::Node;
    using iterator = iterator_mixin<iterator_base>;
    using const_iterator = iterator_mixin<const_iterator_base>;
public:
    static unsigned int BlockSizeInBytes();
    static unsigned int ElementsPerBlock();
    iterator begin();
    const_iterator begin() const;
    iterator end();
    const_iterator end() const;
    // XP2 declaration 0x2707110
    // XP2 declaration 0x270c850
    // XP2 declaration 0x270f010
    // XP2 declaration 0x2710e40
    // XP2 declaration 0x2717b40
    // XP2 declaration 0x2726830
    // XP2 declaration 0x27298e0
    // XP2 declaration 0x2729970
    // XP2 declaration 0x273ecc0
    // XP2 declaration 0x273ed50
    // XP2 declaration 0x273ede0
    // XP2 declaration 0x273ee70
    // XP2 declaration 0x273ef00
    // XP2 declaration 0x273ef90
    // XP2 declaration 0x2748ef0
    // XP2 declaration 0x274d9e0
    // XP2 declaration 0x274fa60
    // XP2 declaration 0x274faf0
    // XP2 declaration 0x27539c0
    // XP2 declaration 0x2753a50
    // XP2 declaration 0x2759740
    // XP2 declaration 0x275c9e0
    // XP2 declaration 0x2760460
    // XP2 declaration 0x27604f0
    // XP2 declaration 0x2765970
    // XP2 declaration 0x2768b60
    // XP2 declaration 0x276b8f0
    // XP2 declaration 0x27be1e0
    // XP2 declaration 0x27be270
    // XP2 declaration 0x27be300
    // XP2 declaration 0x27be390
    // XP2 declaration 0x27c52f0
    // XP2 declaration 0x27c7130
    // XP2 declaration 0x27ccaa0
    // XP2 declaration 0x27cfe30
    // XP2 declaration 0x27d3790
    // XP2 declaration 0x27d3820
    // XP2 declaration 0x27d38b0
    // XP2 declaration 0x27d9690
    // XP2 declaration 0x27db660
    // XP2 declaration 0x27dd1e0
    // XP2 declaration 0x27df000
    // XP2 declaration 0x27e0c40
    // XP2 declaration 0x27e6820
    // XP2 declaration 0x27e9100
    // XP2 declaration 0x27eb130
    // XP2 declaration 0x27eda00
    // XP2 declaration 0x27ef740
    // XP2 declaration 0x27f1dd0
    // XP2 declaration 0x27f6a20
    // XP2 declaration 0x27fb8f0
    // XP2 declaration 0x27fd4d0
    // XP2 declaration 0x27ffe30
    // XP2 declaration 0x2801d90
    // XP2 declaration 0x2803ba0
    // XP2 declaration 0x2808870
    // XP2 declaration 0x280a340
    // XP2 declaration 0x2815f10
    CustomIterableBlockAllocator(mem_hook kMemHook);
    void SetMemHook(mem_hook);
    ~CustomIterableBlockAllocator();
    value_type * Alloc(const value_type &);
    // XP2 declaration 0x2707240
    // XP2 declaration 0x270c920
    // XP2 declaration 0x270f0e0
    // XP2 declaration 0x2710f10
    // XP2 declaration 0x2717c10
    // XP2 declaration 0x2748fc0
    // XP2 declaration 0x274dab0
    // XP2 declaration 0x274fc00
    // XP2 declaration 0x2750410
    // XP2 declaration 0x2753b60
    // XP2 declaration 0x2754360
    // XP2 declaration 0x2759810
    // XP2 declaration 0x275cab0
    // XP2 declaration 0x2760600
    // XP2 declaration 0x2760e10
    // XP2 declaration 0x2765a40
    // XP2 declaration 0x2768c30
    // XP2 declaration 0x276b9c0
    // XP2 declaration 0x27ccb70
    // XP2 declaration 0x27db6f0
    // XP2 declaration 0x27df0d0
    // XP2 declaration 0x27e68f0
    // XP2 declaration 0x27e91d0
    // XP2 declaration 0x27edad0
    // XP2 declaration 0x27f1ea0
    // XP2 declaration 0x27fb9c0
    // XP2 declaration 0x27fd5a0
    // XP2 declaration 0x2801e60
    // XP2 declaration 0x2803c70
    // XP2 declaration 0x2808940
    // XP2 declaration 0x280a410
    value_type * Alloc();
    // XP2 declaration 0x2726900
    // XP2 declaration 0x2729a80
    // XP2 declaration 0x272a220
    // XP2 declaration 0x2741980
    // XP2 declaration 0x2742140
    // XP2 declaration 0x2742960
    // XP2 declaration 0x2742fa0
    // XP2 declaration 0x27435e0
    // XP2 declaration 0x2743b60
    // XP2 declaration 0x27bef00
    // XP2 declaration 0x27bf6c0
    // XP2 declaration 0x27bfea0
    // XP2 declaration 0x27c0650
    // XP2 declaration 0x27c53c0
    // XP2 declaration 0x27c7460
    // XP2 declaration 0x27cff00
    // XP2 declaration 0x27d3a00
    // XP2 declaration 0x27d4900
    // XP2 declaration 0x27d50a0
    // XP2 declaration 0x27d9760
    // XP2 declaration 0x27dd2b0
    // XP2 declaration 0x27e0d10
    // XP2 declaration 0x27eb200
    // XP2 declaration 0x27ef7d0
    // XP2 declaration 0x27f6af0
    // XP2 declaration 0x27fff00
    // XP2 declaration 0x2815fe0
    value_type * Alloc(value_type && kDefault);
    // XP2 declaration 0x27072c0
    // XP2 declaration 0x270c9a0
    // XP2 declaration 0x270f160
    // XP2 declaration 0x2710f90
    // XP2 declaration 0x2717c90
    // XP2 declaration 0x2726990
    // XP2 declaration 0x2729b00
    // XP2 declaration 0x272a2b0
    // XP2 declaration 0x2741a20
    // XP2 declaration 0x27421d0
    // XP2 declaration 0x27429f0
    // XP2 declaration 0x2743030
    // XP2 declaration 0x2743660
    // XP2 declaration 0x2743bf0
    // XP2 declaration 0x2749040
    // XP2 declaration 0x274db30
    // XP2 declaration 0x274fc80
    // XP2 declaration 0x2750490
    // XP2 declaration 0x2753be0
    // XP2 declaration 0x27543e0
    // XP2 declaration 0x2759890
    // XP2 declaration 0x275cb30
    // XP2 declaration 0x2760680
    // XP2 declaration 0x2760e90
    // XP2 declaration 0x2765ac0
    // XP2 declaration 0x2768cb0
    // XP2 declaration 0x276ba40
    // XP2 declaration 0x27befa0
    // XP2 declaration 0x27bf750
    // XP2 declaration 0x27bff30
    // XP2 declaration 0x27c06d0
    // XP2 declaration 0x27c5450
    // XP2 declaration 0x27c74f0
    // XP2 declaration 0x27ccbf0
    // XP2 declaration 0x27cff90
    // XP2 declaration 0x27d3a90
    // XP2 declaration 0x27d4980
    // XP2 declaration 0x27d5120
    // XP2 declaration 0x27d97f0
    // XP2 declaration 0x27db770
    // XP2 declaration 0x27dd340
    // XP2 declaration 0x27df150
    // XP2 declaration 0x27e0da0
    // XP2 declaration 0x27e6970
    // XP2 declaration 0x27e9250
    // XP2 declaration 0x27eb290
    // XP2 declaration 0x27edb50
    // XP2 declaration 0x27ef860
    // XP2 declaration 0x27f1f20
    // XP2 declaration 0x27f6b80
    // XP2 declaration 0x27fba40
    // XP2 declaration 0x27fd620
    // XP2 declaration 0x27fff90
    // XP2 declaration 0x2801ee0
    // XP2 declaration 0x2803cf0
    // XP2 declaration 0x28089c0
    // XP2 declaration 0x280a490
    // XP2 declaration 0x2816070
    value_type * AllocRaw();
    // XP2 declaration 0x2707ce0
    // XP2 declaration 0x270d390
    // XP2 declaration 0x270fb50
    // XP2 declaration 0x2711980
    // XP2 declaration 0x2718ff0
    // XP2 declaration 0x27278f0
    // XP2 declaration 0x272bc10
    // XP2 declaration 0x272bde0
    // XP2 declaration 0x2744dc0
    // XP2 declaration 0x2744f90
    // XP2 declaration 0x2745160
    // XP2 declaration 0x27452e0
    // XP2 declaration 0x2745460
    // XP2 declaration 0x27455c0
    // XP2 declaration 0x2749a20
    // XP2 declaration 0x274e520
    // XP2 declaration 0x2751010
    // XP2 declaration 0x2751220
    // XP2 declaration 0x2754f60
    // XP2 declaration 0x2755130
    // XP2 declaration 0x275a280
    // XP2 declaration 0x275d520
    // XP2 declaration 0x2761a20
    // XP2 declaration 0x2761c30
    // XP2 declaration 0x27664b0
    // XP2 declaration 0x27696a0
    // XP2 declaration 0x276c430
    // XP2 declaration 0x27c1450
    // XP2 declaration 0x27c1620
    // XP2 declaration 0x27c1810
    // XP2 declaration 0x27c19e0
    // XP2 declaration 0x27c5ed0
    // XP2 declaration 0x27c87d0
    // XP2 declaration 0x27cd600
    // XP2 declaration 0x27d0bc0
    // XP2 declaration 0x27d5ed0
    // XP2 declaration 0x27d60c0
    // XP2 declaration 0x27d6290
    // XP2 declaration 0x27da5a0
    // XP2 declaration 0x27dc1a0
    // XP2 declaration 0x27ddda0
    // XP2 declaration 0x27dfb40
    // XP2 declaration 0x27e1890
    // XP2 declaration 0x27e73b0
    // XP2 declaration 0x27e9c40
    // XP2 declaration 0x27ebdc0
    // XP2 declaration 0x27ee560
    // XP2 declaration 0x27f0320
    // XP2 declaration 0x27f29a0
    // XP2 declaration 0x27f75e0
    // XP2 declaration 0x27fc430
    // XP2 declaration 0x27fe000
    // XP2 declaration 0x2800c20
    // XP2 declaration 0x28028d0
    // XP2 declaration 0x28046e0
    // XP2 declaration 0x28093b0
    // XP2 declaration 0x280ae80
    // XP2 declaration 0x2816a40
    void Free(value_type * pVal);
    void FreeRaw(value_type *);
    // XP2 declaration 0x2707eb0
    // XP2 declaration 0x270d670
    // XP2 declaration 0x270fd20
    // XP2 declaration 0x2711b50
    // XP2 declaration 0x2719210
    // XP2 declaration 0x2727aa0
    // XP2 declaration 0x272bf90
    // XP2 declaration 0x272c650
    // XP2 declaration 0x273f130
    // XP2 declaration 0x273fb30
    // XP2 declaration 0x2740530
    // XP2 declaration 0x2740f10
    // XP2 declaration 0x2745700
    // XP2 declaration 0x2745dc0
    // XP2 declaration 0x2749bb0
    // XP2 declaration 0x274e6f0
    // XP2 declaration 0x27513b0
    // XP2 declaration 0x2751a90
    // XP2 declaration 0x27552c0
    // XP2 declaration 0x2755980
    // XP2 declaration 0x275a450
    // XP2 declaration 0x275d6f0
    // XP2 declaration 0x2761e00
    // XP2 declaration 0x27624e0
    // XP2 declaration 0x2766680
    // XP2 declaration 0x2769870
    // XP2 declaration 0x276c600
    // XP2 declaration 0x27be530
    // XP2 declaration 0x27c1b00
    // XP2 declaration 0x27c21c0
    // XP2 declaration 0x27c28a0
    // XP2 declaration 0x27c6060
    // XP2 declaration 0x27c8980
    // XP2 declaration 0x27cd7e0
    // XP2 declaration 0x27d0d70
    // XP2 declaration 0x27d6420
    // XP2 declaration 0x27d6b00
    // XP2 declaration 0x27d71c0
    // XP2 declaration 0x27da750
    // XP2 declaration 0x27dc370
    // XP2 declaration 0x27ddf50
    // XP2 declaration 0x27dfd10
    // XP2 declaration 0x27e1a20
    // XP2 declaration 0x27e7580
    // XP2 declaration 0x27e9e10
    // XP2 declaration 0x27ebf70
    // XP2 declaration 0x27ee740
    // XP2 declaration 0x27f04d0
    // XP2 declaration 0x27f2b80
    // XP2 declaration 0x27f7790
    // XP2 declaration 0x27fc600
    // XP2 declaration 0x27fe190
    // XP2 declaration 0x2800dd0
    // XP2 declaration 0x2802aa0
    // XP2 declaration 0x28048b0
    // XP2 declaration 0x2809540
    // XP2 declaration 0x280b010
    // XP2 declaration 0x2816bd0
    void FreeAll();
    // XP2 declaration 0x2707e30
    // XP2 declaration 0x270d5f0
    // XP2 declaration 0x270fca0
    // XP2 declaration 0x2711ad0
    // XP2 declaration 0x2719190
    // XP2 declaration 0x2727a20
    // XP2 declaration 0x272bf10
    // XP2 declaration 0x272c5d0
    // XP2 declaration 0x273f0b0
    // XP2 declaration 0x273fab0
    // XP2 declaration 0x27404b0
    // XP2 declaration 0x2740e90
    // XP2 declaration 0x2745680
    // XP2 declaration 0x2745d40
    // XP2 declaration 0x2749b30
    // XP2 declaration 0x274e670
    // XP2 declaration 0x2751330
    // XP2 declaration 0x2751a10
    // XP2 declaration 0x2755240
    // XP2 declaration 0x2755900
    // XP2 declaration 0x275a3d0
    // XP2 declaration 0x275d670
    // XP2 declaration 0x2761d80
    // XP2 declaration 0x2762460
    // XP2 declaration 0x2766600
    // XP2 declaration 0x27697f0
    // XP2 declaration 0x276c580
    // XP2 declaration 0x27be4b0
    // XP2 declaration 0x27c1a80
    // XP2 declaration 0x27c2140
    // XP2 declaration 0x27c2820
    // XP2 declaration 0x27c5fe0
    // XP2 declaration 0x27c8900
    // XP2 declaration 0x27cd760
    // XP2 declaration 0x27d0cf0
    // XP2 declaration 0x27d63a0
    // XP2 declaration 0x27d6a80
    // XP2 declaration 0x27d7140
    // XP2 declaration 0x27da6d0
    // XP2 declaration 0x27dc2f0
    // XP2 declaration 0x27dded0
    // XP2 declaration 0x27dfc90
    // XP2 declaration 0x27e19a0
    // XP2 declaration 0x27e7500
    // XP2 declaration 0x27e9d90
    // XP2 declaration 0x27ebef0
    // XP2 declaration 0x27ee6c0
    // XP2 declaration 0x27f0450
    // XP2 declaration 0x27f2b00
    // XP2 declaration 0x27f7710
    // XP2 declaration 0x27fc580
    // XP2 declaration 0x27fe110
    // XP2 declaration 0x2800d50
    // XP2 declaration 0x2802a20
    // XP2 declaration 0x2804830
    // XP2 declaration 0x28094c0
    // XP2 declaration 0x280af90
    // XP2 declaration 0x2816b50
    void Clear();
    // XP2 declaration 0x2707200
    // XP2 declaration 0x270c8e0
    // XP2 declaration 0x270f0a0
    // XP2 declaration 0x2710ed0
    // XP2 declaration 0x2717bd0
    // XP2 declaration 0x27268c0
    // XP2 declaration 0x2729a00
    // XP2 declaration 0x2729a40
    // XP2 declaration 0x2741800
    // XP2 declaration 0x2741840
    // XP2 declaration 0x2741880
    // XP2 declaration 0x27418c0
    // XP2 declaration 0x2741900
    // XP2 declaration 0x2741940
    // XP2 declaration 0x2748f80
    // XP2 declaration 0x274da70
    // XP2 declaration 0x274fb80
    // XP2 declaration 0x274fbc0
    // XP2 declaration 0x2753ae0
    // XP2 declaration 0x2753b20
    // XP2 declaration 0x27597d0
    // XP2 declaration 0x275ca70
    // XP2 declaration 0x2760580
    // XP2 declaration 0x27605c0
    // XP2 declaration 0x2765a00
    // XP2 declaration 0x2768bf0
    // XP2 declaration 0x276b980
    // XP2 declaration 0x27bee00
    // XP2 declaration 0x27bee40
    // XP2 declaration 0x27bee80
    // XP2 declaration 0x27beec0
    // XP2 declaration 0x27c5380
    // XP2 declaration 0x27c71c0
    // XP2 declaration 0x27ccb30
    // XP2 declaration 0x27cfec0
    // XP2 declaration 0x27d3940
    // XP2 declaration 0x27d3980
    // XP2 declaration 0x27d39c0
    // XP2 declaration 0x27d9720
    // XP2 declaration 0x27dbf00
    // XP2 declaration 0x27dd270
    // XP2 declaration 0x27df090
    // XP2 declaration 0x27e0cd0
    // XP2 declaration 0x27e68b0
    // XP2 declaration 0x27e9190
    // XP2 declaration 0x27eb1c0
    // XP2 declaration 0x27eda90
    // XP2 declaration 0x27f0030
    // XP2 declaration 0x27f1e60
    // XP2 declaration 0x27f6ab0
    // XP2 declaration 0x27fb980
    // XP2 declaration 0x27fd560
    // XP2 declaration 0x27ffec0
    // XP2 declaration 0x2801e20
    // XP2 declaration 0x2803c30
    // XP2 declaration 0x2808900
    // XP2 declaration 0x280a3d0
    // XP2 declaration 0x2815fa0
    unsigned int size() const;
};

// Linux XP2 RVA 0x2707150
template<class T, int Bytes, class Hook, int Align>
CustomBlockAllocator<T, Bytes, Hook, Align>::CustomBlockAllocator(Hook hook)
    : m_nElements(0), m_nCapacityInBlocks(0), m_pHead(nullptr),
      m_pEmptyListHead(nullptr), m_kMemHook(hook) {}

// Linux XP2 RVA 0x2707030
template<class T, int Bytes, class Hook, int Align>
CustomBlockAllocator<T, Bytes, Hook, Align>::~CustomBlockAllocator() {
    Clear();
}

// Linux XP2 RVA 0x27070a0
template<class T, int Bytes, class Hook, int Align>
void CustomBlockAllocator<T, Bytes, Hook, Align>::Clear() {
    Node* block = m_pHead;
    while (block) {
        Node* next = block;
        block = block->pNextNode;
        --m_nCapacityInBlocks;
        m_kMemHook.LocalFree(next);
    }
    m_pHead = nullptr;
    m_pEmptyListHead = nullptr;
}

// Linux XP2 RVA 0x2707210
template<class T, int Bytes, class Hook, int Align>
uint CustomBlockAllocator<T, Bytes, Hook, Align>::size() const {
    return m_nElements;
}

// Linux XP2 RVA 0x2707220
template<class T, int Bytes, class Hook, int Align>
uint CustomBlockAllocator<T, Bytes, Hook, Align>::Capacity() const {
    return m_nCapacityInBlocks * ElementsPerBlock();
}

// Linux XP2 RVA 0x2707230
template<class T, int Bytes, class Hook, int Align>
uint CustomBlockAllocator<T, Bytes, Hook, Align>::ElementsPerBlock() {
    return (Bytes - sizeof(Node*)) / sizeof(T);
}

// Linux XP2 RVA 0x2707330
template<class T, int Bytes, class Hook, int Align>
T* CustomBlockAllocator<T, Bytes, Hook, Align>::AllocRaw() {
    if (!m_pEmptyListHead) AllocateNewBlock();
    T* slot = m_pEmptyListHead;
    m_pEmptyListHead = m_pEmptyListHead->ALLOC_GetNext();
    ++m_nElements;
    return slot;
}

// Linux XP2 RVA 0x27073a0
template<class T, int Bytes, class Hook, int Align>
void CustomBlockAllocator<T, Bytes, Hook, Align>::AllocateNewBlock() {
    auto* block = static_cast<Node*>(m_kMemHook.LocalAlloc(Bytes, Align));
    ++m_nCapacityInBlocks;
    block->pNextNode = m_pHead;
    m_pHead = block;
    constexpr auto count = (Bytes - sizeof(Node*)) / sizeof(T);
    for (int i = int(count) - 1; i >= 0; --i) {
        T* slot = &m_pHead->at(i);
        slot->ALLOC_SetNext(m_pEmptyListHead);
        m_pEmptyListHead = slot;
    }
}

// Linux XP2 RVA 0x2707db0
template<class T, int Bytes, class Hook, int Align>
void CustomBlockAllocator<T, Bytes, Hook, Align>::Free(T* slot) {
    slot->~T();
    FreeRaw(slot);
}

// Linux XP2 RVA 0x2707df0
template<class T, int Bytes, class Hook, int Align>
void CustomBlockAllocator<T, Bytes, Hook, Align>::FreeRaw(T* slot) {
    slot->ALLOC_SetNext(m_pEmptyListHead);
    m_pEmptyListHead = slot;
    --m_nElements;
}

} // namespace Types

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include <new>

namespace Types {

// Linux XP2 RVA 0x2a4f310
// Linux XP2 RVA 0x2bfe4b0
template<class T>
T* DefaultBlockAllocatorElement<T>::GetVal() {
    return reinterpret_cast<T*>(aPayload);
}

// Linux XP2 RVA 0x2a4f390
// Linux XP2 RVA 0x2bfe530
template<class T>
DefaultBlockAllocatorElement<T>* DefaultBlockAllocatorElement<T>::ALLOC_GetNext() const {
    return m_pNextElement;
}

// Linux XP2 RVA 0x2a4f2c0
// Linux XP2 RVA 0x2bfe550
template<class T>
void DefaultBlockAllocatorElement<T>::ALLOC_SetNext(DefaultBlockAllocatorElement* next) {
    m_pNextElement = next;
}

// Linux XP2 RVA 0x2a4ef00
// Linux XP2 RVA 0x2bfd430
template<class T, int BLOCK_BYTES, class mem_hook, int T_ALIGN>
BlockAllocator<T, BLOCK_BYTES, mem_hook, T_ALIGN>::BlockAllocator(mem_hook kMemHook)
    : CustomBlockAllocator<DefaultBlockAllocatorElement<T>, BLOCK_BYTES, mem_hook, T_ALIGN>(kMemHook) {}

template<class T, int BLOCK_BYTES, class mem_hook, int T_ALIGN>
BlockAllocator<T, BLOCK_BYTES, mem_hook, T_ALIGN>::~BlockAllocator() = default;

// Linux XP2 RVA 0x2a4ecc0
// Linux XP2 RVA 0x2bfcc20
template<class T, int Bytes, class Hook, int Align>
T* BlockAllocator<T, Bytes, Hook, Align>::Alloc() {
    T* pVal = CustomBlockAllocator<element_type, Bytes, Hook, Align>::AllocRaw()->GetVal();
    ::new (pVal) T;
    return pVal;
}

// Linux XP2 RVA 0x2a4ec90
// Linux XP2 RVA 0x2bfdb60
template<class T, int Bytes, class Hook, int Align>
void BlockAllocator<T, Bytes, Hook, Align>::Free(T* value) {
    value->~T();
    CustomBlockAllocator<element_type, Bytes, Hook, Align>::FreeRaw(
        reinterpret_cast<element_type*>(value));
}

// Linux XP2 RVA 0x2bfde60
template<class T, int Bytes, class Hook, int Align>
unsigned BlockAllocator<T, Bytes, Hook, Align>::size() const {
    return CustomBlockAllocator<element_type, Bytes, Hook, Align>::size();
}

} // namespace Types

#include <new>
#include <utility>

namespace Types {

// Linux XP2 RVA 0x2707110
template<class T, int Bytes, class Hook, int Align>
CustomIterableBlockAllocator<T, Bytes, Hook, Align>::CustomIterableBlockAllocator(Hook hook)
    : CustomBlockAllocator<T, Bytes, Hook, Align>(hook) {}

// The cache destructor at 0x2706d60 goes directly to base teardown.
template<class T, int Bytes, class Hook, int Align>
CustomIterableBlockAllocator<T, Bytes, Hook, Align>::~CustomIterableBlockAllocator() = default;

// Linux XP2 RVA 0x2707200
template<class T, int Bytes, class Hook, int Align>
uint CustomIterableBlockAllocator<T, Bytes, Hook, Align>::size() const {
    return CustomBlockAllocator<T, Bytes, Hook, Align>::size();
}

// Linux XP2 RVA 0x2707240
template<class T, int Bytes, class Hook, int Align>
T* CustomIterableBlockAllocator<T, Bytes, Hook, Align>::Alloc() {
    value_type* pNew = AllocRaw();
    ::new (pNew) value_type();
    return pNew;
}

// Linux XP2 RVA 0x2726900
template<class T, int Bytes, class Hook, int Align>
T* CustomIterableBlockAllocator<T, Bytes, Hook, Align>::Alloc(T&& value) {
    value_type* pNew = AllocRaw();
    return ::new (pNew) value_type(std::move(value));
}

// Linux XP2 RVA 0x27072c0
template<class T, int Bytes, class Hook, int Align>
T* CustomIterableBlockAllocator<T, Bytes, Hook, Align>::AllocRaw() {
    const bool newBlock = !this->m_pEmptyListHead;
    T* slot = CustomBlockAllocator<T, Bytes, Hook, Align>::AllocRaw();
    if (newBlock) {
        constexpr auto count = (Bytes - sizeof(typename CustomBlockAllocator<T, Bytes, Hook, Align>::Node*)) / sizeof(T);
        for (int i = int(count) - 1; i >= 0; --i)
            this->m_pHead->at(i).ALLOC_InitializeBlockElement();
    }
    slot->ALLOC_SetDeleted(false);
    return slot;
}

// Linux XP2 RVA 0x2707ce0
template<class T, int Bytes, class Hook, int Align>
void CustomIterableBlockAllocator<T, Bytes, Hook, Align>::Free(T* slot) {
    CustomBlockAllocator<T, Bytes, Hook, Align>::Free(slot);
    slot->ALLOC_SetDeleted(true);
}

// Linux XP2 RVA 0x2707e30
template<class T, int Bytes, class Hook, int Align>
void CustomIterableBlockAllocator<T, Bytes, Hook, Align>::Clear() {
    if (this->m_nElements) FreeAll();
    CustomBlockAllocator<T, Bytes, Hook, Align>::Clear();
}

// Linux XP2 RVA 0x2707eb0
template<class T, int Bytes, class Hook, int Align>
void CustomIterableBlockAllocator<T, Bytes, Hook, Align>::FreeAll() {
    if (!this->m_nElements) return;
    this->m_pEmptyListHead = nullptr;
    constexpr auto count = (Bytes - sizeof(typename CustomBlockAllocator<T, Bytes, Hook, Align>::Node*)) / sizeof(T);
    Node* block = this->m_pHead;
    do {
        for (int i = int(count) - 1; i >= 0; --i) {
            T* slot = &block->at(i);
            if (!slot->ALLOC_GetDeleted()) {
                slot->~T();
                slot->ALLOC_SetDeleted(true);
            }
            slot->ALLOC_SetNext(nullptr);
            slot->ALLOC_SetNext(this->m_pEmptyListHead);
            this->m_pEmptyListHead = slot;
        }
        block = block->pNextNode;
    } while (block);
    this->m_nElements = 0;
}

} // namespace Types
