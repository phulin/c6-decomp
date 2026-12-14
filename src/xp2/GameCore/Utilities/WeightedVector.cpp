#include "xp2/GameCore/Utilities/WeightedVector.hpp"

namespace xp2::GameCore::Utilities {

// XP2 pending 0x297ac90
WeightedVector<xp2::Type<"FixedPointT<8>, 1">>::WeightedVector() {
    /* XP2 assembly
    0x297ac90: jmp    1ea2220 <Types::Vector<GameCore::Utilities::WeightedVector<FixedPointT<8u>, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<FixedPointT<8u>, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x297ac90);
}

// XP2 pending 0x297ad10
unsigned int WeightedVector<xp2::Type<"FixedPointT<8>, 1">>::push_back(const xp2::Type<"FixedPointT<8>"> & element, int iWeight) {
    /* XP2 assembly
    0x297ad10: push   rbp
    0x297ad11: push   r15
    0x297ad13: push   r14
    0x297ad15: push   rbx
    0x297ad16: push   rax
    0x297ad17: mov    r15d,edx
    0x297ad1a: mov    rbx,rsi
    0x297ad1d: mov    r14,rdi
    0x297ad20: mov    rbp,rsp
    0x297ad23: mov    rdi,rbp
    0x297ad26: call   1fb4370 <GameCore::Utilities::WeightedVector<FixedPointT<8u>, 1>::WeightedElement::WeightedElement()@plt>
    0x297ad2b: mov    rdi,rbp
    0x297ad2e: mov    rsi,rbx
    0x297ad31: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x297ad36: mov    DWORD PTR [rsp+0x4],r15d
    0x297ad3b: mov    rdi,r14
    0x297ad3e: mov    rsi,rbp
    0x297ad41: call   1f39070 <Types::Vector<GameCore::Utilities::WeightedVector<FixedPointT<8u>, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<FixedPointT<8u>, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<FixedPointT<8u>, 1>::WeightedElement const&)@plt>
    0x297ad46: add    rsp,0x8
    0x297ad4a: pop    rbx
    0x297ad4b: pop    r14
    0x297ad4d: pop    r15
    0x297ad4f: pop    rbp
    0x297ad50: ret
    */
    xp2::unimplemented(0x297ad10);
}

// XP2 pending 0x297ad60
int WeightedVector<xp2::Type<"FixedPointT<8>, 1">>::size() const {
    /* XP2 assembly
    0x297ad60: jmp    1f9f1b0 <Types::Vector<GameCore::Utilities::WeightedVector<FixedPointT<8u>, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<FixedPointT<8u>, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x297ad60);
}

// XP2 pending 0x297ae60
WeightedVector<xp2::Type<"FixedPointT<8>, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x297ae60: jmp    1e229f0 <Types::Vector<GameCore::Utilities::WeightedVector<FixedPointT<8u>, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<FixedPointT<8u>, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x297ae60);
}

// XP2 pending 0x2832da0
WeightedVector<xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2832da0: jmp    1ed5740 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2832da0);
}

// XP2 pending 0x2832dd0
void WeightedVector<xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1">>::reserve(unsigned int uiNewSize) {
    /* XP2 assembly
    0x2832dd0: mov    esi,esi
    0x2832dd2: jmp    1ea7530 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, 1u, 1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2832dd0);
}

// XP2 pending 0x2832e20
unsigned int WeightedVector<xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1">>::push_back(xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *const"> & element, int iWeight) {
    /* XP2 assembly
    0x2832e20: push   rbp
    0x2832e21: push   r15
    0x2832e23: push   r14
    0x2832e25: push   rbx
    0x2832e26: sub    rsp,0x18
    0x2832e2a: mov    ebp,edx
    0x2832e2c: mov    rbx,rsi
    0x2832e2f: mov    r14,rdi
    0x2832e32: lea    r15,[rsp+0x8]
    0x2832e37: mov    rdi,r15
    0x2832e3a: call   1fb3ed0 <GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement::WeightedElement()@plt>
    0x2832e3f: mov    rax,QWORD PTR [rbx]
    0x2832e42: mov    QWORD PTR [rsp+0x8],rax
    0x2832e47: mov    DWORD PTR [rsp+0x10],ebp
    0x2832e4b: mov    rdi,r14
    0x2832e4e: mov    rsi,r15
    0x2832e51: call   1e74f40 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement const&)@plt>
    0x2832e56: add    rsp,0x18
    0x2832e5a: pop    rbx
    0x2832e5b: pop    r14
    0x2832e5d: pop    r15
    0x2832e5f: pop    rbp
    0x2832e60: ret
    */
    xp2::unimplemented(0x2832e20);
}

// XP2 pending 0x2832e70
xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>"> * WeightedVector<xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1">>::ChooseByWeight(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName) {
    /* XP2 assembly
    0x2832e70: push   rbp
    0x2832e71: push   r15
    0x2832e73: push   r14
    0x2832e75: push   rbx
    0x2832e76: sub    rsp,0x18
    0x2832e7a: mov    r15,rdx
    0x2832e7d: mov    rbx,rsi
    0x2832e80: mov    r14,rdi
    0x2832e83: lea    rdi,[rsp+0x8]
    0x2832e88: call   1fb3ed0 <GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement::WeightedElement()@plt>
    0x2832e8d: mov    rdi,r14
    0x2832e90: call   1e61da0 <GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::GetTotalWeight()@plt>
    0x2832e95: movzx  esi,ax
    0x2832e98: mov    rdi,rbx
    0x2832e9b: mov    rdx,r15
    0x2832e9e: call   1e6d460 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::operator()(unsigned short, char const*) const@plt>
    0x2832ea3: mov    ebx,eax
    0x2832ea5: mov    rdi,r14
    0x2832ea8: call   1f49310 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x2832ead: test   eax,eax
    0x2832eaf: je     2832ef1
    0x2832eb1: movzx  ebp,bx
    0x2832eb4: xor    ebx,ebx
    0x2832eb6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2832ec0: mov    rdi,r14
    0x2832ec3: mov    rsi,rbx
    0x2832ec6: call   1e0eae0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x2832ecb: mov    ecx,DWORD PTR [rax+0x8]
    0x2832ece: mov    DWORD PTR [rsp+0x10],ecx
    0x2832ed2: mov    rax,QWORD PTR [rax]
    0x2832ed5: mov    QWORD PTR [rsp+0x8],rax
    0x2832eda: sub    ebp,ecx
    0x2832edc: js     2832ef1
    0x2832ede: add    rbx,0x1
    0x2832ee2: mov    rdi,r14
    0x2832ee5: call   1f49310 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x2832eea: mov    eax,eax
    0x2832eec: cmp    rbx,rax
    0x2832eef: jb     2832ec0
    0x2832ef1: mov    rax,QWORD PTR [rsp+0x8]
    0x2832ef6: add    rsp,0x18
    0x2832efa: pop    rbx
    0x2832efb: pop    r14
    0x2832efd: pop    r15
    0x2832eff: pop    rbp
    0x2832f00: ret
    */
    xp2::unimplemented(0x2832e70);
}

// XP2 pending 0x2832f10
xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::iterator"> WeightedVector<xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1">>::begin() {
    /* XP2 assembly
    0x2832f10: jmp    1f55ec0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, 1u, 1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x2832f10);
}

// XP2 pending 0x2832f20
xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::iterator"> WeightedVector<xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1">>::end() {
    /* XP2 assembly
    0x2832f20: jmp    1e9a110 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, 1u, 1u, 0u> >::end()@plt>
    */
    xp2::unimplemented(0x2832f20);
}

// XP2 pending 0x2832f40
WeightedVector<xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2832f40: jmp    1e16de0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2832f40);
}

// XP2 pending 0x283e690
int WeightedVector<xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1">>::GetTotalWeight() {
    /* XP2 assembly
    0x283e690: push   rbp
    0x283e691: push   r15
    0x283e693: push   r14
    0x283e695: push   rbx
    0x283e696: sub    rsp,0x18
    0x283e69a: mov    r14,rdi
    0x283e69d: call   1f49310 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x283e6a2: test   eax,eax
    0x283e6a4: je     283e6df
    0x283e6a6: xor    ebx,ebx
    0x283e6a8: lea    r15,[rsp+0x8]
    0x283e6ad: xor    ebp,ebp
    0x283e6af: nop
    0x283e6b0: mov    rdi,r14
    0x283e6b3: mov    rsi,rbx
    0x283e6b6: call   1e0eae0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x283e6bb: mov    rdi,r15
    0x283e6be: mov    rsi,rax
    0x283e6c1: call   1f3f310 <GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement::WeightedElement(GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement const&)@plt>
    0x283e6c6: add    ebp,DWORD PTR [rsp+0x10]
    0x283e6ca: add    rbx,0x1
    0x283e6ce: mov    rdi,r14
    0x283e6d1: call   1f49310 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>*, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x283e6d6: mov    eax,eax
    0x283e6d8: cmp    rbx,rax
    0x283e6db: jb     283e6b0
    0x283e6dd: jmp    283e6e1
    0x283e6df: xor    ebp,ebp
    0x283e6e1: mov    eax,ebp
    0x283e6e3: add    rsp,0x18
    0x283e6e7: pop    rbx
    0x283e6e8: pop    r14
    0x283e6ea: pop    r15
    0x283e6ec: pop    rbp
    0x283e6ed: ret
    */
    xp2::unimplemented(0x283e690);
}

// XP2 pending 0x203b990
WeightedVector<xp2::Type<"GameCore::CivicTypes, 10">>::WeightedVector() {
    /* XP2 assembly
    0x203b990: jmp    1e44ae0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, 10u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x203b990);
}

// XP2 pending 0x203b9a0
void WeightedVector<xp2::Type<"GameCore::CivicTypes, 10">>::reserve(unsigned int uiNewSize) {
    /* XP2 assembly
    0x203b9a0: mov    esi,esi
    0x203b9a2: jmp    1e8cf10 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, 10u, 1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x203b9a0);
}

// XP2 pending 0x203b9b0
unsigned int WeightedVector<xp2::Type<"GameCore::CivicTypes, 10">>::push_back(const GameCore::CivicTypes & element, int iWeight) {
    /* XP2 assembly
    0x203b9b0: push   rbp
    0x203b9b1: push   r15
    0x203b9b3: push   r14
    0x203b9b5: push   rbx
    0x203b9b6: push   rax
    0x203b9b7: mov    ebp,edx
    0x203b9b9: mov    rbx,rsi
    0x203b9bc: mov    r14,rdi
    0x203b9bf: mov    r15,rsp
    0x203b9c2: mov    rdi,r15
    0x203b9c5: call   1ed3e50 <GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement::WeightedElement()@plt>
    0x203b9ca: mov    eax,DWORD PTR [rbx]
    0x203b9cc: mov    DWORD PTR [rsp],eax
    0x203b9cf: mov    DWORD PTR [rsp+0x4],ebp
    0x203b9d3: mov    rdi,r14
    0x203b9d6: mov    rsi,r15
    0x203b9d9: call   1e22200 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, 10u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement const&)@plt>
    0x203b9de: add    rsp,0x8
    0x203b9e2: pop    rbx
    0x203b9e3: pop    r14
    0x203b9e5: pop    r15
    0x203b9e7: pop    rbp
    0x203b9e8: ret
    */
    xp2::unimplemented(0x203b9b0);
}

// XP2 pending 0x203b9f0
int WeightedVector<xp2::Type<"GameCore::CivicTypes, 10">>::size() const {
    /* XP2 assembly
    0x203b9f0: jmp    1e83c30 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, 10u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x203b9f0);
}

// XP2 pending 0x203ba00
GameCore::CivicTypes WeightedVector<xp2::Type<"GameCore::CivicTypes, 10">>::ChooseAtRandom(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName) {
    /* XP2 assembly
    0x203ba00: push   r15
    0x203ba02: push   r14
    0x203ba04: push   rbx
    0x203ba05: sub    rsp,0x10
    0x203ba09: mov    r14,rdx
    0x203ba0c: mov    r15,rsi
    0x203ba0f: mov    rbx,rdi
    0x203ba12: call   1e83c30 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, 10u, 1u, 0u> >::size() const@plt>
    0x203ba17: movzx  esi,ax
    0x203ba1a: mov    rdi,r15
    0x203ba1d: mov    rdx,r14
    0x203ba20: call   1e6d460 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::operator()(unsigned short, char const*) const@plt>
    0x203ba25: movzx  esi,ax
    0x203ba28: mov    rdi,rbx
    0x203ba2b: call   1ea3630 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, 10u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x203ba30: lea    rdi,[rsp+0x8]
    0x203ba35: mov    rsi,rax
    0x203ba38: call   1eb8ff0 <GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement::WeightedElement(GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement const&)@plt>
    0x203ba3d: mov    eax,DWORD PTR [rsp+0x8]
    0x203ba41: add    rsp,0x10
    0x203ba45: pop    rbx
    0x203ba46: pop    r14
    0x203ba48: pop    r15
    0x203ba4a: ret
    */
    xp2::unimplemented(0x203ba00);
}

// XP2 pending 0x203ba50
WeightedVector<xp2::Type<"GameCore::CivicTypes, 10">>::~WeightedVector() {
    /* XP2 assembly
    0x203ba50: jmp    1e07300 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, 10u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x203ba50);
}

// XP2 pending 0x297ae90
WeightedVector<xp2::Type<"GameCore::CivicTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x297ae90: jmp    1f37490 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x297ae90);
}

// XP2 pending 0x297aea0
int WeightedVector<xp2::Type<"GameCore::CivicTypes, 1">>::size() const {
    /* XP2 assembly
    0x297aea0: jmp    1f1b9d0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x297aea0);
}

// XP2 pending 0x297aec0
unsigned int WeightedVector<xp2::Type<"GameCore::CivicTypes, 1">>::push_back(const GameCore::CivicTypes & element, int iWeight) {
    /* XP2 assembly
    0x297aec0: push   rbp
    0x297aec1: push   r15
    0x297aec3: push   r14
    0x297aec5: push   rbx
    0x297aec6: push   rax
    0x297aec7: mov    ebp,edx
    0x297aec9: mov    rbx,rsi
    0x297aecc: mov    r14,rdi
    0x297aecf: mov    r15,rsp
    0x297aed2: mov    rdi,r15
    0x297aed5: call   1f92cb0 <GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x297aeda: mov    eax,DWORD PTR [rbx]
    0x297aedc: mov    DWORD PTR [rsp],eax
    0x297aedf: mov    DWORD PTR [rsp+0x4],ebp
    0x297aee3: mov    rdi,r14
    0x297aee6: mov    rsi,r15
    0x297aee9: call   1f880c0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement const&)@plt>
    0x297aeee: add    rsp,0x8
    0x297aef2: pop    rbx
    0x297aef3: pop    r14
    0x297aef5: pop    r15
    0x297aef7: pop    rbp
    0x297aef8: ret
    */
    xp2::unimplemented(0x297aec0);
}

// XP2 pending 0x297b010
const GameCore::CivicTypes & WeightedVector<xp2::Type<"GameCore::CivicTypes, 1">>::GetElement(unsigned int iIndex) const {
    /* XP2 assembly
    0x297b010: push   rax
    0x297b011: mov    esi,esi
    0x297b013: call   1f7ffd0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x297b018: pop    rcx
    0x297b019: ret
    */
    xp2::unimplemented(0x297b010);
}

// XP2 pending 0x297b020
void WeightedVector<xp2::Type<"GameCore::CivicTypes, 1">>::SetWeight(unsigned int iIndex, int iWeight) {
    /* XP2 assembly
    0x297b020: push   rbx
    0x297b021: mov    ebx,edx
    0x297b023: mov    esi,esi
    0x297b025: call   1e6f240 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x297b02a: mov    DWORD PTR [rax+0x4],ebx
    0x297b02d: pop    rbx
    0x297b02e: ret
    */
    xp2::unimplemented(0x297b020);
}

// XP2 pending 0x297b030
WeightedVector<xp2::Type<"GameCore::CivicTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x297b030: jmp    1e1d390 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x297b030);
}

