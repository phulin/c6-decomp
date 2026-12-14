#include "xp2/GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26cb1a0
BehaviorTreePriority<xp2::Type<"GameCore::BuildingTypes">>::BehaviorTreePriority() {
    /* XP2 assembly
    0x26cb1a0: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x26cb1a7: mov    DWORD PTR [rdi+0x8],0x0
    0x26cb1ae: ret
    */
    xp2::unimplemented(0x26cb1a0);
}

// XP2 pending 0x26d7580
BehaviorTreePriority<xp2::Type<"GameCore::BuildingTypes">>::BehaviorTreePriority(GameCore::BuildingTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority) {
    /* XP2 assembly
    0x26d7580: mov    DWORD PTR [rdi],esi
    0x26d7582: mov    DWORD PTR [rdi+0x4],edx
    0x26d7585: mov    DWORD PTR [rdi+0x8],ecx
    0x26d7588: ret
    */
    xp2::unimplemented(0x26d7580);
}

// XP2 pending 0x26cd3a0
BehaviorTreePriority<xp2::Type<"GameCore::CivicTypes">>::BehaviorTreePriority() {
    /* XP2 assembly
    0x26cd3a0: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x26cd3a7: mov    DWORD PTR [rdi+0x8],0x0
    0x26cd3ae: ret
    */
    xp2::unimplemented(0x26cd3a0);
}

// XP2 pending 0x26d1520
BehaviorTreePriority<xp2::Type<"GameCore::CivicTypes">>::BehaviorTreePriority(GameCore::CivicTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority) {
    /* XP2 assembly
    0x26d1520: mov    DWORD PTR [rdi],esi
    0x26d1522: mov    DWORD PTR [rdi+0x4],edx
    0x26d1525: mov    DWORD PTR [rdi+0x8],ecx
    0x26d1528: ret
    */
    xp2::unimplemented(0x26d1520);
}

// XP2 pending 0x26d2d90
bool BehaviorTreePriority<xp2::Type<"GameCore::CivicTypes">>::operator<(const BehaviorTreePriority<xp2::Type<"GameCore::CivicTypes">> & other) const {
    /* XP2 assembly
    0x26d2d90: mov    ecx,DWORD PTR [rdi+0x8]
    0x26d2d93: mov    edx,DWORD PTR [rsi+0x8]
    0x26d2d96: mov    al,0x1
    0x26d2d98: cmp    ecx,edx
    0x26d2d9a: jg     26d2da9
    0x26d2d9c: cmp    ecx,edx
    0x26d2d9e: jne    26d2daa
    0x26d2da0: mov    eax,DWORD PTR [rdi+0x4]
    0x26d2da3: cmp    eax,DWORD PTR [rsi+0x4]
    0x26d2da6: setl   al
    0x26d2da9: ret
    0x26d2daa: xor    eax,eax
    0x26d2dac: ret
    */
    xp2::unimplemented(0x26d2d90);
}

// XP2 pending 0x26ccc60
BehaviorTreePriority<xp2::Type<"GameCore::DistrictTypes">>::BehaviorTreePriority() {
    /* XP2 assembly
    0x26ccc60: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x26ccc67: mov    DWORD PTR [rdi+0x8],0x0
    0x26ccc6e: ret
    */
    xp2::unimplemented(0x26ccc60);
}

// XP2 pending 0x26d4fd0
BehaviorTreePriority<xp2::Type<"GameCore::DistrictTypes">>::BehaviorTreePriority(GameCore::DistrictTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority) {
    /* XP2 assembly
    0x26d4fd0: mov    DWORD PTR [rdi],esi
    0x26d4fd2: mov    DWORD PTR [rdi+0x4],edx
    0x26d4fd5: mov    DWORD PTR [rdi+0x8],ecx
    0x26d4fd8: ret
    */
    xp2::unimplemented(0x26d4fd0);
}

// XP2 pending 0x26cbc20
BehaviorTreePriority<xp2::Type<"GameCore::ImprovementTypes">>::BehaviorTreePriority() {
    /* XP2 assembly
    0x26cbc20: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x26cbc27: mov    DWORD PTR [rdi+0x8],0x0
    0x26cbc2e: ret
    */
    xp2::unimplemented(0x26cbc20);
}

