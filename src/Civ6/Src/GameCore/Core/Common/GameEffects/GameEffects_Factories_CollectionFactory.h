#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class IModifierCollection; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

namespace GameEffects::Factories {

template<class CollectionType>
class CollectionFactory : public GameEffects::IModifierCollectionFactory {
    GameEffects::CollectionTypeId m_TypeId;
    std::vector<std::tuple<int, std::weak_ptr<GameEffects::IModifierCollection> >, std::allocator<std::tuple<int, std::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;
public:
    // XP2 declaration 0x243de70
    // XP2 declaration 0x2456ab0
    // XP2 declaration 0x2457570
    // XP2 declaration 0x2458120
    // XP2 declaration 0x2458ac0
    // XP2 declaration 0x24593c0
    // XP2 declaration 0x2459e60
    // XP2 declaration 0x245a820
    // XP2 declaration 0x245b1b0
    // XP2 declaration 0x245bc80
    // XP2 declaration 0x245c540
    // XP2 declaration 0x245ce10
    // XP2 declaration 0x245d720
    // XP2 declaration 0x245ec40
    // XP2 declaration 0x245f540
    // XP2 declaration 0x245fe40
    // XP2 declaration 0x24606d0
    // XP2 declaration 0x2460f60
    // XP2 declaration 0x24617f0
    // XP2 declaration 0x24620d0
    // XP2 declaration 0x24629a0
    // XP2 declaration 0x24638f0
    // XP2 declaration 0x24641b0
    // XP2 declaration 0x2464a80
    // XP2 declaration 0x2465350
    // XP2 declaration 0x2465c20
    // XP2 declaration 0x24665c0
    // XP2 declaration 0x2466ec0
    // XP2 declaration 0x2467790
    // XP2 declaration 0x2560250
    // XP2 declaration 0x2560b20
    // XP2 declaration 0x2561600
    // XP2 declaration 0x2561ef0
    // XP2 declaration 0x2562960
    // XP2 declaration 0x2563230
    // XP2 declaration 0x2563b00
    // XP2 declaration 0x2564660
    // XP2 declaration 0x2565000
    // XP2 declaration 0x25658d0
    // XP2 declaration 0x25661a0
    // XP2 declaration 0x2566a50
    // XP2 declaration 0x2567340
    // XP2 declaration 0x2567c10
    // XP2 declaration 0x25684e0
    // XP2 declaration 0x2568db0
    // XP2 declaration 0x2569680
    // XP2 declaration 0x2569fd0
    // XP2 declaration 0x256a8a0
    // XP2 declaration 0x256b170
    // XP2 declaration 0x256bb10
    // XP2 declaration 0x256c4f0
    // XP2 declaration 0x256cdc0
    // XP2 declaration 0x256d720
    // XP2 declaration 0x256dff0
    // XP2 declaration 0x256eab0
    // XP2 declaration 0x256f370
    // XP2 declaration 0x256fd00
    // XP2 declaration 0x25705d0
    // XP2 declaration 0x2570ea0
    CollectionFactory();
    CollectionFactory(const CollectionFactory &);
    CollectionFactory(CollectionFactory &&);
    CollectionFactory & operator=(const CollectionFactory &);
    CollectionFactory & operator=(CollectionFactory &&);
    // XP2 declaration 0x243e140
    // XP2 declaration 0x243e170
    // XP2 declaration 0x2456be0
    // XP2 declaration 0x2456c10
    // XP2 declaration 0x24576a0
    // XP2 declaration 0x24576d0
    // XP2 declaration 0x2458250
    // XP2 declaration 0x2458280
    // XP2 declaration 0x2458bf0
    // XP2 declaration 0x2458c20
    // XP2 declaration 0x24594f0
    // XP2 declaration 0x2459520
    // XP2 declaration 0x2459f90
    // XP2 declaration 0x2459fc0
    // XP2 declaration 0x245a950
    // XP2 declaration 0x245a980
    // XP2 declaration 0x245b2e0
    // XP2 declaration 0x245b310
    // XP2 declaration 0x245bdb0
    // XP2 declaration 0x245bde0
    // XP2 declaration 0x245c670
    // XP2 declaration 0x245c6a0
    // XP2 declaration 0x245cf40
    // XP2 declaration 0x245cf70
    // XP2 declaration 0x245d850
    // XP2 declaration 0x245d880
    // XP2 declaration 0x245ed70
    // XP2 declaration 0x245eda0
    // XP2 declaration 0x245f670
    // XP2 declaration 0x245f6a0
    // XP2 declaration 0x245ff70
    // XP2 declaration 0x245ffa0
    // XP2 declaration 0x2460800
    // XP2 declaration 0x2460830
    // XP2 declaration 0x2461090
    // XP2 declaration 0x24610c0
    // XP2 declaration 0x2461920
    // XP2 declaration 0x2461950
    // XP2 declaration 0x2462200
    // XP2 declaration 0x2462230
    // XP2 declaration 0x2462ad0
    // XP2 declaration 0x2462b00
    // XP2 declaration 0x2463a20
    // XP2 declaration 0x2463a50
    // XP2 declaration 0x24642e0
    // XP2 declaration 0x2464310
    // XP2 declaration 0x2464bb0
    // XP2 declaration 0x2464be0
    // XP2 declaration 0x2465480
    // XP2 declaration 0x24654b0
    // XP2 declaration 0x2465d50
    // XP2 declaration 0x2465d80
    // XP2 declaration 0x24666f0
    // XP2 declaration 0x2466720
    // XP2 declaration 0x2466ff0
    // XP2 declaration 0x2467020
    // XP2 declaration 0x24678c0
    // XP2 declaration 0x24678f0
    // XP2 declaration 0x2560380
    // XP2 declaration 0x25603b0
    // XP2 declaration 0x2560c50
    // XP2 declaration 0x2560c80
    // XP2 declaration 0x2561730
    // XP2 declaration 0x2561760
    // XP2 declaration 0x2562020
    // XP2 declaration 0x2562050
    // XP2 declaration 0x2562a90
    // XP2 declaration 0x2562ac0
    // XP2 declaration 0x2563360
    // XP2 declaration 0x2563390
    // XP2 declaration 0x2563c30
    // XP2 declaration 0x2563c60
    // XP2 declaration 0x2564790
    // XP2 declaration 0x25647c0
    // XP2 declaration 0x2565130
    // XP2 declaration 0x2565160
    // XP2 declaration 0x2565a00
    // XP2 declaration 0x2565a30
    // XP2 declaration 0x25662d0
    // XP2 declaration 0x2566300
    // XP2 declaration 0x2566b80
    // XP2 declaration 0x2566bb0
    // XP2 declaration 0x2567470
    // XP2 declaration 0x25674a0
    // XP2 declaration 0x2567d40
    // XP2 declaration 0x2567d70
    // XP2 declaration 0x2568610
    // XP2 declaration 0x2568640
    // XP2 declaration 0x2568ee0
    // XP2 declaration 0x2568f10
    // XP2 declaration 0x25697b0
    // XP2 declaration 0x25697e0
    // XP2 declaration 0x256a100
    // XP2 declaration 0x256a130
    // XP2 declaration 0x256a9d0
    // XP2 declaration 0x256aa00
    // XP2 declaration 0x256b2a0
    // XP2 declaration 0x256b2d0
    // XP2 declaration 0x256bc40
    // XP2 declaration 0x256bc70
    // XP2 declaration 0x256c620
    // XP2 declaration 0x256c650
    // XP2 declaration 0x256cef0
    // XP2 declaration 0x256cf20
    // XP2 declaration 0x256d850
    // XP2 declaration 0x256d880
    // XP2 declaration 0x256e120
    // XP2 declaration 0x256e150
    // XP2 declaration 0x256ebe0
    // XP2 declaration 0x256ec10
    // XP2 declaration 0x256f4a0
    // XP2 declaration 0x256f4d0
    // XP2 declaration 0x256fe30
    // XP2 declaration 0x256fe60
    // XP2 declaration 0x2570700
    // XP2 declaration 0x2570730
    // XP2 declaration 0x2570fd0
    // XP2 declaration 0x2571000
    virtual ~CollectionFactory();
    // XP2 declaration 0x243e190
    // XP2 declaration 0x2456c30
    // XP2 declaration 0x24576f0
    // XP2 declaration 0x24582a0
    // XP2 declaration 0x2458c40
    // XP2 declaration 0x2459540
    // XP2 declaration 0x2459fe0
    // XP2 declaration 0x245a9a0
    // XP2 declaration 0x245b330
    // XP2 declaration 0x245be00
    // XP2 declaration 0x245c6c0
    // XP2 declaration 0x245cf90
    // XP2 declaration 0x245d8a0
    // XP2 declaration 0x245edc0
    // XP2 declaration 0x245f6c0
    // XP2 declaration 0x245ffc0
    // XP2 declaration 0x2460850
    // XP2 declaration 0x24610e0
    // XP2 declaration 0x2461970
    // XP2 declaration 0x2462250
    // XP2 declaration 0x2462b20
    // XP2 declaration 0x2463a70
    // XP2 declaration 0x2464330
    // XP2 declaration 0x2464c00
    // XP2 declaration 0x24654d0
    // XP2 declaration 0x2465da0
    // XP2 declaration 0x2466740
    // XP2 declaration 0x2467040
    // XP2 declaration 0x2467910
    // XP2 declaration 0x25603d0
    // XP2 declaration 0x2560ca0
    // XP2 declaration 0x2561780
    // XP2 declaration 0x2562070
    // XP2 declaration 0x2562ae0
    // XP2 declaration 0x25633b0
    // XP2 declaration 0x2563c80
    // XP2 declaration 0x25647e0
    // XP2 declaration 0x2565180
    // XP2 declaration 0x2565a50
    // XP2 declaration 0x2566320
    // XP2 declaration 0x2566bd0
    // XP2 declaration 0x25674c0
    // XP2 declaration 0x2567d90
    // XP2 declaration 0x2568660
    // XP2 declaration 0x2568f30
    // XP2 declaration 0x2569800
    // XP2 declaration 0x256a150
    // XP2 declaration 0x256aa20
    // XP2 declaration 0x256b2f0
    // XP2 declaration 0x256bc90
    // XP2 declaration 0x256c670
    // XP2 declaration 0x256cf40
    // XP2 declaration 0x256d8a0
    // XP2 declaration 0x256e170
    // XP2 declaration 0x256ec30
    // XP2 declaration 0x256f4f0
    // XP2 declaration 0x256fe80
    // XP2 declaration 0x2570750
    // XP2 declaration 0x2571020
    virtual GameEffects::CollectionTypeId GetTypeId() const;
    // XP2 declaration 0x243e1a0
    // XP2 declaration 0x2456c40
    // XP2 declaration 0x2457700
    // XP2 declaration 0x24582b0
    // XP2 declaration 0x2458c50
    // XP2 declaration 0x2459550
    // XP2 declaration 0x2459ff0
    // XP2 declaration 0x245a9b0
    // XP2 declaration 0x245b340
    // XP2 declaration 0x245be10
    // XP2 declaration 0x245c6d0
    // XP2 declaration 0x245cfa0
    // XP2 declaration 0x245d8b0
    // XP2 declaration 0x245edd0
    // XP2 declaration 0x245f6d0
    // XP2 declaration 0x245ffd0
    // XP2 declaration 0x2460860
    // XP2 declaration 0x24610f0
    // XP2 declaration 0x2461980
    // XP2 declaration 0x2462260
    // XP2 declaration 0x2462b30
    // XP2 declaration 0x2463a80
    // XP2 declaration 0x2464340
    // XP2 declaration 0x2464c10
    // XP2 declaration 0x24654e0
    // XP2 declaration 0x2465db0
    // XP2 declaration 0x2466750
    // XP2 declaration 0x2467050
    // XP2 declaration 0x2467920
    // XP2 declaration 0x25603e0
    // XP2 declaration 0x2560cb0
    // XP2 declaration 0x2561790
    // XP2 declaration 0x2562080
    // XP2 declaration 0x2562af0
    // XP2 declaration 0x25633c0
    // XP2 declaration 0x2563c90
    // XP2 declaration 0x25647f0
    // XP2 declaration 0x2565190
    // XP2 declaration 0x2565a60
    // XP2 declaration 0x2566330
    // XP2 declaration 0x2566be0
    // XP2 declaration 0x25674d0
    // XP2 declaration 0x2567da0
    // XP2 declaration 0x2568670
    // XP2 declaration 0x2568f40
    // XP2 declaration 0x2569810
    // XP2 declaration 0x256a160
    // XP2 declaration 0x256aa30
    // XP2 declaration 0x256b300
    // XP2 declaration 0x256bca0
    // XP2 declaration 0x256c680
    // XP2 declaration 0x256cf50
    // XP2 declaration 0x256d8b0
    // XP2 declaration 0x256e180
    // XP2 declaration 0x256ec40
    // XP2 declaration 0x256f500
    // XP2 declaration 0x256fe90
    // XP2 declaration 0x2570760
    // XP2 declaration 0x2571030
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x243e1b0
    // XP2 declaration 0x2456c50
    // XP2 declaration 0x2457710
    // XP2 declaration 0x24582c0
    // XP2 declaration 0x2458c60
    // XP2 declaration 0x2459560
    // XP2 declaration 0x245a000
    // XP2 declaration 0x245a9c0
    // XP2 declaration 0x245b350
    // XP2 declaration 0x245be20
    // XP2 declaration 0x245c6e0
    // XP2 declaration 0x245cfb0
    // XP2 declaration 0x245d8c0
    // XP2 declaration 0x245ede0
    // XP2 declaration 0x245f6e0
    // XP2 declaration 0x245ffe0
    // XP2 declaration 0x2460870
    // XP2 declaration 0x2461100
    // XP2 declaration 0x2461990
    // XP2 declaration 0x2462270
    // XP2 declaration 0x2462b40
    // XP2 declaration 0x2463a90
    // XP2 declaration 0x2464350
    // XP2 declaration 0x2464c20
    // XP2 declaration 0x24654f0
    // XP2 declaration 0x2465dc0
    // XP2 declaration 0x2466760
    // XP2 declaration 0x2467060
    // XP2 declaration 0x2467930
    // XP2 declaration 0x25603f0
    // XP2 declaration 0x2560cc0
    // XP2 declaration 0x25617a0
    // XP2 declaration 0x2562090
    // XP2 declaration 0x2562b00
    // XP2 declaration 0x25633d0
    // XP2 declaration 0x2563ca0
    // XP2 declaration 0x2564800
    // XP2 declaration 0x25651a0
    // XP2 declaration 0x2565a70
    // XP2 declaration 0x2566340
    // XP2 declaration 0x2566bf0
    // XP2 declaration 0x25674e0
    // XP2 declaration 0x2567db0
    // XP2 declaration 0x2568680
    // XP2 declaration 0x2568f50
    // XP2 declaration 0x2569820
    // XP2 declaration 0x256a170
    // XP2 declaration 0x256aa40
    // XP2 declaration 0x256b310
    // XP2 declaration 0x256bcb0
    // XP2 declaration 0x256c690
    // XP2 declaration 0x256cf60
    // XP2 declaration 0x256d8c0
    // XP2 declaration 0x256e190
    // XP2 declaration 0x256ec50
    // XP2 declaration 0x256f510
    // XP2 declaration 0x256fea0
    // XP2 declaration 0x2570770
    // XP2 declaration 0x2571040
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x243e1c0
    // XP2 declaration 0x2456c60
    // XP2 declaration 0x2457720
    // XP2 declaration 0x24582d0
    // XP2 declaration 0x2458c70
    // XP2 declaration 0x2459570
    // XP2 declaration 0x245a010
    // XP2 declaration 0x245a9d0
    // XP2 declaration 0x245b360
    // XP2 declaration 0x245be30
    // XP2 declaration 0x245c6f0
    // XP2 declaration 0x245cfc0
    // XP2 declaration 0x245d8d0
    // XP2 declaration 0x245edf0
    // XP2 declaration 0x245f6f0
    // XP2 declaration 0x245fff0
    // XP2 declaration 0x2460880
    // XP2 declaration 0x2461110
    // XP2 declaration 0x24619a0
    // XP2 declaration 0x2462280
    // XP2 declaration 0x2462b50
    // XP2 declaration 0x2463aa0
    // XP2 declaration 0x2464360
    // XP2 declaration 0x2464c30
    // XP2 declaration 0x2465500
    // XP2 declaration 0x2465dd0
    // XP2 declaration 0x2466770
    // XP2 declaration 0x2467070
    // XP2 declaration 0x2467940
    // XP2 declaration 0x2560400
    // XP2 declaration 0x2560cd0
    // XP2 declaration 0x25617b0
    // XP2 declaration 0x25620a0
    // XP2 declaration 0x2562b10
    // XP2 declaration 0x25633e0
    // XP2 declaration 0x2563cb0
    // XP2 declaration 0x2564810
    // XP2 declaration 0x25651b0
    // XP2 declaration 0x2565a80
    // XP2 declaration 0x2566350
    // XP2 declaration 0x2566c00
    // XP2 declaration 0x25674f0
    // XP2 declaration 0x2567dc0
    // XP2 declaration 0x2568690
    // XP2 declaration 0x2568f60
    // XP2 declaration 0x2569830
    // XP2 declaration 0x256a180
    // XP2 declaration 0x256aa50
    // XP2 declaration 0x256b320
    // XP2 declaration 0x256bcc0
    // XP2 declaration 0x256c6a0
    // XP2 declaration 0x256cf70
    // XP2 declaration 0x256d8d0
    // XP2 declaration 0x256e1a0
    // XP2 declaration 0x256ec60
    // XP2 declaration 0x256f520
    // XP2 declaration 0x256feb0
    // XP2 declaration 0x2570780
    // XP2 declaration 0x2571050
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);
private:
    // XP2 declaration 0x243e400
    // XP2 declaration 0x2456de0
    // XP2 declaration 0x24578a0
    // XP2 declaration 0x2458450
    // XP2 declaration 0x2458df0
    // XP2 declaration 0x24596f0
    // XP2 declaration 0x245a190
    // XP2 declaration 0x245ab50
    // XP2 declaration 0x245b4e0
    // XP2 declaration 0x245bfb0
    // XP2 declaration 0x245c870
    // XP2 declaration 0x245d140
    // XP2 declaration 0x245da50
    // XP2 declaration 0x245ef70
    // XP2 declaration 0x245f870
    // XP2 declaration 0x2460170
    // XP2 declaration 0x2460a00
    // XP2 declaration 0x2461290
    // XP2 declaration 0x2461b20
    // XP2 declaration 0x2462400
    // XP2 declaration 0x2462cd0
    // XP2 declaration 0x2463c20
    // XP2 declaration 0x24644e0
    // XP2 declaration 0x2464db0
    // XP2 declaration 0x2465680
    // XP2 declaration 0x2465f50
    // XP2 declaration 0x24668f0
    // XP2 declaration 0x24671f0
    // XP2 declaration 0x2467ac0
    // XP2 declaration 0x2560580
    // XP2 declaration 0x2560e50
    // XP2 declaration 0x2561930
    // XP2 declaration 0x2562220
    // XP2 declaration 0x2562c90
    // XP2 declaration 0x2563560
    // XP2 declaration 0x2563e30
    // XP2 declaration 0x2564990
    // XP2 declaration 0x2565330
    // XP2 declaration 0x2565c00
    // XP2 declaration 0x25664d0
    // XP2 declaration 0x2566d80
    // XP2 declaration 0x2567670
    // XP2 declaration 0x2567f40
    // XP2 declaration 0x2568810
    // XP2 declaration 0x25690e0
    // XP2 declaration 0x25699b0
    // XP2 declaration 0x256a300
    // XP2 declaration 0x256abd0
    // XP2 declaration 0x256b4a0
    // XP2 declaration 0x256be40
    // XP2 declaration 0x256c820
    // XP2 declaration 0x256d0f0
    // XP2 declaration 0x256da50
    // XP2 declaration 0x256e320
    // XP2 declaration 0x256ede0
    // XP2 declaration 0x256f6a0
    // XP2 declaration 0x2570030
    // XP2 declaration 0x2570900
    // XP2 declaration 0x25711d0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x243e4e0
    // XP2 declaration 0x2456ec0
    // XP2 declaration 0x2457980
    // XP2 declaration 0x2458530
    // XP2 declaration 0x2458ed0
    // XP2 declaration 0x24597d0
    // XP2 declaration 0x245a270
    // XP2 declaration 0x245ac30
    // XP2 declaration 0x245b5c0
    // XP2 declaration 0x245c090
    // XP2 declaration 0x245c950
    // XP2 declaration 0x245d220
    // XP2 declaration 0x245db30
    // XP2 declaration 0x245f050
    // XP2 declaration 0x245f950
    // XP2 declaration 0x2460250
    // XP2 declaration 0x2460ae0
    // XP2 declaration 0x2461370
    // XP2 declaration 0x2461c00
    // XP2 declaration 0x24624e0
    // XP2 declaration 0x2462db0
    // XP2 declaration 0x2463d00
    // XP2 declaration 0x24645c0
    // XP2 declaration 0x2464e90
    // XP2 declaration 0x2465760
    // XP2 declaration 0x2466030
    // XP2 declaration 0x24669d0
    // XP2 declaration 0x24672d0
    // XP2 declaration 0x2467ba0
    // XP2 declaration 0x2560660
    // XP2 declaration 0x2560f30
    // XP2 declaration 0x2561a10
    // XP2 declaration 0x2562300
    // XP2 declaration 0x2562d70
    // XP2 declaration 0x2563640
    // XP2 declaration 0x2563f10
    // XP2 declaration 0x2564a70
    // XP2 declaration 0x2565410
    // XP2 declaration 0x2565ce0
    // XP2 declaration 0x25665b0
    // XP2 declaration 0x2566e60
    // XP2 declaration 0x2567750
    // XP2 declaration 0x2568020
    // XP2 declaration 0x25688f0
    // XP2 declaration 0x25691c0
    // XP2 declaration 0x2569a90
    // XP2 declaration 0x256a3e0
    // XP2 declaration 0x256acb0
    // XP2 declaration 0x256b580
    // XP2 declaration 0x256bf20
    // XP2 declaration 0x256c900
    // XP2 declaration 0x256d1d0
    // XP2 declaration 0x256db30
    // XP2 declaration 0x256e400
    // XP2 declaration 0x256eec0
    // XP2 declaration 0x256f780
    // XP2 declaration 0x2570110
    // XP2 declaration 0x25709e0
    // XP2 declaration 0x25712b0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
};

} // namespace GameEffects::Factories