// XP2 pending 0x2c99490
void WeightedVector<xp2::Type<"GameCore::CivicTypes, 1">>::clear() {
    /* XP2 assembly
    0x2c99490: jmp    1ec9bc0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, 1u, 1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x2c99490);
}

// XP2 pending 0x2974840
WeightedVector<xp2::Type<"GameCore::DirectionTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2974840: jmp    1e7de40 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2974840);
}

// XP2 pending 0x2974850
unsigned int WeightedVector<xp2::Type<"GameCore::DirectionTypes, 1">>::push_back(const GameCore::DirectionTypes & element, int iWeight) {
    /* XP2 assembly
    0x2974850: push   rbp
    0x2974851: push   r15
    0x2974853: push   r14
    0x2974855: push   rbx
    0x2974856: push   rax
    0x2974857: mov    ebp,edx
    0x2974859: mov    rbx,rsi
    0x297485c: mov    r14,rdi
    0x297485f: mov    r15,rsp
    0x2974862: mov    rdi,r15
    0x2974865: call   1f00a20 <GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x297486a: mov    eax,DWORD PTR [rbx]
    0x297486c: mov    DWORD PTR [rsp],eax
    0x297486f: mov    DWORD PTR [rsp+0x4],ebp
    0x2974873: mov    rdi,r14
    0x2974876: mov    rsi,r15
    0x2974879: call   1f93540 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement const&)@plt>
    0x297487e: add    rsp,0x8
    0x2974882: pop    rbx
    0x2974883: pop    r14
    0x2974885: pop    r15
    0x2974887: pop    rbp
    0x2974888: ret
    */
    xp2::unimplemented(0x2974850);
}

// XP2 pending 0x2974890
int WeightedVector<xp2::Type<"GameCore::DirectionTypes, 1">>::size() const {
    /* XP2 assembly
    0x2974890: jmp    1f54c80 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2974890);
}

// XP2 pending 0x2974930
WeightedVector<xp2::Type<"GameCore::DirectionTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2974930: jmp    1ecb490 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2974930);
}

// XP2 pending 0x2c4f9e0
WeightedVector<xp2::Type<"GameCore::DiscussionTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2c4f9e0: jmp    1e999b0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2c4f9e0);
}

// XP2 pending 0x2c4f9f0
unsigned int WeightedVector<xp2::Type<"GameCore::DiscussionTypes, 1">>::push_back(const GameCore::DiscussionTypes & element, int iWeight) {
    /* XP2 assembly
    0x2c4f9f0: push   rbp
    0x2c4f9f1: push   r15
    0x2c4f9f3: push   r14
    0x2c4f9f5: push   rbx
    0x2c4f9f6: push   rax
    0x2c4f9f7: mov    ebp,edx
    0x2c4f9f9: mov    rbx,rsi
    0x2c4f9fc: mov    r14,rdi
    0x2c4f9ff: mov    r15,rsp
    0x2c4fa02: mov    rdi,r15
    0x2c4fa05: call   1ecd3c0 <GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x2c4fa0a: mov    eax,DWORD PTR [rbx]
    0x2c4fa0c: mov    DWORD PTR [rsp],eax
    0x2c4fa0f: mov    DWORD PTR [rsp+0x4],ebp
    0x2c4fa13: mov    rdi,r14
    0x2c4fa16: mov    rsi,r15
    0x2c4fa19: call   1f07a50 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement const&)@plt>
    0x2c4fa1e: add    rsp,0x8
    0x2c4fa22: pop    rbx
    0x2c4fa23: pop    r14
    0x2c4fa25: pop    r15
    0x2c4fa27: pop    rbp
    0x2c4fa28: ret
    */
    xp2::unimplemented(0x2c4f9f0);
}

// XP2 pending 0x2c4faa0
WeightedVector<xp2::Type<"GameCore::DiscussionTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2c4faa0: jmp    1f65020 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2c4faa0);
}

// XP2 pending 0x2704960
WeightedVector<xp2::Type<"GameCore::DistrictTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2704960: jmp    1f69540 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2704960);
}

// XP2 pending 0x2704980
unsigned int WeightedVector<xp2::Type<"GameCore::DistrictTypes, 1">>::push_back(const GameCore::DistrictTypes & element, int iWeight) {
    /* XP2 assembly
    0x2704980: push   rbp
    0x2704981: push   r15
    0x2704983: push   r14
    0x2704985: push   rbx
    0x2704986: push   rax
    0x2704987: mov    ebp,edx
    0x2704989: mov    rbx,rsi
    0x270498c: mov    r14,rdi
    0x270498f: mov    r15,rsp
    0x2704992: mov    rdi,r15
    0x2704995: call   1e40400 <GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x270499a: mov    eax,DWORD PTR [rbx]
    0x270499c: mov    DWORD PTR [rsp],eax
    0x270499f: mov    DWORD PTR [rsp+0x4],ebp
    0x27049a3: mov    rdi,r14
    0x27049a6: mov    rsi,r15
    0x27049a9: call   1f08fb0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement const&)@plt>
    0x27049ae: add    rsp,0x8
    0x27049b2: pop    rbx
    0x27049b3: pop    r14
    0x27049b5: pop    r15
    0x27049b7: pop    rbp
    0x27049b8: ret
    */
    xp2::unimplemented(0x2704980);
}

// XP2 pending 0x27049c0
int WeightedVector<xp2::Type<"GameCore::DistrictTypes, 1">>::size() const {
    /* XP2 assembly
    0x27049c0: jmp    1e52f10 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x27049c0);
}

// XP2 pending 0x27049d0
GameCore::DistrictTypes WeightedVector<xp2::Type<"GameCore::DistrictTypes, 1">>::ChooseAtRandom(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName) {
    /* XP2 assembly
    0x27049d0: push   r15
    0x27049d2: push   r14
    0x27049d4: push   rbx
    0x27049d5: sub    rsp,0x10
    0x27049d9: mov    r14,rdx
    0x27049dc: mov    r15,rsi
    0x27049df: mov    rbx,rdi
    0x27049e2: call   1e52f10 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x27049e7: movzx  esi,ax
    0x27049ea: mov    rdi,r15
    0x27049ed: mov    rdx,r14
    0x27049f0: call   1e6d460 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::operator()(unsigned short, char const*) const@plt>
    0x27049f5: movzx  esi,ax
    0x27049f8: mov    rdi,rbx
    0x27049fb: call   1e7bd00 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x2704a00: lea    rdi,[rsp+0x8]
    0x2704a05: mov    rsi,rax
    0x2704a08: call   1f331f0 <GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement::WeightedElement(GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement const&)@plt>
    0x2704a0d: mov    eax,DWORD PTR [rsp+0x8]
    0x2704a11: add    rsp,0x10
    0x2704a15: pop    rbx
    0x2704a16: pop    r14
    0x2704a18: pop    r15
    0x2704a1a: ret
    */
    xp2::unimplemented(0x27049d0);
}

// XP2 pending 0x2704a20
WeightedVector<xp2::Type<"GameCore::DistrictTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2704a20: jmp    1e42ae0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2704a20);
}

// XP2 pending 0x2c9a700
void WeightedVector<xp2::Type<"GameCore::DistrictTypes, 1">>::clear() {
    /* XP2 assembly
    0x2c9a700: jmp    1e8fd10 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, 1u, 1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x2c9a700);
}

// XP2 pending 0x2c97120
WeightedVector<xp2::Type<"GameCore::GreatPersonClassTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2c97120: jmp    1e4af30 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2c97120);
}

// XP2 pending 0x2c97130
int WeightedVector<xp2::Type<"GameCore::GreatPersonClassTypes, 1">>::size() const {
    /* XP2 assembly
    0x2c97130: jmp    1ea2f70 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2c97130);
}

// XP2 pending 0x2c971b0
WeightedVector<xp2::Type<"GameCore::GreatPersonClassTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2c971b0: jmp    1ea5060 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2c971b0);
}

// XP2 pending 0x2c971c0
void WeightedVector<xp2::Type<"GameCore::GreatPersonClassTypes, 1">>::clear() {
    /* XP2 assembly
    0x2c971c0: jmp    1e055e0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement, 1u, 1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x2c971c0);
}

// XP2 pending 0x2c971d0
unsigned int WeightedVector<xp2::Type<"GameCore::GreatPersonClassTypes, 1">>::push_back(const GameCore::GreatPersonClassTypes & element, int iWeight) {
    /* XP2 assembly
    0x2c971d0: push   rbp
    0x2c971d1: push   r15
    0x2c971d3: push   r14
    0x2c971d5: push   rbx
    0x2c971d6: push   rax
    0x2c971d7: mov    ebp,edx
    0x2c971d9: mov    rbx,rsi
    0x2c971dc: mov    r14,rdi
    0x2c971df: mov    r15,rsp
    0x2c971e2: mov    rdi,r15
    0x2c971e5: call   1ec1740 <GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x2c971ea: mov    eax,DWORD PTR [rbx]
    0x2c971ec: mov    DWORD PTR [rsp],eax
    0x2c971ef: mov    DWORD PTR [rsp+0x4],ebp
    0x2c971f3: mov    rdi,r14
    0x2c971f6: mov    rsi,r15
    0x2c971f9: call   1e46c30 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement const&)@plt>
    0x2c971fe: add    rsp,0x8
    0x2c97202: pop    rbx
    0x2c97203: pop    r14
    0x2c97205: pop    r15
    0x2c97207: pop    rbp
    0x2c97208: ret
    */
    xp2::unimplemented(0x2c971d0);
}

// XP2 pending 0x29d4190
void WeightedVector<xp2::Type<"GameCore::GreatPersonIndividualTypes, 10">>::clear() {
    /* XP2 assembly
    0x29d4190: jmp    1f8b3f0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement, 10u, 1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x29d4190);
}

// XP2 pending 0x29d41c0
unsigned int WeightedVector<xp2::Type<"GameCore::GreatPersonIndividualTypes, 10">>::push_back(const GameCore::GreatPersonIndividualTypes & element, int iWeight) {
    /* XP2 assembly
    0x29d41c0: push   rbp
    0x29d41c1: push   r15
    0x29d41c3: push   r14
    0x29d41c5: push   rbx
    0x29d41c6: push   rax
    0x29d41c7: mov    ebp,edx
    0x29d41c9: mov    rbx,rsi
    0x29d41cc: mov    r14,rdi
    0x29d41cf: mov    r15,rsp
    0x29d41d2: mov    rdi,r15
    0x29d41d5: call   1ef7d60 <GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement::WeightedElement()@plt>
    0x29d41da: mov    eax,DWORD PTR [rbx]
    0x29d41dc: mov    DWORD PTR [rsp],eax
    0x29d41df: mov    DWORD PTR [rsp+0x4],ebp
    0x29d41e3: mov    rdi,r14
    0x29d41e6: mov    rsi,r15
    0x29d41e9: call   1f0e7d0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement, 10u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement const&)@plt>
    0x29d41ee: add    rsp,0x8
    0x29d41f2: pop    rbx
    0x29d41f3: pop    r14
    0x29d41f5: pop    r15
    0x29d41f7: pop    rbp
    0x29d41f8: ret
    */
    xp2::unimplemented(0x29d41c0);
}

// XP2 pending 0x29d4200
WeightedVector<xp2::Type<"GameCore::GreatPersonIndividualTypes, 10">>::WeightedVector() {
    /* XP2 assembly
    0x29d4200: jmp    1e49040 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement, 10u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x29d4200);
}

// XP2 pending 0x29d4210
int WeightedVector<xp2::Type<"GameCore::GreatPersonIndividualTypes, 10">>::size() const {
    /* XP2 assembly
    0x29d4210: jmp    1eaa740 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement, 10u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x29d4210);
}

// XP2 pending 0x29d4270
WeightedVector<xp2::Type<"GameCore::GreatPersonIndividualTypes, 10">>::~WeightedVector() {
    /* XP2 assembly
    0x29d4270: jmp    1e346b0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement, 10u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x29d4270);
}

// XP2 pending 0x2df2a40
WeightedVector<xp2::Type<"GameCore::NamedDesertTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2df2a40: jmp    1e680a0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2df2a40);
}

// XP2 pending 0x2df2a90
unsigned int WeightedVector<xp2::Type<"GameCore::NamedDesertTypes, 1">>::push_back(const GameCore::NamedDesertTypes & element, int iWeight) {
    /* XP2 assembly
    0x2df2a90: push   rbp
    0x2df2a91: push   r15
    0x2df2a93: push   r14
    0x2df2a95: push   rbx
    0x2df2a96: push   rax
    0x2df2a97: mov    ebp,edx
    0x2df2a99: mov    rbx,rsi
    0x2df2a9c: mov    r14,rdi
    0x2df2a9f: mov    r15,rsp
    0x2df2aa2: mov    rdi,r15
    0x2df2aa5: call   1ea8ee0 <GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x2df2aaa: mov    eax,DWORD PTR [rbx]
    0x2df2aac: mov    DWORD PTR [rsp],eax
    0x2df2aaf: mov    DWORD PTR [rsp+0x4],ebp
    0x2df2ab3: mov    rdi,r14
    0x2df2ab6: mov    rsi,r15
    0x2df2ab9: call   1e6eb50 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement const&)@plt>
    0x2df2abe: add    rsp,0x8
    0x2df2ac2: pop    rbx
    0x2df2ac3: pop    r14
    0x2df2ac5: pop    r15
    0x2df2ac7: pop    rbp
    0x2df2ac8: ret
    */
    xp2::unimplemented(0x2df2a90);
}

// XP2 pending 0x2df2ad0
int WeightedVector<xp2::Type<"GameCore::NamedDesertTypes, 1">>::size() const {
    /* XP2 assembly
    0x2df2ad0: jmp    1f554b0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2df2ad0);
}

// XP2 pending 0x2df2b60
WeightedVector<xp2::Type<"GameCore::NamedDesertTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2df2b60: jmp    1e6fb10 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2df2b60);
}

// XP2 pending 0x2df2ca0
WeightedVector<xp2::Type<"GameCore::NamedLakeTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2df2ca0: jmp    1ef7e10 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2df2ca0);
}

// XP2 pending 0x2df2d00
unsigned int WeightedVector<xp2::Type<"GameCore::NamedLakeTypes, 1">>::push_back(const GameCore::NamedLakeTypes & element, int iWeight) {
    /* XP2 assembly
    0x2df2d00: push   rbp
    0x2df2d01: push   r15
    0x2df2d03: push   r14
    0x2df2d05: push   rbx
    0x2df2d06: push   rax
    0x2df2d07: mov    ebp,edx
    0x2df2d09: mov    rbx,rsi
    0x2df2d0c: mov    r14,rdi
    0x2df2d0f: mov    r15,rsp
    0x2df2d12: mov    rdi,r15
    0x2df2d15: call   1ec00f0 <GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x2df2d1a: mov    eax,DWORD PTR [rbx]
    0x2df2d1c: mov    DWORD PTR [rsp],eax
    0x2df2d1f: mov    DWORD PTR [rsp+0x4],ebp
    0x2df2d23: mov    rdi,r14
    0x2df2d26: mov    rsi,r15
    0x2df2d29: call   1fa17a0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement const&)@plt>
    0x2df2d2e: add    rsp,0x8
    0x2df2d32: pop    rbx
    0x2df2d33: pop    r14
    0x2df2d35: pop    r15
    0x2df2d37: pop    rbp
    0x2df2d38: ret
    */
    xp2::unimplemented(0x2df2d00);
}

// XP2 pending 0x2df2d40
int WeightedVector<xp2::Type<"GameCore::NamedLakeTypes, 1">>::size() const {
    /* XP2 assembly
    0x2df2d40: jmp    1eff000 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2df2d40);
}

// XP2 pending 0x2df2dd0
WeightedVector<xp2::Type<"GameCore::NamedLakeTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2df2dd0: jmp    1e88270 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2df2dd0);
}

// XP2 pending 0x2df2b70
WeightedVector<xp2::Type<"GameCore::NamedMountainTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2df2b70: jmp    1edf830 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2df2b70);
}

// XP2 pending 0x2df2bc0
unsigned int WeightedVector<xp2::Type<"GameCore::NamedMountainTypes, 1">>::push_back(const GameCore::NamedMountainTypes & element, int iWeight) {
    /* XP2 assembly
    0x2df2bc0: push   rbp
    0x2df2bc1: push   r15
    0x2df2bc3: push   r14
    0x2df2bc5: push   rbx
    0x2df2bc6: push   rax
    0x2df2bc7: mov    ebp,edx
    0x2df2bc9: mov    rbx,rsi
    0x2df2bcc: mov    r14,rdi
    0x2df2bcf: mov    r15,rsp
    0x2df2bd2: mov    rdi,r15
    0x2df2bd5: call   1f03440 <GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x2df2bda: mov    eax,DWORD PTR [rbx]
    0x2df2bdc: mov    DWORD PTR [rsp],eax
    0x2df2bdf: mov    DWORD PTR [rsp+0x4],ebp
    0x2df2be3: mov    rdi,r14
    0x2df2be6: mov    rsi,r15
    0x2df2be9: call   1e01d40 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement const&)@plt>
    0x2df2bee: add    rsp,0x8
    0x2df2bf2: pop    rbx
    0x2df2bf3: pop    r14
    0x2df2bf5: pop    r15
    0x2df2bf7: pop    rbp
    0x2df2bf8: ret
    */
    xp2::unimplemented(0x2df2bc0);
}

