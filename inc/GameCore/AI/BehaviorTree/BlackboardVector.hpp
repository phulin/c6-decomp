#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/BehaviorTree/BlackboardData.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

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
