#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::BehaviorTree { class Blackboard; }
namespace GameCore::AI::BehaviorTree { class Factory; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/BehaviorTree/BlackboardVector.hpp"
#include "uint.hpp"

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

} // namespace GameCore::AI::BehaviorTree