// XP2 pending 0x2df2c00
int WeightedVector<xp2::Type<"GameCore::NamedMountainTypes, 1">>::size() const {
    /* XP2 assembly
    0x2df2c00: jmp    1fb34d0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2df2c00);
}

// XP2 pending 0x2df2c90
WeightedVector<xp2::Type<"GameCore::NamedMountainTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2df2c90: jmp    1e518f0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2df2c90);
}

// XP2 pending 0x2df2de0
WeightedVector<xp2::Type<"GameCore::NamedOceanTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2df2de0: jmp    1efd0b0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2df2de0);
}

// XP2 pending 0x2df2e40
unsigned int WeightedVector<xp2::Type<"GameCore::NamedOceanTypes, 1">>::push_back(const GameCore::NamedOceanTypes & element, int iWeight) {
    /* XP2 assembly
    0x2df2e40: push   rbp
    0x2df2e41: push   r15
    0x2df2e43: push   r14
    0x2df2e45: push   rbx
    0x2df2e46: push   rax
    0x2df2e47: mov    ebp,edx
    0x2df2e49: mov    rbx,rsi
    0x2df2e4c: mov    r14,rdi
    0x2df2e4f: mov    r15,rsp
    0x2df2e52: mov    rdi,r15
    0x2df2e55: call   1f1fe30 <GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x2df2e5a: mov    eax,DWORD PTR [rbx]
    0x2df2e5c: mov    DWORD PTR [rsp],eax
    0x2df2e5f: mov    DWORD PTR [rsp+0x4],ebp
    0x2df2e63: mov    rdi,r14
    0x2df2e66: mov    rsi,r15
    0x2df2e69: call   1e403f0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement const&)@plt>
    0x2df2e6e: add    rsp,0x8
    0x2df2e72: pop    rbx
    0x2df2e73: pop    r14
    0x2df2e75: pop    r15
    0x2df2e77: pop    rbp
    0x2df2e78: ret
    */
    xp2::unimplemented(0x2df2e40);
}

// XP2 pending 0x2df2e80
int WeightedVector<xp2::Type<"GameCore::NamedOceanTypes, 1">>::size() const {
    /* XP2 assembly
    0x2df2e80: jmp    1e3a210 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2df2e80);
}

// XP2 pending 0x2df2f10
WeightedVector<xp2::Type<"GameCore::NamedOceanTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2df2f10: jmp    1eacb20 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2df2f10);
}

// XP2 pending 0x2dea210
WeightedVector<xp2::Type<"GameCore::NamedRiverTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2dea210: jmp    1e45a40 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2dea210);
}

// XP2 pending 0x2dea280
unsigned int WeightedVector<xp2::Type<"GameCore::NamedRiverTypes, 1">>::push_back(const GameCore::NamedRiverTypes & element, int iWeight) {
    /* XP2 assembly
    0x2dea280: push   rbp
    0x2dea281: push   r15
    0x2dea283: push   r14
    0x2dea285: push   rbx
    0x2dea286: push   rax
    0x2dea287: mov    ebp,edx
    0x2dea289: mov    rbx,rsi
    0x2dea28c: mov    r14,rdi
    0x2dea28f: mov    r15,rsp
    0x2dea292: mov    rdi,r15
    0x2dea295: call   1f67ff0 <GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x2dea29a: mov    eax,DWORD PTR [rbx]
    0x2dea29c: mov    DWORD PTR [rsp],eax
    0x2dea29f: mov    DWORD PTR [rsp+0x4],ebp
    0x2dea2a3: mov    rdi,r14
    0x2dea2a6: mov    rsi,r15
    0x2dea2a9: call   1e63a30 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement const&)@plt>
    0x2dea2ae: add    rsp,0x8
    0x2dea2b2: pop    rbx
    0x2dea2b3: pop    r14
    0x2dea2b5: pop    r15
    0x2dea2b7: pop    rbp
    0x2dea2b8: ret
    */
    xp2::unimplemented(0x2dea280);
}

// XP2 pending 0x2dea2c0
int WeightedVector<xp2::Type<"GameCore::NamedRiverTypes, 1">>::size() const {
    /* XP2 assembly
    0x2dea2c0: jmp    1f4cdb0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2dea2c0);
}

// XP2 pending 0x2dea350
WeightedVector<xp2::Type<"GameCore::NamedRiverTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2dea350: jmp    1edc6e0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2dea350);
}

// XP2 pending 0x2df2f20
WeightedVector<xp2::Type<"GameCore::NamedSeaTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2df2f20: jmp    1ebab20 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2df2f20);
}

// XP2 pending 0x2df2f80
unsigned int WeightedVector<xp2::Type<"GameCore::NamedSeaTypes, 1">>::push_back(const GameCore::NamedSeaTypes & element, int iWeight) {
    /* XP2 assembly
    0x2df2f80: push   rbp
    0x2df2f81: push   r15
    0x2df2f83: push   r14
    0x2df2f85: push   rbx
    0x2df2f86: push   rax
    0x2df2f87: mov    ebp,edx
    0x2df2f89: mov    rbx,rsi
    0x2df2f8c: mov    r14,rdi
    0x2df2f8f: mov    r15,rsp
    0x2df2f92: mov    rdi,r15
    0x2df2f95: call   1e2e2a0 <GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x2df2f9a: mov    eax,DWORD PTR [rbx]
    0x2df2f9c: mov    DWORD PTR [rsp],eax
    0x2df2f9f: mov    DWORD PTR [rsp+0x4],ebp
    0x2df2fa3: mov    rdi,r14
    0x2df2fa6: mov    rsi,r15
    0x2df2fa9: call   1eb8170 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement const&)@plt>
    0x2df2fae: add    rsp,0x8
    0x2df2fb2: pop    rbx
    0x2df2fb3: pop    r14
    0x2df2fb5: pop    r15
    0x2df2fb7: pop    rbp
    0x2df2fb8: ret
    */
    xp2::unimplemented(0x2df2f80);
}

// XP2 pending 0x2df2fc0
int WeightedVector<xp2::Type<"GameCore::NamedSeaTypes, 1">>::size() const {
    /* XP2 assembly
    0x2df2fc0: jmp    1f9ff40 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2df2fc0);
}

// XP2 pending 0x2df3050
WeightedVector<xp2::Type<"GameCore::NamedSeaTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2df3050: jmp    1f061e0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2df3050);
}

// XP2 pending 0x2dd9620
WeightedVector<xp2::Type<"GameCore::NamedVolcanoTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2dd9620: jmp    1ec5670 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2dd9620);
}

// XP2 pending 0x2dd9670
unsigned int WeightedVector<xp2::Type<"GameCore::NamedVolcanoTypes, 1">>::push_back(const GameCore::NamedVolcanoTypes & element, int iWeight) {
    /* XP2 assembly
    0x2dd9670: push   rbp
    0x2dd9671: push   r15
    0x2dd9673: push   r14
    0x2dd9675: push   rbx
    0x2dd9676: push   rax
    0x2dd9677: mov    ebp,edx
    0x2dd9679: mov    rbx,rsi
    0x2dd967c: mov    r14,rdi
    0x2dd967f: mov    r15,rsp
    0x2dd9682: mov    rdi,r15
    0x2dd9685: call   1e8df10 <GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x2dd968a: mov    eax,DWORD PTR [rbx]
    0x2dd968c: mov    DWORD PTR [rsp],eax
    0x2dd968f: mov    DWORD PTR [rsp+0x4],ebp
    0x2dd9693: mov    rdi,r14
    0x2dd9696: mov    rsi,r15
    0x2dd9699: call   1f1e960 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement const&)@plt>
    0x2dd969e: add    rsp,0x8
    0x2dd96a2: pop    rbx
    0x2dd96a3: pop    r14
    0x2dd96a5: pop    r15
    0x2dd96a7: pop    rbp
    0x2dd96a8: ret
    */
    xp2::unimplemented(0x2dd9670);
}

// XP2 pending 0x2dd96b0
int WeightedVector<xp2::Type<"GameCore::NamedVolcanoTypes, 1">>::size() const {
    /* XP2 assembly
    0x2dd96b0: jmp    1f2d620 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2dd96b0);
}

// XP2 pending 0x2dd9740
WeightedVector<xp2::Type<"GameCore::NamedVolcanoTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2dd9740: jmp    1e26970 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2dd9740);
}

// XP2 pending 0x2baabb0
WeightedVector<xp2::Type<"GameCore::Player::RandomPromotionSelection, 20">>::WeightedVector() {
    /* XP2 assembly
    0x2baabb0: jmp    1f65700 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement, 20u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2baabb0);
}

// XP2 pending 0x2baabc0
unsigned int WeightedVector<xp2::Type<"GameCore::Player::RandomPromotionSelection, 20">>::push_back(const GameCore::Player::RandomPromotionSelection & element, int iWeight) {
    /* XP2 assembly
    0x2baabc0: push   rbp
    0x2baabc1: push   r15
    0x2baabc3: push   r14
    0x2baabc5: push   rbx
    0x2baabc6: sub    rsp,0x18
    0x2baabca: mov    ebp,edx
    0x2baabcc: mov    rbx,rsi
    0x2baabcf: mov    r14,rdi
    0x2baabd2: lea    r15,[rsp+0x8]
    0x2baabd7: mov    rdi,r15
    0x2baabda: call   1f71ca0 <GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement::WeightedElement()@plt>
    0x2baabdf: mov    rax,QWORD PTR [rbx]
    0x2baabe2: mov    QWORD PTR [rsp+0x8],rax
    0x2baabe7: mov    DWORD PTR [rsp+0x10],ebp
    0x2baabeb: mov    rdi,r14
    0x2baabee: mov    rsi,r15
    0x2baabf1: call   1ecd6a0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement, 20u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement const&)@plt>
    0x2baabf6: add    rsp,0x18
    0x2baabfa: pop    rbx
    0x2baabfb: pop    r14
    0x2baabfd: pop    r15
    0x2baabff: pop    rbp
    0x2baac00: ret
    */
    xp2::unimplemented(0x2baabc0);
}

// XP2 pending 0x2baac20
int WeightedVector<xp2::Type<"GameCore::Player::RandomPromotionSelection, 20">>::size() const {
    /* XP2 assembly
    0x2baac20: jmp    1eb7400 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement, 20u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2baac20);
}

// XP2 pending 0x2baad70
WeightedVector<xp2::Type<"GameCore::Player::RandomPromotionSelection, 20">>::~WeightedVector() {
    /* XP2 assembly
    0x2baad70: jmp    1e11cd0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement, 20u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2baad70);
}

// XP2 pending 0x26a6170
int WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::size() const {
    /* XP2 assembly
    0x26a6170: jmp    1ee7fd0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x26a6170);
}

// XP2 pending 0x26a6180
WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x26a6180: jmp    1e3c100 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26a6180);
}

// XP2 pending 0x2708f60
xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::const_iterator"> WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::begin() const {
    /* XP2 assembly
    0x2708f60: jmp    1f4b150 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x2708f60);
}

// XP2 pending 0x2708f70
xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::const_iterator"> WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::end() const {
    /* XP2 assembly
    0x2708f70: jmp    1eaae00 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x2708f70);
}

// XP2 pending 0x2709000
WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::WeightedVector(const WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">> &) {
    /* XP2 assembly
    0x2709000: jmp    1e26590 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector(Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> > const&)@plt>
    */
    xp2::unimplemented(0x2709000);
}

// XP2 pending 0x28292e0
WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x28292e0: jmp    1eaedb0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x28292e0);
}

// XP2 pending 0x28293c0
void WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::clear() {
    /* XP2 assembly
    0x28293c0: jmp    1f374b0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x28293c0);
}

// XP2 pending 0x2829c00
xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator"> WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::begin() {
    /* XP2 assembly
    0x2829c00: jmp    1e7eaf0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x2829c00);
}

// XP2 pending 0x2829c10
xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator"> WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::end() {
    /* XP2 assembly
    0x2829c10: jmp    1fb5570 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> >::end()@plt>
    */
    xp2::unimplemented(0x2829c10);
}

// XP2 pending 0x2829c20
unsigned int WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::push_back(const GameCore::PlayerTypes & element, int iWeight) {
    /* XP2 assembly
    0x2829c20: push   rbp
    0x2829c21: push   r15
    0x2829c23: push   r14
    0x2829c25: push   rbx
    0x2829c26: push   rax
    0x2829c27: mov    ebp,edx
    0x2829c29: mov    rbx,rsi
    0x2829c2c: mov    r14,rdi
    0x2829c2f: mov    r15,rsp
    0x2829c32: mov    rdi,r15
    0x2829c35: call   1f89360 <GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x2829c3a: mov    eax,DWORD PTR [rbx]
    0x2829c3c: mov    DWORD PTR [rsp],eax
    0x2829c3f: mov    DWORD PTR [rsp+0x4],ebp
    0x2829c43: mov    rdi,r14
    0x2829c46: mov    rsi,r15
    0x2829c49: call   1eb0760 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement const&)@plt>
    0x2829c4e: add    rsp,0x8
    0x2829c52: pop    rbx
    0x2829c53: pop    r14
    0x2829c55: pop    r15
    0x2829c57: pop    rbp
    0x2829c58: ret
    */
    xp2::unimplemented(0x2829c20);
}

// XP2 pending 0x282a230
void WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x282a230: mov    rax,rdi
    0x282a233: mov    rdi,rsi
    0x282a236: mov    rsi,rax
    0x282a239: jmp    1e3ab70 <Serialization::OStream& Serialization::operator<< <GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> > const&)@plt>
    */
    xp2::unimplemented(0x282a230);
}

// XP2 pending 0x282b5c0
WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">> & WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::operator=(const WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">> &) {
    /* XP2 assembly
    0x282b5c0: push   rbx
    0x282b5c1: mov    rbx,rdi
    0x282b5c4: call   1ed4160 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> >::operator=(Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> > const&)@plt>
    0x282b5c9: mov    rax,rbx
    0x282b5cc: pop    rbx
    0x282b5cd: ret
    */
    xp2::unimplemented(0x282b5c0);
}

// XP2 pending 0x282b670
void WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x282b670: mov    rax,rdi
    0x282b673: mov    rdi,rsi
    0x282b676: mov    rsi,rax
    0x282b679: jmp    1e64180 <Serialization::IStream& Serialization::operator>><GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1u, 1u, 0u> >&)@plt>
    */
    xp2::unimplemented(0x282b670);
}

// XP2 pending 0x213caf0
WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">>::WeightedVector() {
    /* XP2 assembly
    0x213caf0: jmp    1e8bd40 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x213caf0);
}

// XP2 pending 0x213cb00
void WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">>::reserve(unsigned int uiNewSize) {
    /* XP2 assembly
    0x213cb00: mov    esi,esi
    0x213cb02: jmp    1e44dd0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1u, 1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x213cb00);
}

// XP2 pending 0x213cb10
unsigned int WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">>::push_back(const GameCore::PlotCoord & element, int iWeight) {
    /* XP2 assembly
    0x213cb10: push   rbp
    0x213cb11: push   r15
    0x213cb13: push   r14
    0x213cb15: push   rbx
    0x213cb16: sub    rsp,0x18
    0x213cb1a: mov    ebp,edx
    0x213cb1c: mov    rbx,rsi
    0x213cb1f: mov    r14,rdi
    0x213cb22: lea    r15,[rsp+0x8]
    0x213cb27: mov    rdi,r15
    0x213cb2a: call   1f53260 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement::WeightedElement()@plt>
    0x213cb2f: mov    rax,QWORD PTR [rbx]
    0x213cb32: mov    QWORD PTR [rsp+0x8],rax
    0x213cb37: mov    DWORD PTR [rsp+0x10],ebp
    0x213cb3b: mov    rdi,r14
    0x213cb3e: mov    rsi,r15
    0x213cb41: call   1f74b60 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement const&)@plt>
    0x213cb46: add    rsp,0x18
    0x213cb4a: pop    rbx
    0x213cb4b: pop    r14
    0x213cb4d: pop    r15
    0x213cb4f: pop    rbp
    0x213cb50: ret
    */
    xp2::unimplemented(0x213cb10);
}