#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include <memory>
#include <tuple>
#include <utility>
#include <vector>

namespace GameEffects::Factories {

// Linux XP2 template CollectionFactory.CollectionFactory
template<class CollectionType>
CollectionFactory<CollectionType>::CollectionFactory()
    : m_TypeId(GameCore::Utilities::MakeHash(CollectionType::GetTypeName())) {}

// Linux XP2 template CollectionFactory.Destroy
template<class CollectionType>
CollectionFactory<CollectionType>::~CollectionFactory() = default;

// Linux XP2 template CollectionFactory.GetTypeId
template<class CollectionType>
CollectionTypeId CollectionFactory<CollectionType>::GetTypeId() const { return m_TypeId; }

// Linux XP2 template CollectionFactory.GetTypeName
template<class CollectionType>
const char* CollectionFactory<CollectionType>::GetTypeName() const {
    return CollectionType::GetTypeName();
}

// Linux XP2 template CollectionFactory.GetTypeInfo
template<class CollectionType>
void CollectionFactory<CollectionType>::GetTypeInfo(TypeInfo& info) const {
    CollectionType::GetTypeInfo(info);
}

// Linux XP2 template CollectionFactory.Create
template<class CollectionType>
ModifierCollectionReference CollectionFactory<CollectionType>::Create(const CollectionParameters& params) {
    if (!params.Owner) return {};
    auto collection = GetExistingCollection(params.Owner->GetInstanceId());
    if (collection) return collection;

    Memory::Allocator<CollectionType> allocator;
    collection = std::allocate_shared<CollectionType>(allocator);
    if (!collection || !collection->Initialize(params)) return {};
    RegisterExistingCollection(collection, params.Owner->GetInstanceId());
    return collection;
}

// Linux XP2 template CollectionFactory.GetExistingCollection
template<class CollectionType>
ModifierCollectionReference CollectionFactory<CollectionType>::GetExistingCollection(int ownerId) const {
    for (const auto& c6b29 : m_Collections) { auto& id = std::get<0>(c6b29); (void)id; auto& weak = std::get<1>(c6b29); (void)weak;
        if (ownerId == id) {
            if (auto collection = weak.lock()) return std::move(collection);
        }
    }
    return {};
}

// Linux XP2 template CollectionFactory.RegisterExistingCollection
template<class CollectionType>
void CollectionFactory<CollectionType>::RegisterExistingCollection(
    ModifierCollectionReference collection, int ownerId) {
    for (auto& c6b30 : m_Collections) { auto& id = std::get<0>(c6b30); (void)id; auto& weak = std::get<1>(c6b30); (void)weak;
        if (weak.expired()) {
            id = ownerId;
            weak = collection;
            return;
        }
    }
    m_Collections.emplace_back(ownerId, collection);
}

} // namespace GameEffects::Factories
