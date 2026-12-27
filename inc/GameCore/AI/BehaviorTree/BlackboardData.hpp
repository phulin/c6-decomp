#pragma once

#include "Libraries.hpp"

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