// XP2 pending 0x213cb60
void WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">>::clear() {
    /* XP2 assembly
    0x213cb60: jmp    1e36690 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1u, 1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x213cb60);
}

// XP2 pending 0x213cb70
int WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">>::size() const {
    /* XP2 assembly
    0x213cb70: jmp    1f32630 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x213cb70);
}

// XP2 pending 0x213cb80
GameCore::PlotCoord WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">>::ChooseByWeight(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName) {
    /* XP2 assembly
    0x213cb80: push   rbp
    0x213cb81: push   r15
    0x213cb83: push   r14
    0x213cb85: push   r12
    0x213cb87: push   rbx
    0x213cb88: sub    rsp,0x10
    0x213cb8c: mov    r12,rcx
    0x213cb8f: mov    rbx,rdx
    0x213cb92: mov    r15,rsi
    0x213cb95: mov    r14,rdi
    0x213cb98: mov    rdi,rsp
    0x213cb9b: call   1f53260 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement::WeightedElement()@plt>
    0x213cba0: mov    rdi,r15
    0x213cba3: call   1fb59e0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::GetTotalWeight()@plt>
    0x213cba8: movzx  esi,ax
    0x213cbab: mov    rdi,rbx
    0x213cbae: mov    rdx,r12
    0x213cbb1: call   1e6d460 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::operator()(unsigned short, char const*) const@plt>
    0x213cbb6: mov    ebx,eax
    0x213cbb8: mov    rdi,r15
    0x213cbbb: call   1f32630 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x213cbc0: test   eax,eax
    0x213cbc2: je     213cc00
    0x213cbc4: movzx  ebp,bx
    0x213cbc7: xor    ebx,ebx
    0x213cbc9: nop    DWORD PTR [rax+0x0]
    0x213cbd0: mov    rdi,r15
    0x213cbd3: mov    rsi,rbx
    0x213cbd6: call   1fa9710 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x213cbdb: mov    ecx,DWORD PTR [rax+0x8]
    0x213cbde: mov    DWORD PTR [rsp+0x8],ecx
    0x213cbe2: mov    rax,QWORD PTR [rax]
    0x213cbe5: mov    QWORD PTR [rsp],rax
    0x213cbe9: sub    ebp,ecx
    0x213cbeb: js     213cc00
    0x213cbed: add    rbx,0x1
    0x213cbf1: mov    rdi,r15
    0x213cbf4: call   1f32630 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x213cbf9: mov    eax,eax
    0x213cbfb: cmp    rbx,rax
    0x213cbfe: jb     213cbd0
    0x213cc00: mov    rsi,rsp
    0x213cc03: mov    rdi,r14
    0x213cc06: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x213cc0b: mov    rax,r14
    0x213cc0e: add    rsp,0x10
    0x213cc12: pop    rbx
    0x213cc13: pop    r12
    0x213cc15: pop    r14
    0x213cc17: pop    r15
    0x213cc19: pop    rbp
    0x213cc1a: ret
    */
    xp2::unimplemented(0x213cb80);
}

// XP2 pending 0x213cc20
WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x213cc20: jmp    1f1c4c0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x213cc20);
}

// XP2 pending 0x213d080
GameCore::PlotCoord WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">>::ChooseAtRandom(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName) {
    /* XP2 assembly
    0x213d080: push   r15
    0x213d082: push   r14
    0x213d084: push   r12
    0x213d086: push   rbx
    0x213d087: sub    rsp,0x18
    0x213d08b: mov    r14,rcx
    0x213d08e: mov    r12,rdx
    0x213d091: mov    rbx,rsi
    0x213d094: mov    r15,rdi
    0x213d097: mov    rdi,rbx
    0x213d09a: call   1f32630 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x213d09f: movzx  esi,ax
    0x213d0a2: mov    rdi,r12
    0x213d0a5: mov    rdx,r14
    0x213d0a8: call   1e6d460 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::operator()(unsigned short, char const*) const@plt>
    0x213d0ad: movzx  esi,ax
    0x213d0b0: mov    rdi,rbx
    0x213d0b3: call   1fa9710 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x213d0b8: lea    rbx,[rsp+0x8]
    0x213d0bd: mov    rdi,rbx
    0x213d0c0: mov    rsi,rax
    0x213d0c3: call   1f08780 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement::WeightedElement(GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement const&)@plt>
    0x213d0c8: mov    rdi,r15
    0x213d0cb: mov    rsi,rbx
    0x213d0ce: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x213d0d3: mov    rax,r15
    0x213d0d6: add    rsp,0x18
    0x213d0da: pop    rbx
    0x213d0db: pop    r12
    0x213d0dd: pop    r14
    0x213d0df: pop    r15
    0x213d0e1: ret
    */
    xp2::unimplemented(0x213d080);
}

// XP2 pending 0x2140980
int WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">>::GetTotalWeight() {
    /* XP2 assembly
    0x2140980: push   rbp
    0x2140981: push   r15
    0x2140983: push   r14
    0x2140985: push   rbx
    0x2140986: sub    rsp,0x18
    0x214098a: mov    r14,rdi
    0x214098d: call   1f32630 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x2140992: test   eax,eax
    0x2140994: je     21409cf
    0x2140996: xor    ebx,ebx
    0x2140998: lea    r15,[rsp+0x8]
    0x214099d: xor    ebp,ebp
    0x214099f: nop
    0x21409a0: mov    rdi,r14
    0x21409a3: mov    rsi,rbx
    0x21409a6: call   1fa9710 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x21409ab: mov    rdi,r15
    0x21409ae: mov    rsi,rax
    0x21409b1: call   1f08780 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement::WeightedElement(GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement const&)@plt>
    0x21409b6: add    ebp,DWORD PTR [rsp+0x10]
    0x21409ba: add    rbx,0x1
    0x21409be: mov    rdi,r14
    0x21409c1: call   1f32630 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x21409c6: mov    eax,eax
    0x21409c8: cmp    rbx,rax
    0x21409cb: jb     21409a0
    0x21409cd: jmp    21409d1
    0x21409cf: xor    ebp,ebp
    0x21409d1: mov    eax,ebp
    0x21409d3: add    rsp,0x18
    0x21409d7: pop    rbx
    0x21409d8: pop    r14
    0x21409da: pop    r15
    0x21409dc: pop    rbp
    0x21409dd: ret
    */
    xp2::unimplemented(0x2140980);
}

// XP2 pending 0x26a8cb0
WeightedVector<xp2::Type<"GameCore::QuestTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x26a8cb0: jmp    1ed3180 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x26a8cb0);
}

// XP2 pending 0x26a8cc0
unsigned int WeightedVector<xp2::Type<"GameCore::QuestTypes, 1">>::push_back(const GameCore::QuestTypes & element, int iWeight) {
    /* XP2 assembly
    0x26a8cc0: push   rbp
    0x26a8cc1: push   r15
    0x26a8cc3: push   r14
    0x26a8cc5: push   rbx
    0x26a8cc6: push   rax
    0x26a8cc7: mov    ebp,edx
    0x26a8cc9: mov    rbx,rsi
    0x26a8ccc: mov    r14,rdi
    0x26a8ccf: mov    r15,rsp
    0x26a8cd2: mov    rdi,r15
    0x26a8cd5: call   1eac710 <GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x26a8cda: mov    eax,DWORD PTR [rbx]
    0x26a8cdc: mov    DWORD PTR [rsp],eax
    0x26a8cdf: mov    DWORD PTR [rsp+0x4],ebp
    0x26a8ce3: mov    rdi,r14
    0x26a8ce6: mov    rsi,r15
    0x26a8ce9: call   1f2fbb0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement const&)@plt>
    0x26a8cee: add    rsp,0x8
    0x26a8cf2: pop    rbx
    0x26a8cf3: pop    r14
    0x26a8cf5: pop    r15
    0x26a8cf7: pop    rbp
    0x26a8cf8: ret
    */
    xp2::unimplemented(0x26a8cc0);
}

// XP2 pending 0x26a8d00
int WeightedVector<xp2::Type<"GameCore::QuestTypes, 1">>::size() const {
    /* XP2 assembly
    0x26a8d00: jmp    1e29630 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x26a8d00);
}

// XP2 pending 0x26a8d90
WeightedVector<xp2::Type<"GameCore::QuestTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x26a8d90: jmp    1ea16c0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26a8d90);
}

// XP2 pending 0x217a4b0
WeightedVector<xp2::Type<"GameCore::ReligionTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x217a4b0: jmp    1e45230 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x217a4b0);
}

// XP2 pending 0x217a4f0
unsigned int WeightedVector<xp2::Type<"GameCore::ReligionTypes, 1">>::push_back(const GameCore::ReligionTypes & element, int iWeight) {
    /* XP2 assembly
    0x217a4f0: push   rbp
    0x217a4f1: push   r15
    0x217a4f3: push   r14
    0x217a4f5: push   rbx
    0x217a4f6: push   rax
    0x217a4f7: mov    ebp,edx
    0x217a4f9: mov    rbx,rsi
    0x217a4fc: mov    r14,rdi
    0x217a4ff: mov    r15,rsp
    0x217a502: mov    rdi,r15
    0x217a505: call   1e49c10 <GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x217a50a: mov    eax,DWORD PTR [rbx]
    0x217a50c: mov    DWORD PTR [rsp],eax
    0x217a50f: mov    DWORD PTR [rsp+0x4],ebp
    0x217a513: mov    rdi,r14
    0x217a516: mov    rsi,r15
    0x217a519: call   1f276c0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement const&)@plt>
    0x217a51e: add    rsp,0x8
    0x217a522: pop    rbx
    0x217a523: pop    r14
    0x217a525: pop    r15
    0x217a527: pop    rbp
    0x217a528: ret
    */
    xp2::unimplemented(0x217a4f0);
}

// XP2 pending 0x217a530
int WeightedVector<xp2::Type<"GameCore::ReligionTypes, 1">>::size() const {
    /* XP2 assembly
    0x217a530: jmp    1f1d380 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x217a530);
}

// XP2 pending 0x217a540
GameCore::ReligionTypes WeightedVector<xp2::Type<"GameCore::ReligionTypes, 1">>::ChooseAtRandom(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName) {
    /* XP2 assembly
    0x217a540: push   r15
    0x217a542: push   r14
    0x217a544: push   rbx
    0x217a545: sub    rsp,0x10
    0x217a549: mov    r14,rdx
    0x217a54c: mov    r15,rsi
    0x217a54f: mov    rbx,rdi
    0x217a552: call   1f1d380 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x217a557: movzx  esi,ax
    0x217a55a: mov    rdi,r15
    0x217a55d: mov    rdx,r14
    0x217a560: call   1e6d460 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::operator()(unsigned short, char const*) const@plt>
    0x217a565: movzx  esi,ax
    0x217a568: mov    rdi,rbx
    0x217a56b: call   1e2e4d0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x217a570: lea    rdi,[rsp+0x8]
    0x217a575: mov    rsi,rax
    0x217a578: call   1fae8c0 <GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement::WeightedElement(GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement const&)@plt>
    0x217a57d: mov    eax,DWORD PTR [rsp+0x8]
    0x217a581: add    rsp,0x10
    0x217a585: pop    rbx
    0x217a586: pop    r14
    0x217a588: pop    r15
    0x217a58a: ret
    */
    xp2::unimplemented(0x217a540);
}

// XP2 pending 0x217a590
WeightedVector<xp2::Type<"GameCore::ReligionTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x217a590: jmp    1ed2940 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x217a590);
}

// XP2 pending 0x2c4f370
WeightedVector<xp2::Type<"GameCore::ResolutionTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2c4f370: jmp    1f8ca30 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2c4f370);
}

// XP2 pending 0x2c4f390
unsigned int WeightedVector<xp2::Type<"GameCore::ResolutionTypes, 1">>::push_back(const GameCore::ResolutionTypes & element, int iWeight) {
    /* XP2 assembly
    0x2c4f390: push   rbp
    0x2c4f391: push   r15
    0x2c4f393: push   r14
    0x2c4f395: push   rbx
    0x2c4f396: push   rax
    0x2c4f397: mov    ebp,edx
    0x2c4f399: mov    rbx,rsi
    0x2c4f39c: mov    r14,rdi
    0x2c4f39f: mov    r15,rsp
    0x2c4f3a2: mov    rdi,r15
    0x2c4f3a5: call   1e9ddb0 <GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x2c4f3aa: mov    eax,DWORD PTR [rbx]
    0x2c4f3ac: mov    DWORD PTR [rsp],eax
    0x2c4f3af: mov    DWORD PTR [rsp+0x4],ebp
    0x2c4f3b3: mov    rdi,r14
    0x2c4f3b6: mov    rsi,r15
    0x2c4f3b9: call   1fa1dd0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement const&)@plt>
    0x2c4f3be: add    rsp,0x8
    0x2c4f3c2: pop    rbx
    0x2c4f3c3: pop    r14
    0x2c4f3c5: pop    r15
    0x2c4f3c7: pop    rbp
    0x2c4f3c8: ret
    */
    xp2::unimplemented(0x2c4f390);
}

// XP2 pending 0x2c4f3d0
int WeightedVector<xp2::Type<"GameCore::ResolutionTypes, 1">>::size() const {
    /* XP2 assembly
    0x2c4f3d0: jmp    1f9ac30 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2c4f3d0);
}

// XP2 pending 0x2c4f680
WeightedVector<xp2::Type<"GameCore::ResolutionTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2c4f680: jmp    1eafda0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2c4f680);
}

// XP2 pending 0x2d85290
WeightedVector<xp2::Type<"GameCore::ResourceTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2d85290: jmp    1f1efc0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2d85290);
}

// XP2 pending 0x2d852a0
unsigned int WeightedVector<xp2::Type<"GameCore::ResourceTypes, 1">>::push_back(const GameCore::ResourceTypes & element, int iWeight) {
    /* XP2 assembly
    0x2d852a0: push   rbp
    0x2d852a1: push   r15
    0x2d852a3: push   r14
    0x2d852a5: push   rbx
    0x2d852a6: push   rax
    0x2d852a7: mov    ebp,edx
    0x2d852a9: mov    rbx,rsi
    0x2d852ac: mov    r14,rdi
    0x2d852af: mov    r15,rsp
    0x2d852b2: mov    rdi,r15
    0x2d852b5: call   1e78d20 <GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x2d852ba: mov    eax,DWORD PTR [rbx]
    0x2d852bc: mov    DWORD PTR [rsp],eax
    0x2d852bf: mov    DWORD PTR [rsp+0x4],ebp
    0x2d852c3: mov    rdi,r14
    0x2d852c6: mov    rsi,r15
    0x2d852c9: call   1e3f5c0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement const&)@plt>
    0x2d852ce: add    rsp,0x8
    0x2d852d2: pop    rbx
    0x2d852d3: pop    r14
    0x2d852d5: pop    r15
    0x2d852d7: pop    rbp
    0x2d852d8: ret
    */
    xp2::unimplemented(0x2d852a0);
}

// XP2 pending 0x2d852e0
GameCore::ResourceTypes WeightedVector<xp2::Type<"GameCore::ResourceTypes, 1">>::ChooseByWeight(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName) {
    /* XP2 assembly
    0x2d852e0: push   rbp
    0x2d852e1: push   r15
    0x2d852e3: push   r14
    0x2d852e5: push   rbx
    0x2d852e6: push   rax
    0x2d852e7: mov    r15,rdx
    0x2d852ea: mov    rbx,rsi
    0x2d852ed: mov    r14,rdi
    0x2d852f0: mov    rdi,rsp
    0x2d852f3: call   1e78d20 <GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x2d852f8: mov    rdi,r14
    0x2d852fb: call   1e0ec90 <GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::GetTotalWeight()@plt>
    0x2d85300: movzx  esi,ax
    0x2d85303: mov    rdi,rbx
    0x2d85306: mov    rdx,r15
    0x2d85309: call   1e6d460 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::operator()(unsigned short, char const*) const@plt>
    0x2d8530e: mov    ebx,eax
    0x2d85310: mov    rdi,r14
    0x2d85313: call   1e8c9d0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x2d85318: test   eax,eax
    0x2d8531a: je     2d8535b
    0x2d8531c: movzx  ebp,bx
    0x2d8531f: xor    ebx,ebx
    0x2d85321: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d85330: mov    rdi,r14
    0x2d85333: mov    rsi,rbx
    0x2d85336: call   1fa58e0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x2d8533b: mov    rax,QWORD PTR [rax]
    0x2d8533e: mov    QWORD PTR [rsp],rax
    0x2d85342: sub    ebp,DWORD PTR [rsp+0x4]
    0x2d85346: js     2d8535b
    0x2d85348: add    rbx,0x1
    0x2d8534c: mov    rdi,r14
    0x2d8534f: call   1e8c9d0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x2d85354: mov    eax,eax
    0x2d85356: cmp    rbx,rax
    0x2d85359: jb     2d85330
    0x2d8535b: mov    eax,DWORD PTR [rsp]
    0x2d8535e: add    rsp,0x8
    0x2d85362: pop    rbx
    0x2d85363: pop    r14
    0x2d85365: pop    r15
    0x2d85367: pop    rbp
    0x2d85368: ret
    */
    xp2::unimplemented(0x2d852e0);
}