// XP2 pending 0x26d44f0
BehaviorTreePriority<xp2::Type<"GameCore::ImprovementTypes">>::BehaviorTreePriority(GameCore::ImprovementTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority) {
    /* XP2 assembly
    0x26d44f0: mov    DWORD PTR [rdi],esi
    0x26d44f2: mov    DWORD PTR [rdi+0x4],edx
    0x26d44f5: mov    DWORD PTR [rdi+0x8],ecx
    0x26d44f8: ret
    */
    xp2::unimplemented(0x26d44f0);
}

// XP2 pending 0x26caa60
BehaviorTreePriority<xp2::Type<"GameCore::TechTypes">>::BehaviorTreePriority() {
    /* XP2 assembly
    0x26caa60: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x26caa67: mov    DWORD PTR [rdi+0x8],0x0
    0x26caa6e: ret
    */
    xp2::unimplemented(0x26caa60);
}

// XP2 pending 0x26d14c0
BehaviorTreePriority<xp2::Type<"GameCore::TechTypes">>::BehaviorTreePriority(GameCore::TechTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority) {
    /* XP2 assembly
    0x26d14c0: mov    DWORD PTR [rdi],esi
    0x26d14c2: mov    DWORD PTR [rdi+0x4],edx
    0x26d14c5: mov    DWORD PTR [rdi+0x8],ecx
    0x26d14c8: ret
    */
    xp2::unimplemented(0x26d14c0);
}

// XP2 pending 0x26d2220
bool BehaviorTreePriority<xp2::Type<"GameCore::TechTypes">>::operator<(const BehaviorTreePriority<xp2::Type<"GameCore::TechTypes">> & other) const {
    /* XP2 assembly
    0x26d2220: mov    ecx,DWORD PTR [rdi+0x8]
    0x26d2223: mov    edx,DWORD PTR [rsi+0x8]
    0x26d2226: mov    al,0x1
    0x26d2228: cmp    ecx,edx
    0x26d222a: jg     26d2239
    0x26d222c: cmp    ecx,edx
    0x26d222e: jne    26d223a
    0x26d2230: mov    eax,DWORD PTR [rdi+0x4]
    0x26d2233: cmp    eax,DWORD PTR [rsi+0x4]
    0x26d2236: setl   al
    0x26d2239: ret
    0x26d223a: xor    eax,eax
    0x26d223c: ret
    */
    xp2::unimplemented(0x26d2220);
}

// XP2 pending 0x26ca320
BehaviorTreePriority<xp2::Type<"GameCore::UnitTypes">>::BehaviorTreePriority() {
    /* XP2 assembly
    0x26ca320: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x26ca327: mov    DWORD PTR [rdi+0x8],0x0
    0x26ca32e: ret
    */
    xp2::unimplemented(0x26ca320);
}

// XP2 pending 0x26d7250
BehaviorTreePriority<xp2::Type<"GameCore::UnitTypes">>::BehaviorTreePriority(GameCore::UnitTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority) {
    /* XP2 assembly
    0x26d7250: mov    DWORD PTR [rdi],esi
    0x26d7252: mov    DWORD PTR [rdi+0x4],edx
    0x26d7255: mov    DWORD PTR [rdi+0x8],ecx
    0x26d7258: ret
    */
    xp2::unimplemented(0x26d7250);
}

// XP2 pending 0x26cc360
BehaviorTreePriority<xp2::Type<"unsigned int">>::BehaviorTreePriority() {
    /* XP2 assembly
    0x26cc360: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x26cc367: mov    DWORD PTR [rdi+0x8],0x0
    0x26cc36e: ret
    */
    xp2::unimplemented(0x26cc360);
}

// XP2 pending 0x26d1750
BehaviorTreePriority<xp2::Type<"unsigned int">>::BehaviorTreePriority(unsigned int item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority) {
    /* XP2 assembly
    0x26d1750: mov    DWORD PTR [rdi],esi
    0x26d1752: mov    DWORD PTR [rdi+0x4],edx
    0x26d1755: mov    DWORD PTR [rdi+0x8],ecx
    0x26d1758: ret
    */
    xp2::unimplemented(0x26d1750);
}

} // namespace xp2::GameCore::AI::BehaviorTree
