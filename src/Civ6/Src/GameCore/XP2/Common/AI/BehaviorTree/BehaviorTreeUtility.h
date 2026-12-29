#pragma once

#include "Reconstruction/inc/Libraries.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::AI::BehaviorTree {

enum class BEHAVIOR_TREE_PRIORITY : int32 { BTP_NO_PRIORITY = 0, BTP_LOW_PRIORITY = 1, BTP_MEDIUM_PRIORITY = 2, BTP_HIGH_PRIORITY = 3, };

template<class T>
struct BehaviorTreePriority {
    T Item;
    int NumTurns;
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;
    // XP2 declaration 0x26ca320
    // XP2 declaration 0x26caa60
    // XP2 declaration 0x26cb1a0
    // XP2 declaration 0x26cbc20
    // XP2 declaration 0x26cc360
    // XP2 declaration 0x26ccc60
    // XP2 declaration 0x26cd3a0
    BehaviorTreePriority();
    // XP2 declaration 0x26d14c0
    // XP2 declaration 0x26d1520
    // XP2 declaration 0x26d1750
    // XP2 declaration 0x26d44f0
    // XP2 declaration 0x26d4fd0
    // XP2 declaration 0x26d7250
    // XP2 declaration 0x26d7580
    BehaviorTreePriority(T item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
    // XP2 declaration 0x26d2220
    // XP2 declaration 0x26d2d90
    bool operator<(const BehaviorTreePriority & other) const;
};

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::AI::BehaviorTree {

using TechPriority = GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>;

} // namespace GameCore::AI::BehaviorTree

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI::BehaviorTree {

using TechPriorityList = ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, ::Types::LinearAlloc::Default<1, 0> >;

using UnitPriority = GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>;

using UnitPriorityList = ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0> >;

using BuildingPriority = GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>;

using BuildingPriorityList = ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, ::Types::LinearAlloc::Default<1, 0> >;

using CivicPriority = GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>;

using CivicPriorityList = ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, ::Types::LinearAlloc::Default<1, 0> >;

using ImprovementPriority = GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>;

using ImprovementPriorityList = ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, ::Types::LinearAlloc::Default<1, 0> >;

using IdPriority = GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>;

using IdPriorityList = ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> >;

using DistrictPriority = GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>;

using DistrictPriorityList = ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI::BehaviorTree

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI::BehaviorTree {

template<class T>
class BlackboardData {
public:
    static const int AVAILABLE_INDEX = -1;
private:
    T m_data;
    int m_nextUnusedIndex;
public:
    // XP2 declaration 0x26ca3f0
    // XP2 declaration 0x26cab30
    // XP2 declaration 0x26cb270
    // XP2 declaration 0x26cb340
    // XP2 declaration 0x26cb400
    // XP2 declaration 0x26cb4d0
    // XP2 declaration 0x26cb5b0
    // XP2 declaration 0x26cbcf0
    // XP2 declaration 0x26cc430
    // XP2 declaration 0x26cc500
    // XP2 declaration 0x26ccd30
    // XP2 declaration 0x26cd470
    BlackboardData();
    // XP2 declaration 0x26c5eb0
    // XP2 declaration 0x26c5fc0
    // XP2 declaration 0x26c60d0
    // XP2 declaration 0x26c6170
    // XP2 declaration 0x26c6280
    // XP2 declaration 0x26c6390
    // XP2 declaration 0x26c6430
    // XP2 declaration 0x26c64d0
    // XP2 declaration 0x26c6570
    // XP2 declaration 0x26c6610
    // XP2 declaration 0x26c6720
    // XP2 declaration 0x26c6830
    ~BlackboardData();
    // XP2 declaration 0x26f0120
    // XP2 declaration 0x26f0190
    // XP2 declaration 0x26f01f0
    // XP2 declaration 0x26f0260
    // XP2 declaration 0x26f02d0
    // XP2 declaration 0x26f0340
    // XP2 declaration 0x26f03b0
    // XP2 declaration 0x26f0420
    // XP2 declaration 0x26f0490
    // XP2 declaration 0x26f04f0
    // XP2 declaration 0x26f0560
    // XP2 declaration 0x26f05d0
    // XP2 declaration 0x26f0640
    // XP2 declaration 0x26f06a0
    // XP2 declaration 0x26f0710
    // XP2 declaration 0x26f0780
    // XP2 declaration 0x26f07e0
    // XP2 declaration 0x26f0840
    // XP2 declaration 0x26f08a0
    // XP2 declaration 0x26f0900
    // XP2 declaration 0x26f0970
    // XP2 declaration 0x26f09d0
    // XP2 declaration 0x26f0a30
    // XP2 declaration 0x26f0aa0
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26ca390
    // XP2 declaration 0x26caad0
    // XP2 declaration 0x26cb210
    // XP2 declaration 0x26cb2e0
    // XP2 declaration 0x26cb3a0
    // XP2 declaration 0x26cb470
    // XP2 declaration 0x26cb550
    // XP2 declaration 0x26cbc90
    // XP2 declaration 0x26cc3d0
    // XP2 declaration 0x26cc4a0
    // XP2 declaration 0x26cccd0
    // XP2 declaration 0x26cd410
    // XP2 declaration 0x26f0180
    // XP2 declaration 0x26f0250
    // XP2 declaration 0x26f02c0
    // XP2 declaration 0x26f0330
    // XP2 declaration 0x26f03a0
    // XP2 declaration 0x26f0410
    // XP2 declaration 0x26f0480
    // XP2 declaration 0x26f0550
    // XP2 declaration 0x26f05c0
    // XP2 declaration 0x26f0630
    // XP2 declaration 0x26f0700
    // XP2 declaration 0x26f0770
    // XP2 declaration 0x26f0960
    // XP2 declaration 0x26f0a90
    int NextUnused() const;
    // XP2 declaration 0x26b2390
    // XP2 declaration 0x26b3640
    // XP2 declaration 0x26b3810
    // XP2 declaration 0x26ca360
    // XP2 declaration 0x26caaa0
    // XP2 declaration 0x26cb1e0
    // XP2 declaration 0x26cb2c0
    // XP2 declaration 0x26cb380
    // XP2 declaration 0x26cb440
    // XP2 declaration 0x26cb520
    // XP2 declaration 0x26cbc60
    // XP2 declaration 0x26cc3a0
    // XP2 declaration 0x26cc480
    // XP2 declaration 0x26ccca0
    // XP2 declaration 0x26cd3e0
    // XP2 declaration 0x26d17d0
    // XP2 declaration 0x26d1850
    // XP2 declaration 0x26d18d0
    // XP2 declaration 0x26d1950
    // XP2 declaration 0x26d19d0
    // XP2 declaration 0x26d45d0
    // XP2 declaration 0x26d4650
    // XP2 declaration 0x26da2d0
    // XP2 declaration 0x26dcbe0
    // XP2 declaration 0x26ddc30
    // XP2 declaration 0x26ddca0
    T & Data();
    // XP2 declaration 0x26e3cb0
    // XP2 declaration 0x26e3ce0
    // XP2 declaration 0x26e3d10
    // XP2 declaration 0x26e3d30
    // XP2 declaration 0x26e3d50
    // XP2 declaration 0x26e3d80
    // XP2 declaration 0x26e3db0
    // XP2 declaration 0x26e3de0
    // XP2 declaration 0x26e3e10
    // XP2 declaration 0x26e3e30
    // XP2 declaration 0x26e3e60
    // XP2 declaration 0x26e3e90
    const T & Data() const;
    operator T() const;
    // XP2 declaration 0x26ca3a0
    // XP2 declaration 0x26caae0
    // XP2 declaration 0x26cb220
    // XP2 declaration 0x26cb2f0
    // XP2 declaration 0x26cb3b0
    // XP2 declaration 0x26cb480
    // XP2 declaration 0x26cb560
    // XP2 declaration 0x26cbca0
    // XP2 declaration 0x26cc3e0
    // XP2 declaration 0x26cc4b0
    // XP2 declaration 0x26ccce0
    // XP2 declaration 0x26cd420
    void Reset();
    // XP2 declaration 0x26ce500
    // XP2 declaration 0x26ce7d0
    // XP2 declaration 0x26ceaa0
    // XP2 declaration 0x26ced70
    // XP2 declaration 0x26cef30
    // XP2 declaration 0x26cf0f0
    // XP2 declaration 0x26cf2b0
    // XP2 declaration 0x26cf470
    // XP2 declaration 0x26cf740
    // XP2 declaration 0x26cfa10
    // XP2 declaration 0x26cfbd0
    // XP2 declaration 0x26cfea0
    static void Serialize(::Serialization::OStream & saveTo, const BlackboardData & readFrom);
    // XP2 declaration 0x26cd590
    // XP2 declaration 0x26cd6d0
    // XP2 declaration 0x26cd810
    // XP2 declaration 0x26cd950
    // XP2 declaration 0x26cda90
    // XP2 declaration 0x26cdbd0
    // XP2 declaration 0x26cdd10
    // XP2 declaration 0x26cde50
    // XP2 declaration 0x26cdf90
    // XP2 declaration 0x26ce0d0
    // XP2 declaration 0x26ce210
    // XP2 declaration 0x26ce350
    static void Deserialize(::Serialization::IStream & loadFrom, BlackboardData & writeTo);
};

} // namespace GameCore::AI::BehaviorTree

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI::BehaviorTree {

template<class T>
class BlackboardVector {
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
private:
    ::Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<T >, ::Types::LinearAlloc::Default<1, 0> > m_data;
    int m_firstUnusedIndex;
public:
    // XP2 declaration 0x26c4bb0
    // XP2 declaration 0x26c4bd0
    // XP2 declaration 0x26c4bf0
    // XP2 declaration 0x26c4c10
    // XP2 declaration 0x26c4c30
    // XP2 declaration 0x26c4c50
    // XP2 declaration 0x26c4c70
    // XP2 declaration 0x26c4c90
    // XP2 declaration 0x26c4cb0
    // XP2 declaration 0x26c4cd0
    // XP2 declaration 0x26c4cf0
    // XP2 declaration 0x26c4d10
    BlackboardVector();
    // XP2 declaration 0x26e3ea0
    // XP2 declaration 0x26e3ec0
    // XP2 declaration 0x26e3ee0
    // XP2 declaration 0x26e3f00
    // XP2 declaration 0x26e3f20
    // XP2 declaration 0x26e3f40
    // XP2 declaration 0x26e3f60
    // XP2 declaration 0x26e3f80
    // XP2 declaration 0x26e3fa0
    // XP2 declaration 0x26e3fc0
    // XP2 declaration 0x26e3fe0
    // XP2 declaration 0x26e4000
    T & operator[](int index);
    // XP2 declaration 0x26e2360
    // XP2 declaration 0x26e2440
    // XP2 declaration 0x26e2520
    // XP2 declaration 0x26e2600
    // XP2 declaration 0x26e26e0
    // XP2 declaration 0x26e27c0
    // XP2 declaration 0x26e28a0
    // XP2 declaration 0x26e2980
    // XP2 declaration 0x26e2a60
    // XP2 declaration 0x26e2b40
    // XP2 declaration 0x26e2c20
    // XP2 declaration 0x26e2d00
    const T & operator[](int index) const;
    // XP2 declaration 0x26b2340
    // XP2 declaration 0x26b3600
    // XP2 declaration 0x26b37d0
    // XP2 declaration 0x26d1780
    // XP2 declaration 0x26d1800
    // XP2 declaration 0x26d1880
    // XP2 declaration 0x26d1900
    // XP2 declaration 0x26d1980
    // XP2 declaration 0x26d3320
    // XP2 declaration 0x26d4580
    // XP2 declaration 0x26d4600
    // XP2 declaration 0x26d50d0
    // XP2 declaration 0x26d5100
    // XP2 declaration 0x26d5130
    // XP2 declaration 0x26d7e00
    // XP2 declaration 0x26d7e30
    // XP2 declaration 0x26d7e60
    // XP2 declaration 0x26da290
    // XP2 declaration 0x26dcb70
    // XP2 declaration 0x26dcba0
    // XP2 declaration 0x26dcc10
    // XP2 declaration 0x26dcc40
    // XP2 declaration 0x26ddbe0
    // XP2 declaration 0x26ddc60
    T & at(int index);
    const T & at(int) const;
    // XP2 declaration 0x26b2330
    // XP2 declaration 0x26b35f0
    // XP2 declaration 0x26b37c0
    // XP2 declaration 0x26d1770
    // XP2 declaration 0x26d17f0
    // XP2 declaration 0x26d1870
    // XP2 declaration 0x26d18f0
    // XP2 declaration 0x26d1970
    // XP2 declaration 0x26d3310
    // XP2 declaration 0x26d4570
    // XP2 declaration 0x26d45f0
    // XP2 declaration 0x26d50c0
    // XP2 declaration 0x26d50f0
    // XP2 declaration 0x26d5120
    // XP2 declaration 0x26d7df0
    // XP2 declaration 0x26d7e20
    // XP2 declaration 0x26d7e50
    // XP2 declaration 0x26da280
    // XP2 declaration 0x26dcb60
    // XP2 declaration 0x26dcb90
    // XP2 declaration 0x26dcc00
    // XP2 declaration 0x26dcc30
    // XP2 declaration 0x26ddbd0
    // XP2 declaration 0x26ddc50
    size_t size() const;
    // XP2 declaration 0x26c4e60
    // XP2 declaration 0x26c4e70
    // XP2 declaration 0x26c4e80
    // XP2 declaration 0x26c4e90
    // XP2 declaration 0x26c4ea0
    // XP2 declaration 0x26c4eb0
    // XP2 declaration 0x26c4ec0
    // XP2 declaration 0x26c4ed0
    // XP2 declaration 0x26c4ee0
    // XP2 declaration 0x26c4ef0
    // XP2 declaration 0x26c4f00
    // XP2 declaration 0x26c4f10
    void reserve(size_t num);
    // XP2 declaration 0x26c4f20
    // XP2 declaration 0x26c4f40
    // XP2 declaration 0x26c4f60
    // XP2 declaration 0x26c4f80
    // XP2 declaration 0x26c4fa0
    // XP2 declaration 0x26c4fc0
    // XP2 declaration 0x26c4fe0
    // XP2 declaration 0x26c5000
    // XP2 declaration 0x26c5020
    // XP2 declaration 0x26c5040
    // XP2 declaration 0x26c5060
    // XP2 declaration 0x26c5080
    void clear();
    // XP2 declaration 0x26c5260
    // XP2 declaration 0x26c5370
    // XP2 declaration 0x26c5480
    // XP2 declaration 0x26c5520
    // XP2 declaration 0x26c5570
    // XP2 declaration 0x26c55c0
    // XP2 declaration 0x26c5630
    // XP2 declaration 0x26c56f0
    // XP2 declaration 0x26c5800
    // XP2 declaration 0x26c58a0
    // XP2 declaration 0x26c59a0
    // XP2 declaration 0x26c5ab0
    T & emplace();
    // XP2 declaration 0x26e22e0
    // XP2 declaration 0x26e23c0
    // XP2 declaration 0x26e24a0
    // XP2 declaration 0x26e2580
    // XP2 declaration 0x26e2660
    // XP2 declaration 0x26e2740
    // XP2 declaration 0x26e2820
    // XP2 declaration 0x26e2900
    // XP2 declaration 0x26e29e0
    // XP2 declaration 0x26e2ac0
    // XP2 declaration 0x26e2ba0
    // XP2 declaration 0x26e2c80
    int emplace(const T & val);
    // XP2 declaration 0x26f00d0
    // XP2 declaration 0x26f0130
    // XP2 declaration 0x26f01a0
    // XP2 declaration 0x26f0200
    // XP2 declaration 0x26f0270
    // XP2 declaration 0x26f02e0
    // XP2 declaration 0x26f0350
    // XP2 declaration 0x26f03c0
    // XP2 declaration 0x26f0430
    // XP2 declaration 0x26f04a0
    // XP2 declaration 0x26f0500
    // XP2 declaration 0x26f0570
    // XP2 declaration 0x26f05e0
    // XP2 declaration 0x26f0650
    // XP2 declaration 0x26f06b0
    // XP2 declaration 0x26f0720
    // XP2 declaration 0x26f0790
    // XP2 declaration 0x26f07f0
    // XP2 declaration 0x26f0850
    // XP2 declaration 0x26f08b0
    // XP2 declaration 0x26f0910
    // XP2 declaration 0x26f0980
    // XP2 declaration 0x26f09e0
    // XP2 declaration 0x26f0a40
    void free(uint num);
    // XP2 declaration 0x26ce390
    // XP2 declaration 0x26ce660
    // XP2 declaration 0x26ce930
    // XP2 declaration 0x26cec00
    // XP2 declaration 0x26cedc0
    // XP2 declaration 0x26cef80
    // XP2 declaration 0x26cf140
    // XP2 declaration 0x26cf300
    // XP2 declaration 0x26cf5d0
    // XP2 declaration 0x26cf8a0
    // XP2 declaration 0x26cfa60
    // XP2 declaration 0x26cfd30
    static void Serialize(::Serialization::OStream & saveTo, const BlackboardVector & readFrom);
    // XP2 declaration 0x26cd490
    // XP2 declaration 0x26cd5d0
    // XP2 declaration 0x26cd710
    // XP2 declaration 0x26cd850
    // XP2 declaration 0x26cd990
    // XP2 declaration 0x26cdad0
    // XP2 declaration 0x26cdc10
    // XP2 declaration 0x26cdd50
    // XP2 declaration 0x26cde90
    // XP2 declaration 0x26cdfd0
    // XP2 declaration 0x26ce110
    // XP2 declaration 0x26ce250
    static void Deserialize(::Serialization::IStream & loadFrom, BlackboardVector & writeTo);
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree { class Blackboard; }
namespace GameCore::AI::BehaviorTree { class Factory; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI::BehaviorTree {

template<class T>
class SharedData {
    friend class Factory;
    GameCore::AI::BehaviorTree::BlackboardVector<T > * m_storage;
    int m_dataType;
    uint m_index;
public:
    // XP2 declaration 0x26b2270
    // XP2 declaration 0x26b33e0
    // XP2 declaration 0x26b3420
    // XP2 declaration 0x26d1270
    // XP2 declaration 0x26d12b0
    // XP2 declaration 0x26d12f0
    // XP2 declaration 0x26d1330
    // XP2 declaration 0x26d1370
    // XP2 declaration 0x26d16c0
    // XP2 declaration 0x26d4410
    // XP2 declaration 0x26d4450
    // XP2 declaration 0x26d4ea0
    // XP2 declaration 0x26d4f00
    // XP2 declaration 0x26d4f40
    // XP2 declaration 0x26d7180
    // XP2 declaration 0x26d71c0
    // XP2 declaration 0x26d7340
    // XP2 declaration 0x26da230
    // XP2 declaration 0x26dc9c0
    // XP2 declaration 0x26dca00
    // XP2 declaration 0x26dca40
    // XP2 declaration 0x26dca80
    // XP2 declaration 0x26dda40
    // XP2 declaration 0x26dda80
    T * Get();
    // XP2 declaration 0x26b22b0
    // XP2 declaration 0x26b3190
    // XP2 declaration 0x26b35a0
    // XP2 declaration 0x26d4fe0
    // XP2 declaration 0x26d5020
    // XP2 declaration 0x26d5080
    // XP2 declaration 0x26d72e0
    // XP2 declaration 0x26d75e0
    // XP2 declaration 0x26d7680
    // XP2 declaration 0x26db290
    // XP2 declaration 0x26dcae0
    // XP2 declaration 0x26dcb20
    // XP2 declaration 0x26deb80
    // XP2 declaration 0x26ef720
    // XP2 declaration 0x26ef7b0
    // XP2 declaration 0x26ef930
    // XP2 declaration 0x26ef9c0
    // XP2 declaration 0x26efaf0
    // XP2 declaration 0x26efb80
    // XP2 declaration 0x26efcb0
    // XP2 declaration 0x26efee0
    // XP2 declaration 0x26eff70
    // XP2 declaration 0x26f0000
    // XP2 declaration 0x26f0090
    const T * Get() const;
    // XP2 declaration 0x26ef0a0
    // XP2 declaration 0x26ef0d0
    // XP2 declaration 0x26ef100
    // XP2 declaration 0x26ef130
    // XP2 declaration 0x26ef160
    // XP2 declaration 0x26ef190
    // XP2 declaration 0x26ef1c0
    // XP2 declaration 0x26ef1f0
    // XP2 declaration 0x26ef220
    // XP2 declaration 0x26ef250
    // XP2 declaration 0x26ef280
    // XP2 declaration 0x26ef2b0
    // XP2 declaration 0x26ef2e0
    // XP2 declaration 0x26ef310
    // XP2 declaration 0x26ef340
    // XP2 declaration 0x26ef370
    // XP2 declaration 0x26ef3d0
    // XP2 declaration 0x26ef400
    // XP2 declaration 0x26ef430
    // XP2 declaration 0x26ef460
    // XP2 declaration 0x26ef490
    // XP2 declaration 0x26ef4c0
    // XP2 declaration 0x26ef4f0
    // XP2 declaration 0x26ef520
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x26ef630
    // XP2 declaration 0x26ef680
    // XP2 declaration 0x26ef6d0
    // XP2 declaration 0x26ef760
    // XP2 declaration 0x26ef7f0
    // XP2 declaration 0x26ef840
    // XP2 declaration 0x26ef890
    // XP2 declaration 0x26ef8e0
    // XP2 declaration 0x26ef970
    // XP2 declaration 0x26efa00
    // XP2 declaration 0x26efa50
    // XP2 declaration 0x26efaa0
    // XP2 declaration 0x26efb30
    // XP2 declaration 0x26efbc0
    // XP2 declaration 0x26efc10
    // XP2 declaration 0x26efc60
    // XP2 declaration 0x26efd50
    // XP2 declaration 0x26efda0
    // XP2 declaration 0x26efdf0
    // XP2 declaration 0x26efe40
    // XP2 declaration 0x26efe90
    // XP2 declaration 0x26eff20
    // XP2 declaration 0x26effb0
    // XP2 declaration 0x26f0040
    void Write(::Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee430
    // XP2 declaration 0x26ee450
    // XP2 declaration 0x26ee470
    // XP2 declaration 0x26ee490
    // XP2 declaration 0x26ee4b0
    // XP2 declaration 0x26ee4d0
    // XP2 declaration 0x26ee4f0
    // XP2 declaration 0x26ee510
    // XP2 declaration 0x26ee530
    // XP2 declaration 0x26ee550
    // XP2 declaration 0x26ee570
    // XP2 declaration 0x26ee590
    // XP2 declaration 0x26ee5b0
    // XP2 declaration 0x26ee5d0
    // XP2 declaration 0x26ee5f0
    // XP2 declaration 0x26ee610
    // XP2 declaration 0x26ee630
    // XP2 declaration 0x26ee650
    // XP2 declaration 0x26ee670
    // XP2 declaration 0x26ee690
    // XP2 declaration 0x26ee6b0
    // XP2 declaration 0x26ee6d0
    // XP2 declaration 0x26ee6f0
    // XP2 declaration 0x26ee710
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eeb40
    // XP2 declaration 0x26eeb60
    // XP2 declaration 0x26eeb80
    // XP2 declaration 0x26eeba0
    // XP2 declaration 0x26eebc0
    // XP2 declaration 0x26eebe0
    // XP2 declaration 0x26eec00
    // XP2 declaration 0x26eec20
    // XP2 declaration 0x26eec40
    // XP2 declaration 0x26eec60
    // XP2 declaration 0x26eec80
    // XP2 declaration 0x26eeca0
    // XP2 declaration 0x26eecc0
    // XP2 declaration 0x26eece0
    // XP2 declaration 0x26eed00
    // XP2 declaration 0x26eed20
    // XP2 declaration 0x26eed40
    // XP2 declaration 0x26eed60
    // XP2 declaration 0x26eed80
    // XP2 declaration 0x26eeda0
    // XP2 declaration 0x26eedc0
    // XP2 declaration 0x26eede0
    // XP2 declaration 0x26eee00
    // XP2 declaration 0x26eee20
    void Release();
    // XP2 declaration 0x26eeb20
    int DataType() const;
    // XP2 declaration 0x26eeb30
    uint Index() const;
    // XP2 declaration 0x26eded0
    // XP2 declaration 0x26ee120
    // XP2 declaration 0x26ee150
    // XP2 declaration 0x26ee2b0
    // XP2 declaration 0x26ee370
    // XP2 declaration 0x26ee3c0
    // XP2 declaration 0x26ee3f0
    // XP2 declaration 0x26ee420
    static SharedData Zero();
private:
    // XP2 declaration 0x26e2390
    // XP2 declaration 0x26e2470
    // XP2 declaration 0x26e2550
    // XP2 declaration 0x26e2630
    // XP2 declaration 0x26e2710
    // XP2 declaration 0x26e27f0
    // XP2 declaration 0x26e28d0
    // XP2 declaration 0x26e29b0
    // XP2 declaration 0x26e2a90
    // XP2 declaration 0x26e2b70
    // XP2 declaration 0x26e2c50
    // XP2 declaration 0x26e2d30
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<T > * vec, int dataType, uint index);
};

// Linux XP2 template BehaviorTreePriority.default
template<class T>
BehaviorTreePriority<T>::BehaviorTreePriority()
    : Item(static_cast<T>(-1)), NumTurns(-1), Priority(BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY) {}

// Linux XP2 template BehaviorTreePriority.value
template<class T>
BehaviorTreePriority<T>::BehaviorTreePriority(T item, int turns, BEHAVIOR_TREE_PRIORITY priority)
    : Item(item), NumTurns(turns), Priority(priority) {}

// Linux XP2 template BehaviorTreePriority.less
template<class T>
bool BehaviorTreePriority<T>::operator<(const BehaviorTreePriority& other) const {
    if (Priority > other.Priority) return true;
    if (Priority == other.Priority) return NumTurns < other.NumTurns;
    return false;
}

// Linux XP2 template BlackboardData.default
template<class T>
BlackboardData<T>::BlackboardData() : m_data(), m_nextUnusedIndex(AVAILABLE_INDEX) {}

// Linux XP2 template BlackboardData.copy
// Implicit memberwise copy constructor on the generated class.

// Linux XP2 template BlackboardData.~BlackboardData
template<class T>
BlackboardData<T>::~BlackboardData() { m_nextUnusedIndex = AVAILABLE_INDEX; }

// Linux XP2 template BlackboardData.Data
template<class T>
T& BlackboardData<T>::Data() { return m_data; }

// Linux XP2 template BlackboardData.DataConst
template<class T>
const T& BlackboardData<T>::Data() const { return m_data; }

// Linux XP2 template BlackboardData.NextUnusedConst
template<class T>
int BlackboardData<T>::NextUnused() const { return m_nextUnusedIndex; }

// Linux XP2 template BlackboardData.Reset
template<class T>
void BlackboardData<T>::Reset() { m_nextUnusedIndex = AVAILABLE_INDEX; }

// Linux XP2 template BlackboardData.Uninitialize
template<class T>
void BlackboardData<T>::Uninitialize(int nextUnused) { m_nextUnusedIndex = nextUnused; }

// Linux XP2 template BlackboardData.Serialize
template<class T>
void BlackboardData<T>::Serialize(Serialization::OStream& out, const BlackboardData& slot) {
    const int version = 1;
    out << version;
    out << slot.m_data;
    out << slot.m_nextUnusedIndex;
}

// Linux XP2 template BlackboardData.Deserialize
template<class T>
void BlackboardData<T>::Deserialize(Serialization::IStream& in, BlackboardData& slot) {
    int version;
    in >> version;
    in >> slot.m_data;
    in >> slot.m_nextUnusedIndex;
}

// Linux XP2 template BlackboardVector.BlackboardVector
template<class T>
BlackboardVector<T>::BlackboardVector() : m_firstUnusedIndex(FREE_BUT_NO_FOLLOWUP_INDEX) {}

// Generated class uses implicit destruction and copy assignment.
// Linux XP2 template BlackboardVector.~BlackboardVector
// Linux XP2 template BlackboardVector.operator=

// Linux XP2 template BlackboardVector.reserve
template<class T>
void BlackboardVector<T>::reserve(size_t num) { m_data.reserve(num); }

// Linux XP2 template BlackboardVector.clear
template<class T>
void BlackboardVector<T>::clear() {
    m_data.clear();
    m_firstUnusedIndex = FREE_BUT_NO_FOLLOWUP_INDEX;
}

// Linux XP2 template BlackboardVector.sizeConst
template<class T>
size_t BlackboardVector<T>::size() const { return m_data.size(); }

// Linux XP2 template BlackboardVector.at
template<class T>
T& BlackboardVector<T>::at(int index) { return m_data[index].Data(); }

// Linux XP2 template BlackboardVector.operator[]
template<class T>
T& BlackboardVector<T>::operator[](int index) { return m_data[index].Data(); }

// Linux XP2 template BlackboardVector.operator[]Const
template<class T>
const T& BlackboardVector<T>::operator[](int index) const { return m_data[index].Data(); }

// Linux XP2 template BlackboardVector.free
template<class T>
void BlackboardVector<T>::free(uint num) {
    if (num >= m_data.size() || m_data[num].NextUnused() != AVAILABLE_INDEX) return;
    m_data[num].Uninitialize(m_firstUnusedIndex);
    m_firstUnusedIndex = static_cast<int>(num);
}

// Linux XP2 template BlackboardVector.emplace
template<class T>
T& BlackboardVector<T>::emplace() {
    if (m_firstUnusedIndex < 0) return m_data.emplace_back().Data();
    auto& slot = m_data[m_firstUnusedIndex];
    m_firstUnusedIndex = slot.NextUnused();
    slot.Reset();
    return slot.Data();
}

// Linux XP2 template BlackboardVector.insert
template<class T>
int BlackboardVector<T>::emplace(const T& val) {
    const int index = m_firstUnusedIndex;
    if (index < 0) {
        m_data.emplace_back().Data() = val;
        return static_cast<int>(m_data.size() - 1);
    }
    auto& slot = m_data[index];
    m_firstUnusedIndex = slot.NextUnused();
    slot.Reset();
    slot.Data() = val;
    return index;
}

// Linux XP2 template BlackboardVector.Serialize
template<class T>
void BlackboardVector<T>::Serialize(Serialization::OStream& out, const BlackboardVector& list) {
    const int version = 1;
    out << version;
    out << list.m_data;
    out << list.m_firstUnusedIndex;
}

// Linux XP2 template BlackboardVector.Deserialize
template<class T>
void BlackboardVector<T>::Deserialize(Serialization::IStream& in, BlackboardVector& list) {
    int version;
    in >> version;
    in >> list.m_data;
    in >> list.m_firstUnusedIndex;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 template SharedData.Zero
template<class T>
SharedData<T> SharedData<T>::Zero() {
    SharedData result;
    result.m_storage = nullptr;
    result.m_dataType = -1;
    result.m_index = UINT32_MAX;
    return result;
}

// Linux XP2 template SharedData.Initialize
template<class T>
void SharedData<T>::Initialize(BlackboardVector<T>* vec, int dataType, uint index) {
    m_storage = vec;
    m_dataType = dataType;
    m_index = index;
}

// Linux XP2 template SharedData.DataTypeConst
template<class T>
int SharedData<T>::DataType() const { return m_dataType; }

// Linux XP2 template SharedData.IndexConst
template<class T>
uint SharedData<T>::Index() const { return m_index; }

// Linux XP2 template SharedData.Get
template<class T>
T* SharedData<T>::Get() {
    if (!m_storage || m_index == UINT32_MAX || m_index >= m_storage->size()) return nullptr;
    return &m_storage->at(static_cast<int>(m_index));
}

// Linux XP2 template SharedData.GetConst
template<class T>
const T* SharedData<T>::Get() const {
    if (!m_storage || m_index == UINT32_MAX || m_index >= m_storage->size()) return nullptr;
    return &m_storage->at(static_cast<int>(m_index));
}

// Linux XP2 template SharedData.Release
template<class T>
void SharedData<T>::Release() {
    if (m_storage) m_storage->free(m_index);
}

// Linux XP2 template SharedData.WriteConst
template<class T>
void SharedData<T>::Write(Serialization::OStream& stream) const {
    stream << m_dataType;
    stream << (Get() ? m_index : UINT32_MAX);
}

// Linux XP2 template SharedData.Read
template<class T>
void SharedData<T>::Read(Serialization::IStream& stream) {
    stream >> m_dataType;
    stream >> m_index;
}

} // namespace GameCore::AI::BehaviorTree

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore { struct PlotCoord; }

namespace Serialization {

template<class T, class A>
OStream& operator<<(OStream&, const ::Types::Vector<T, A>&);
template<class T, class A>
IStream& operator>>(IStream&, ::Types::Vector<T, A>&);
template<class A, String::Encoding E>
OStream& operator<<(OStream&, const String::BasicT<A, E>&);
template<class A, String::Encoding E>
IStream& operator>>(IStream&, String::BasicT<A, E>&);
OStream& operator<<(OStream&, const GameCore::PlotCoord&);
IStream& operator>>(IStream&, GameCore::PlotCoord&);
OStream& operator<<(OStream&, const FixedPointT<8>&);
IStream& operator>>(IStream&, FixedPointT<8>&);

OStream& operator<<(OStream& out, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>& value);
IStream& operator>>(IStream& in, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>& value);
OStream& operator<<(OStream& out, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>& value);
IStream& operator>>(IStream& in, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>& value);
OStream& operator<<(OStream& out, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>& value);
IStream& operator>>(IStream& in, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>& value);
OStream& operator<<(OStream& out, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>& value);
IStream& operator>>(IStream& in, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>& value);
OStream& operator<<(OStream& out, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>& value);
IStream& operator>>(IStream& in, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>& value);
OStream& operator<<(OStream& out, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>& value);
IStream& operator>>(IStream& in, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>& value);
OStream& operator<<(OStream& out, const GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned>& value);
IStream& operator>>(IStream& in, GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned>& value);

} // namespace Serialization