// XP2 pending 0x2d85370
WeightedVector<xp2::Type<"GameCore::ResourceTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2d85370: jmp    1edc730 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2d85370);
}

// XP2 pending 0x2d85770
int WeightedVector<xp2::Type<"GameCore::ResourceTypes, 1">>::GetTotalWeight() {
    /* XP2 assembly
    0x2d85770: push   rbp
    0x2d85771: push   r15
    0x2d85773: push   r14
    0x2d85775: push   rbx
    0x2d85776: push   rax
    0x2d85777: mov    r14,rdi
    0x2d8577a: call   1e8c9d0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x2d8577f: test   eax,eax
    0x2d85781: je     2d857bf
    0x2d85783: xor    ebx,ebx
    0x2d85785: mov    r15,rsp
    0x2d85788: xor    ebp,ebp
    0x2d8578a: nop    WORD PTR [rax+rax*1+0x0]
    0x2d85790: mov    rdi,r14
    0x2d85793: mov    rsi,rbx
    0x2d85796: call   1fa58e0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x2d8579b: mov    rdi,r15
    0x2d8579e: mov    rsi,rax
    0x2d857a1: call   1f71200 <GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement::WeightedElement(GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement const&)@plt>
    0x2d857a6: add    ebp,DWORD PTR [rsp+0x4]
    0x2d857aa: add    rbx,0x1
    0x2d857ae: mov    rdi,r14
    0x2d857b1: call   1e8c9d0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    0x2d857b6: mov    eax,eax
    0x2d857b8: cmp    rbx,rax
    0x2d857bb: jb     2d85790
    0x2d857bd: jmp    2d857c1
    0x2d857bf: xor    ebp,ebp
    0x2d857c1: mov    eax,ebp
    0x2d857c3: add    rsp,0x8
    0x2d857c7: pop    rbx
    0x2d857c8: pop    r14
    0x2d857ca: pop    r15
    0x2d857cc: pop    rbp
    0x2d857cd: ret
    */
    xp2::unimplemented(0x2d85770);
}

// XP2 pending 0x2189e90
WeightedVector<xp2::Type<"GameCore::TechTypes, 10">>::WeightedVector() {
    /* XP2 assembly
    0x2189e90: jmp    1f26570 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, 10u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2189e90);
}

// XP2 pending 0x2189ea0
void WeightedVector<xp2::Type<"GameCore::TechTypes, 10">>::clear() {
    /* XP2 assembly
    0x2189ea0: jmp    1e54ac0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, 10u, 1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x2189ea0);
}

// XP2 pending 0x2189eb0
unsigned int WeightedVector<xp2::Type<"GameCore::TechTypes, 10">>::push_back(const GameCore::TechTypes & element, int iWeight) {
    /* XP2 assembly
    0x2189eb0: push   rbp
    0x2189eb1: push   r15
    0x2189eb3: push   r14
    0x2189eb5: push   rbx
    0x2189eb6: push   rax
    0x2189eb7: mov    ebp,edx
    0x2189eb9: mov    rbx,rsi
    0x2189ebc: mov    r14,rdi
    0x2189ebf: mov    r15,rsp
    0x2189ec2: mov    rdi,r15
    0x2189ec5: call   1e8a0c0 <GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement::WeightedElement()@plt>
    0x2189eca: mov    eax,DWORD PTR [rbx]
    0x2189ecc: mov    DWORD PTR [rsp],eax
    0x2189ecf: mov    DWORD PTR [rsp+0x4],ebp
    0x2189ed3: mov    rdi,r14
    0x2189ed6: mov    rsi,r15
    0x2189ed9: call   1e73030 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, 10u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement const&)@plt>
    0x2189ede: add    rsp,0x8
    0x2189ee2: pop    rbx
    0x2189ee3: pop    r14
    0x2189ee5: pop    r15
    0x2189ee7: pop    rbp
    0x2189ee8: ret
    */
    xp2::unimplemented(0x2189eb0);
}

// XP2 pending 0x2189ef0
int WeightedVector<xp2::Type<"GameCore::TechTypes, 10">>::size() const {
    /* XP2 assembly
    0x2189ef0: jmp    1f0cc20 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, 10u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2189ef0);
}

// XP2 pending 0x2189f00
GameCore::TechTypes WeightedVector<xp2::Type<"GameCore::TechTypes, 10">>::ChooseAtRandom(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName) {
    /* XP2 assembly
    0x2189f00: push   r15
    0x2189f02: push   r14
    0x2189f04: push   rbx
    0x2189f05: sub    rsp,0x10
    0x2189f09: mov    r14,rdx
    0x2189f0c: mov    r15,rsi
    0x2189f0f: mov    rbx,rdi
    0x2189f12: call   1f0cc20 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, 10u, 1u, 0u> >::size() const@plt>
    0x2189f17: movzx  esi,ax
    0x2189f1a: mov    rdi,r15
    0x2189f1d: mov    rdx,r14
    0x2189f20: call   1e6d460 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::operator()(unsigned short, char const*) const@plt>
    0x2189f25: movzx  esi,ax
    0x2189f28: mov    rdi,rbx
    0x2189f2b: call   1e2d1d0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, 10u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x2189f30: lea    rdi,[rsp+0x8]
    0x2189f35: mov    rsi,rax
    0x2189f38: call   1f34930 <GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement::WeightedElement(GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement const&)@plt>
    0x2189f3d: mov    eax,DWORD PTR [rsp+0x8]
    0x2189f41: add    rsp,0x10
    0x2189f45: pop    rbx
    0x2189f46: pop    r14
    0x2189f48: pop    r15
    0x2189f4a: ret
    */
    xp2::unimplemented(0x2189f00);
}

// XP2 pending 0x2189f50
WeightedVector<xp2::Type<"GameCore::TechTypes, 10">>::~WeightedVector() {
    /* XP2 assembly
    0x2189f50: jmp    1f36420 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, 10u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2189f50);
}

// XP2 pending 0x2a2e650
WeightedVector<xp2::Type<"GameCore::TechTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x2a2e650: jmp    1e34ea0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2a2e650);
}

// XP2 pending 0x2a2e660
int WeightedVector<xp2::Type<"GameCore::TechTypes, 1">>::size() const {
    /* XP2 assembly
    0x2a2e660: jmp    1f07680 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2a2e660);
}

// XP2 pending 0x2a2e680
unsigned int WeightedVector<xp2::Type<"GameCore::TechTypes, 1">>::push_back(const GameCore::TechTypes & element, int iWeight) {
    /* XP2 assembly
    0x2a2e680: push   rbp
    0x2a2e681: push   r15
    0x2a2e683: push   r14
    0x2a2e685: push   rbx
    0x2a2e686: push   rax
    0x2a2e687: mov    ebp,edx
    0x2a2e689: mov    rbx,rsi
    0x2a2e68c: mov    r14,rdi
    0x2a2e68f: mov    r15,rsp
    0x2a2e692: mov    rdi,r15
    0x2a2e695: call   1f3a050 <GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x2a2e69a: mov    eax,DWORD PTR [rbx]
    0x2a2e69c: mov    DWORD PTR [rsp],eax
    0x2a2e69f: mov    DWORD PTR [rsp+0x4],ebp
    0x2a2e6a3: mov    rdi,r14
    0x2a2e6a6: mov    rsi,r15
    0x2a2e6a9: call   1f2af70 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement const&)@plt>
    0x2a2e6ae: add    rsp,0x8
    0x2a2e6b2: pop    rbx
    0x2a2e6b3: pop    r14
    0x2a2e6b5: pop    r15
    0x2a2e6b7: pop    rbp
    0x2a2e6b8: ret
    */
    xp2::unimplemented(0x2a2e680);
}

// XP2 pending 0x2a2e7d0
const GameCore::TechTypes & WeightedVector<xp2::Type<"GameCore::TechTypes, 1">>::GetElement(unsigned int iIndex) const {
    /* XP2 assembly
    0x2a2e7d0: push   rax
    0x2a2e7d1: mov    esi,esi
    0x2a2e7d3: call   1f7b980 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x2a2e7d8: pop    rcx
    0x2a2e7d9: ret
    */
    xp2::unimplemented(0x2a2e7d0);
}

// XP2 pending 0x2a2e7e0
void WeightedVector<xp2::Type<"GameCore::TechTypes, 1">>::SetWeight(unsigned int iIndex, int iWeight) {
    /* XP2 assembly
    0x2a2e7e0: push   rbx
    0x2a2e7e1: mov    ebx,edx
    0x2a2e7e3: mov    esi,esi
    0x2a2e7e5: call   1e009f0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x2a2e7ea: mov    DWORD PTR [rax+0x4],ebx
    0x2a2e7ed: pop    rbx
    0x2a2e7ee: ret
    */
    xp2::unimplemented(0x2a2e7e0);
}

// XP2 pending 0x2a2e7f0
WeightedVector<xp2::Type<"GameCore::TechTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x2a2e7f0: jmp    1ee8b50 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2a2e7f0);
}

// XP2 pending 0x2c99df0
void WeightedVector<xp2::Type<"GameCore::TechTypes, 1">>::clear() {
    /* XP2 assembly
    0x2c99df0: jmp    1f2baa0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, 1u, 1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x2c99df0);
}

// XP2 pending 0x1fe5810
WeightedVector<xp2::Type<"GameCore::UnitTypes, 1">>::WeightedVector() {
    /* XP2 assembly
    0x1fe5810: jmp    1eeb3e0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x1fe5810);
}

// XP2 pending 0x1fe5820
void WeightedVector<xp2::Type<"GameCore::UnitTypes, 1">>::reserve(unsigned int uiNewSize) {
    /* XP2 assembly
    0x1fe5820: mov    esi,esi
    0x1fe5822: jmp    1ee0530 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, 1u, 1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x1fe5820);
}

// XP2 pending 0x1fe5880
unsigned int WeightedVector<xp2::Type<"GameCore::UnitTypes, 1">>::push_back(const GameCore::UnitTypes & element, int iWeight) {
    /* XP2 assembly
    0x1fe5880: push   rbp
    0x1fe5881: push   r15
    0x1fe5883: push   r14
    0x1fe5885: push   rbx
    0x1fe5886: push   rax
    0x1fe5887: mov    ebp,edx
    0x1fe5889: mov    rbx,rsi
    0x1fe588c: mov    r14,rdi
    0x1fe588f: mov    r15,rsp
    0x1fe5892: mov    rdi,r15
    0x1fe5895: call   1f73560 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement::WeightedElement()@plt>
    0x1fe589a: mov    eax,DWORD PTR [rbx]
    0x1fe589c: mov    DWORD PTR [rsp],eax
    0x1fe589f: mov    DWORD PTR [rsp+0x4],ebp
    0x1fe58a3: mov    rdi,r14
    0x1fe58a6: mov    rsi,r15
    0x1fe58a9: call   1ec99b0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement const&)@plt>
    0x1fe58ae: add    rsp,0x8
    0x1fe58b2: pop    rbx
    0x1fe58b3: pop    r14
    0x1fe58b5: pop    r15
    0x1fe58b7: pop    rbp
    0x1fe58b8: ret
    */
    xp2::unimplemented(0x1fe5880);
}

// XP2 pending 0x1fe58c0
int WeightedVector<xp2::Type<"GameCore::UnitTypes, 1">>::size() const {
    /* XP2 assembly
    0x1fe58c0: jmp    1e52720 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x1fe58c0);
}

// XP2 pending 0x1fe58d0
const GameCore::UnitTypes & WeightedVector<xp2::Type<"GameCore::UnitTypes, 1">>::GetElement(unsigned int iIndex) const {
    /* XP2 assembly
    0x1fe58d0: push   rax
    0x1fe58d1: mov    esi,esi
    0x1fe58d3: call   1eb02b0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fe58d8: pop    rcx
    0x1fe58d9: ret
    */
    xp2::unimplemented(0x1fe58d0);
}

// XP2 pending 0x1fe58e0
WeightedVector<xp2::Type<"GameCore::UnitTypes, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x1fe58e0: jmp    1f04490 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x1fe58e0);
}

// XP2 pending 0x2c98820
void WeightedVector<xp2::Type<"GameCore::UnitTypes, 1">>::clear() {
    /* XP2 assembly
    0x2c98820: jmp    1f5f890 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, 1u, 1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x2c98820);
}

// XP2 pending 0x29db900
WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">>::WeightedVector() {
    /* XP2 assembly
    0x29db900: jmp    1ec4be0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x29db900);
}

// XP2 pending 0x29db960
unsigned int WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">>::push_back(const xp2::Type<"GameCore::Game::History::Moment *const"> & element, int iWeight) {
    /* XP2 assembly
    0x29db960: push   rbp
    0x29db961: push   r15
    0x29db963: push   r14
    0x29db965: push   rbx
    0x29db966: sub    rsp,0x18
    0x29db96a: mov    ebp,edx
    0x29db96c: mov    rbx,rsi
    0x29db96f: mov    r14,rdi
    0x29db972: lea    r15,[rsp+0x8]
    0x29db977: mov    rdi,r15
    0x29db97a: call   1f8e190 <GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement::WeightedElement()@plt>
    0x29db97f: mov    rax,QWORD PTR [rbx]
    0x29db982: mov    QWORD PTR [rsp+0x8],rax
    0x29db987: mov    DWORD PTR [rsp+0x10],ebp
    0x29db98b: mov    rdi,r14
    0x29db98e: mov    rsi,r15
    0x29db991: call   1e98490 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement const&)@plt>
    0x29db996: add    rsp,0x18
    0x29db99a: pop    rbx
    0x29db99b: pop    r14
    0x29db99d: pop    r15
    0x29db99f: pop    rbp
    0x29db9a0: ret
    */
    xp2::unimplemented(0x29db960);
}

// XP2 pending 0x29db9b0
void WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">>::StableSortItems() {
    /* XP2 assembly
    0x29db9b0: push   r15
    0x29db9b2: push   r14
    0x29db9b4: push   r12
    0x29db9b6: push   rbx
    0x29db9b7: push   rax
    0x29db9b8: mov    rbx,rdi
    0x29db9bb: call   1ea5eb0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, 1u, 1u, 0u> >::begin()@plt>
    0x29db9c0: mov    r14,rax
    0x29db9c3: mov    rdi,rbx
    0x29db9c6: call   1f43e00 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, 1u, 1u, 0u> >::end()@plt>
    0x29db9cb: mov    r15,rax
    0x29db9ce: sub    rax,r14
    0x29db9d1: mov    rbx,rax
    0x29db9d4: sar    rbx,0x4
    0x29db9d8: xor    r12d,r12d
    0x29db9db: mov    r9d,0x0
    0x29db9e1: cmp    rax,0x801
    0x29db9e7: jl     29db9f7
    0x29db9e9: mov    rdi,rbx
    0x29db9ec: call   1f85780 <std::__1::pair<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement*, long> std::__1::get_temporary_buffer<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement>(long)@plt>
    0x29db9f1: mov    r12,rax
    0x29db9f4: mov    r9,rdx
    0x29db9f7: mov    rdx,rsp
    0x29db9fa: mov    rdi,r14
    0x29db9fd: mov    rsi,r15
    0x29dba00: mov    rcx,rbx
    0x29dba03: mov    r8,r12
    0x29dba06: call   1e249c0 <void std::__1::__stable_sort<std::__1::__less<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement>&, GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement*>(GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement*, GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement*, std::__1::__less<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement>&, std::__1::iterator_traits<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement*>::difference_type, std::__1::iterator_traits<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement*>::value_type*, long)@plt>
    0x29dba0b: test   r12,r12
    0x29dba0e: je     29dba18
    0x29dba10: mov    rdi,r12
    0x29dba13: call   1e79f60 <operator delete(void*)@plt>
    0x29dba18: add    rsp,0x8
    0x29dba1c: pop    rbx
    0x29dba1d: pop    r12
    0x29dba1f: pop    r14
    0x29dba21: pop    r15
    0x29dba23: ret
    0x29dba24: mov    rbx,rax
    0x29dba27: test   r12,r12
    0x29dba2a: je     29dba34
    0x29dba2c: mov    rdi,r12
    0x29dba2f: call   1e79f60 <operator delete(void*)@plt>
    0x29dba34: mov    rdi,rbx
    0x29dba37: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29db9b0);
}

// XP2 pending 0x29dba40
int WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">>::size() const {
    /* XP2 assembly
    0x29dba40: jmp    1eb7340 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x29dba40);
}

// XP2 pending 0x29dba50
const xp2::Type<"GameCore::Game::History::Moment *const"> & WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">>::GetElement(unsigned int iIndex) const {
    /* XP2 assembly
    0x29dba50: push   rax
    0x29dba51: mov    esi,esi
    0x29dba53: call   1ef86f0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, 1u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x29dba58: pop    rcx
    0x29dba59: ret
    */
    xp2::unimplemented(0x29dba50);
}

// XP2 pending 0x29dba60
WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x29dba60: jmp    1e278a0 <Types::Vector<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::Game::History::Moment const*, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x29dba60);
}

// XP2 pending 0x294d220
WeightedVector<xp2::Type<"const char *, 1">>::WeightedVector() {
    /* XP2 assembly
    0x294d220: jmp    1ea8910 <Types::Vector<GameCore::Utilities::WeightedVector<char const*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<char const*, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x294d220);
}

// XP2 pending 0x294d230
unsigned int WeightedVector<xp2::Type<"const char *, 1">>::push_back(const xp2::Type<"char *const"> & element, int iWeight) {
    /* XP2 assembly
    0x294d230: push   rbp
    0x294d231: push   r15
    0x294d233: push   r14
    0x294d235: push   rbx
    0x294d236: sub    rsp,0x18
    0x294d23a: mov    ebp,edx
    0x294d23c: mov    rbx,rsi
    0x294d23f: mov    r14,rdi
    0x294d242: lea    r15,[rsp+0x8]
    0x294d247: mov    rdi,r15
    0x294d24a: call   1f94c90 <GameCore::Utilities::WeightedVector<char const*, 1>::WeightedElement::WeightedElement()@plt>
    0x294d24f: mov    rax,QWORD PTR [rbx]
    0x294d252: mov    QWORD PTR [rsp+0x8],rax
    0x294d257: mov    DWORD PTR [rsp+0x10],ebp
    0x294d25b: mov    rdi,r14
    0x294d25e: mov    rsi,r15
    0x294d261: call   1ea9330 <Types::Vector<GameCore::Utilities::WeightedVector<char const*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<char const*, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<char const*, 1>::WeightedElement const&)@plt>
    0x294d266: add    rsp,0x18
    0x294d26a: pop    rbx
    0x294d26b: pop    r14
    0x294d26d: pop    r15
    0x294d26f: pop    rbp
    0x294d270: ret
    */
    xp2::unimplemented(0x294d230);
}

// XP2 pending 0x294d2d0
WeightedVector<xp2::Type<"const char *, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x294d2d0: jmp    1f5dd10 <Types::Vector<GameCore::Utilities::WeightedVector<char const*, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<char const*, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x294d2d0);
}

// XP2 pending 0x263cdb0
WeightedVector<xp2::Type<"int, 1">>::WeightedVector() {
    /* XP2 assembly
    0x263cdb0: jmp    1ed2ac0 <Types::Vector<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x263cdb0);
}

// XP2 pending 0x263ce10
unsigned int WeightedVector<xp2::Type<"int, 1">>::push_back(const int & element, int iWeight) {
    /* XP2 assembly
    0x263ce10: push   rbp
    0x263ce11: push   r15
    0x263ce13: push   r14
    0x263ce15: push   rbx
    0x263ce16: push   rax
    0x263ce17: mov    ebp,edx
    0x263ce19: mov    rbx,rsi
    0x263ce1c: mov    r14,rdi
    0x263ce1f: mov    r15,rsp
    0x263ce22: mov    rdi,r15
    0x263ce25: call   1e1faf0 <GameCore::Utilities::WeightedVector<int, 1>::WeightedElement::WeightedElement()@plt>
    0x263ce2a: mov    eax,DWORD PTR [rbx]
    0x263ce2c: mov    DWORD PTR [rsp],eax
    0x263ce2f: mov    DWORD PTR [rsp+0x4],ebp
    0x263ce33: mov    rdi,r14
    0x263ce36: mov    rsi,r15
    0x263ce39: call   1f33330 <Types::Vector<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<int, 1>::WeightedElement const&)@plt>
    0x263ce3e: add    rsp,0x8
    0x263ce42: pop    rbx
    0x263ce43: pop    r14
    0x263ce45: pop    r15
    0x263ce47: pop    rbp
    0x263ce48: ret
    */
    xp2::unimplemented(0x263ce10);
}

// XP2 pending 0x263ce70
int WeightedVector<xp2::Type<"int, 1">>::size() const {
    /* XP2 assembly
    0x263ce70: jmp    1f40730 <Types::Vector<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, 1u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x263ce70);
}

// XP2 pending 0x263cf30
WeightedVector<xp2::Type<"int, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x263cf30: jmp    1f18d70 <Types::Vector<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x263cf30);
}

// XP2 pending 0x29fbac0
void WeightedVector<xp2::Type<"int, 1">>::reserve(unsigned int uiNewSize) {
    /* XP2 assembly
    0x29fbac0: mov    esi,esi
    0x29fbac2: jmp    1e52350 <Types::Vector<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, 1u, 1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x29fbac0);
}

// XP2 pending 0x29fbc90
xp2::Type<"GameCore::Utilities::WeightedVector<int, 1>::iterator"> WeightedVector<xp2::Type<"int, 1">>::begin() {
    /* XP2 assembly
    0x29fbc90: jmp    1ed8330 <Types::Vector<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, 1u, 1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x29fbc90);
}

// XP2 pending 0x29fbca0
xp2::Type<"GameCore::Utilities::WeightedVector<int, 1>::iterator"> WeightedVector<xp2::Type<"int, 1">>::end() {
    /* XP2 assembly
    0x29fbca0: jmp    1ef2050 <Types::Vector<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, 1u, 1u, 0u> >::end()@plt>
    */
    xp2::unimplemented(0x29fbca0);
}

// XP2 pending 0x2a134d0
void WeightedVector<xp2::Type<"int, 1">>::clear() {
    /* XP2 assembly
    0x2a134d0: jmp    1ec6410 <Types::Vector<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, 1u, 1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x2a134d0);
}

// XP2 pending 0x2b079e0
WeightedVector<xp2::Type<"int, 20">>::WeightedVector() {
    /* XP2 assembly
    0x2b079e0: jmp    1e644c0 <Types::Vector<GameCore::Utilities::WeightedVector<int, 20>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 20>::WeightedElement, 20u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2b079e0);
}

// XP2 pending 0x2b07a80
unsigned int WeightedVector<xp2::Type<"int, 20">>::push_back(const int & element, int iWeight) {
    /* XP2 assembly
    0x2b07a80: push   rbp
    0x2b07a81: push   r15
    0x2b07a83: push   r14
    0x2b07a85: push   rbx
    0x2b07a86: push   rax
    0x2b07a87: mov    ebp,edx
    0x2b07a89: mov    rbx,rsi
    0x2b07a8c: mov    r14,rdi
    0x2b07a8f: mov    r15,rsp
    0x2b07a92: mov    rdi,r15
    0x2b07a95: call   1f69250 <GameCore::Utilities::WeightedVector<int, 20>::WeightedElement::WeightedElement()@plt>
    0x2b07a9a: mov    eax,DWORD PTR [rbx]
    0x2b07a9c: mov    DWORD PTR [rsp],eax
    0x2b07a9f: mov    DWORD PTR [rsp+0x4],ebp
    0x2b07aa3: mov    rdi,r14
    0x2b07aa6: mov    rsi,r15
    0x2b07aa9: call   1f039c0 <Types::Vector<GameCore::Utilities::WeightedVector<int, 20>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 20>::WeightedElement, 20u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<int, 20>::WeightedElement const&)@plt>
    0x2b07aae: add    rsp,0x8
    0x2b07ab2: pop    rbx
    0x2b07ab3: pop    r14
    0x2b07ab5: pop    r15
    0x2b07ab7: pop    rbp
    0x2b07ab8: ret
    */
    xp2::unimplemented(0x2b07a80);
}

// XP2 pending 0x2b07ac0
int WeightedVector<xp2::Type<"int, 20">>::size() const {
    /* XP2 assembly
    0x2b07ac0: jmp    1f964c0 <Types::Vector<GameCore::Utilities::WeightedVector<int, 20>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 20>::WeightedElement, 20u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2b07ac0);
}

// XP2 pending 0x2b07b60
WeightedVector<xp2::Type<"int, 20">>::~WeightedVector() {
    /* XP2 assembly
    0x2b07b60: jmp    1eb6e10 <Types::Vector<GameCore::Utilities::WeightedVector<int, 20>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 20>::WeightedElement, 20u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2b07b60);
}

// XP2 pending 0x297a9b0
WeightedVector<xp2::Type<"int, 30">>::WeightedVector() {
    /* XP2 assembly
    0x297a9b0: jmp    1f6e5b0 <Types::Vector<GameCore::Utilities::WeightedVector<int, 30>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 30>::WeightedElement, 30u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x297a9b0);
}

// XP2 pending 0x297aa50
unsigned int WeightedVector<xp2::Type<"int, 30">>::push_back(const int & element, int iWeight) {
    /* XP2 assembly
    0x297aa50: push   rbp
    0x297aa51: push   r15
    0x297aa53: push   r14
    0x297aa55: push   rbx
    0x297aa56: push   rax
    0x297aa57: mov    ebp,edx
    0x297aa59: mov    rbx,rsi
    0x297aa5c: mov    r14,rdi
    0x297aa5f: mov    r15,rsp
    0x297aa62: mov    rdi,r15
    0x297aa65: call   1eef910 <GameCore::Utilities::WeightedVector<int, 30>::WeightedElement::WeightedElement()@plt>
    0x297aa6a: mov    eax,DWORD PTR [rbx]
    0x297aa6c: mov    DWORD PTR [rsp],eax
    0x297aa6f: mov    DWORD PTR [rsp+0x4],ebp
    0x297aa73: mov    rdi,r14
    0x297aa76: mov    rsi,r15
    0x297aa79: call   1ed3b10 <Types::Vector<GameCore::Utilities::WeightedVector<int, 30>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 30>::WeightedElement, 30u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<int, 30>::WeightedElement const&)@plt>
    0x297aa7e: add    rsp,0x8
    0x297aa82: pop    rbx
    0x297aa83: pop    r14
    0x297aa85: pop    r15
    0x297aa87: pop    rbp
    0x297aa88: ret
    */
    xp2::unimplemented(0x297aa50);
}

// XP2 pending 0x297aa90
int WeightedVector<xp2::Type<"int, 30">>::size() const {
    /* XP2 assembly
    0x297aa90: jmp    1f911a0 <Types::Vector<GameCore::Utilities::WeightedVector<int, 30>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 30>::WeightedElement, 30u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x297aa90);
}

// XP2 pending 0x297ab90
WeightedVector<xp2::Type<"int, 30">>::~WeightedVector() {
    /* XP2 assembly
    0x297ab90: jmp    1e01020 <Types::Vector<GameCore::Utilities::WeightedVector<int, 30>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 30>::WeightedElement, 30u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x297ab90);
}

// XP2 pending 0x2b557b0
WeightedVector<xp2::Type<"int, 50">>::WeightedVector() {
    /* XP2 assembly
    0x2b557b0: jmp    1f7c690 <Types::Vector<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, 50u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2b557b0);
}

// XP2 pending 0x2b557e0
unsigned int WeightedVector<xp2::Type<"int, 50">>::push_back(const int & element, int iWeight) {
    /* XP2 assembly
    0x2b557e0: push   rbp
    0x2b557e1: push   r15
    0x2b557e3: push   r14
    0x2b557e5: push   rbx
    0x2b557e6: push   rax
    0x2b557e7: mov    ebp,edx
    0x2b557e9: mov    rbx,rsi
    0x2b557ec: mov    r14,rdi
    0x2b557ef: mov    r15,rsp
    0x2b557f2: mov    rdi,r15
    0x2b557f5: call   1ec90c0 <GameCore::Utilities::WeightedVector<int, 50>::WeightedElement::WeightedElement()@plt>
    0x2b557fa: mov    eax,DWORD PTR [rbx]
    0x2b557fc: mov    DWORD PTR [rsp],eax
    0x2b557ff: mov    DWORD PTR [rsp+0x4],ebp
    0x2b55803: mov    rdi,r14
    0x2b55806: mov    rsi,r15
    0x2b55809: call   1f53400 <Types::Vector<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, 50u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<int, 50>::WeightedElement const&)@plt>
    0x2b5580e: add    rsp,0x8
    0x2b55812: pop    rbx
    0x2b55813: pop    r14
    0x2b55815: pop    r15
    0x2b55817: pop    rbp
    0x2b55818: ret
    */
    xp2::unimplemented(0x2b557e0);
}

// XP2 pending 0x2b55820
int WeightedVector<xp2::Type<"int, 50">>::size() const {
    /* XP2 assembly
    0x2b55820: jmp    1f0c540 <Types::Vector<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, 50u, 1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2b55820);
}

// XP2 pending 0x2b558c0
WeightedVector<xp2::Type<"int, 50">>::~WeightedVector() {
    /* XP2 assembly
    0x2b558c0: jmp    1e449d0 <Types::Vector<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, 50u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2b558c0);
}

// XP2 pending 0x29fee20
WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">>::WeightedVector() {
    /* XP2 assembly
    0x29fee20: jmp    1e60790 <Types::Vector<GameCore::Utilities::WeightedVector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x29fee20);
}

// XP2 pending 0x29fee30
unsigned int WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">>::push_back(const xp2::Type<"std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >"> & element, int iWeight) {
    /* XP2 assembly
    0x29fee30: push   rbp
    0x29fee31: push   r15
    0x29fee33: push   r14
    0x29fee35: push   rbx
    0x29fee36: sub    rsp,0x28
    0x29fee3a: mov    r15d,edx
    0x29fee3d: mov    rbx,rsi
    0x29fee40: mov    r14,rdi
    0x29fee43: lea    rbp,[rsp+0x8]
    0x29fee48: mov    rdi,rbp
    0x29fee4b: call   1f4b0d0 <GameCore::Utilities::WeightedVector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 1>::WeightedElement::WeightedElement()@plt>
    0x29fee50: mov    rdi,rbp
    0x29fee53: mov    rsi,rbx
    0x29fee56: call   1f368f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::operator=(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x29fee5b: mov    DWORD PTR [rsp+0x20],r15d
    0x29fee60: lea    rsi,[rsp+0x8]
    0x29fee65: mov    rdi,r14
    0x29fee68: call   1f1ca10 <Types::Vector<GameCore::Utilities::WeightedVector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 1>::WeightedElement const&)@plt>
    0x29fee6d: mov    ebx,eax
    0x29fee6f: lea    rdi,[rsp+0x8]
    0x29fee74: call   1f958f0 <GameCore::Utilities::WeightedVector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 1>::WeightedElement::~WeightedElement()@plt>
    0x29fee79: mov    eax,ebx
    0x29fee7b: add    rsp,0x28
    0x29fee7f: pop    rbx
    0x29fee80: pop    r14
    0x29fee82: pop    r15
    0x29fee84: pop    rbp
    0x29fee85: ret
    0x29fee86: mov    rbx,rax
    0x29fee89: lea    rdi,[rsp+0x8]
    0x29fee8e: call   1f958f0 <GameCore::Utilities::WeightedVector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 1>::WeightedElement::~WeightedElement()@plt>
    0x29fee93: mov    rdi,rbx
    0x29fee96: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29fee30);
}

// XP2 pending 0x29fef70
WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x29fef70: jmp    1ecf270 <Types::Vector<GameCore::Utilities::WeightedVector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x29fef70);
}

// XP2 pending 0x29fc9c0
WeightedVector<xp2::Type<"unsigned int, 1">>::WeightedVector() {
    /* XP2 assembly
    0x29fc9c0: jmp    1f67b10 <Types::Vector<GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement, 1u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x29fc9c0);
}

// XP2 pending 0x29fc9d0
void WeightedVector<xp2::Type<"unsigned int, 1">>::reserve(unsigned int uiNewSize) {
    /* XP2 assembly
    0x29fc9d0: mov    esi,esi
    0x29fc9d2: jmp    1f28e70 <Types::Vector<GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement, 1u, 1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x29fc9d0);
}

// XP2 pending 0x29fc9e0
unsigned int WeightedVector<xp2::Type<"unsigned int, 1">>::push_back(const unsigned int & element, int iWeight) {
    /* XP2 assembly
    0x29fc9e0: push   rbp
    0x29fc9e1: push   r15
    0x29fc9e3: push   r14
    0x29fc9e5: push   rbx
    0x29fc9e6: push   rax
    0x29fc9e7: mov    ebp,edx
    0x29fc9e9: mov    rbx,rsi
    0x29fc9ec: mov    r14,rdi
    0x29fc9ef: mov    r15,rsp
    0x29fc9f2: mov    rdi,r15
    0x29fc9f5: call   1e9cad0 <GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement::WeightedElement()@plt>
    0x29fc9fa: mov    eax,DWORD PTR [rbx]
    0x29fc9fc: mov    DWORD PTR [rsp],eax
    0x29fc9ff: mov    DWORD PTR [rsp+0x4],ebp
    0x29fca03: mov    rdi,r14
    0x29fca06: mov    rsi,r15
    0x29fca09: call   1f42590 <Types::Vector<GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement, 1u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement const&)@plt>
    0x29fca0e: add    rsp,0x8
    0x29fca12: pop    rbx
    0x29fca13: pop    r14
    0x29fca15: pop    r15
    0x29fca17: pop    rbp
    0x29fca18: ret
    */
    xp2::unimplemented(0x29fc9e0);
}

// XP2 pending 0x29fcab0
WeightedVector<xp2::Type<"unsigned int, 1">>::~WeightedVector() {
    /* XP2 assembly
    0x29fcab0: jmp    1fb5760 <Types::Vector<GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement, 1u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x29fcab0);
}

// XP2 pending 0x2a02480
WeightedVector<xp2::Type<"unsigned int, 25">>::WeightedVector() {
    /* XP2 assembly
    0x2a02480: jmp    1f57d00 <Types::Vector<GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement, 25u, 1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2a02480);
}

// XP2 pending 0x2a02490
unsigned int WeightedVector<xp2::Type<"unsigned int, 25">>::push_back(const unsigned int & element, int iWeight) {
    /* XP2 assembly
    0x2a02490: push   rbp
    0x2a02491: push   r15
    0x2a02493: push   r14
    0x2a02495: push   rbx
    0x2a02496: push   rax
    0x2a02497: mov    ebp,edx
    0x2a02499: mov    rbx,rsi
    0x2a0249c: mov    r14,rdi
    0x2a0249f: mov    r15,rsp
    0x2a024a2: mov    rdi,r15
    0x2a024a5: call   1ec61d0 <GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement::WeightedElement()@plt>
    0x2a024aa: mov    eax,DWORD PTR [rbx]
    0x2a024ac: mov    DWORD PTR [rsp],eax
    0x2a024af: mov    DWORD PTR [rsp+0x4],ebp
    0x2a024b3: mov    rdi,r14
    0x2a024b6: mov    rsi,r15
    0x2a024b9: call   1edcc10 <Types::Vector<GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement, 25u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement const&)@plt>
    0x2a024be: add    rsp,0x8
    0x2a024c2: pop    rbx
    0x2a024c3: pop    r14
    0x2a024c5: pop    r15
    0x2a024c7: pop    rbp
    0x2a024c8: ret
    */
    xp2::unimplemented(0x2a02490);
}

// XP2 pending 0x2a02560
WeightedVector<xp2::Type<"unsigned int, 25">>::~WeightedVector() {
    /* XP2 assembly
    0x2a02560: jmp    1eae4f0 <Types::Vector<GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement, 25u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2a02560);
}

// XP2 pending 0x297f860
WeightedVector<xp2::Type<"FixedPointT<8>, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x297f860: push   rbx
    0x297f861: mov    rbx,rdi
    0x297f864: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x297f869: mov    DWORD PTR [rbx+0x4],0x0
    0x297f870: pop    rbx
    0x297f871: ret
    */
    xp2::unimplemented(0x297f860);
}

// XP2 pending 0x297f9f0
WeightedVector<xp2::Type<"FixedPointT<8>, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"FixedPointT<8>, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x297f9f0: push   r14
    0x297f9f2: push   rbx
    0x297f9f3: push   rax
    0x297f9f4: mov    rbx,rsi
    0x297f9f7: mov    r14,rdi
    0x297f9fa: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x297f9ff: mov    eax,DWORD PTR [rbx+0x4]
    0x297fa02: mov    DWORD PTR [r14+0x4],eax
    0x297fa06: add    rsp,0x8
    0x297fa0a: pop    rbx
    0x297fa0b: pop    r14
    0x297fa0d: ret
    */
    xp2::unimplemented(0x297f9f0);
}

// XP2 pending 0x283e4e0
WeightedVector<xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x283e4e0: mov    rax,QWORD PTR [rsi]
    0x283e4e3: mov    QWORD PTR [rdi],rax
    0x283e4e6: mov    eax,DWORD PTR [rsi+0x8]
    0x283e4e9: mov    DWORD PTR [rdi+0x8],eax
    0x283e4ec: ret
    */
    xp2::unimplemented(0x283e4e0);
}

// XP2 pending 0x283e510
WeightedVector<xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x283e510: mov    QWORD PTR [rdi],0x0
    0x283e517: mov    DWORD PTR [rdi+0x8],0x0
    0x283e51e: ret
    */
    xp2::unimplemented(0x283e510);
}

// XP2 pending 0x2053a20
WeightedVector<xp2::Type<"GameCore::CivicTypes, 10">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::CivicTypes, 10">>::WeightedElement & source) {
    /* XP2 assembly
    0x2053a20: mov    eax,DWORD PTR [rsi]
    0x2053a22: mov    DWORD PTR [rdi],eax
    0x2053a24: mov    eax,DWORD PTR [rsi+0x4]
    0x2053a27: mov    DWORD PTR [rdi+0x4],eax
    0x2053a2a: ret
    */
    xp2::unimplemented(0x2053a20);
}

// XP2 pending 0x2053a30
WeightedVector<xp2::Type<"GameCore::CivicTypes, 10">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2053a30: mov    QWORD PTR [rdi],0x0
    0x2053a37: ret
    */
    xp2::unimplemented(0x2053a30);
}

// XP2 pending 0x2980280
WeightedVector<xp2::Type<"GameCore::CivicTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2980280: mov    QWORD PTR [rdi],0x0
    0x2980287: ret
    */
    xp2::unimplemented(0x2980280);
}

// XP2 pending 0x2980400
WeightedVector<xp2::Type<"GameCore::CivicTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::CivicTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2980400: mov    eax,DWORD PTR [rsi]
    0x2980402: mov    DWORD PTR [rdi],eax
    0x2980404: mov    eax,DWORD PTR [rsi+0x4]
    0x2980407: mov    DWORD PTR [rdi+0x4],eax
    0x298040a: ret
    */
    xp2::unimplemented(0x2980400);
}

// XP2 pending 0x2976610
WeightedVector<xp2::Type<"GameCore::DirectionTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2976610: mov    QWORD PTR [rdi],0x0
    0x2976617: ret
    */
    xp2::unimplemented(0x2976610);
}

// XP2 pending 0x2976790
WeightedVector<xp2::Type<"GameCore::DirectionTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::DirectionTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2976790: mov    eax,DWORD PTR [rsi]
    0x2976792: mov    DWORD PTR [rdi],eax
    0x2976794: mov    eax,DWORD PTR [rsi+0x4]
    0x2976797: mov    DWORD PTR [rdi+0x4],eax
    0x297679a: ret
    */
    xp2::unimplemented(0x2976790);
}

// XP2 pending 0x2c55100
WeightedVector<xp2::Type<"GameCore::DiscussionTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2c55100: mov    QWORD PTR [rdi],0x0
    0x2c55107: ret
    */
    xp2::unimplemented(0x2c55100);
}

// XP2 pending 0x2c55280
WeightedVector<xp2::Type<"GameCore::DiscussionTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::DiscussionTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2c55280: mov    eax,DWORD PTR [rsi]
    0x2c55282: mov    DWORD PTR [rdi],eax
    0x2c55284: mov    eax,DWORD PTR [rsi+0x4]
    0x2c55287: mov    DWORD PTR [rdi+0x4],eax
    0x2c5528a: ret
    */
    xp2::unimplemented(0x2c55280);
}

// XP2 pending 0x2704cc0
WeightedVector<xp2::Type<"GameCore::DistrictTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2704cc0: mov    QWORD PTR [rdi],0x0
    0x2704cc7: ret
    */
    xp2::unimplemented(0x2704cc0);
}

// XP2 pending 0x2704e40
WeightedVector<xp2::Type<"GameCore::DistrictTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::DistrictTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2704e40: mov    eax,DWORD PTR [rsi]
    0x2704e42: mov    DWORD PTR [rdi],eax
    0x2704e44: mov    eax,DWORD PTR [rsi+0x4]
    0x2704e47: mov    DWORD PTR [rdi+0x4],eax
    0x2704e4a: ret
    */
    xp2::unimplemented(0x2704e40);
}

// XP2 pending 0x2c974d0
WeightedVector<xp2::Type<"GameCore::GreatPersonClassTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::GreatPersonClassTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2c974d0: mov    eax,DWORD PTR [rsi]
    0x2c974d2: mov    DWORD PTR [rdi],eax
    0x2c974d4: mov    eax,DWORD PTR [rsi+0x4]
    0x2c974d7: mov    DWORD PTR [rdi+0x4],eax
    0x2c974da: ret
    */
    xp2::unimplemented(0x2c974d0);
}

// XP2 pending 0x2c975f0
WeightedVector<xp2::Type<"GameCore::GreatPersonClassTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2c975f0: mov    QWORD PTR [rdi],0x0
    0x2c975f7: ret
    */
    xp2::unimplemented(0x2c975f0);
}

// XP2 pending 0x29d9330
WeightedVector<xp2::Type<"GameCore::GreatPersonIndividualTypes, 10">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x29d9330: mov    QWORD PTR [rdi],0x0
    0x29d9337: ret
    */
    xp2::unimplemented(0x29d9330);
}

// XP2 pending 0x29d94b0
WeightedVector<xp2::Type<"GameCore::GreatPersonIndividualTypes, 10">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::GreatPersonIndividualTypes, 10">>::WeightedElement & source) {
    /* XP2 assembly
    0x29d94b0: mov    eax,DWORD PTR [rsi]
    0x29d94b2: mov    DWORD PTR [rdi],eax
    0x29d94b4: mov    eax,DWORD PTR [rsi+0x4]
    0x29d94b7: mov    DWORD PTR [rdi+0x4],eax
    0x29d94ba: ret
    */
    xp2::unimplemented(0x29d94b0);
}

// XP2 pending 0x2df8df0
WeightedVector<xp2::Type<"GameCore::NamedDesertTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2df8df0: mov    QWORD PTR [rdi],0x0
    0x2df8df7: ret
    */
    xp2::unimplemented(0x2df8df0);
}

// XP2 pending 0x2df8f70
WeightedVector<xp2::Type<"GameCore::NamedDesertTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::NamedDesertTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2df8f70: mov    eax,DWORD PTR [rsi]
    0x2df8f72: mov    DWORD PTR [rdi],eax
    0x2df8f74: mov    eax,DWORD PTR [rsi+0x4]
    0x2df8f77: mov    DWORD PTR [rdi+0x4],eax
    0x2df8f7a: ret
    */
    xp2::unimplemented(0x2df8f70);
}

// XP2 pending 0x2df95b0
WeightedVector<xp2::Type<"GameCore::NamedLakeTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2df95b0: mov    QWORD PTR [rdi],0x0
    0x2df95b7: ret
    */
    xp2::unimplemented(0x2df95b0);
}

// XP2 pending 0x2df9730
WeightedVector<xp2::Type<"GameCore::NamedLakeTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::NamedLakeTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2df9730: mov    eax,DWORD PTR [rsi]
    0x2df9732: mov    DWORD PTR [rdi],eax
    0x2df9734: mov    eax,DWORD PTR [rsi+0x4]
    0x2df9737: mov    DWORD PTR [rdi+0x4],eax
    0x2df973a: ret
    */
    xp2::unimplemented(0x2df9730);
}

// XP2 pending 0x2df91d0
WeightedVector<xp2::Type<"GameCore::NamedMountainTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2df91d0: mov    QWORD PTR [rdi],0x0
    0x2df91d7: ret
    */
    xp2::unimplemented(0x2df91d0);
}

// XP2 pending 0x2df9350
WeightedVector<xp2::Type<"GameCore::NamedMountainTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::NamedMountainTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2df9350: mov    eax,DWORD PTR [rsi]
    0x2df9352: mov    DWORD PTR [rdi],eax
    0x2df9354: mov    eax,DWORD PTR [rsi+0x4]
    0x2df9357: mov    DWORD PTR [rdi+0x4],eax
    0x2df935a: ret
    */
    xp2::unimplemented(0x2df9350);
}

// XP2 pending 0x2df9990
WeightedVector<xp2::Type<"GameCore::NamedOceanTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2df9990: mov    QWORD PTR [rdi],0x0
    0x2df9997: ret
    */
    xp2::unimplemented(0x2df9990);
}

// XP2 pending 0x2df9b10
WeightedVector<xp2::Type<"GameCore::NamedOceanTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::NamedOceanTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2df9b10: mov    eax,DWORD PTR [rsi]
    0x2df9b12: mov    DWORD PTR [rdi],eax
    0x2df9b14: mov    eax,DWORD PTR [rsi+0x4]
    0x2df9b17: mov    DWORD PTR [rdi+0x4],eax
    0x2df9b1a: ret
    */
    xp2::unimplemented(0x2df9b10);
}

// XP2 pending 0x2ded0a0
WeightedVector<xp2::Type<"GameCore::NamedRiverTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2ded0a0: mov    QWORD PTR [rdi],0x0
    0x2ded0a7: ret
    */
    xp2::unimplemented(0x2ded0a0);
}

// XP2 pending 0x2ded220
WeightedVector<xp2::Type<"GameCore::NamedRiverTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::NamedRiverTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2ded220: mov    eax,DWORD PTR [rsi]
    0x2ded222: mov    DWORD PTR [rdi],eax
    0x2ded224: mov    eax,DWORD PTR [rsi+0x4]
    0x2ded227: mov    DWORD PTR [rdi+0x4],eax
    0x2ded22a: ret
    */
    xp2::unimplemented(0x2ded220);
}

// XP2 pending 0x2df9d70
WeightedVector<xp2::Type<"GameCore::NamedSeaTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2df9d70: mov    QWORD PTR [rdi],0x0
    0x2df9d77: ret
    */
    xp2::unimplemented(0x2df9d70);
}

// XP2 pending 0x2df9ef0
WeightedVector<xp2::Type<"GameCore::NamedSeaTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::NamedSeaTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2df9ef0: mov    eax,DWORD PTR [rsi]
    0x2df9ef2: mov    DWORD PTR [rdi],eax
    0x2df9ef4: mov    eax,DWORD PTR [rsi+0x4]
    0x2df9ef7: mov    DWORD PTR [rdi+0x4],eax
    0x2df9efa: ret
    */
    xp2::unimplemented(0x2df9ef0);
}

// XP2 pending 0x2de3940
WeightedVector<xp2::Type<"GameCore::NamedVolcanoTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2de3940: mov    QWORD PTR [rdi],0x0
    0x2de3947: ret
    */
    xp2::unimplemented(0x2de3940);
}

// XP2 pending 0x2de3ac0
WeightedVector<xp2::Type<"GameCore::NamedVolcanoTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::NamedVolcanoTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2de3ac0: mov    eax,DWORD PTR [rsi]
    0x2de3ac2: mov    DWORD PTR [rdi],eax
    0x2de3ac4: mov    eax,DWORD PTR [rsi+0x4]
    0x2de3ac7: mov    DWORD PTR [rdi+0x4],eax
    0x2de3aca: ret
    */
    xp2::unimplemented(0x2de3ac0);
}

// XP2 pending 0x2bb94e0
WeightedVector<xp2::Type<"GameCore::Player::RandomPromotionSelection, 20">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2bb94e0: mov    QWORD PTR [rdi],0x0
    0x2bb94e7: mov    DWORD PTR [rdi+0x8],0x0
    0x2bb94ee: ret
    */
    xp2::unimplemented(0x2bb94e0);
}

// XP2 pending 0x2bb96a0
WeightedVector<xp2::Type<"GameCore::Player::RandomPromotionSelection, 20">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::Player::RandomPromotionSelection, 20">>::WeightedElement & source) {
    /* XP2 assembly
    0x2bb96a0: mov    rax,QWORD PTR [rsi]
    0x2bb96a3: mov    QWORD PTR [rdi],rax
    0x2bb96a6: mov    eax,DWORD PTR [rsi+0x8]
    0x2bb96a9: mov    DWORD PTR [rdi+0x8],eax
    0x2bb96ac: ret
    */
    xp2::unimplemented(0x2bb96a0);
}

// XP2 pending 0x2708f80
WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2708f80: mov    eax,DWORD PTR [rsi]
    0x2708f82: mov    DWORD PTR [rdi],eax
    0x2708f84: mov    eax,DWORD PTR [rsi+0x4]
    0x2708f87: mov    DWORD PTR [rdi+0x4],eax
    0x2708f8a: ret
    */
    xp2::unimplemented(0x2708f80);
}

// XP2 pending 0x282a350
void WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::WeightedElement::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x282a350: push   r14
    0x282a352: push   rbx
    0x282a353: push   rax
    0x282a354: mov    r14,rsi
    0x282a357: mov    rbx,rdi
    0x282a35a: mov    rdi,r14
    0x282a35d: mov    rsi,rbx
    0x282a360: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x282a365: lea    rsi,[rbx+0x4]
    0x282a369: mov    rdi,r14
    0x282a36c: add    rsp,0x8
    0x282a370: pop    rbx
    0x282a371: pop    r14
    0x282a373: jmp    1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    */
    xp2::unimplemented(0x282a350);
}

// XP2 pending 0x282b7b0
WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x282b7b0: mov    QWORD PTR [rdi],0x0
    0x282b7b7: ret
    */
    xp2::unimplemented(0x282b7b0);
}

// XP2 pending 0x282b7c0
void WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::WeightedElement::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x282b7c0: push   r14
    0x282b7c2: push   rbx
    0x282b7c3: push   rax
    0x282b7c4: mov    r14,rsi
    0x282b7c7: mov    rbx,rdi
    0x282b7ca: mov    rdi,r14
    0x282b7cd: mov    rsi,rbx
    0x282b7d0: call   1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x282b7d5: lea    rsi,[rbx+0x4]
    0x282b7d9: mov    rdi,r14
    0x282b7dc: add    rsp,0x8
    0x282b7e0: pop    rbx
    0x282b7e1: pop    r14
    0x282b7e3: jmp    1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    */
    xp2::unimplemented(0x282b7c0);
}

// XP2 pending 0x2140770
WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2140770: push   r14
    0x2140772: push   rbx
    0x2140773: push   rax
    0x2140774: mov    rbx,rsi
    0x2140777: mov    r14,rdi
    0x214077a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x214077f: mov    eax,DWORD PTR [rbx+0x8]
    0x2140782: mov    DWORD PTR [r14+0x8],eax
    0x2140786: add    rsp,0x8
    0x214078a: pop    rbx
    0x214078b: pop    r14
    0x214078d: ret
    */
    xp2::unimplemented(0x2140770);
}

// XP2 pending 0x2140790
WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2140790: push   rbx
    0x2140791: mov    rbx,rdi
    0x2140794: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2140799: mov    DWORD PTR [rbx+0x8],0x0
    0x21407a0: pop    rbx
    0x21407a1: ret
    */
    xp2::unimplemented(0x2140790);
}

// XP2 pending 0x26ab970
WeightedVector<xp2::Type<"GameCore::QuestTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x26ab970: mov    QWORD PTR [rdi],0x0
    0x26ab977: ret
    */
    xp2::unimplemented(0x26ab970);
}

// XP2 pending 0x26abaf0
WeightedVector<xp2::Type<"GameCore::QuestTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::QuestTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x26abaf0: mov    eax,DWORD PTR [rsi]
    0x26abaf2: mov    DWORD PTR [rdi],eax
    0x26abaf4: mov    eax,DWORD PTR [rsi+0x4]
    0x26abaf7: mov    DWORD PTR [rdi+0x4],eax
    0x26abafa: ret
    */
    xp2::unimplemented(0x26abaf0);
}

// XP2 pending 0x2182590
WeightedVector<xp2::Type<"GameCore::ReligionTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2182590: mov    QWORD PTR [rdi],0x0
    0x2182597: ret
    */
    xp2::unimplemented(0x2182590);
}

// XP2 pending 0x2182710
WeightedVector<xp2::Type<"GameCore::ReligionTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::ReligionTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2182710: mov    eax,DWORD PTR [rsi]
    0x2182712: mov    DWORD PTR [rdi],eax
    0x2182714: mov    eax,DWORD PTR [rsi+0x4]
    0x2182717: mov    DWORD PTR [rdi+0x4],eax
    0x218271a: ret
    */
    xp2::unimplemented(0x2182710);
}

// XP2 pending 0x2c547a0
WeightedVector<xp2::Type<"GameCore::ResolutionTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2c547a0: mov    QWORD PTR [rdi],0x0
    0x2c547a7: ret
    */
    xp2::unimplemented(0x2c547a0);
}

// XP2 pending 0x2c54920
WeightedVector<xp2::Type<"GameCore::ResolutionTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::ResolutionTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2c54920: mov    eax,DWORD PTR [rsi]
    0x2c54922: mov    DWORD PTR [rdi],eax
    0x2c54924: mov    eax,DWORD PTR [rsi+0x4]
    0x2c54927: mov    DWORD PTR [rdi+0x4],eax
    0x2c5492a: ret
    */
    xp2::unimplemented(0x2c54920);
}

// XP2 pending 0x2d85530
WeightedVector<xp2::Type<"GameCore::ResourceTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2d85530: mov    QWORD PTR [rdi],0x0
    0x2d85537: ret
    */
    xp2::unimplemented(0x2d85530);
}

// XP2 pending 0x2d856b0
WeightedVector<xp2::Type<"GameCore::ResourceTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::ResourceTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2d856b0: mov    eax,DWORD PTR [rsi]
    0x2d856b2: mov    DWORD PTR [rdi],eax
    0x2d856b4: mov    eax,DWORD PTR [rsi+0x4]
    0x2d856b7: mov    DWORD PTR [rdi+0x4],eax
    0x2d856ba: ret
    */
    xp2::unimplemented(0x2d856b0);
}

// XP2 pending 0x2190ed0
WeightedVector<xp2::Type<"GameCore::TechTypes, 10">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2190ed0: mov    QWORD PTR [rdi],0x0
    0x2190ed7: ret
    */
    xp2::unimplemented(0x2190ed0);
}

// XP2 pending 0x2191050
WeightedVector<xp2::Type<"GameCore::TechTypes, 10">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::TechTypes, 10">>::WeightedElement & source) {
    /* XP2 assembly
    0x2191050: mov    eax,DWORD PTR [rsi]
    0x2191052: mov    DWORD PTR [rdi],eax
    0x2191054: mov    eax,DWORD PTR [rsi+0x4]
    0x2191057: mov    DWORD PTR [rdi+0x4],eax
    0x219105a: ret
    */
    xp2::unimplemented(0x2191050);
}

// XP2 pending 0x2a31350
WeightedVector<xp2::Type<"GameCore::TechTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2a31350: mov    QWORD PTR [rdi],0x0
    0x2a31357: ret
    */
    xp2::unimplemented(0x2a31350);
}

// XP2 pending 0x2a314d0
WeightedVector<xp2::Type<"GameCore::TechTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::TechTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x2a314d0: mov    eax,DWORD PTR [rsi]
    0x2a314d2: mov    DWORD PTR [rdi],eax
    0x2a314d4: mov    eax,DWORD PTR [rsi+0x4]
    0x2a314d7: mov    DWORD PTR [rdi+0x4],eax
    0x2a314da: ret
    */
    xp2::unimplemented(0x2a314d0);
}

// XP2 pending 0x1ffa930
WeightedVector<xp2::Type<"GameCore::UnitTypes, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"GameCore::UnitTypes, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x1ffa930: mov    eax,DWORD PTR [rsi]
    0x1ffa932: mov    DWORD PTR [rdi],eax
    0x1ffa934: mov    eax,DWORD PTR [rsi+0x4]
    0x1ffa937: mov    DWORD PTR [rdi+0x4],eax
    0x1ffa93a: ret
    */
    xp2::unimplemented(0x1ffa930);
}

// XP2 pending 0x1ffa940
WeightedVector<xp2::Type<"GameCore::UnitTypes, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x1ffa940: mov    QWORD PTR [rdi],0x0
    0x1ffa947: ret
    */
    xp2::unimplemented(0x1ffa940);
}

// XP2 pending 0x29de200
WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x29de200: mov    QWORD PTR [rdi],0x0
    0x29de207: mov    DWORD PTR [rdi+0x8],0x0
    0x29de20e: ret
    */
    xp2::unimplemented(0x29de200);
}

// XP2 pending 0x29de380
WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x29de380: mov    rax,QWORD PTR [rsi]
    0x29de383: mov    QWORD PTR [rdi],rax
    0x29de386: mov    eax,DWORD PTR [rsi+0x8]
    0x29de389: mov    DWORD PTR [rdi+0x8],eax
    0x29de38c: ret
    */
    xp2::unimplemented(0x29de380);
}

// XP2 pending 0x29debc0
bool WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">>::WeightedElement::operator<(const WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">>::WeightedElement & b2) const {
    /* XP2 assembly
    0x29debc0: mov    eax,DWORD PTR [rdi+0x8]
    0x29debc3: cmp    eax,DWORD PTR [rsi+0x8]
    0x29debc6: setg   al
    0x29debc9: ret
    */
    xp2::unimplemented(0x29debc0);
}

// XP2 pending 0x294d620
WeightedVector<xp2::Type<"const char *, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x294d620: mov    QWORD PTR [rdi],0x0
    0x294d627: mov    DWORD PTR [rdi+0x8],0x0
    0x294d62e: ret
    */
    xp2::unimplemented(0x294d620);
}

// XP2 pending 0x294d7a0
WeightedVector<xp2::Type<"const char *, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"const char *, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x294d7a0: mov    rax,QWORD PTR [rsi]
    0x294d7a3: mov    QWORD PTR [rdi],rax
    0x294d7a6: mov    eax,DWORD PTR [rsi+0x8]
    0x294d7a9: mov    DWORD PTR [rdi+0x8],eax
    0x294d7ac: ret
    */
    xp2::unimplemented(0x294d7a0);
}

// XP2 pending 0x263ece0
WeightedVector<xp2::Type<"int, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x263ece0: mov    QWORD PTR [rdi],0x0
    0x263ece7: ret
    */
    xp2::unimplemented(0x263ece0);
}

// XP2 pending 0x263ee60
WeightedVector<xp2::Type<"int, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"int, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x263ee60: mov    eax,DWORD PTR [rsi]
    0x263ee62: mov    DWORD PTR [rdi],eax
    0x263ee64: mov    eax,DWORD PTR [rsi+0x4]
    0x263ee67: mov    DWORD PTR [rdi+0x4],eax
    0x263ee6a: ret
    */
    xp2::unimplemented(0x263ee60);
}

// XP2 pending 0x2b08d00
WeightedVector<xp2::Type<"int, 20">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2b08d00: mov    QWORD PTR [rdi],0x0
    0x2b08d07: ret
    */
    xp2::unimplemented(0x2b08d00);
}

// XP2 pending 0x2b08eb0
WeightedVector<xp2::Type<"int, 20">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"int, 20">>::WeightedElement & source) {
    /* XP2 assembly
    0x2b08eb0: mov    eax,DWORD PTR [rsi]
    0x2b08eb2: mov    DWORD PTR [rdi],eax
    0x2b08eb4: mov    eax,DWORD PTR [rsi+0x4]
    0x2b08eb7: mov    DWORD PTR [rdi+0x4],eax
    0x2b08eba: ret
    */
    xp2::unimplemented(0x2b08eb0);
}

// XP2 pending 0x297f350
WeightedVector<xp2::Type<"int, 30">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x297f350: mov    QWORD PTR [rdi],0x0
    0x297f357: ret
    */
    xp2::unimplemented(0x297f350);
}

// XP2 pending 0x297f500
WeightedVector<xp2::Type<"int, 30">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"int, 30">>::WeightedElement & source) {
    /* XP2 assembly
    0x297f500: mov    eax,DWORD PTR [rsi]
    0x297f502: mov    DWORD PTR [rdi],eax
    0x297f504: mov    eax,DWORD PTR [rsi+0x4]
    0x297f507: mov    DWORD PTR [rdi+0x4],eax
    0x297f50a: ret
    */
    xp2::unimplemented(0x297f500);
}

// XP2 pending 0x2b55cc0
WeightedVector<xp2::Type<"int, 50">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2b55cc0: mov    QWORD PTR [rdi],0x0
    0x2b55cc7: ret
    */
    xp2::unimplemented(0x2b55cc0);
}

// XP2 pending 0x2b55e70
WeightedVector<xp2::Type<"int, 50">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"int, 50">>::WeightedElement & source) {
    /* XP2 assembly
    0x2b55e70: mov    eax,DWORD PTR [rsi]
    0x2b55e72: mov    DWORD PTR [rdi],eax
    0x2b55e74: mov    eax,DWORD PTR [rsi+0x4]
    0x2b55e77: mov    DWORD PTR [rdi+0x4],eax
    0x2b55e7a: ret
    */
    xp2::unimplemented(0x2b55e70);
}

// XP2 pending 0x29ff040
WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x29ff040: xorps  xmm0,xmm0
    0x29ff043: movups XMMWORD PTR [rdi+0xc],xmm0
    0x29ff047: movups XMMWORD PTR [rdi],xmm0
    0x29ff04a: ret
    */
    xp2::unimplemented(0x29ff040);
}

// XP2 pending 0x29ff0a0
WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">>::WeightedElement::~WeightedElement() {
    /* XP2 assembly
    0x29ff0a0: jmp    1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    */
    xp2::unimplemented(0x29ff0a0);
}

// XP2 pending 0x29ff1e0
WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x29ff1e0: push   r14
    0x29ff1e2: push   rbx
    0x29ff1e3: push   rax
    0x29ff1e4: mov    rbx,rsi
    0x29ff1e7: mov    r14,rdi
    0x29ff1ea: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x29ff1ef: mov    eax,DWORD PTR [rbx+0x18]
    0x29ff1f2: mov    DWORD PTR [r14+0x18],eax
    0x29ff1f6: add    rsp,0x8
    0x29ff1fa: pop    rbx
    0x29ff1fb: pop    r14
    0x29ff1fd: ret
    */
    xp2::unimplemented(0x29ff1e0);
}

// XP2 pending 0x29ff3d0
WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">>::WeightedElement & WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">>::WeightedElement::operator=(const WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">>::WeightedElement &) {
    /* XP2 assembly
    0x29ff3d0: push   r14
    0x29ff3d2: push   rbx
    0x29ff3d3: push   rax
    0x29ff3d4: mov    r14,rsi
    0x29ff3d7: mov    rbx,rdi
    0x29ff3da: call   1f368f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::operator=(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x29ff3df: mov    eax,DWORD PTR [r14+0x18]
    0x29ff3e3: mov    DWORD PTR [rbx+0x18],eax
    0x29ff3e6: mov    rax,rbx
    0x29ff3e9: add    rsp,0x8
    0x29ff3ed: pop    rbx
    0x29ff3ee: pop    r14
    0x29ff3f0: ret
    */
    xp2::unimplemented(0x29ff3d0);
}

// XP2 pending 0x29fe960
WeightedVector<xp2::Type<"unsigned int, 1">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"unsigned int, 1">>::WeightedElement & source) {
    /* XP2 assembly
    0x29fe960: mov    eax,DWORD PTR [rsi]
    0x29fe962: mov    DWORD PTR [rdi],eax
    0x29fe964: mov    eax,DWORD PTR [rsi+0x4]
    0x29fe967: mov    DWORD PTR [rdi+0x4],eax
    0x29fe96a: ret
    */
    xp2::unimplemented(0x29fe960);
}

// XP2 pending 0x29fe9d0
WeightedVector<xp2::Type<"unsigned int, 1">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x29fe9d0: mov    QWORD PTR [rdi],0x0
    0x29fe9d7: ret
    */
    xp2::unimplemented(0x29fe9d0);
}

// XP2 pending 0x2a045f0
WeightedVector<xp2::Type<"unsigned int, 25">>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2a045f0: mov    QWORD PTR [rdi],0x0
    0x2a045f7: ret
    */
    xp2::unimplemented(0x2a045f0);
}

// XP2 pending 0x2a047a0
WeightedVector<xp2::Type<"unsigned int, 25">>::WeightedElement::WeightedElement(const WeightedVector<xp2::Type<"unsigned int, 25">>::WeightedElement & source) {
    /* XP2 assembly
    0x2a047a0: mov    eax,DWORD PTR [rsi]
    0x2a047a2: mov    DWORD PTR [rdi],eax
    0x2a047a4: mov    eax,DWORD PTR [rsi+0x4]
    0x2a047a7: mov    DWORD PTR [rdi+0x4],eax
    0x2a047aa: ret
    */
    xp2::unimplemented(0x2a047a0);
}

} // namespace xp2::GameCore::Utilities
