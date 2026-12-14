#include "xp2/GameCore/AI/CityBuild.hpp"
#include "xp2/GameCore/Player/ComponentID.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fd1090
xp2::Type<"FAutoArchive"> & CityBuild::GetAutoArchive() {
    /* XP2 assembly
    0x1fd1090: mov    rax,rdi
    0x1fd1093: ret
    */
    xp2::unimplemented(0x1fd1090);
}

// XP2 pending 0x1fd2fb0
void CityBuild::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x1fd2fb0: push   rbp
    0x1fd2fb1: push   r15
    0x1fd2fb3: push   r14
    0x1fd2fb5: push   r13
    0x1fd2fb7: push   r12
    0x1fd2fb9: push   rbx
    0x1fd2fba: sub    rsp,0x18
    0x1fd2fbe: mov    rbx,rsi
    0x1fd2fc1: mov    rbp,rdi
    0x1fd2fc4: mov    DWORD PTR [rsp+0xc],0x11
    0x1fd2fcc: lea    rsi,[rsp+0xc]
    0x1fd2fd1: mov    rdi,rbx
    0x1fd2fd4: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x1fd2fd9: mov    rsi,QWORD PTR [rbp+0x98]
    0x1fd2fe0: mov    r15,rsp
    0x1fd2fe3: mov    rdi,r15
    0x1fd2fe6: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x1fd2feb: mov    rdi,rbx
    0x1fd2fee: mov    rsi,r15
    0x1fd2ff1: call   1eb2f20 <Serialization::operator<<(Serialization::OStream&, GameCore::Player::CityID const&)@plt>
    0x1fd2ff6: lea    rsi,[rbp+0xa0]
    0x1fd2ffd: mov    rdi,rbx
    0x1fd3000: call   1f30870 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::CityBuild> const&)@plt>
    0x1fd3005: lea    rsi,[rbp+0xb8]
    0x1fd300c: mov    rdi,rbx
    0x1fd300f: call   1f4bd10 <void Serialization::EnumToStream<FAutoVariable<GameCore::PlayerTypes, GameCore::AI::CityBuild> >(Serialization::OStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::CityBuild> const&)@plt>
    0x1fd3014: lea    rsi,[rbp+0x130]
    0x1fd301b: mov    rdi,rbx
    0x1fd301e: call   1f30870 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::CityBuild> const&)@plt>
    0x1fd3023: lea    rsi,[rbp+0x5d8]
    0x1fd302a: mov    rdi,rbx
    0x1fd302d: call   1e97140 <Serialization::OStream& operator<< <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild> const&)@plt>
    0x1fd3032: lea    rsi,[rbp+0x608]
    0x1fd3039: mov    rdi,rbx
    0x1fd303c: call   1e97140 <Serialization::OStream& operator<< <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild> const&)@plt>
    0x1fd3041: lea    rsi,[rbp+0x638]
    0x1fd3048: mov    rdi,rbx
    0x1fd304b: call   1eb57e0 <Serialization::OStream& operator<< <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::AI::CityBuild> const&)@plt>
    0x1fd3050: lea    rsi,[rbp+0x248]
    0x1fd3057: mov    rdi,rbx
    0x1fd305a: call   1f20f70 <Serialization::OStream& operator<< <GameCore::ImprovementTypes, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<GameCore::ImprovementTypes, GameCore::AI::CityBuild> const&)@plt>
    0x1fd305f: lea    rsi,[rbp+0xd0]
    0x1fd3066: mov    rdi,rbx
    0x1fd3069: call   1fa0400 <Serialization::OStream& operator<< <GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild> const&)@plt>
    0x1fd306e: lea    rsi,[rbp+0xe8]
    0x1fd3075: mov    rdi,rbx
    0x1fd3078: call   1e43950 <Serialization::OStream& operator<< <bool, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::CityBuild> const&)@plt>
    0x1fd307d: lea    rsi,[rbp+0x100]
    0x1fd3084: mov    rdi,rbx
    0x1fd3087: call   1f5d410 <Serialization::OStream& operator<< <int, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<int, GameCore::AI::CityBuild> const&)@plt>
    0x1fd308c: lea    rsi,[rbp+0x118]
    0x1fd3093: mov    rdi,rbx
    0x1fd3096: call   1f5d410 <Serialization::OStream& operator<< <int, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<int, GameCore::AI::CityBuild> const&)@plt>
    0x1fd309b: lea    rsi,[rbp+0x3d8]
    0x1fd30a2: mov    rdi,rbx
    0x1fd30a5: call   1f249f0 <Serialization::OStream& operator<< <Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild> const&)@plt>
    0x1fd30aa: lea    rsi,[rbp+0x428]
    0x1fd30b1: mov    rdi,rbx
    0x1fd30b4: call   1f55c70 <Serialization::OStream& operator<< <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild> const&)@plt>
    0x1fd30b9: lea    rsi,[rbp+0x148]
    0x1fd30c0: mov    rdi,rbx
    0x1fd30c3: call   1f19990 <Serialization::OStream& operator<< <GameCore::AI::Control::Handle, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::CityBuild> const&)@plt>
    0x1fd30c8: lea    rsi,[rbp+0x168]
    0x1fd30cf: mov    rdi,rbx
    0x1fd30d2: call   1f55e00 <Serialization::OStream& operator<< <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild> const&)@plt>
    0x1fd30d7: lea    rsi,[rbp+0x1a8]
    0x1fd30de: mov    rdi,rbx
    0x1fd30e1: call   1e43950 <Serialization::OStream& operator<< <bool, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::CityBuild> const&)@plt>
    0x1fd30e6: lea    rsi,[rbp+0x218]
    0x1fd30ed: mov    rdi,rbx
    0x1fd30f0: call   1ee0790 <Serialization::OStream& operator<< <GameCore::PlotCoord, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild> const&)@plt>
    0x1fd30f5: lea    rsi,[rbp+0x230]
    0x1fd30fc: mov    rdi,rbx
    0x1fd30ff: call   1ee0790 <Serialization::OStream& operator<< <GameCore::PlotCoord, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild> const&)@plt>
    0x1fd3104: lea    rsi,[rbp+0x2b8]
    0x1fd310b: mov    rdi,rbx
    0x1fd310e: call   1e72db0 <Serialization::OStream& operator<< <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild> const&)@plt>
    0x1fd3113: lea    rsi,[rbp+0x290]
    0x1fd311a: mov    rdi,rbx
    0x1fd311d: call   1f8dda0 <Serialization::OStream& operator<< <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild> const&)@plt>
    0x1fd3122: lea    rsi,[rbp+0x2e0]
    0x1fd3129: mov    rdi,rbx
    0x1fd312c: call   1f8dda0 <Serialization::OStream& operator<< <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild> const&)@plt>
    0x1fd3131: lea    rsi,[rbp+0x260]
    0x1fd3138: mov    rdi,rbx
    0x1fd313b: call   1ecb1f0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1fd3140: lea    rsi,[rbp+0x308]
    0x1fd3147: mov    rdi,rbx
    0x1fd314a: call   1ea1de0 <Serialization::OStream& operator<< <GameCore::AI::Trade::City, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<GameCore::AI::Trade::City, GameCore::AI::CityBuild> const&)@plt>
    0x1fd314f: lea    rsi,[rbp+0x358]
    0x1fd3156: mov    rdi,rbx
    0x1fd3159: call   1e72db0 <Serialization::OStream& operator<< <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild> const&)@plt>
    0x1fd315e: lea    rsi,[rbp+0x4d0]
    0x1fd3165: mov    rdi,rbx
    0x1fd3168: call   1eb0a60 <Serialization::OStream& Serialization::operator<< <GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1fd316d: mov    QWORD PTR [rsp+0x10],rbp
    0x1fd3172: lea    r15,[rbp+0x4f8]
    0x1fd3179: mov    rdi,r15
    0x1fd317c: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fd3181: mov    ebp,eax
    0x1fd3183: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fd3188: mov    rdi,rax
    0x1fd318b: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1fd3190: test   eax,eax
    0x1fd3192: mov    ecx,0x1
    0x1fd3197: cmovg  ecx,eax
    0x1fd319a: xor    r14d,r14d
    0x1fd319d: xor    edx,edx
    0x1fd319f: mov    eax,ebp
    0x1fd31a1: div    ecx
    0x1fd31a3: mov    DWORD PTR [rsp],eax
    0x1fd31a6: mov    rsi,rsp
    0x1fd31a9: mov    rdi,rbx
    0x1fd31ac: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x1fd31b1: cmp    DWORD PTR [rsp],0x0
    0x1fd31b5: jle    1fd3274
    0x1fd31bb: mov    rax,QWORD PTR [rsp+0x10]
    0x1fd31c0: lea    r12,[rax+0x520]
    0x1fd31c7: lea    r13,[rax+0x548]
    0x1fd31ce: xchg   ax,ax
    0x1fd31d0: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fd31d5: mov    rdi,rax
    0x1fd31d8: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1fd31dd: imul   eax,r14d
    0x1fd31e1: mov    rdi,r15
    0x1fd31e4: mov    rsi,rax
    0x1fd31e7: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x1fd31ec: mov    rbp,rax
    0x1fd31ef: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fd31f4: mov    rdi,rbx
    0x1fd31f7: mov    rsi,rbp
    0x1fd31fa: mov    rdx,rax
    0x1fd31fd: call   1eb4360 <bool Serialization::WriteIndexHashArray<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::OStream&, FixedPointT<8u> const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x1fd3202: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1fd3207: mov    rdi,rax
    0x1fd320a: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x1fd320f: imul   eax,r14d
    0x1fd3213: mov    rdi,r12
    0x1fd3216: mov    rsi,rax
    0x1fd3219: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x1fd321e: mov    rbp,rax
    0x1fd3221: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1fd3226: mov    rdi,rbx
    0x1fd3229: mov    rsi,rbp
    0x1fd322c: mov    rdx,rax
    0x1fd322f: call   1eab390 <bool Serialization::WriteIndexHashArray<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::OStream&, FixedPointT<8u> const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x1fd3234: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x1fd3239: mov    rdi,rax
    0x1fd323c: call   1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x1fd3241: imul   eax,r14d
    0x1fd3245: mov    rdi,r13
    0x1fd3248: mov    rsi,rax
    0x1fd324b: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x1fd3250: mov    rbp,rax
    0x1fd3253: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x1fd3258: mov    rdi,rbx
    0x1fd325b: mov    rsi,rbp
    0x1fd325e: mov    rdx,rax
    0x1fd3261: call   1eac3f0 <bool Serialization::WriteIndexHashArray<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Serialization::OStream&, FixedPointT<8u> const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x1fd3266: add    r14d,0x1
    0x1fd326a: cmp    r14d,DWORD PTR [rsp]
    0x1fd326e: jl     1fd31d0
    0x1fd3274: mov    rbp,QWORD PTR [rsp+0x10]
    0x1fd3279: lea    rdi,[rbp+0x570]
    0x1fd3280: call   1e01130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x1fd3285: mov    r14,rax
    0x1fd3288: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fd328d: mov    rdi,rbx
    0x1fd3290: mov    rsi,r14
    0x1fd3293: mov    rdx,rax
    0x1fd3296: call   1e3be80 <bool Serialization::WriteIndexHashArray<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::OStream&, FixedPointT<8u> const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x1fd329b: lea    rdi,[rbp+0x5c0]
    0x1fd32a2: call   1e01130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x1fd32a7: mov    r14,rax
    0x1fd32aa: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fd32af: mov    rdi,rbx
    0x1fd32b2: mov    rsi,r14
    0x1fd32b5: mov    rdx,rax
    0x1fd32b8: call   1e3be80 <bool Serialization::WriteIndexHashArray<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::OStream&, FixedPointT<8u> const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x1fd32bd: lea    rdi,[rbp+0x598]
    0x1fd32c4: call   1e01130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x1fd32c9: mov    r14,rax
    0x1fd32cc: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x1fd32d1: mov    rdi,rbx
    0x1fd32d4: mov    rsi,r14
    0x1fd32d7: mov    rdx,rax
    0x1fd32da: call   1ef1c30 <bool Serialization::WriteIndexHashArray<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Serialization::OStream&, FixedPointT<8u> const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x1fd32df: lea    rsi,[rbp+0x3a8]
    0x1fd32e6: mov    rdi,rbx
    0x1fd32e9: call   1e87780 <Serialization::OStream& operator<< <FixedPointT<8u>, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild> const&)@plt>
    0x1fd32ee: lea    rsi,[rbp+0x3c0]
    0x1fd32f5: mov    rdi,rbx
    0x1fd32f8: call   1e87780 <Serialization::OStream& operator<< <FixedPointT<8u>, GameCore::AI::CityBuild>(Serialization::OStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild> const&)@plt>
    0x1fd32fd: add    rbp,0x390
    0x1fd3304: mov    rdi,rbp
    0x1fd3307: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x1fd330c: mov    rbp,rax
    0x1fd330f: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x1fd3314: mov    rdi,rbx
    0x1fd3317: mov    rsi,rbp
    0x1fd331a: mov    rdx,rax
    0x1fd331d: call   1f6b7f0 <bool Serialization::WriteIndexHashArray<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Serialization::OStream&, int const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x1fd3322: add    rsp,0x18
    0x1fd3326: pop    rbx
    0x1fd3327: pop    r12
    0x1fd3329: pop    r13
    0x1fd332b: pop    r14
    0x1fd332d: pop    r15
    0x1fd332f: pop    rbp
    0x1fd3330: ret
    */
    xp2::unimplemented(0x1fd2fb0);
}

// XP2 pending 0x1fd3360
void CityBuild::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x1fd3360: push   rbp
    0x1fd3361: push   r15
    0x1fd3363: push   r14
    0x1fd3365: push   r13
    0x1fd3367: push   r12
    0x1fd3369: push   rbx
    0x1fd336a: sub    rsp,0x58
    0x1fd336e: mov    rbx,rsi
    0x1fd3371: mov    rbp,rdi
    0x1fd3374: lea    rsi,[rsp+0x4]
    0x1fd3379: mov    rdi,rbx
    0x1fd337c: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x1fd3381: lea    r14,[rsp+0x50]
    0x1fd3386: mov    rdi,r14
    0x1fd3389: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x1fd338e: mov    rdi,rbx
    0x1fd3391: mov    rsi,r14
    0x1fd3394: call   1fa2730 <Serialization::operator>>(Serialization::IStream&, GameCore::Player::ComponentID&)@plt>
    0x1fd3399: mov    rdi,r14
    0x1fd339c: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x1fd33a1: mov    QWORD PTR [rbp+0x98],rax
    0x1fd33a8: mov    edx,0x1
    0x1fd33ad: mov    rdi,rbp
    0x1fd33b0: mov    rsi,rax
    0x1fd33b3: call   1e0cfb0 <GameCore::AI::CityBuild::Initialize(GameCore::City::Instance*, bool)@plt>
    0x1fd33b8: lea    rsi,[rbp+0xa0]
    0x1fd33bf: mov    rdi,rbx
    0x1fd33c2: call   1e2f100 <Serialization::IStream& operator>><unsigned int, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::CityBuild>&)@plt>
    0x1fd33c7: lea    rdi,[rbp+0xb8]
    0x1fd33ce: call   1f36360 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd33d3: mov    rdi,rbx
    0x1fd33d6: mov    rsi,rax
    0x1fd33d9: call   1e592e0 <void Serialization::EnumFromStream<GameCore::PlayerTypes>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x1fd33de: lea    rsi,[rbp+0x130]
    0x1fd33e5: mov    rdi,rbx
    0x1fd33e8: call   1e2f100 <Serialization::IStream& operator>><unsigned int, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::CityBuild>&)@plt>
    0x1fd33ed: lea    rsi,[rbp+0x5d8]
    0x1fd33f4: mov    edx,DWORD PTR [rsp+0x4]
    0x1fd33f8: mov    DWORD PTR [rsp+0x10],0xc
    0x1fd3400: lea    rcx,[rsp+0x10]
    0x1fd3405: mov    rdi,rbx
    0x1fd3408: mov    r8,rsi
    0x1fd340b: call   1f57940 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>&>(Serialization::IStream&, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>&, int, int&&, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>&)@plt>
    0x1fd3410: lea    rsi,[rbp+0x608]
    0x1fd3417: mov    edx,DWORD PTR [rsp+0x4]
    0x1fd341b: mov    DWORD PTR [rsp+0x10],0x10
    0x1fd3423: lea    rcx,[rsp+0x10]
    0x1fd3428: mov    rdi,rbx
    0x1fd342b: mov    r8,rsi
    0x1fd342e: call   1f57940 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>&>(Serialization::IStream&, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>&, int, int&&, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>&)@plt>
    0x1fd3433: lea    rsi,[rbp+0x638]
    0x1fd343a: mov    edx,DWORD PTR [rsp+0x4]
    0x1fd343e: mov    DWORD PTR [rsp+0x10],0xd
    0x1fd3446: lea    rcx,[rsp+0x10]
    0x1fd344b: mov    rdi,rbx
    0x1fd344e: mov    r8,rsi
    0x1fd3451: call   1e50250 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::AI::CityBuild>, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::AI::CityBuild>&>(Serialization::IStream&, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::AI::CityBuild>&, int, int&&, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::AI::CityBuild>&)@plt>
    0x1fd3456: lea    rsi,[rbp+0x248]
    0x1fd345d: mov    rdi,rbx
    0x1fd3460: call   1f06280 <Serialization::IStream& operator>><GameCore::ImprovementTypes, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<GameCore::ImprovementTypes, GameCore::AI::CityBuild>&)@plt>
    0x1fd3465: lea    rsi,[rbp+0xd0]
    0x1fd346c: mov    rdi,rbx
    0x1fd346f: call   1f52830 <Serialization::IStream& operator>><GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild>&)@plt>
    0x1fd3474: lea    rsi,[rbp+0xe8]
    0x1fd347b: mov    edx,DWORD PTR [rsp+0x4]
    0x1fd347f: mov    DWORD PTR [rsp+0x10],0xa
    0x1fd3487: mov    BYTE PTR [rsp],0x0
    0x1fd348b: lea    rcx,[rsp+0x10]
    0x1fd3490: mov    r8,rsp
    0x1fd3493: mov    rdi,rbx
    0x1fd3496: call   1f023b0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<bool, GameCore::AI::CityBuild>, bool>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::CityBuild>&, int, int&&, bool&&)@plt>
    0x1fd349b: lea    rsi,[rbp+0x100]
    0x1fd34a2: mov    edx,DWORD PTR [rsp+0x4]
    0x1fd34a6: mov    DWORD PTR [rsp+0x10],0x8
    0x1fd34ae: mov    DWORD PTR [rsp],0x0
    0x1fd34b5: lea    rcx,[rsp+0x10]
    0x1fd34ba: mov    r8,rsp
    0x1fd34bd: mov    rdi,rbx
    0x1fd34c0: call   1e667c0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<int, GameCore::AI::CityBuild>, int>(Serialization::IStream&, FAutoVariable<int, GameCore::AI::CityBuild>&, int, int&&, int&&)@plt>
    0x1fd34c5: lea    rsi,[rbp+0x118]
    0x1fd34cc: mov    edx,DWORD PTR [rsp+0x4]
    0x1fd34d0: mov    DWORD PTR [rsp+0x10],0xb
    0x1fd34d8: mov    DWORD PTR [rsp],0x0
    0x1fd34df: lea    rcx,[rsp+0x10]
    0x1fd34e4: mov    r8,rsp
    0x1fd34e7: mov    rdi,rbx
    0x1fd34ea: call   1e667c0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<int, GameCore::AI::CityBuild>, int>(Serialization::IStream&, FAutoVariable<int, GameCore::AI::CityBuild>&, int, int&&, int&&)@plt>
    0x1fd34ef: lea    rsi,[rbp+0x3d8]
    0x1fd34f6: mov    rdi,rbx
    0x1fd34f9: call   1ec9e50 <Serialization::IStream& operator>><Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>&)@plt>
    0x1fd34fe: lea    rsi,[rbp+0x428]
    0x1fd3505: mov    rdi,rbx
    0x1fd3508: call   1e15c10 <Serialization::IStream& operator>><Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>&)@plt>
    0x1fd350d: lea    rsi,[rbp+0x148]
    0x1fd3514: mov    rdi,rbx
    0x1fd3517: call   1f508f0 <Serialization::IStream& operator>><GameCore::AI::Control::Handle, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::CityBuild>&)@plt>
    0x1fd351c: lea    rsi,[rbp+0x168]
    0x1fd3523: mov    rdi,rbx
    0x1fd3526: call   1fac5a0 <Serialization::IStream& operator>><Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>&)@plt>
    0x1fd352b: lea    rdi,[rbp+0x1a8]
    0x1fd3532: call   1f8c220 <FAutoVariable<bool, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd3537: mov    edx,DWORD PTR [rsp+0x4]
    0x1fd353b: mov    DWORD PTR [rsp+0x10],0x5
    0x1fd3543: mov    BYTE PTR [rsp],0x0
    0x1fd3547: lea    rcx,[rsp+0x10]
    0x1fd354c: mov    r8,rsp
    0x1fd354f: mov    rdi,rbx
    0x1fd3552: mov    rsi,rax
    0x1fd3555: call   1e5ab10 <Serialization::IStream& Serialization::ReadVersioned<bool, bool>(Serialization::IStream&, bool&, int, int&&, bool&&)@plt>
    0x1fd355a: lea    rdi,[rbp+0x218]
    0x1fd3561: call   1f51050 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd3566: mov    r12,rax
    0x1fd3569: mov    r15d,DWORD PTR [rsp+0x4]
    0x1fd356e: mov    DWORD PTR [rsp],0x5
    0x1fd3575: lea    r14,[rsp+0x10]
    0x1fd357a: mov    rdi,r14
    0x1fd357d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1fd3582: mov    rcx,rsp
    0x1fd3585: mov    rdi,rbx
    0x1fd3588: mov    rsi,r12
    0x1fd358b: mov    edx,r15d
    0x1fd358e: mov    r8,r14
    0x1fd3591: call   1e32fa0 <Serialization::IStream& Serialization::ReadVersioned<GameCore::PlotCoord, GameCore::PlotCoord>(Serialization::IStream&, GameCore::PlotCoord&, int, int&&, GameCore::PlotCoord&&)@plt>
    0x1fd3596: lea    rdi,[rbp+0x230]
    0x1fd359d: call   1f51050 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd35a2: mov    r12,rax
    0x1fd35a5: mov    r15d,DWORD PTR [rsp+0x4]
    0x1fd35aa: mov    DWORD PTR [rsp],0x6
    0x1fd35b1: lea    r14,[rsp+0x10]
    0x1fd35b6: mov    rdi,r14
    0x1fd35b9: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1fd35be: mov    rcx,rsp
    0x1fd35c1: mov    rdi,rbx
    0x1fd35c4: mov    rsi,r12
    0x1fd35c7: mov    edx,r15d
    0x1fd35ca: mov    r8,r14
    0x1fd35cd: call   1e32fa0 <Serialization::IStream& Serialization::ReadVersioned<GameCore::PlotCoord, GameCore::PlotCoord>(Serialization::IStream&, GameCore::PlotCoord&, int, int&&, GameCore::PlotCoord&&)@plt>
    0x1fd35d2: lea    rsi,[rbp+0x2b8]
    0x1fd35d9: mov    rdi,rbx
    0x1fd35dc: call   1e587f0 <Serialization::IStream& operator>><Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>&)@plt>
    0x1fd35e1: lea    rsi,[rbp+0x290]
    0x1fd35e8: mov    rdi,rbx
    0x1fd35eb: call   1f20ad0 <Serialization::IStream& operator>><Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>&)@plt>
    0x1fd35f0: lea    rsi,[rbp+0x2e0]
    0x1fd35f7: mov    rdi,rbx
    0x1fd35fa: call   1f20ad0 <Serialization::IStream& operator>><Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>&)@plt>
    0x1fd35ff: lea    rsi,[rbp+0x260]
    0x1fd3606: mov    rdi,rbx
    0x1fd3609: call   1f32090 <Serialization::IStream& Serialization::operator>><GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1fd360e: lea    rsi,[rbp+0x308]
    0x1fd3615: mov    rdi,rbx
    0x1fd3618: call   1f19780 <Serialization::IStream& operator>><GameCore::AI::Trade::City, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<GameCore::AI::Trade::City, GameCore::AI::CityBuild>&)@plt>
    0x1fd361d: lea    rdi,[rbp+0x358]
    0x1fd3624: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd3629: mov    r12,rax
    0x1fd362c: mov    r15d,DWORD PTR [rsp+0x4]
    0x1fd3631: mov    DWORD PTR [rsp],0x4
    0x1fd3638: lea    r14,[rsp+0x10]
    0x1fd363d: mov    rdi,r14
    0x1fd3640: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fd3645: mov    rcx,rsp
    0x1fd3648: mov    rdi,rbx
    0x1fd364b: mov    rsi,r12
    0x1fd364e: mov    edx,r15d
    0x1fd3651: mov    r8,r14
    0x1fd3654: call   1e3eda0 <Serialization::IStream& Serialization::ReadVersioned<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&, int, int&&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x1fd3659: lea    rdi,[rsp+0x10]
    0x1fd365e: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fd3663: cmp    DWORD PTR [rsp+0x4],0x6
    0x1fd3668: ja     1fd375e
    0x1fd366e: lea    r15,[rbp+0x4e8]
    0x1fd3675: lea    rdi,[rbp+0x4f8]
    0x1fd367c: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fd3681: mov    r14d,eax
    0x1fd3684: mov    rdi,rbx
    0x1fd3687: mov    rsi,r15
    0x1fd368a: call   1e587f0 <Serialization::IStream& operator>><Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>&)@plt>
    0x1fd368f: mov    rdi,r15
    0x1fd3692: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd3697: mov    esi,r14d
    0x1fd369a: mov    rdi,rax
    0x1fd369d: call   1f74be0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x1fd36a2: lea    r15,[rbp+0x510]
    0x1fd36a9: lea    rdi,[rbp+0x520]
    0x1fd36b0: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fd36b5: mov    r14d,eax
    0x1fd36b8: mov    rdi,rbx
    0x1fd36bb: mov    rsi,r15
    0x1fd36be: call   1e587f0 <Serialization::IStream& operator>><Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>&)@plt>
    0x1fd36c3: mov    rdi,r15
    0x1fd36c6: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd36cb: mov    esi,r14d
    0x1fd36ce: mov    rdi,rax
    0x1fd36d1: call   1f74be0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x1fd36d6: lea    r15,[rbp+0x538]
    0x1fd36dd: lea    rdi,[rbp+0x548]
    0x1fd36e4: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fd36e9: mov    r14d,eax
    0x1fd36ec: mov    rdi,rbx
    0x1fd36ef: mov    rsi,r15
    0x1fd36f2: call   1e587f0 <Serialization::IStream& operator>><Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>&)@plt>
    0x1fd36f7: mov    rdi,r15
    0x1fd36fa: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd36ff: mov    esi,r14d
    0x1fd3702: mov    rdi,rax
    0x1fd3705: call   1f74be0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x1fd370a: lea    r15,[rbp+0x560]
    0x1fd3711: lea    rdi,[rbp+0x570]
    0x1fd3718: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fd371d: mov    r14d,eax
    0x1fd3720: mov    rdi,rbx
    0x1fd3723: mov    rsi,r15
    0x1fd3726: call   1e587f0 <Serialization::IStream& operator>><Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>(Serialization::IStream&, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>&)@plt>
    0x1fd372b: mov    rdi,r15
    0x1fd372e: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd3733: mov    esi,r14d
    0x1fd3736: mov    rdi,rax
    0x1fd3739: call   1f74be0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x1fd373e: mov    rdi,QWORD PTR [rbp+0x98]
    0x1fd3745: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x1fd374a: mov    rdi,rax
    0x1fd374d: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x1fd3752: test   al,al
    0x1fd3754: je     1fd375e
    0x1fd3756: mov    rdi,rbp
    0x1fd3759: call   1ece830 <GameCore::AI::CityBuild::InitializePlotAnalyzers()@plt>
    0x1fd375e: lea    rsi,[rbp+0x4d0]
    0x1fd3765: mov    edx,DWORD PTR [rsp+0x4]
    0x1fd3769: mov    DWORD PTR [rsp+0x10],0x9
    0x1fd3771: lea    rcx,[rsp+0x10]
    0x1fd3776: mov    rdi,rbx
    0x1fd3779: mov    r8,rsi
    0x1fd377c: call   1f66970 <Serialization::IStream& Serialization::ReadVersioned<Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >&>(Serialization::IStream&, Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >&, int, int&&, Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1fd3781: cmp    DWORD PTR [rsp+0x4],0x9
    0x1fd3786: jb     1fd37a8
    0x1fd3788: mov    rdi,QWORD PTR [rbp+0x98]
    0x1fd378f: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x1fd3794: mov    rdi,rax
    0x1fd3797: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x1fd379c: test   al,al
    0x1fd379e: je     1fd37a8
    0x1fd37a0: mov    rdi,rbp
    0x1fd37a3: call   1ece830 <GameCore::AI::CityBuild::InitializePlotAnalyzers()@plt>
    0x1fd37a8: mov    QWORD PTR [rsp+0x30],rbp
    0x1fd37ad: mov    DWORD PTR [rsp+0x10],0x0
    0x1fd37b5: mov    edx,DWORD PTR [rsp+0x4]
    0x1fd37b9: mov    DWORD PTR [rsp],0x7
    0x1fd37c0: mov    rcx,rsp
    0x1fd37c3: lea    rsi,[rsp+0x10]
    0x1fd37c8: mov    rdi,rbx
    0x1fd37cb: mov    r8,rsi
    0x1fd37ce: call   1e04a40 <Serialization::IStream& Serialization::ReadVersioned<int, int&>(Serialization::IStream&, int&, int, int&&, int&)@plt>
    0x1fd37d3: cmp    DWORD PTR [rsp+0x10],0x0
    0x1fd37d8: mov    r14,rbx
    0x1fd37db: jle    1fd395d
    0x1fd37e1: mov    rax,QWORD PTR [rsp+0x30]
    0x1fd37e6: lea    rcx,[rax+0x4e8]
    0x1fd37ed: mov    QWORD PTR [rsp+0x48],rcx
    0x1fd37f2: lea    rcx,[rax+0x510]
    0x1fd37f9: mov    QWORD PTR [rsp+0x40],rcx
    0x1fd37fe: lea    rax,[rax+0x538]
    0x1fd3805: mov    QWORD PTR [rsp+0x38],rax
    0x1fd380a: xor    r12d,r12d
    0x1fd380d: mov    QWORD PTR [rsp+0x28],r14
    0x1fd3812: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd3820: mov    rdi,QWORD PTR [rsp+0x48]
    0x1fd3825: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd382a: mov    r15,rax
    0x1fd382d: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fd3832: mov    rdi,rax
    0x1fd3835: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1fd383a: imul   eax,r12d
    0x1fd383e: mov    rdi,r15
    0x1fd3841: mov    rsi,rax
    0x1fd3844: call   1e683f0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x1fd3849: mov    r15,rax
    0x1fd384c: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fd3851: mov    rbp,rax
    0x1fd3854: mov    ebx,DWORD PTR [rsp+0x4]
    0x1fd3858: mov    DWORD PTR [rsp],0x7
    0x1fd385f: xor    esi,esi
    0x1fd3861: lea    r13,[rsp+0x8]
    0x1fd3866: mov    rdi,r13
    0x1fd3869: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd386e: mov    rdi,r14
    0x1fd3871: mov    rsi,r15
    0x1fd3874: mov    rdx,rbp
    0x1fd3877: mov    ecx,ebx
    0x1fd3879: mov    r14,rsp
    0x1fd387c: mov    r8,r14
    0x1fd387f: mov    r9,r13
    0x1fd3882: call   1f919c0 <bool Serialization::ReadIndexHashArrayVersioned<FixedPointT<8u>, FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::IStream&, FixedPointT<8u>*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1fd3887: mov    rdi,QWORD PTR [rsp+0x40]
    0x1fd388c: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd3891: mov    rbx,rax
    0x1fd3894: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1fd3899: mov    rdi,rax
    0x1fd389c: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x1fd38a1: imul   eax,r12d
    0x1fd38a5: mov    rdi,rbx
    0x1fd38a8: mov    rsi,rax
    0x1fd38ab: call   1e683f0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x1fd38b0: mov    r15,rax
    0x1fd38b3: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1fd38b8: mov    rbp,rax
    0x1fd38bb: mov    ebx,DWORD PTR [rsp+0x4]
    0x1fd38bf: mov    DWORD PTR [rsp],0x7
    0x1fd38c6: xor    esi,esi
    0x1fd38c8: mov    rdi,r13
    0x1fd38cb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd38d0: mov    rdi,QWORD PTR [rsp+0x28]
    0x1fd38d5: mov    rsi,r15
    0x1fd38d8: mov    rdx,rbp
    0x1fd38db: mov    ecx,ebx
    0x1fd38dd: mov    r8,r14
    0x1fd38e0: mov    r9,r13
    0x1fd38e3: call   1e78550 <bool Serialization::ReadIndexHashArrayVersioned<FixedPointT<8u>, FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::IStream&, FixedPointT<8u>*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1fd38e8: mov    rdi,QWORD PTR [rsp+0x38]
    0x1fd38ed: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd38f2: mov    rbx,rax
    0x1fd38f5: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x1fd38fa: mov    rdi,rax
    0x1fd38fd: call   1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x1fd3902: imul   eax,r12d
    0x1fd3906: mov    rdi,rbx
    0x1fd3909: mov    rsi,rax
    0x1fd390c: call   1e683f0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x1fd3911: mov    r15,rax
    0x1fd3914: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x1fd3919: mov    rbp,rax
    0x1fd391c: mov    ebx,DWORD PTR [rsp+0x4]
    0x1fd3920: mov    DWORD PTR [rsp],0x7
    0x1fd3927: xor    esi,esi
    0x1fd3929: mov    rdi,r13
    0x1fd392c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd3931: mov    rdi,QWORD PTR [rsp+0x28]
    0x1fd3936: mov    rsi,r15
    0x1fd3939: mov    rdx,rbp
    0x1fd393c: mov    ecx,ebx
    0x1fd393e: mov    r8,r14
    0x1fd3941: mov    r14,QWORD PTR [rsp+0x28]
    0x1fd3946: mov    r9,r13
    0x1fd3949: call   1f31ea0 <bool Serialization::ReadIndexHashArrayVersioned<FixedPointT<8u>, FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Serialization::IStream&, FixedPointT<8u>*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1fd394e: add    r12d,0x1
    0x1fd3952: cmp    r12d,DWORD PTR [rsp+0x10]
    0x1fd3957: jl     1fd3820
    0x1fd395d: mov    rbx,QWORD PTR [rsp+0x30]
    0x1fd3962: lea    rdi,[rbx+0x560]
    0x1fd3969: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd396e: mov    rdi,rax
    0x1fd3971: call   1f44d30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1fd3976: mov    r15,rax
    0x1fd3979: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fd397e: mov    rbp,rax
    0x1fd3981: mov    r12d,DWORD PTR [rsp+0x4]
    0x1fd3986: mov    DWORD PTR [rsp],0x7
    0x1fd398d: lea    rdi,[rsp+0x8]
    0x1fd3992: xor    esi,esi
    0x1fd3994: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd3999: mov    r8,rsp
    0x1fd399c: mov    r13,r14
    0x1fd399f: mov    rdi,r13
    0x1fd39a2: mov    rsi,r15
    0x1fd39a5: mov    rdx,rbp
    0x1fd39a8: mov    ecx,r12d
    0x1fd39ab: lea    r9,[rsp+0x8]
    0x1fd39b0: call   1f58f50 <bool Serialization::ReadIndexHashArrayVersioned<FixedPointT<8u>, FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::IStream&, FixedPointT<8u>*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1fd39b5: lea    rdi,[rbx+0x5b0]
    0x1fd39bc: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd39c1: mov    rdi,rax
    0x1fd39c4: call   1f44d30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1fd39c9: mov    r14,rax
    0x1fd39cc: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fd39d1: mov    rbp,rax
    0x1fd39d4: mov    r12d,DWORD PTR [rsp+0x4]
    0x1fd39d9: mov    DWORD PTR [rsp],0x11
    0x1fd39e0: lea    r15,[rsp+0x8]
    0x1fd39e5: xor    esi,esi
    0x1fd39e7: mov    rdi,r15
    0x1fd39ea: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd39ef: mov    r8,rsp
    0x1fd39f2: mov    rdi,r13
    0x1fd39f5: mov    rsi,r14
    0x1fd39f8: mov    rdx,rbp
    0x1fd39fb: mov    ecx,r12d
    0x1fd39fe: mov    r9,r15
    0x1fd3a01: call   1f58f50 <bool Serialization::ReadIndexHashArrayVersioned<FixedPointT<8u>, FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::IStream&, FixedPointT<8u>*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1fd3a06: lea    rdi,[rbx+0x588]
    0x1fd3a0d: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd3a12: mov    rdi,rax
    0x1fd3a15: call   1f44d30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1fd3a1a: mov    r14,rax
    0x1fd3a1d: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x1fd3a22: mov    rbp,rax
    0x1fd3a25: mov    r12d,DWORD PTR [rsp+0x4]
    0x1fd3a2a: mov    DWORD PTR [rsp],0x3
    0x1fd3a31: lea    r15,[rsp+0x8]
    0x1fd3a36: xor    esi,esi
    0x1fd3a38: mov    rdi,r15
    0x1fd3a3b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd3a40: mov    r8,rsp
    0x1fd3a43: mov    rdi,r13
    0x1fd3a46: mov    rsi,r14
    0x1fd3a49: mov    rdx,rbp
    0x1fd3a4c: mov    ecx,r12d
    0x1fd3a4f: mov    r9,r15
    0x1fd3a52: call   1eea2f0 <bool Serialization::ReadIndexHashArrayVersioned<FixedPointT<8u>, FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Serialization::IStream&, FixedPointT<8u>*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1fd3a57: lea    r15,[rbx+0x3a8]
    0x1fd3a5e: mov    ebp,DWORD PTR [rsp+0x4]
    0x1fd3a62: mov    DWORD PTR [rsp],0xe
    0x1fd3a69: lea    r12,[rsp+0x8]
    0x1fd3a6e: xor    esi,esi
    0x1fd3a70: mov    rdi,r12
    0x1fd3a73: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd3a78: mov    rcx,rsp
    0x1fd3a7b: mov    rdi,r13
    0x1fd3a7e: mov    rsi,r15
    0x1fd3a81: mov    edx,ebp
    0x1fd3a83: mov    r8,r12
    0x1fd3a86: call   1ea64d0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>, FixedPointT<8u> >(Serialization::IStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1fd3a8b: lea    r15,[rbx+0x3c0]
    0x1fd3a92: mov    ebp,DWORD PTR [rsp+0x4]
    0x1fd3a96: mov    DWORD PTR [rsp],0xf
    0x1fd3a9d: lea    r12,[rsp+0x8]
    0x1fd3aa2: xor    esi,esi
    0x1fd3aa4: mov    rdi,r12
    0x1fd3aa7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd3aac: mov    rcx,rsp
    0x1fd3aaf: mov    rdi,r13
    0x1fd3ab2: mov    rsi,r15
    0x1fd3ab5: mov    edx,ebp
    0x1fd3ab7: mov    r8,r12
    0x1fd3aba: call   1ea64d0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>, FixedPointT<8u> >(Serialization::IStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1fd3abf: lea    rdi,[rbx+0x380]
    0x1fd3ac6: call   1faecc0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd3acb: mov    rdi,rax
    0x1fd3ace: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1fd3ad3: mov    rbp,rax
    0x1fd3ad6: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x1fd3adb: mov    ecx,DWORD PTR [rsp+0x4]
    0x1fd3adf: mov    DWORD PTR [rsp],0x2
    0x1fd3ae6: mov    DWORD PTR [rsp+0x8],0x0
    0x1fd3aee: mov    r8,rsp
    0x1fd3af1: lea    r9,[rsp+0x8]
    0x1fd3af6: mov    rdi,r13
    0x1fd3af9: mov    rsi,rbp
    0x1fd3afc: mov    rdx,rax
    0x1fd3aff: call   1ee4b70 <bool Serialization::ReadIndexHashArrayVersioned<int, int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Serialization::IStream&, int*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&, int, int&&, int&&)@plt>
    0x1fd3b04: lea    rdi,[rbx+0x498]
    0x1fd3b0b: call   1e6f320 <GameCore::AI::CityEvaluationJob::MarkUpdated()@plt>
    0x1fd3b10: mov    rdi,QWORD PTR [rbx+0x98]
    0x1fd3b17: mov    rsi,rbx
    0x1fd3b1a: call   1f47ee0 <GameCore::City::Instance::SetCityBuildAI(GameCore::AI::CityBuild*)@plt>
    0x1fd3b1f: mov    rdi,rbx
    0x1fd3b22: call   1e4a770 <GameCore::AI::CityBuild::InitializeLists()@plt>
    0x1fd3b27: mov    rdi,rbx
    0x1fd3b2a: call   1f60f40 <GameCore::AI::CityBuild::InitializeArchive()@plt>
    0x1fd3b2f: add    rsp,0x58
    0x1fd3b33: pop    rbx
    0x1fd3b34: pop    r12
    0x1fd3b36: pop    r13
    0x1fd3b38: pop    r14
    0x1fd3b3a: pop    r15
    0x1fd3b3c: pop    rbp
    0x1fd3b3d: ret
    0x1fd3b3e: mov    rbx,rax
    0x1fd3b41: lea    rdi,[rsp+0x10]
    0x1fd3b46: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fd3b4b: mov    rdi,rbx
    0x1fd3b4e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fd3360);
}

// XP2 pending 0x1fd5c70
CityBuild::CityBuild() {
    /* XP2 assembly
    0x1fd5c70: push   rbp
    0x1fd5c71: push   r15
    0x1fd5c73: push   r14
    0x1fd5c75: push   r13
    0x1fd5c77: push   r12
    0x1fd5c79: push   rbx
    0x1fd5c7a: sub    rsp,0x198
    0x1fd5c81: mov    r12,rdi
    0x1fd5c84: lea    rsi,[rip+0xe26b95]        # 2dfc820 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x50>
    0x1fd5c8b: lea    rdi,[rsp+0x18]
    0x1fd5c90: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd5c95: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x1fd5c9a: lea    rdx,[rsp+0x18]
    0x1fd5c9f: mov    rdi,r12
    0x1fd5ca2: mov    rsi,r12
    0x1fd5ca5: mov    rcx,rax
    0x1fd5ca8: call   1e1a740 <FAutoArchiveClassContainer<GameCore::AI::CityBuild>::FAutoArchiveClassContainer(GameCore::AI::CityBuild&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x1fd5cad: lea    rdi,[rsp+0x18]
    0x1fd5cb2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd5cb7: lea    rsi,[rip+0xe26b70]        # 2dfc82e <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x5e>
    0x1fd5cbe: lea    rdi,[rsp+0x18]
    0x1fd5cc3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd5cc8: lea    r14,[r12+0xa0]
    0x1fd5cd0: lea    rcx,[rip+0xe26699]        # 2dfc370 <GameCore::INVALID_ID>
    0x1fd5cd7: lea    rsi,[rsp+0x18]
    0x1fd5cdc: xor    r8d,r8d
    0x1fd5cdf: mov    rdi,r14
    0x1fd5ce2: mov    rdx,r12
    0x1fd5ce5: call   1ec19a0 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x1fd5cea: lea    rdi,[rsp+0x18]
    0x1fd5cef: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd5cf4: lea    rsi,[rip+0xe26b3c]        # 2dfc837 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x67>
    0x1fd5cfb: lea    rdi,[rsp+0x18]
    0x1fd5d00: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd5d05: lea    r15,[r12+0xb8]
    0x1fd5d0d: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x1fd5d15: lea    rsi,[rsp+0x18]
    0x1fd5d1a: lea    rcx,[rsp+0x10]
    0x1fd5d1f: xor    r8d,r8d
    0x1fd5d22: mov    rdi,r15
    0x1fd5d25: mov    rdx,r12
    0x1fd5d28: call   1ebc3f0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::PlayerTypes&&, bool)@plt>
    0x1fd5d2d: lea    rdi,[rsp+0x18]
    0x1fd5d32: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd5d37: lea    rsi,[rip+0xe26b07]        # 2dfc845 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x75>
    0x1fd5d3e: lea    rdi,[rsp+0x18]
    0x1fd5d43: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd5d48: lea    r13,[r12+0xd0]
    0x1fd5d50: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x1fd5d58: lea    rsi,[rsp+0x18]
    0x1fd5d5d: lea    rcx,[rsp+0x10]
    0x1fd5d62: xor    r8d,r8d
    0x1fd5d65: mov    rdi,r13
    0x1fd5d68: mov    rdx,r12
    0x1fd5d6b: call   1f9ff10 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x1fd5d70: lea    rdi,[rsp+0x18]
    0x1fd5d75: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd5d7a: lea    rsi,[rip+0xe26ad1]        # 2dfc852 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x82>
    0x1fd5d81: lea    rdi,[rsp+0x18]
    0x1fd5d86: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd5d8b: lea    rbx,[r12+0xe8]
    0x1fd5d93: mov    BYTE PTR [rsp+0x10],0x0
    0x1fd5d98: lea    rsi,[rsp+0x18]
    0x1fd5d9d: lea    rcx,[rsp+0x10]
    0x1fd5da2: xor    r8d,r8d
    0x1fd5da5: mov    rdi,rbx
    0x1fd5da8: mov    rdx,r12
    0x1fd5dab: call   1f364c0 <FAutoVariable<bool, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x1fd5db0: lea    rdi,[rsp+0x18]
    0x1fd5db5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd5dba: lea    rsi,[rip+0xe26a9f]        # 2dfc860 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x90>
    0x1fd5dc1: lea    rdi,[rsp+0x18]
    0x1fd5dc6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd5dcb: lea    rbp,[r12+0x100]
    0x1fd5dd3: mov    DWORD PTR [rsp+0x10],0x0
    0x1fd5ddb: lea    rsi,[rsp+0x18]
    0x1fd5de0: lea    rcx,[rsp+0x10]
    0x1fd5de5: xor    r8d,r8d
    0x1fd5de8: mov    rdi,rbp
    0x1fd5deb: mov    rdx,r12
    0x1fd5dee: call   1f77960 <FAutoVariable<int, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x1fd5df3: lea    rdi,[rsp+0x18]
    0x1fd5df8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd5dfd: lea    rsi,[rip+0xe26a6f]        # 2dfc873 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xa3>
    0x1fd5e04: lea    rdi,[rsp+0x18]
    0x1fd5e09: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd5e0e: lea    rdi,[r12+0x118]
    0x1fd5e16: mov    DWORD PTR [rsp+0x10],0x0
    0x1fd5e1e: lea    rsi,[rsp+0x18]
    0x1fd5e23: lea    rcx,[rsp+0x10]
    0x1fd5e28: xor    r8d,r8d
    0x1fd5e2b: mov    QWORD PTR [rsp+0x190],rdi
    0x1fd5e33: mov    rdx,r12
    0x1fd5e36: call   1f77960 <FAutoVariable<int, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x1fd5e3b: lea    rdi,[rsp+0x18]
    0x1fd5e40: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd5e45: lea    rsi,[rip+0xe26a39]        # 2dfc885 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xb5>
    0x1fd5e4c: lea    rdi,[rsp+0x18]
    0x1fd5e51: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd5e56: lea    rdi,[r12+0x130]
    0x1fd5e5e: lea    rcx,[rip+0xe2650b]        # 2dfc370 <GameCore::INVALID_ID>
    0x1fd5e65: lea    rsi,[rsp+0x18]
    0x1fd5e6a: xor    r8d,r8d
    0x1fd5e6d: mov    QWORD PTR [rsp+0x188],rdi
    0x1fd5e75: mov    rdx,r12
    0x1fd5e78: call   1ec19a0 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x1fd5e7d: lea    rdi,[rsp+0x18]
    0x1fd5e82: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd5e87: lea    rsi,[rip+0xe26a02]        # 2dfc890 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xc0>
    0x1fd5e8e: lea    rdi,[rsp+0x18]
    0x1fd5e93: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd5e98: lea    rdi,[r12+0x148]
    0x1fd5ea0: lea    rsi,[rsp+0x18]
    0x1fd5ea5: mov    QWORD PTR [rsp+0x180],rdi
    0x1fd5ead: mov    rdx,r12
    0x1fd5eb0: call   1ececf0 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd5eb5: lea    rdi,[rsp+0x18]
    0x1fd5eba: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd5ebf: lea    rsi,[rip+0xe269e3]        # 2dfc8a9 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xd9>
    0x1fd5ec6: lea    rdi,[rsp+0x18]
    0x1fd5ecb: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd5ed0: lea    rdi,[r12+0x168]
    0x1fd5ed8: lea    rsi,[rsp+0x18]
    0x1fd5edd: mov    QWORD PTR [rsp+0x178],rdi
    0x1fd5ee5: mov    rdx,r12
    0x1fd5ee8: call   1f230b0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd5eed: lea    rdi,[rsp+0x18]
    0x1fd5ef2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd5ef7: lea    rsi,[rip+0xe269be]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x1fd5efe: lea    rdi,[rsp+0x18]
    0x1fd5f03: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd5f08: lea    rdi,[r12+0x190]
    0x1fd5f10: mov    DWORD PTR [rsp+0x10],0x2
    0x1fd5f18: lea    rsi,[rsp+0x18]
    0x1fd5f1d: lea    rcx,[rsp+0x10]
    0x1fd5f22: xor    r8d,r8d
    0x1fd5f25: mov    QWORD PTR [rsp+0x170],rdi
    0x1fd5f2d: mov    rdx,r12
    0x1fd5f30: call   1f9ff10 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x1fd5f35: lea    rdi,[rsp+0x18]
    0x1fd5f3a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd5f3f: lea    rsi,[rip+0xe26981]        # 2dfc8c7 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xf7>
    0x1fd5f46: lea    rdi,[rsp+0x18]
    0x1fd5f4b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd5f50: lea    rdi,[r12+0x1a8]
    0x1fd5f58: mov    BYTE PTR [rsp+0x10],0x0
    0x1fd5f5d: lea    rsi,[rsp+0x18]
    0x1fd5f62: lea    rcx,[rsp+0x10]
    0x1fd5f67: xor    r8d,r8d
    0x1fd5f6a: mov    QWORD PTR [rsp+0x168],rdi
    0x1fd5f72: mov    rdx,r12
    0x1fd5f75: call   1f364c0 <FAutoVariable<bool, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x1fd5f7a: lea    rdi,[rsp+0x18]
    0x1fd5f7f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd5f84: lea    rdi,[r12+0x1c0]
    0x1fd5f8c: mov    QWORD PTR [rsp+0x160],rdi
    0x1fd5f94: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x1fd5f99: lea    rdi,[r12+0x1d0]
    0x1fd5fa1: mov    QWORD PTR [rsp+0x158],rdi
    0x1fd5fa9: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x1fd5fae: lea    rdi,[r12+0x1e0]
    0x1fd5fb6: mov    QWORD PTR [rsp+0x150],rdi
    0x1fd5fbe: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x1fd5fc3: lea    rdi,[r12+0x1f0]
    0x1fd5fcb: mov    QWORD PTR [rsp+0x148],rdi
    0x1fd5fd3: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x1fd5fd8: lea    rdi,[r12+0x200]
    0x1fd5fe0: mov    QWORD PTR [rsp+0x140],rdi
    0x1fd5fe8: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x1fd5fed: mov    QWORD PTR [r12+0x210],0x0
    0x1fd5ff9: lea    rsi,[rip+0xe268d5]        # 2dfc8d5 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x105>
    0x1fd6000: lea    rdi,[rsp+0x18]
    0x1fd6005: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd600a: lea    rdi,[r12+0x218]
    0x1fd6012: lea    rsi,[rsp+0x18]
    0x1fd6017: mov    QWORD PTR [rsp+0x138],rdi
    0x1fd601f: mov    rdx,r12
    0x1fd6022: call   1e9c9a0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd6027: lea    rdi,[rsp+0x18]
    0x1fd602c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6031: lea    rsi,[rip+0xe268af]        # 2dfc8e7 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x117>
    0x1fd6038: lea    rdi,[rsp+0x18]
    0x1fd603d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd6042: lea    rdi,[r12+0x230]
    0x1fd604a: lea    rsi,[rsp+0x18]
    0x1fd604f: mov    QWORD PTR [rsp+0x130],rdi
    0x1fd6057: mov    rdx,r12
    0x1fd605a: call   1e9c9a0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd605f: lea    rdi,[rsp+0x18]
    0x1fd6064: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6069: lea    rsi,[rip+0xe26887]        # 2dfc8f7 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x127>
    0x1fd6070: lea    rdi,[rsp+0x18]
    0x1fd6075: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd607a: lea    rdi,[r12+0x248]
    0x1fd6082: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x1fd608a: lea    rsi,[rsp+0x18]
    0x1fd608f: lea    rcx,[rsp+0x10]
    0x1fd6094: xor    r8d,r8d
    0x1fd6097: mov    QWORD PTR [rsp+0x128],rdi
    0x1fd609f: mov    rdx,r12
    0x1fd60a2: call   1e0e990 <FAutoVariable<GameCore::ImprovementTypes, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::ImprovementTypes&&, bool)@plt>
    0x1fd60a7: lea    rdi,[rsp+0x18]
    0x1fd60ac: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd60b1: lea    rdi,[r12+0x260]
    0x1fd60b9: mov    QWORD PTR [rsp+0x120],rdi
    0x1fd60c1: call   1f34320 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fd60c6: lea    rsi,[rip+0xe26842]        # 2dfc90f <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x13f>
    0x1fd60cd: lea    rdi,[rsp+0x18]
    0x1fd60d2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd60d7: lea    rdi,[r12+0x278]
    0x1fd60df: mov    DWORD PTR [rsp+0x10],0x64
    0x1fd60e7: lea    rsi,[rsp+0x18]
    0x1fd60ec: lea    rcx,[rsp+0x10]
    0x1fd60f1: xor    r8d,r8d
    0x1fd60f4: mov    QWORD PTR [rsp+0x118],rdi
    0x1fd60fc: mov    rdx,r12
    0x1fd60ff: call   1f77960 <FAutoVariable<int, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x1fd6104: lea    rdi,[rsp+0x18]
    0x1fd6109: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd610e: lea    rsi,[rip+0xe26812]        # 2dfc927 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x157>
    0x1fd6115: lea    rdi,[rsp+0x18]
    0x1fd611a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd611f: lea    rdi,[r12+0x290]
    0x1fd6127: lea    rsi,[rsp+0x18]
    0x1fd612c: mov    QWORD PTR [rsp+0x110],rdi
    0x1fd6134: mov    rdx,r12
    0x1fd6137: call   1f7dd50 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd613c: lea    rdi,[rsp+0x18]
    0x1fd6141: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6146: lea    rsi,[rip+0xe267ea]        # 2dfc937 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x167>
    0x1fd614d: lea    rdi,[rsp+0x18]
    0x1fd6152: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd6157: lea    rdi,[r12+0x2b8]
    0x1fd615f: lea    rsi,[rsp+0x18]
    0x1fd6164: mov    QWORD PTR [rsp+0x108],rdi
    0x1fd616c: mov    rdx,r12
    0x1fd616f: call   1e725c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd6174: lea    rdi,[rsp+0x18]
    0x1fd6179: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd617e: lea    rsi,[rip+0xe267c4]        # 2dfc949 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x179>
    0x1fd6185: lea    rdi,[rsp+0x18]
    0x1fd618a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd618f: lea    rdi,[r12+0x2e0]
    0x1fd6197: lea    rsi,[rsp+0x18]
    0x1fd619c: mov    QWORD PTR [rsp+0x100],rdi
    0x1fd61a4: mov    rdx,r12
    0x1fd61a7: call   1f7dd50 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd61ac: lea    rdi,[rsp+0x18]
    0x1fd61b1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd61b6: lea    rsi,[rip+0xe267a2]        # 2dfc95f <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x18f>
    0x1fd61bd: lea    rdi,[rsp+0x18]
    0x1fd61c2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd61c7: lea    rdi,[r12+0x308]
    0x1fd61cf: lea    rsi,[rsp+0x18]
    0x1fd61d4: mov    QWORD PTR [rsp+0xf8],rdi
    0x1fd61dc: mov    rdx,r12
    0x1fd61df: call   1e0e630 <FAutoVariable<GameCore::AI::Trade::City, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd61e4: lea    rdi,[rsp+0x18]
    0x1fd61e9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd61ee: lea    rsi,[rip+0xe26776]        # 2dfc96b <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x19b>
    0x1fd61f5: lea    rdi,[rsp+0x18]
    0x1fd61fa: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd61ff: lea    rdi,[r12+0x358]
    0x1fd6207: lea    rsi,[rsp+0x18]
    0x1fd620c: mov    QWORD PTR [rsp+0xf0],rdi
    0x1fd6214: mov    rdx,r12
    0x1fd6217: call   1e725c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd621c: lea    rdi,[rsp+0x18]
    0x1fd6221: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6226: lea    rsi,[rip+0xe26751]        # 2dfc97e <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x1ae>
    0x1fd622d: lea    rdi,[rsp+0x18]
    0x1fd6232: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd6237: lea    rdi,[r12+0x380]
    0x1fd623f: lea    rsi,[rsp+0x18]
    0x1fd6244: mov    QWORD PTR [rsp+0xe8],rdi
    0x1fd624c: mov    rdx,r12
    0x1fd624f: call   1f7dd50 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd6254: lea    rdi,[rsp+0x18]
    0x1fd6259: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd625e: lea    rsi,[rip+0xe2672f]        # 2dfc994 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x1c4>
    0x1fd6265: lea    rdi,[rsp+0x18]
    0x1fd626a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd626f: lea    rdi,[rsp+0x10]
    0x1fd6274: xor    esi,esi
    0x1fd6276: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd627b: lea    rdi,[r12+0x3a8]
    0x1fd6283: lea    rsi,[rsp+0x18]
    0x1fd6288: lea    rcx,[rsp+0x10]
    0x1fd628d: xor    r8d,r8d
    0x1fd6290: mov    QWORD PTR [rsp+0xe0],rdi
    0x1fd6298: mov    rdx,r12
    0x1fd629b: call   1e3d280 <FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&, FixedPointT<8u>&&, bool)@plt>
    0x1fd62a0: lea    rdi,[rsp+0x18]
    0x1fd62a5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd62aa: lea    rsi,[rip+0xe266f2]        # 2dfc9a3 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x1d3>
    0x1fd62b1: lea    rdi,[rsp+0x18]
    0x1fd62b6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd62bb: lea    rdi,[rsp+0x10]
    0x1fd62c0: xor    esi,esi
    0x1fd62c2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd62c7: lea    rdi,[r12+0x3c0]
    0x1fd62cf: lea    rsi,[rsp+0x18]
    0x1fd62d4: lea    rcx,[rsp+0x10]
    0x1fd62d9: xor    r8d,r8d
    0x1fd62dc: mov    QWORD PTR [rsp+0xd8],rdi
    0x1fd62e4: mov    rdx,r12
    0x1fd62e7: call   1e3d280 <FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&, FixedPointT<8u>&&, bool)@plt>
    0x1fd62ec: lea    rdi,[rsp+0x18]
    0x1fd62f1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd62f6: lea    rsi,[rip+0xe266c1]        # 2dfc9be <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x1ee>
    0x1fd62fd: lea    rdi,[rsp+0x18]
    0x1fd6302: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd6307: lea    rdi,[r12+0x3d8]
    0x1fd630f: lea    rsi,[rsp+0x18]
    0x1fd6314: mov    QWORD PTR [rsp+0xd0],rdi
    0x1fd631c: mov    rdx,r12
    0x1fd631f: call   1ea8f10 <FAutoVariable<Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd6324: lea    rdi,[rsp+0x18]
    0x1fd6329: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd632e: lea    rsi,[rip+0xe26698]        # 2dfc9cd <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x1fd>
    0x1fd6335: lea    rdi,[rsp+0x18]
    0x1fd633a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd633f: lea    rdi,[r12+0x400]
    0x1fd6347: lea    rsi,[rsp+0x18]
    0x1fd634c: mov    QWORD PTR [rsp+0xc8],rdi
    0x1fd6354: mov    rdx,r12
    0x1fd6357: call   1e544c0 <FAutoVariable<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd635c: lea    rdi,[rsp+0x18]
    0x1fd6361: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6366: lea    rsi,[rip+0xe2666f]        # 2dfc9dc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x20c>
    0x1fd636d: lea    rdi,[rsp+0x18]
    0x1fd6372: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd6377: lea    rdi,[r12+0x428]
    0x1fd637f: lea    rsi,[rsp+0x18]
    0x1fd6384: mov    QWORD PTR [rsp+0xc0],rdi
    0x1fd638c: mov    rdx,r12
    0x1fd638f: call   1eef9c0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd6394: lea    rdi,[rsp+0x18]
    0x1fd6399: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd639e: lea    rsi,[rip+0xe26644]        # 2dfc9e9 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x219>
    0x1fd63a5: lea    rdi,[rsp+0x18]
    0x1fd63aa: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd63af: lea    rdi,[r12+0x450]
    0x1fd63b7: lea    rsi,[rsp+0x18]
    0x1fd63bc: mov    QWORD PTR [rsp+0xb8],rdi
    0x1fd63c4: mov    rdx,r12
    0x1fd63c7: call   1f60790 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd63cc: lea    rdi,[rsp+0x18]
    0x1fd63d1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd63d6: lea    rsi,[rip+0xe2661b]        # 2dfc9f8 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x228>
    0x1fd63dd: lea    rdi,[rsp+0x18]
    0x1fd63e2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd63e7: lea    rdi,[r12+0x468]
    0x1fd63ef: lea    rsi,[rsp+0x18]
    0x1fd63f4: mov    QWORD PTR [rsp+0xb0],rdi
    0x1fd63fc: mov    rdx,r12
    0x1fd63ff: call   1f60790 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd6404: lea    rdi,[rsp+0x18]
    0x1fd6409: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd640e: lea    rsi,[rip+0xe265f2]        # 2dfca07 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x237>
    0x1fd6415: lea    rdi,[rsp+0x18]
    0x1fd641a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd641f: lea    rdi,[r12+0x480]
    0x1fd6427: lea    rsi,[rsp+0x18]
    0x1fd642c: mov    QWORD PTR [rsp+0xa8],rdi
    0x1fd6434: mov    rdx,r12
    0x1fd6437: call   1f60790 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd643c: lea    rdi,[rsp+0x18]
    0x1fd6441: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6446: lea    rdi,[r12+0x498]
    0x1fd644e: mov    QWORD PTR [rsp+0xa0],rdi
    0x1fd6456: call   1e680b0 <GameCore::AI::CityEvaluationJob::CityEvaluationJob()@plt>
    0x1fd645b: lea    rdi,[r12+0x4d0]
    0x1fd6463: mov    QWORD PTR [rsp+0x98],rdi
    0x1fd646b: call   1f31d20 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fd6470: lea    rsi,[rip+0xe265a2]        # 2dfca19 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x249>
    0x1fd6477: lea    rdi,[rsp+0x18]
    0x1fd647c: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd6481: lea    rdi,[r12+0x4e8]
    0x1fd6489: lea    rsi,[rsp+0x18]
    0x1fd648e: mov    QWORD PTR [rsp+0x90],rdi
    0x1fd6496: mov    rdx,r12
    0x1fd6499: call   1e725c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd649e: lea    rdi,[rsp+0x18]
    0x1fd64a3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd64a8: lea    rsi,[rip+0xe26580]        # 2dfca2f <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x25f>
    0x1fd64af: lea    rdi,[rsp+0x18]
    0x1fd64b4: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd64b9: lea    rdi,[r12+0x510]
    0x1fd64c1: lea    rsi,[rsp+0x18]
    0x1fd64c6: mov    QWORD PTR [rsp+0x88],rdi
    0x1fd64ce: mov    rdx,r12
    0x1fd64d1: call   1e725c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd64d6: lea    rdi,[rsp+0x18]
    0x1fd64db: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd64e0: lea    rsi,[rip+0xe2655e]        # 2dfca45 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x275>
    0x1fd64e7: lea    rdi,[rsp+0x18]
    0x1fd64ec: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd64f1: lea    rdi,[r12+0x538]
    0x1fd64f9: lea    rsi,[rsp+0x18]
    0x1fd64fe: mov    QWORD PTR [rsp+0x80],rdi
    0x1fd6506: mov    rdx,r12
    0x1fd6509: call   1e725c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd650e: lea    rdi,[rsp+0x18]
    0x1fd6513: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6518: lea    rsi,[rip+0xe2653f]        # 2dfca5e <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x28e>
    0x1fd651f: lea    rdi,[rsp+0x18]
    0x1fd6524: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd6529: lea    rdi,[r12+0x560]
    0x1fd6531: lea    rsi,[rsp+0x18]
    0x1fd6536: mov    QWORD PTR [rsp+0x78],rdi
    0x1fd653b: mov    rdx,r12
    0x1fd653e: call   1e725c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd6543: lea    rdi,[rsp+0x18]
    0x1fd6548: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd654d: lea    rsi,[rip+0xe2651c]        # 2dfca70 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x2a0>
    0x1fd6554: lea    rdi,[rsp+0x18]
    0x1fd6559: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd655e: lea    rdi,[r12+0x588]
    0x1fd6566: lea    rsi,[rsp+0x18]
    0x1fd656b: mov    QWORD PTR [rsp+0x70],rdi
    0x1fd6570: mov    rdx,r12
    0x1fd6573: call   1e725c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd6578: lea    rdi,[rsp+0x18]
    0x1fd657d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6582: lea    rsi,[rip+0xe264fc]        # 2dfca85 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x2b5>
    0x1fd6589: lea    rdi,[rsp+0x18]
    0x1fd658e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd6593: lea    rdi,[r12+0x5b0]
    0x1fd659b: lea    rsi,[rsp+0x18]
    0x1fd65a0: mov    QWORD PTR [rsp+0x68],rdi
    0x1fd65a5: mov    rdx,r12
    0x1fd65a8: call   1e725c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd65ad: lea    rdi,[rsp+0x18]
    0x1fd65b2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd65b7: lea    rsi,[rip+0xe264df]        # 2dfca9d <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x2cd>
    0x1fd65be: lea    rdi,[rsp+0x18]
    0x1fd65c3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd65c8: lea    rdi,[r12+0x5d8]
    0x1fd65d0: lea    rsi,[rsp+0x18]
    0x1fd65d5: mov    QWORD PTR [rsp+0x60],rdi
    0x1fd65da: mov    rdx,r12
    0x1fd65dd: call   1e041c0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd65e2: lea    rdi,[rsp+0x18]
    0x1fd65e7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd65ec: lea    rsi,[rip+0xe264ba]        # 2dfcaad <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x2dd>
    0x1fd65f3: lea    rdi,[rsp+0x18]
    0x1fd65f8: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd65fd: lea    rdi,[r12+0x608]
    0x1fd6605: lea    rsi,[rsp+0x18]
    0x1fd660a: mov    QWORD PTR [rsp+0x58],rdi
    0x1fd660f: mov    rdx,r12
    0x1fd6612: call   1e041c0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd6617: lea    rdi,[rsp+0x18]
    0x1fd661c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6621: lea    rsi,[rip+0xe26499]        # 2dfcac1 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x2f1>
    0x1fd6628: lea    rdi,[rsp+0x18]
    0x1fd662d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x1fd6632: mov    QWORD PTR [rsp+0x38],rbp
    0x1fd6637: mov    QWORD PTR [rsp+0x40],rbx
    0x1fd663c: mov    rbx,r14
    0x1fd663f: mov    QWORD PTR [rsp+0x48],r13
    0x1fd6644: mov    QWORD PTR [rsp+0x50],r15
    0x1fd6649: lea    r14,[r12+0x638]
    0x1fd6651: lea    rsi,[rsp+0x18]
    0x1fd6656: mov    rdi,r14
    0x1fd6659: mov    rdx,r12
    0x1fd665c: call   1e58e40 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::AI::CityBuild>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x1fd6661: lea    rdi,[rsp+0x18]
    0x1fd6666: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd666b: lea    r15,[r12+0x650]
    0x1fd6673: lea    rbp,[r12+0x668]
    0x1fd667b: xor    r13d,r13d
    0x1fd667e: xchg   ax,ax
    0x1fd6680: mov    rdi,rbp
    0x1fd6683: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fd6688: add    r13,0xffffffffffffffe8
    0x1fd668c: add    rbp,0x18
    0x1fd6690: cmp    r13,0xffffffffffffffd0
    0x1fd6694: jne    1fd6680
    0x1fd6696: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x1fd669b: mov    rbp,QWORD PTR [rax]
    0x1fd669e: lea    rdx,[rip+0xe26703]        # 2dfcda8 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x5d8>
    0x1fd66a5: lea    r8,[rip+0xe26423]        # 2dfcacf <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x2ff>
    0x1fd66ac: mov    esi,0xcbf885ac
    0x1fd66b1: xor    ecx,ecx
    0x1fd66b3: mov    rdi,rax
    0x1fd66b6: call   QWORD PTR [rbp+0x40]
    0x1fd66b9: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x1fd66be: mov    rbp,rax
    0x1fd66c1: mov    rax,QWORD PTR [rbp+0x0]
    0x1fd66c5: mov    r15,QWORD PTR [rax+0x28]
    0x1fd66c9: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x1fd66ce: mov    rcx,QWORD PTR [rax]
    0x1fd66d1: mov    esi,0x10b39140
    0x1fd66d6: mov    rdi,rax
    0x1fd66d9: call   QWORD PTR [rcx+0x20]
    0x1fd66dc: movzx  edx,al
    0x1fd66df: mov    esi,0xcbf885ac
    0x1fd66e4: mov    rdi,rbp
    0x1fd66e7: call   r15
    0x1fd66ea: add    rsp,0x198
    0x1fd66f1: pop    rbx
    0x1fd66f2: pop    r12
    0x1fd66f4: pop    r13
    0x1fd66f6: pop    r14
    0x1fd66f8: pop    r15
    0x1fd66fa: pop    rbp
    0x1fd66fb: ret
    0x1fd66fc: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6701: lea    rdi,[rsp+0x18]
    0x1fd6706: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd670b: jmp    1fd6c2a
    0x1fd6710: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6715: jmp    1fd6c41
    0x1fd671a: mov    QWORD PTR [rsp+0x8],rax
    0x1fd671f: lea    rdi,[rsp+0x18]
    0x1fd6724: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6729: jmp    1fd6c4b
    0x1fd672e: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6733: jmp    1fd6c4b
    0x1fd6738: mov    QWORD PTR [rsp+0x8],rax
    0x1fd673d: lea    rdi,[rsp+0x18]
    0x1fd6742: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6747: jmp    1fd6c55
    0x1fd674c: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6751: jmp    1fd6c55
    0x1fd6756: mov    QWORD PTR [rsp+0x8],rax
    0x1fd675b: lea    rdi,[rsp+0x18]
    0x1fd6760: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6765: jmp    1fd6c5f
    0x1fd676a: mov    QWORD PTR [rsp+0x8],rax
    0x1fd676f: jmp    1fd6c5f
    0x1fd6774: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6779: lea    rdi,[rsp+0x18]
    0x1fd677e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6783: jmp    1fd6c69
    0x1fd6788: mov    QWORD PTR [rsp+0x8],rax
    0x1fd678d: jmp    1fd6c69
    0x1fd6792: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6797: lea    rdi,[rsp+0x18]
    0x1fd679c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd67a1: jmp    1fd6c73
    0x1fd67a6: mov    QWORD PTR [rsp+0x8],rax
    0x1fd67ab: jmp    1fd6c73
    0x1fd67b0: mov    QWORD PTR [rsp+0x8],rax
    0x1fd67b5: lea    rdi,[rsp+0x18]
    0x1fd67ba: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd67bf: jmp    1fd6c80
    0x1fd67c4: mov    QWORD PTR [rsp+0x8],rax
    0x1fd67c9: jmp    1fd6c80
    0x1fd67ce: mov    QWORD PTR [rsp+0x8],rax
    0x1fd67d3: lea    rdi,[rsp+0x18]
    0x1fd67d8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd67dd: jmp    1fd6c8d
    0x1fd67e2: mov    QWORD PTR [rsp+0x8],rax
    0x1fd67e7: jmp    1fd6c8d
    0x1fd67ec: mov    QWORD PTR [rsp+0x8],rax
    0x1fd67f1: lea    rdi,[rsp+0x18]
    0x1fd67f6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd67fb: jmp    1fd6c9a
    0x1fd6800: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6805: jmp    1fd6c9a
    0x1fd680a: mov    QWORD PTR [rsp+0x8],rax
    0x1fd680f: jmp    1fd6ca7
    0x1fd6814: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6819: jmp    1fd6cb4
    0x1fd681e: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6823: lea    rdi,[rsp+0x18]
    0x1fd6828: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd682d: jmp    1fd6cc1
    0x1fd6832: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6837: jmp    1fd6cc1
    0x1fd683c: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6841: lea    rdi,[rsp+0x18]
    0x1fd6846: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd684b: jmp    1fd6cce
    0x1fd6850: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6855: jmp    1fd6cce
    0x1fd685a: mov    QWORD PTR [rsp+0x8],rax
    0x1fd685f: lea    rdi,[rsp+0x18]
    0x1fd6864: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6869: jmp    1fd6cdb
    0x1fd686e: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6873: jmp    1fd6cdb
    0x1fd6878: mov    QWORD PTR [rsp+0x8],rax
    0x1fd687d: lea    rdi,[rsp+0x18]
    0x1fd6882: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6887: jmp    1fd6ce8
    0x1fd688c: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6891: jmp    1fd6ce8
    0x1fd6896: mov    QWORD PTR [rsp+0x8],rax
    0x1fd689b: lea    rdi,[rsp+0x18]
    0x1fd68a0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd68a5: jmp    1fd6cf5
    0x1fd68aa: mov    QWORD PTR [rsp+0x8],rax
    0x1fd68af: jmp    1fd6cf5
    0x1fd68b4: mov    QWORD PTR [rsp+0x8],rax
    0x1fd68b9: lea    rdi,[rsp+0x18]
    0x1fd68be: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd68c3: jmp    1fd6d02
    0x1fd68c8: mov    QWORD PTR [rsp+0x8],rax
    0x1fd68cd: jmp    1fd6d02
    0x1fd68d2: mov    QWORD PTR [rsp+0x8],rax
    0x1fd68d7: jmp    1fd6d0f
    0x1fd68dc: mov    QWORD PTR [rsp+0x8],rax
    0x1fd68e1: jmp    1fd6d1c
    0x1fd68e6: mov    QWORD PTR [rsp+0x8],rax
    0x1fd68eb: lea    rdi,[rsp+0x18]
    0x1fd68f0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd68f5: jmp    1fd6d29
    0x1fd68fa: mov    QWORD PTR [rsp+0x8],rax
    0x1fd68ff: jmp    1fd6d29
    0x1fd6904: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6909: lea    rdi,[rsp+0x18]
    0x1fd690e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6913: jmp    1fd6d36
    0x1fd6918: mov    QWORD PTR [rsp+0x8],rax
    0x1fd691d: jmp    1fd6d36
    0x1fd6922: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6927: lea    rdi,[rsp+0x18]
    0x1fd692c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6931: jmp    1fd6d43
    0x1fd6936: mov    QWORD PTR [rsp+0x8],rax
    0x1fd693b: jmp    1fd6d43
    0x1fd6940: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6945: lea    rdi,[rsp+0x18]
    0x1fd694a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd694f: jmp    1fd6d50
    0x1fd6954: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6959: jmp    1fd6d50
    0x1fd695e: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6963: lea    rdi,[rsp+0x18]
    0x1fd6968: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd696d: jmp    1fd6d5d
    0x1fd6972: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6977: jmp    1fd6d5d
    0x1fd697c: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6981: lea    rdi,[rsp+0x18]
    0x1fd6986: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd698b: jmp    1fd6d6a
    0x1fd6990: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6995: jmp    1fd6d6a
    0x1fd699a: mov    QWORD PTR [rsp+0x8],rax
    0x1fd699f: lea    rdi,[rsp+0x18]
    0x1fd69a4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd69a9: jmp    1fd6d77
    0x1fd69ae: mov    QWORD PTR [rsp+0x8],rax
    0x1fd69b3: jmp    1fd6d77
    0x1fd69b8: mov    QWORD PTR [rsp+0x8],rax
    0x1fd69bd: jmp    1fd6d84
    0x1fd69c2: mov    QWORD PTR [rsp+0x8],rax
    0x1fd69c7: lea    rdi,[rsp+0x18]
    0x1fd69cc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd69d1: jmp    1fd6d91
    0x1fd69d6: mov    QWORD PTR [rsp+0x8],rax
    0x1fd69db: jmp    1fd6d91
    0x1fd69e0: mov    QWORD PTR [rsp+0x8],rax
    0x1fd69e5: lea    rdi,[rsp+0x18]
    0x1fd69ea: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd69ef: jmp    1fd6d9e
    0x1fd69f4: mov    QWORD PTR [rsp+0x8],rax
    0x1fd69f9: jmp    1fd6d9e
    0x1fd69fe: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6a03: lea    rdi,[rsp+0x18]
    0x1fd6a08: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6a0d: jmp    1fd6dab
    0x1fd6a12: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6a17: jmp    1fd6dab
    0x1fd6a1c: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6a21: jmp    1fd6db8
    0x1fd6a26: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6a2b: jmp    1fd6dc5
    0x1fd6a30: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6a35: jmp    1fd6dd2
    0x1fd6a3a: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6a3f: jmp    1fd6ddf
    0x1fd6a44: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6a49: jmp    1fd6dec
    0x1fd6a4e: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6a53: lea    rdi,[rsp+0x18]
    0x1fd6a58: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6a5d: jmp    1fd6df9
    0x1fd6a62: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6a67: jmp    1fd6df9
    0x1fd6a6c: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6a71: lea    rdi,[rsp+0x18]
    0x1fd6a76: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6a7b: jmp    1fd6e06
    0x1fd6a80: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6a85: jmp    1fd6e06
    0x1fd6a8a: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6a8f: lea    rdi,[rsp+0x18]
    0x1fd6a94: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6a99: jmp    1fd6e13
    0x1fd6a9e: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6aa3: jmp    1fd6e13
    0x1fd6aa8: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6aad: lea    rdi,[rsp+0x18]
    0x1fd6ab2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6ab7: jmp    1fd6e20
    0x1fd6abc: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6ac1: jmp    1fd6e20
    0x1fd6ac6: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6acb: lea    rdi,[rsp+0x18]
    0x1fd6ad0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6ad5: jmp    1fd6e2d
    0x1fd6ada: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6adf: jmp    1fd6e2d
    0x1fd6ae4: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6ae9: lea    rdi,[rsp+0x18]
    0x1fd6aee: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6af3: jmp    1fd6e3a
    0x1fd6af8: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6afd: jmp    1fd6e3a
    0x1fd6b02: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6b07: lea    rdi,[rsp+0x18]
    0x1fd6b0c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6b11: jmp    1fd6e42
    0x1fd6b16: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6b1b: jmp    1fd6e42
    0x1fd6b20: mov    rbx,rax
    0x1fd6b23: lea    rdi,[rsp+0x18]
    0x1fd6b28: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6b2d: jmp    1fd6e4f
    0x1fd6b32: mov    rbx,rax
    0x1fd6b35: jmp    1fd6e4f
    0x1fd6b3a: mov    rbx,rax
    0x1fd6b3d: lea    rdi,[rsp+0x18]
    0x1fd6b42: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6b47: jmp    1fd6e57
    0x1fd6b4c: mov    rbx,rax
    0x1fd6b4f: jmp    1fd6e57
    0x1fd6b54: mov    rbx,rax
    0x1fd6b57: lea    rdi,[rsp+0x18]
    0x1fd6b5c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6b61: jmp    1fd6e5f
    0x1fd6b66: mov    rbx,rax
    0x1fd6b69: jmp    1fd6e5f
    0x1fd6b6e: mov    rbx,rax
    0x1fd6b71: lea    rdi,[rsp+0x18]
    0x1fd6b76: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6b7b: jmp    1fd6e67
    0x1fd6b80: mov    rbx,rax
    0x1fd6b83: jmp    1fd6e67
    0x1fd6b88: mov    r15,rbx
    0x1fd6b8b: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6b90: lea    rbp,[r12+0x680]
    0x1fd6b98: mov    rbx,0xffffffffffffffd0
    0x1fd6b9f: nop
    0x1fd6ba0: mov    rdi,rbp
    0x1fd6ba3: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fd6ba8: add    rbp,0xffffffffffffffe8
    0x1fd6bac: add    rbx,0x18
    0x1fd6bb0: jne    1fd6ba0
    0x1fd6bb2: mov    rbx,r15
    0x1fd6bb5: jmp    1fd6c22
    0x1fd6bb7: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6bbc: lea    rdi,[rsp+0x18]
    0x1fd6bc1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6bc6: jmp    1fd6d0f
    0x1fd6bcb: mov    QWORD PTR [rsp+0x8],rax
    0x1fd6bd0: lea    rdi,[rsp+0x18]
    0x1fd6bd5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6bda: jmp    1fd6d1c
    0x1fd6bdf: mov    rbx,rax
    0x1fd6be2: lea    rdi,[rsp+0x18]
    0x1fd6be7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fd6bec: mov    rdi,rbx
    0x1fd6bef: call   1f76d40 <_Unwind_Resume@plt>
    0x1fd6bf4: mov    rbp,rax
    0x1fd6bf7: test   r13,r13
    0x1fd6bfa: mov    QWORD PTR [rsp+0x8],rbp
    0x1fd6bff: je     1fd6c22
    0x1fd6c01: sub    r15,r13
    0x1fd6c04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd6c10: mov    rdi,r15
    0x1fd6c13: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fd6c18: add    r15,0xffffffffffffffe8
    0x1fd6c1c: add    r13,0x18
    0x1fd6c20: jne    1fd6c10
    0x1fd6c22: mov    rdi,r14
    0x1fd6c25: call   1fa0da0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6c2a: mov    r15,QWORD PTR [rsp+0x50]
    0x1fd6c2f: mov    r13,QWORD PTR [rsp+0x48]
    0x1fd6c34: mov    r14,rbx
    0x1fd6c37: mov    rbx,QWORD PTR [rsp+0x40]
    0x1fd6c3c: mov    rbp,QWORD PTR [rsp+0x38]
    0x1fd6c41: mov    rdi,QWORD PTR [rsp+0x58]
    0x1fd6c46: call   1f8d4d0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6c4b: mov    rdi,QWORD PTR [rsp+0x60]
    0x1fd6c50: call   1f8d4d0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6c55: mov    rdi,QWORD PTR [rsp+0x68]
    0x1fd6c5a: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6c5f: mov    rdi,QWORD PTR [rsp+0x70]
    0x1fd6c64: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6c69: mov    rdi,QWORD PTR [rsp+0x78]
    0x1fd6c6e: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6c73: mov    rdi,QWORD PTR [rsp+0x80]
    0x1fd6c7b: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6c80: mov    rdi,QWORD PTR [rsp+0x88]
    0x1fd6c88: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6c8d: mov    rdi,QWORD PTR [rsp+0x90]
    0x1fd6c95: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6c9a: mov    rdi,QWORD PTR [rsp+0x98]
    0x1fd6ca2: call   1f46850 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fd6ca7: mov    rdi,QWORD PTR [rsp+0xa0]
    0x1fd6caf: call   1e147b0 <Platform::Job::~Job()@plt>
    0x1fd6cb4: mov    rdi,QWORD PTR [rsp+0xa8]
    0x1fd6cbc: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6cc1: mov    rdi,QWORD PTR [rsp+0xb0]
    0x1fd6cc9: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6cce: mov    rdi,QWORD PTR [rsp+0xb8]
    0x1fd6cd6: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6cdb: mov    rdi,QWORD PTR [rsp+0xc0]
    0x1fd6ce3: call   1e689e0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6ce8: mov    rdi,QWORD PTR [rsp+0xc8]
    0x1fd6cf0: call   1e104b0 <FAutoVariable<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6cf5: mov    rdi,QWORD PTR [rsp+0xd0]
    0x1fd6cfd: call   1ec6a80 <FAutoVariable<Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6d02: mov    rdi,QWORD PTR [rsp+0xd8]
    0x1fd6d0a: call   1f16390 <FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6d0f: mov    rdi,QWORD PTR [rsp+0xe0]
    0x1fd6d17: call   1f16390 <FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6d1c: mov    rdi,QWORD PTR [rsp+0xe8]
    0x1fd6d24: call   1ef97c0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6d29: mov    rdi,QWORD PTR [rsp+0xf0]
    0x1fd6d31: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6d36: mov    rdi,QWORD PTR [rsp+0xf8]
    0x1fd6d3e: call   1e08460 <FAutoVariable<GameCore::AI::Trade::City, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6d43: mov    rdi,QWORD PTR [rsp+0x100]
    0x1fd6d4b: call   1ef97c0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6d50: mov    rdi,QWORD PTR [rsp+0x108]
    0x1fd6d58: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6d5d: mov    rdi,QWORD PTR [rsp+0x110]
    0x1fd6d65: call   1ef97c0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6d6a: mov    rdi,QWORD PTR [rsp+0x118]
    0x1fd6d72: call   1e685d0 <FAutoVariable<int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6d77: mov    rdi,QWORD PTR [rsp+0x120]
    0x1fd6d7f: call   1e854a0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fd6d84: mov    rdi,QWORD PTR [rsp+0x128]
    0x1fd6d8c: call   1f8c730 <FAutoVariable<GameCore::ImprovementTypes, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6d91: mov    rdi,QWORD PTR [rsp+0x130]
    0x1fd6d99: call   1ed49f0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6d9e: mov    rdi,QWORD PTR [rsp+0x138]
    0x1fd6da6: call   1ed49f0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6dab: mov    rdi,QWORD PTR [rsp+0x140]
    0x1fd6db3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd6db8: mov    rdi,QWORD PTR [rsp+0x148]
    0x1fd6dc0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd6dc5: mov    rdi,QWORD PTR [rsp+0x150]
    0x1fd6dcd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd6dd2: mov    rdi,QWORD PTR [rsp+0x158]
    0x1fd6dda: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd6ddf: mov    rdi,QWORD PTR [rsp+0x160]
    0x1fd6de7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd6dec: mov    rdi,QWORD PTR [rsp+0x168]
    0x1fd6df4: call   1f89380 <FAutoVariable<bool, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6df9: mov    rdi,QWORD PTR [rsp+0x170]
    0x1fd6e01: call   1edba70 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6e06: mov    rdi,QWORD PTR [rsp+0x178]
    0x1fd6e0e: call   1e72a70 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6e13: mov    rdi,QWORD PTR [rsp+0x180]
    0x1fd6e1b: call   1fac800 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6e20: mov    rdi,QWORD PTR [rsp+0x188]
    0x1fd6e28: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6e2d: mov    rdi,QWORD PTR [rsp+0x190]
    0x1fd6e35: call   1e685d0 <FAutoVariable<int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6e3a: mov    rdi,rbp
    0x1fd6e3d: call   1e685d0 <FAutoVariable<int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6e42: mov    rdi,rbx
    0x1fd6e45: call   1f89380 <FAutoVariable<bool, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6e4a: mov    rbx,QWORD PTR [rsp+0x8]
    0x1fd6e4f: mov    rdi,r13
    0x1fd6e52: call   1edba70 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6e57: mov    rdi,r15
    0x1fd6e5a: call   1e56010 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6e5f: mov    rdi,r14
    0x1fd6e62: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd6e67: mov    rdi,r12
    0x1fd6e6a: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x1fd6e6f: mov    rdi,rbx
    0x1fd6e72: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fd5c70);
}

// XP2 pending 0x1fd6e80
CityBuild::~CityBuild() {
    /* XP2 assembly
    0x1fd6e80: push   rbp
    0x1fd6e81: push   r15
    0x1fd6e83: push   r14
    0x1fd6e85: push   r13
    0x1fd6e87: push   r12
    0x1fd6e89: push   rbx
    0x1fd6e8a: sub    rsp,0x28
    0x1fd6e8e: mov    r13,rdi
    0x1fd6e91: mov    rdi,QWORD PTR [r13+0x98]
    0x1fd6e98: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd6e9d: mov    edi,eax
    0x1fd6e9f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fd6ea4: mov    r14,rax
    0x1fd6ea7: mov    rdi,r14
    0x1fd6eaa: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x1fd6eaf: lea    rdi,[rax+0x270]
    0x1fd6eb6: lea    rbx,[r13+0x1c0]
    0x1fd6ebd: mov    rsi,rbx
    0x1fd6ec0: call   1e5c5c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x1fd6ec5: mov    rdi,r14
    0x1fd6ec8: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x1fd6ecd: lea    rdi,[rax+0xf0]
    0x1fd6ed4: lea    rbp,[r13+0x1e0]
    0x1fd6edb: mov    rsi,rbp
    0x1fd6ede: call   1fa1810 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x1fd6ee3: mov    QWORD PTR [rsp+0x18],rbp
    0x1fd6ee8: mov    QWORD PTR [rsp+0x20],rbx
    0x1fd6eed: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fd6ef2: mov    rdi,rax
    0x1fd6ef5: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x1fd6efa: mov    rbx,rax
    0x1fd6efd: lea    rdi,[rbx+0x1710]
    0x1fd6f04: lea    rsi,[r13+0x1d0]
    0x1fd6f0b: mov    QWORD PTR [rsp+0x10],rsi
    0x1fd6f10: call   1e570f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x1fd6f15: lea    rdi,[rbx+0x1338]
    0x1fd6f1c: lea    rsi,[r13+0x1f0]
    0x1fd6f23: mov    QWORD PTR [rsp+0x8],rsi
    0x1fd6f28: call   1e16ed0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x1fd6f2d: add    rbx,0x1350
    0x1fd6f34: lea    r12,[r13+0x200]
    0x1fd6f3b: mov    rdi,rbx
    0x1fd6f3e: mov    rsi,r12
    0x1fd6f41: call   1ee2c80 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x1fd6f46: mov    rdi,r14
    0x1fd6f49: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x1fd6f4e: mov    r15,rax
    0x1fd6f51: lea    r14,[r13+0x428]
    0x1fd6f58: mov    rdi,r14
    0x1fd6f5b: call   1eb66f0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd6f60: mov    rbp,rax
    0x1fd6f63: mov    rdi,rbp
    0x1fd6f66: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fd6f6b: mov    rbx,rax
    0x1fd6f6e: mov    rdi,rbp
    0x1fd6f71: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fd6f76: mov    rbp,rax
    0x1fd6f79: cmp    rbx,rbp
    0x1fd6f7c: je     1fd6fac
    0x1fd6f7e: xchg   ax,ax
    0x1fd6f80: mov    esi,DWORD PTR [rbx]
    0x1fd6f82: cmp    esi,0xffffffff
    0x1fd6f85: je     1fd6fa3
    0x1fd6f87: mov    rdi,r15
    0x1fd6f8a: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x1fd6f8f: test   rax,rax
    0x1fd6f92: je     1fd6fa3
    0x1fd6f94: mov    esi,DWORD PTR [rbx]
    0x1fd6f96: mov    edx,0xffffffff
    0x1fd6f9b: mov    rdi,r15
    0x1fd6f9e: call   1e20c00 <GameCore::AI::BehaviorTree::Manager::DestroyTree(unsigned int, unsigned int)@plt>
    0x1fd6fa3: add    rbx,0x4
    0x1fd6fa7: cmp    rbp,rbx
    0x1fd6faa: jne    1fd6f80
    0x1fd6fac: lea    rdi,[r13+0x158]
    0x1fd6fb3: call   1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    0x1fd6fb8: lea    rbx,[r13+0x148]
    0x1fd6fbf: test   rax,rax
    0x1fd6fc2: je     1fd6fe5
    0x1fd6fc4: call   1f99700 <GameCore::Context::Globals::IsShuttingDown()@plt>
    0x1fd6fc9: test   al,al
    0x1fd6fcb: jne    1fd6fe5
    0x1fd6fcd: mov    rdi,rbx
    0x1fd6fd0: call   1e71060 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd6fd5: mov    rdi,rax
    0x1fd6fd8: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x1fd6fdd: mov    rdi,rax
    0x1fd6fe0: call   1e22d20 <GameCore::AI::Control::Contract::FailContract()@plt>
    0x1fd6fe5: lea    r15,[r13+0x400]
    0x1fd6fec: mov    rdi,r15
    0x1fd6fef: call   1ed1620 <FAutoVariable<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd6ff4: mov    QWORD PTR [rsp],rbx
    0x1fd6ff8: mov    rdi,rax
    0x1fd6ffb: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fd7000: lea    rbx,[r13+0x680]
    0x1fd7007: mov    rbp,0xffffffffffffffd0
    0x1fd700e: xchg   ax,ax
    0x1fd7010: mov    rdi,rbx
    0x1fd7013: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fd7018: add    rbx,0xffffffffffffffe8
    0x1fd701c: add    rbp,0x18
    0x1fd7020: jne    1fd7010
    0x1fd7022: lea    rdi,[r13+0x638]
    0x1fd7029: call   1fa0da0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd702e: lea    rdi,[r13+0x608]
    0x1fd7035: call   1f8d4d0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd703a: lea    rdi,[r13+0x5d8]
    0x1fd7041: call   1f8d4d0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7046: lea    rdi,[r13+0x5b0]
    0x1fd704d: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7052: lea    rdi,[r13+0x588]
    0x1fd7059: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd705e: lea    rdi,[r13+0x560]
    0x1fd7065: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd706a: lea    rdi,[r13+0x538]
    0x1fd7071: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7076: lea    rdi,[r13+0x510]
    0x1fd707d: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7082: lea    rdi,[r13+0x4e8]
    0x1fd7089: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd708e: lea    rdi,[r13+0x4d0]
    0x1fd7095: call   1f46850 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fd709a: lea    rdi,[r13+0x498]
    0x1fd70a1: call   1e147b0 <Platform::Job::~Job()@plt>
    0x1fd70a6: lea    rdi,[r13+0x480]
    0x1fd70ad: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd70b2: lea    rdi,[r13+0x468]
    0x1fd70b9: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd70be: lea    rdi,[r13+0x450]
    0x1fd70c5: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd70ca: mov    rdi,r14
    0x1fd70cd: call   1e689e0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd70d2: mov    rdi,r15
    0x1fd70d5: call   1e104b0 <FAutoVariable<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd70da: lea    rdi,[r13+0x3d8]
    0x1fd70e1: call   1ec6a80 <FAutoVariable<Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd70e6: lea    rdi,[r13+0x3c0]
    0x1fd70ed: call   1f16390 <FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd70f2: lea    rdi,[r13+0x3a8]
    0x1fd70f9: call   1f16390 <FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd70fe: lea    rdi,[r13+0x380]
    0x1fd7105: call   1ef97c0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd710a: lea    rdi,[r13+0x358]
    0x1fd7111: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7116: lea    rdi,[r13+0x308]
    0x1fd711d: call   1e08460 <FAutoVariable<GameCore::AI::Trade::City, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7122: lea    rdi,[r13+0x2e0]
    0x1fd7129: call   1ef97c0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd712e: lea    rdi,[r13+0x2b8]
    0x1fd7135: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd713a: lea    rdi,[r13+0x290]
    0x1fd7141: call   1ef97c0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7146: lea    rdi,[r13+0x278]
    0x1fd714d: call   1e685d0 <FAutoVariable<int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7152: lea    rdi,[r13+0x260]
    0x1fd7159: call   1e854a0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fd715e: lea    rdi,[r13+0x248]
    0x1fd7165: call   1f8c730 <FAutoVariable<GameCore::ImprovementTypes, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd716a: lea    rdi,[r13+0x230]
    0x1fd7171: call   1ed49f0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7176: lea    rdi,[r13+0x218]
    0x1fd717d: call   1ed49f0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7182: mov    rdi,r12
    0x1fd7185: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd718a: mov    rdi,QWORD PTR [rsp+0x8]
    0x1fd718f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd7194: mov    rdi,QWORD PTR [rsp+0x18]
    0x1fd7199: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd719e: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fd71a3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd71a8: mov    rdi,QWORD PTR [rsp+0x20]
    0x1fd71ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd71b2: lea    rdi,[r13+0x1a8]
    0x1fd71b9: call   1f89380 <FAutoVariable<bool, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd71be: lea    rdi,[r13+0x190]
    0x1fd71c5: call   1edba70 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd71ca: lea    rdi,[r13+0x168]
    0x1fd71d1: call   1e72a70 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd71d6: mov    rdi,QWORD PTR [rsp]
    0x1fd71da: call   1fac800 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd71df: lea    rdi,[r13+0x130]
    0x1fd71e6: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd71eb: lea    rdi,[r13+0x118]
    0x1fd71f2: call   1e685d0 <FAutoVariable<int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd71f7: lea    rdi,[r13+0x100]
    0x1fd71fe: call   1e685d0 <FAutoVariable<int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7203: lea    rdi,[r13+0xe8]
    0x1fd720a: call   1f89380 <FAutoVariable<bool, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd720f: lea    rdi,[r13+0xd0]
    0x1fd7216: call   1edba70 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd721b: lea    rdi,[r13+0xb8]
    0x1fd7222: call   1e56010 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7227: lea    rdi,[r13+0xa0]
    0x1fd722e: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7233: mov    rdi,r13
    0x1fd7236: add    rsp,0x28
    0x1fd723a: pop    rbx
    0x1fd723b: pop    r12
    0x1fd723d: pop    r13
    0x1fd723f: pop    r14
    0x1fd7241: pop    r15
    0x1fd7243: pop    rbp
    0x1fd7244: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x1fd7249: jmp    1fd7251
    0x1fd724b: jmp    1fd7251
    0x1fd724d: jmp    1fd7251
    0x1fd724f: jmp    1fd7251
    0x1fd7251: mov    r14,rax
    0x1fd7254: lea    rbx,[r13+0x680]
    0x1fd725b: mov    rbp,0xffffffffffffffd0
    0x1fd7262: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd7270: mov    rdi,rbx
    0x1fd7273: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fd7278: add    rbx,0xffffffffffffffe8
    0x1fd727c: add    rbp,0x18
    0x1fd7280: jne    1fd7270
    0x1fd7282: lea    rdi,[r13+0x638]
    0x1fd7289: call   1fa0da0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd728e: lea    rdi,[r13+0x608]
    0x1fd7295: call   1f8d4d0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd729a: lea    rdi,[r13+0x5d8]
    0x1fd72a1: call   1f8d4d0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd72a6: lea    rdi,[r13+0x5b0]
    0x1fd72ad: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd72b2: lea    rdi,[r13+0x588]
    0x1fd72b9: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd72be: lea    rdi,[r13+0x560]
    0x1fd72c5: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd72ca: lea    rdi,[r13+0x538]
    0x1fd72d1: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd72d6: lea    rdi,[r13+0x510]
    0x1fd72dd: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd72e2: lea    rdi,[r13+0x4e8]
    0x1fd72e9: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd72ee: lea    rdi,[r13+0x4d0]
    0x1fd72f5: call   1f46850 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fd72fa: lea    rdi,[r13+0x498]
    0x1fd7301: call   1e147b0 <Platform::Job::~Job()@plt>
    0x1fd7306: lea    rdi,[r13+0x480]
    0x1fd730d: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7312: lea    rdi,[r13+0x468]
    0x1fd7319: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd731e: lea    rdi,[r13+0x450]
    0x1fd7325: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd732a: lea    rdi,[r13+0x428]
    0x1fd7331: call   1e689e0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7336: lea    rdi,[r13+0x400]
    0x1fd733d: call   1e104b0 <FAutoVariable<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7342: lea    rdi,[r13+0x3d8]
    0x1fd7349: call   1ec6a80 <FAutoVariable<Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd734e: lea    rdi,[r13+0x3c0]
    0x1fd7355: call   1f16390 <FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd735a: lea    rdi,[r13+0x3a8]
    0x1fd7361: call   1f16390 <FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7366: lea    rdi,[r13+0x380]
    0x1fd736d: call   1ef97c0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7372: lea    rdi,[r13+0x358]
    0x1fd7379: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd737e: lea    rdi,[r13+0x308]
    0x1fd7385: call   1e08460 <FAutoVariable<GameCore::AI::Trade::City, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd738a: lea    rdi,[r13+0x2e0]
    0x1fd7391: call   1ef97c0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7396: lea    rdi,[r13+0x2b8]
    0x1fd739d: call   1f38660 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd73a2: lea    rdi,[r13+0x290]
    0x1fd73a9: call   1ef97c0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd73ae: lea    rdi,[r13+0x278]
    0x1fd73b5: call   1e685d0 <FAutoVariable<int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd73ba: lea    rdi,[r13+0x260]
    0x1fd73c1: call   1e854a0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fd73c6: lea    rdi,[r13+0x248]
    0x1fd73cd: call   1f8c730 <FAutoVariable<GameCore::ImprovementTypes, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd73d2: lea    rdi,[r13+0x230]
    0x1fd73d9: call   1ed49f0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd73de: lea    rdi,[r13+0x218]
    0x1fd73e5: call   1ed49f0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd73ea: lea    rdi,[r13+0x200]
    0x1fd73f1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd73f6: lea    rdi,[r13+0x1f0]
    0x1fd73fd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd7402: lea    rdi,[r13+0x1e0]
    0x1fd7409: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd740e: lea    rdi,[r13+0x1d0]
    0x1fd7415: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd741a: lea    rdi,[r13+0x1c0]
    0x1fd7421: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd7426: lea    rdi,[r13+0x1a8]
    0x1fd742d: call   1f89380 <FAutoVariable<bool, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7432: lea    rdi,[r13+0x190]
    0x1fd7439: call   1edba70 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd743e: lea    rdi,[r13+0x168]
    0x1fd7445: call   1e72a70 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd744a: lea    rdi,[r13+0x148]
    0x1fd7451: call   1fac800 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7456: lea    rdi,[r13+0x130]
    0x1fd745d: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7462: lea    rdi,[r13+0x118]
    0x1fd7469: call   1e685d0 <FAutoVariable<int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd746e: lea    rdi,[r13+0x100]
    0x1fd7475: call   1e685d0 <FAutoVariable<int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd747a: lea    rdi,[r13+0xe8]
    0x1fd7481: call   1f89380 <FAutoVariable<bool, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7486: lea    rdi,[r13+0xd0]
    0x1fd748d: call   1edba70 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd7492: lea    rdi,[r13+0xb8]
    0x1fd7499: call   1e56010 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd749e: lea    rdi,[r13+0xa0]
    0x1fd74a5: call   1ec2830 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::~FAutoVariable()@plt>
    0x1fd74aa: mov    rdi,r13
    0x1fd74ad: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x1fd74b2: mov    rdi,r14
    0x1fd74b5: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x1fd6e80);
}

// XP2 pending 0x1fd74c0
void CityBuild::Initialize(GameCore::City::Instance * pCity, bool bIsPreUnserialize) {
    /* XP2 assembly
    0x1fd74c0: push   rbp
    0x1fd74c1: push   r15
    0x1fd74c3: push   r14
    0x1fd74c5: push   r13
    0x1fd74c7: push   r12
    0x1fd74c9: push   rbx
    0x1fd74ca: sub    rsp,0x118
    0x1fd74d1: mov    DWORD PTR [rsp+0x14],edx
    0x1fd74d5: mov    rbp,rsi
    0x1fd74d8: mov    rbx,rdi
    0x1fd74db: mov    BYTE PTR [rsp],0x0
    0x1fd74df: lea    rdi,[rbx+0x1a8]
    0x1fd74e6: mov    rsi,rsp
    0x1fd74e9: call   1ea9a70 <FAutoVariable<bool, GameCore::AI::CityBuild>::operator=(bool&&)@plt>
    0x1fd74ee: mov    QWORD PTR [rbx+0x98],rbp
    0x1fd74f5: mov    rdi,rbp
    0x1fd74f8: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x1fd74fd: mov    DWORD PTR [rsp],eax
    0x1fd7500: lea    rdi,[rbx+0xa0]
    0x1fd7507: mov    rsi,rsp
    0x1fd750a: call   1fa1c70 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::operator=(unsigned int&&)@plt>
    0x1fd750f: mov    rdi,QWORD PTR [rbx+0x98]
    0x1fd7516: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd751b: mov    DWORD PTR [rsp],eax
    0x1fd751e: lea    rdi,[rbx+0xb8]
    0x1fd7525: mov    rsi,rsp
    0x1fd7528: call   1f00980 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::CityBuild>::operator=(GameCore::PlayerTypes&&)@plt>
    0x1fd752d: lea    rdi,[rbx+0x308]
    0x1fd7534: call   1e4e7c0 <FAutoVariable<GameCore::AI::Trade::City, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7539: mov    rdi,rax
    0x1fd753c: mov    rsi,rbp
    0x1fd753f: call   1e8d9e0 <GameCore::AI::Trade::City::Initialize(GameCore::City::Instance*)@plt>
    0x1fd7544: mov    rdi,rbx
    0x1fd7547: call   1f60f40 <GameCore::AI::CityBuild::InitializeArchive()@plt>
    0x1fd754c: mov    DWORD PTR [rsp],0xffffffff
    0x1fd7553: lea    rdi,[rbx+0xd0]
    0x1fd755a: mov    rsi,rsp
    0x1fd755d: call   1ec5f60 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild>::operator=(GameCore::AI::Control::ControlPriority&&)@plt>
    0x1fd7562: mov    BYTE PTR [rsp],0x0
    0x1fd7566: lea    rdi,[rbx+0xe8]
    0x1fd756d: mov    rsi,rsp
    0x1fd7570: call   1ea9a70 <FAutoVariable<bool, GameCore::AI::CityBuild>::operator=(bool&&)@plt>
    0x1fd7575: mov    DWORD PTR [rsp],0x0
    0x1fd757c: lea    rdi,[rbx+0x100]
    0x1fd7583: mov    rsi,rsp
    0x1fd7586: call   1e814d0 <FAutoVariable<int, GameCore::AI::CityBuild>::operator=(int&&)@plt>
    0x1fd758b: mov    rdi,QWORD PTR [rbx+0x98]
    0x1fd7592: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd7597: mov    edi,eax
    0x1fd7599: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fd759e: mov    QWORD PTR [rsp+0x18],rax
    0x1fd75a3: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1fd75a8: mov    rdi,rax
    0x1fd75ab: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x1fd75b0: mov    DWORD PTR [rsp],eax
    0x1fd75b3: lea    rdi,[rbx+0x468]
    0x1fd75ba: mov    rsi,rsp
    0x1fd75bd: call   1fa1c70 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::operator=(unsigned int&&)@plt>
    0x1fd75c2: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fd75c7: mov    rdi,rax
    0x1fd75ca: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1fd75cf: mov    DWORD PTR [rsp],eax
    0x1fd75d2: lea    rdi,[rbx+0x450]
    0x1fd75d9: mov    rsi,rsp
    0x1fd75dc: call   1fa1c70 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::operator=(unsigned int&&)@plt>
    0x1fd75e1: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x1fd75e6: mov    rdi,rax
    0x1fd75e9: call   1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x1fd75ee: mov    DWORD PTR [rsp],eax
    0x1fd75f1: lea    rdi,[rbx+0x480]
    0x1fd75f8: mov    rsi,rsp
    0x1fd75fb: call   1fa1c70 <FAutoVariable<unsigned int, GameCore::AI::CityBuild>::operator=(unsigned int&&)@plt>
    0x1fd7600: lea    rdi,[rbx+0x428]
    0x1fd7607: call   1eb66f0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd760c: lea    rdx,[rip+0xe24d5d]        # 2dfc370 <GameCore::INVALID_ID>
    0x1fd7613: mov    esi,0x6
    0x1fd7618: mov    rdi,rax
    0x1fd761b: call   1e4a180 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, unsigned int const&)@plt>
    0x1fd7620: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x1fd7625: mov    r13d,eax
    0x1fd7628: lea    rdi,[rbx+0x638]
    0x1fd762f: call   1e537e0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7634: mov    rbp,rax
    0x1fd7637: mov    r12,rsp
    0x1fd763a: xor    esi,esi
    0x1fd763c: mov    rdi,r12
    0x1fd763f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd7644: mov    rdi,rbp
    0x1fd7647: mov    rsi,r12
    0x1fd764a: call   1f3ee20 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::Reset(FixedPointT<8u> const&)@plt>
    0x1fd764f: lea    rdi,[rbx+0x5d8]
    0x1fd7656: call   1f50dd0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd765b: mov    rbp,rax
    0x1fd765e: mov    r12,rsp
    0x1fd7661: xor    esi,esi
    0x1fd7663: mov    rdi,r12
    0x1fd7666: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd766b: mov    rdi,rbp
    0x1fd766e: mov    rsi,r12
    0x1fd7671: call   1e18f30 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(FixedPointT<8u> const&)@plt>
    0x1fd7676: lea    rdi,[rbx+0x608]
    0x1fd767d: call   1f50dd0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7682: mov    rbp,rax
    0x1fd7685: mov    r12,rsp
    0x1fd7688: xor    esi,esi
    0x1fd768a: mov    rdi,r12
    0x1fd768d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd7692: mov    rdi,rbp
    0x1fd7695: mov    rsi,r12
    0x1fd7698: call   1e18f30 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(FixedPointT<8u> const&)@plt>
    0x1fd769d: lea    r12,[rbx+0x4d0]
    0x1fd76a4: movsxd r13,r13d
    0x1fd76a7: mov    rdi,r12
    0x1fd76aa: mov    rsi,r13
    0x1fd76ad: call   1f798c0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x1fd76b2: lea    rdi,[rbx+0x510]
    0x1fd76b9: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd76be: mov    rbp,rax
    0x1fd76c1: mov    r14d,DWORD PTR [rbx+0x478]
    0x1fd76c8: imul   r14d,r13d
    0x1fd76cc: mov    r15,rsp
    0x1fd76cf: xor    esi,esi
    0x1fd76d1: mov    rdi,r15
    0x1fd76d4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd76d9: mov    rdi,rbp
    0x1fd76dc: mov    esi,r14d
    0x1fd76df: mov    rdx,r15
    0x1fd76e2: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x1fd76e7: lea    rdi,[rbx+0x4e8]
    0x1fd76ee: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd76f3: mov    r14,rax
    0x1fd76f6: mov    ebp,DWORD PTR [rbx+0x460]
    0x1fd76fc: imul   ebp,r13d
    0x1fd7700: mov    r15,rsp
    0x1fd7703: xor    esi,esi
    0x1fd7705: mov    rdi,r15
    0x1fd7708: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd770d: mov    rdi,r14
    0x1fd7710: mov    esi,ebp
    0x1fd7712: mov    rdx,r15
    0x1fd7715: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x1fd771a: lea    rdi,[rbx+0x538]
    0x1fd7721: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7726: mov    r14,rax
    0x1fd7729: mov    ebp,DWORD PTR [rbx+0x490]
    0x1fd772f: imul   ebp,r13d
    0x1fd7733: mov    r15,rsp
    0x1fd7736: xor    esi,esi
    0x1fd7738: mov    rdi,r15
    0x1fd773b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd7740: mov    rdi,r14
    0x1fd7743: mov    esi,ebp
    0x1fd7745: mov    rdx,r15
    0x1fd7748: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x1fd774d: lea    rdi,[rbx+0x560]
    0x1fd7754: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7759: mov    r14,rax
    0x1fd775c: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fd7761: mov    rdi,rax
    0x1fd7764: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x1fd7769: mov    ebp,eax
    0x1fd776b: mov    r15,rsp
    0x1fd776e: xor    esi,esi
    0x1fd7770: mov    rdi,r15
    0x1fd7773: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd7778: mov    rdi,r14
    0x1fd777b: mov    esi,ebp
    0x1fd777d: mov    rdx,r15
    0x1fd7780: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x1fd7785: lea    rdi,[rbx+0x5b0]
    0x1fd778c: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7791: mov    r14,rax
    0x1fd7794: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fd7799: mov    rdi,rax
    0x1fd779c: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x1fd77a1: mov    ebp,eax
    0x1fd77a3: mov    r15,rsp
    0x1fd77a6: xor    esi,esi
    0x1fd77a8: mov    rdi,r15
    0x1fd77ab: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd77b0: mov    rdi,r14
    0x1fd77b3: mov    esi,ebp
    0x1fd77b5: mov    rdx,r15
    0x1fd77b8: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x1fd77bd: lea    rdi,[rbx+0x588]
    0x1fd77c4: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd77c9: mov    r14,rax
    0x1fd77cc: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x1fd77d1: mov    rdi,rax
    0x1fd77d4: call   1eaffd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::GetCount() const@plt>
    0x1fd77d9: mov    ebp,eax
    0x1fd77db: mov    r15,rsp
    0x1fd77de: xor    esi,esi
    0x1fd77e0: mov    rdi,r15
    0x1fd77e3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd77e8: mov    rdi,r14
    0x1fd77eb: mov    esi,ebp
    0x1fd77ed: mov    rdx,r15
    0x1fd77f0: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x1fd77f5: lea    rdi,[rbx+0x3d8]
    0x1fd77fc: call   1f66cf0 <FAutoVariable<Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7801: mov    rbp,rax
    0x1fd7804: mov    r14,rsp
    0x1fd7807: mov    rdi,r14
    0x1fd780a: call   1e7b600 <GameCore::AI::CityPlotReservationInfo::CityPlotReservationInfo()@plt>
    0x1fd780f: mov    rdi,rbp
    0x1fd7812: mov    esi,r13d
    0x1fd7815: mov    rdx,r14
    0x1fd7818: call   1e636c0 <Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::AI::CityPlotReservationInfo const&)@plt>
    0x1fd781d: lea    rdi,[rbx+0x380]
    0x1fd7824: call   1faecc0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7829: mov    rbp,rax
    0x1fd782c: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x1fd7831: mov    rdi,rax
    0x1fd7834: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x1fd7839: mov    DWORD PTR [rsp],0x0
    0x1fd7840: mov    rdx,rsp
    0x1fd7843: mov    rdi,rbp
    0x1fd7846: mov    esi,eax
    0x1fd7848: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x1fd784d: mov    rbp,rsp
    0x1fd7850: xor    esi,esi
    0x1fd7852: mov    rdi,rbp
    0x1fd7855: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd785a: lea    rdi,[rbx+0x3a8]
    0x1fd7861: mov    rsi,rbp
    0x1fd7864: call   1ed76a0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>::operator=(FixedPointT<8u>&&)@plt>
    0x1fd7869: mov    rbp,rsp
    0x1fd786c: xor    esi,esi
    0x1fd786e: mov    rdi,rbp
    0x1fd7871: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd7876: lea    rdi,[rbx+0x3c0]
    0x1fd787d: mov    rsi,rbp
    0x1fd7880: call   1ed76a0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>::operator=(FixedPointT<8u>&&)@plt>
    0x1fd7885: mov    rdi,QWORD PTR [rbx+0x98]
    0x1fd788c: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x1fd7891: mov    rdi,rax
    0x1fd7894: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x1fd7899: test   al,al
    0x1fd789b: je     1fd78a5
    0x1fd789d: mov    rdi,rbx
    0x1fd78a0: call   1ece830 <GameCore::AI::CityBuild::InitializePlotAnalyzers()@plt>
    0x1fd78a5: lea    rdi,[rbx+0x498]
    0x1fd78ac: mov    rsi,r12
    0x1fd78af: call   1e97610 <GameCore::AI::CityEvaluationJob::Initialize(Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1fd78b4: mov    r15,QWORD PTR [rsp+0x18]
    0x1fd78b9: mov    rdi,r15
    0x1fd78bc: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x1fd78c1: mov    rdi,rax
    0x1fd78c4: call   1fb5380 <GameCore::AI::GrandStrategic::GetCityPlanner()@plt>
    0x1fd78c9: mov    QWORD PTR [rbx+0x210],rax
    0x1fd78d0: mov    rdi,r15
    0x1fd78d3: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x1fd78d8: lea    rbp,[rax+0x270]
    0x1fd78df: mov    rdx,QWORD PTR [rip+0x1b3ceba]        # 3b147a0 <GameCore::AI::CityBuild::ReceiveContract(GameCore::AI::Control::Handle&)+0x1b3c9d0>
    0x1fd78e6: lea    r14,[rsp+0xe0]
    0x1fd78ee: xor    ecx,ecx
    0x1fd78f0: mov    rdi,r14
    0x1fd78f3: mov    rsi,rbx
    0x1fd78f6: call   1e126a0 <std::__1::function<bool (GameCore::AI::Control::Handle&)> GameCore::Message::Slot<GameCore::AI::CityBuild, bool, GameCore::AI::Control::Handle&>(GameCore::AI::CityBuild*, bool (GameCore::AI::CityBuild::*)(GameCore::AI::Control::Handle&))@plt>
    0x1fd78fb: mov    rdi,rsp
    0x1fd78fe: mov    rsi,rbp
    0x1fd7901: mov    rdx,r14
    0x1fd7904: call   1e33b80 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::Handle&)>)@plt>
    0x1fd7909: lea    rdi,[rbx+0x1c0]
    0x1fd7910: mov    rsi,rsp
    0x1fd7913: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x1fd7918: mov    rdi,rsp
    0x1fd791b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd7920: lea    rdi,[rsp+0xe0]
    0x1fd7928: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x1fd792d: mov    rdi,r15
    0x1fd7930: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x1fd7935: lea    rbp,[rax+0xf0]
    0x1fd793c: mov    rdx,QWORD PTR [rip+0x1b3acc5]        # 3b12608 <GameCore::AI::CityBuild::ReconsiderDistrictConstruction(GameCore::DistrictTypes)+0x1b3a748>
    0x1fd7943: lea    r14,[rsp+0xb0]
    0x1fd794b: xor    ecx,ecx
    0x1fd794d: mov    rdi,r14
    0x1fd7950: mov    rsi,rbx
    0x1fd7953: call   1fa7b90 <std::__1::function<void (GameCore::DistrictTypes)> GameCore::Message::Slot<GameCore::AI::CityBuild, void, GameCore::DistrictTypes>(GameCore::AI::CityBuild*, void (GameCore::AI::CityBuild::*)(GameCore::DistrictTypes))@plt>
    0x1fd7958: mov    rdi,rsp
    0x1fd795b: mov    rsi,rbp
    0x1fd795e: mov    rdx,r14
    0x1fd7961: call   1e138d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::DistrictTypes)>)@plt>
    0x1fd7966: lea    rdi,[rbx+0x1e0]
    0x1fd796d: mov    rsi,rsp
    0x1fd7970: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x1fd7975: mov    rdi,rsp
    0x1fd7978: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd797d: lea    rdi,[rsp+0xb0]
    0x1fd7985: call   1f08e90 <std::__1::function<void (GameCore::DistrictTypes)>::~function()@plt>
    0x1fd798a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fd798f: mov    rdi,rax
    0x1fd7992: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x1fd7997: mov    r12,rax
    0x1fd799a: lea    r14,[r12+0x1710]
    0x1fd79a2: mov    rdx,QWORD PTR [rip+0x1b31f37]        # 3b098e0 <GameCore::AI::CityBuild::ReconsiderWonderConstruction(GameCore::City::Instance*, GameCore::BuildingTypes)+0x1b31980>
    0x1fd79a9: lea    r15,[rsp+0x80]
    0x1fd79b1: xor    ecx,ecx
    0x1fd79b3: mov    rdi,r15
    0x1fd79b6: mov    rsi,rbx
    0x1fd79b9: call   1f0c680 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes)> GameCore::Message::Slot<GameCore::AI::CityBuild, void, GameCore::City::Instance*, GameCore::BuildingTypes>(GameCore::AI::CityBuild*, void (GameCore::AI::CityBuild::*)(GameCore::City::Instance*, GameCore::BuildingTypes))@plt>
    0x1fd79be: mov    rdi,rsp
    0x1fd79c1: mov    rsi,r14
    0x1fd79c4: mov    rdx,r15
    0x1fd79c7: call   1f98480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes)>)@plt>
    0x1fd79cc: lea    rdi,[rbx+0x1d0]
    0x1fd79d3: mov    rsi,rsp
    0x1fd79d6: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x1fd79db: mov    rdi,rsp
    0x1fd79de: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd79e3: lea    rdi,[rsp+0x80]
    0x1fd79eb: call   1ec3930 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes)>::~function()@plt>
    0x1fd79f0: lea    rbp,[r12+0x1338]
    0x1fd79f8: lea    r14,[rsp+0x50]
    0x1fd79fd: mov    rdi,r14
    0x1fd7a00: mov    rsi,rbx
    0x1fd7a03: call   1fd8070 <std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)>::function<GameCore::AI::CityBuild::Initialize(GameCore::City::Instance*, bool)::$_5, void>(GameCore::AI::CityBuild::Initialize(GameCore::City::Instance*, bool)::$_5)>
    0x1fd7a08: mov    rdi,rsp
    0x1fd7a0b: mov    rsi,rbp
    0x1fd7a0e: mov    rdx,r14
    0x1fd7a11: call   1f12100 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)>)@plt>
    0x1fd7a16: lea    rdi,[rbx+0x1f0]
    0x1fd7a1d: mov    rsi,rsp
    0x1fd7a20: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x1fd7a25: mov    rdi,rsp
    0x1fd7a28: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd7a2d: lea    rdi,[rsp+0x50]
    0x1fd7a32: call   1e704c0 <std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)>::~function()@plt>
    0x1fd7a37: add    r12,0x1350
    0x1fd7a3e: lea    rbp,[rsp+0x20]
    0x1fd7a43: mov    rdi,rbp
    0x1fd7a46: mov    rsi,rbx
    0x1fd7a49: call   1fd8090 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool)>::function<GameCore::AI::CityBuild::Initialize(GameCore::City::Instance*, bool)::$_6, void>(GameCore::AI::CityBuild::Initialize(GameCore::City::Instance*, bool)::$_6)>
    0x1fd7a4e: mov    rdi,rsp
    0x1fd7a51: mov    rsi,r12
    0x1fd7a54: mov    rdx,rbp
    0x1fd7a57: call   1f2c970 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool)>)@plt>
    0x1fd7a5c: lea    rdi,[rbx+0x200]
    0x1fd7a63: mov    rsi,rsp
    0x1fd7a66: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x1fd7a6b: mov    rdi,rsp
    0x1fd7a6e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd7a73: lea    rdi,[rsp+0x20]
    0x1fd7a78: call   1eb0db0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool)>::~function()@plt>
    0x1fd7a7d: cmp    BYTE PTR [rsp+0x14],0x0
    0x1fd7a82: jne    1fd7a8c
    0x1fd7a84: mov    rdi,rbx
    0x1fd7a87: call   1e4a770 <GameCore::AI::CityBuild::InitializeLists()@plt>
    0x1fd7a8c: add    rsp,0x118
    0x1fd7a93: pop    rbx
    0x1fd7a94: pop    r12
    0x1fd7a96: pop    r13
    0x1fd7a98: pop    r14
    0x1fd7a9a: pop    r15
    0x1fd7a9c: pop    rbp
    0x1fd7a9d: ret
    0x1fd7a9e: mov    rbx,rax
    0x1fd7aa1: mov    rdi,rsp
    0x1fd7aa4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd7aa9: jmp    1fd7aae
    0x1fd7aab: mov    rbx,rax
    0x1fd7aae: lea    rdi,[rsp+0x20]
    0x1fd7ab3: call   1eb0db0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool)>::~function()@plt>
    0x1fd7ab8: mov    rdi,rbx
    0x1fd7abb: call   1f76d40 <_Unwind_Resume@plt>
    0x1fd7ac0: mov    rbx,rax
    0x1fd7ac3: mov    rdi,rsp
    0x1fd7ac6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd7acb: jmp    1fd7ad0
    0x1fd7acd: mov    rbx,rax
    0x1fd7ad0: lea    rdi,[rsp+0x50]
    0x1fd7ad5: call   1e704c0 <std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)>::~function()@plt>
    0x1fd7ada: mov    rdi,rbx
    0x1fd7add: call   1f76d40 <_Unwind_Resume@plt>
    0x1fd7ae2: mov    rbx,rax
    0x1fd7ae5: mov    rdi,rsp
    0x1fd7ae8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd7aed: jmp    1fd7af2
    0x1fd7aef: mov    rbx,rax
    0x1fd7af2: lea    rdi,[rsp+0x80]
    0x1fd7afa: call   1ec3930 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes)>::~function()@plt>
    0x1fd7aff: mov    rdi,rbx
    0x1fd7b02: call   1f76d40 <_Unwind_Resume@plt>
    0x1fd7b07: mov    rbx,rax
    0x1fd7b0a: mov    rdi,rsp
    0x1fd7b0d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd7b12: jmp    1fd7b17
    0x1fd7b14: mov    rbx,rax
    0x1fd7b17: lea    rdi,[rsp+0xb0]
    0x1fd7b1f: call   1f08e90 <std::__1::function<void (GameCore::DistrictTypes)>::~function()@plt>
    0x1fd7b24: mov    rdi,rbx
    0x1fd7b27: call   1f76d40 <_Unwind_Resume@plt>
    0x1fd7b2c: mov    rbx,rax
    0x1fd7b2f: mov    rdi,rsp
    0x1fd7b32: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x1fd7b37: jmp    1fd7b3c
    0x1fd7b39: mov    rbx,rax
    0x1fd7b3c: lea    rdi,[rsp+0xe0]
    0x1fd7b44: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x1fd7b49: mov    rdi,rbx
    0x1fd7b4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fd74c0);
}

// XP2 pending 0x1fd7b60
void CityBuild::InitializeArchive() {
    /* XP2 assembly
    0x1fd7b60: push   r14
    0x1fd7b62: push   rbx
    0x1fd7b63: push   rax
    0x1fd7b64: mov    rbx,rdi
    0x1fd7b67: mov    r14,rsp
    0x1fd7b6a: mov    rdi,r14
    0x1fd7b6d: mov    rsi,rbx
    0x1fd7b70: call   1e2e220 <GameCore::AI::CityBuild::GetComponentID() const@plt>
    0x1fd7b75: mov    rdi,r14
    0x1fd7b78: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x1fd7b7d: mov    rdi,rbx
    0x1fd7b80: mov    rsi,rax
    0x1fd7b83: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x1fd7b88: mov    rdi,rbx
    0x1fd7b8b: call   1f2dd40 <FAutoArchive::getHeader()@plt>
    0x1fd7b90: mov    esi,0x6
    0x1fd7b95: mov    rdi,rax
    0x1fd7b98: call   1f89570 <FAutoArchiveHeader::SetPriority(unsigned char)@plt>
    0x1fd7b9d: mov    esi,0x1
    0x1fd7ba2: mov    rdi,rbx
    0x1fd7ba5: call   1f61e10 <FAutoArchive::SetDebugFullPayloadDeltaUnion(bool)@plt>
    0x1fd7baa: add    rsp,0x8
    0x1fd7bae: pop    rbx
    0x1fd7baf: pop    r14
    0x1fd7bb1: ret
    */
    xp2::unimplemented(0x1fd7b60);
}

// XP2 pending 0x1fd7bc0
void CityBuild::InitializePlotAnalyzers() {
    /* XP2 assembly
    0x1fd7bc0: push   rbp
    0x1fd7bc1: push   r15
    0x1fd7bc3: push   r14
    0x1fd7bc5: push   r13
    0x1fd7bc7: push   r12
    0x1fd7bc9: push   rbx
    0x1fd7bca: sub    rsp,0x68
    0x1fd7bce: mov    rbx,rdi
    0x1fd7bd1: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x1fd7bd6: mov    r12d,eax
    0x1fd7bd9: mov    rdi,QWORD PTR [rbx+0x98]
    0x1fd7be0: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd7be5: mov    edi,eax
    0x1fd7be7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fd7bec: mov    rdi,rax
    0x1fd7bef: call   1e763c0 <GameCore::Player::Instance::GetLevel() const@plt>
    0x1fd7bf4: mov    r14d,eax
    0x1fd7bf7: call   1fb79a0 <GameCore::Definitions::GetCivilizationLevelDefinitions()@plt>
    0x1fd7bfc: mov    rdi,rax
    0x1fd7bff: mov    esi,r14d
    0x1fd7c02: call   1f1faf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::Find(unsigned int) const@plt>
    0x1fd7c07: test   rax,rax
    0x1fd7c0a: je     1fd7db4
    0x1fd7c10: test   r12d,r12d
    0x1fd7c13: jle    1fd7d77
    0x1fd7c19: lea    rax,[rbx+0x4d0]
    0x1fd7c20: mov    QWORD PTR [rsp+0x38],rax
    0x1fd7c25: lea    rax,[rbx+0x510]
    0x1fd7c2c: mov    QWORD PTR [rsp+0x30],rax
    0x1fd7c31: lea    rax,[rbx+0x4e8]
    0x1fd7c38: mov    QWORD PTR [rsp+0x28],rax
    0x1fd7c3d: lea    rax,[rbx+0x538]
    0x1fd7c44: mov    QWORD PTR [rsp+0x20],rax
    0x1fd7c49: lea    rax,[rbx+0x560]
    0x1fd7c50: mov    QWORD PTR [rsp+0x18],rax
    0x1fd7c55: lea    rax,[rbx+0x588]
    0x1fd7c5c: mov    QWORD PTR [rsp+0x10],rax
    0x1fd7c61: lea    rax,[rbx+0x3d8]
    0x1fd7c68: mov    QWORD PTR [rsp+0x8],rax
    0x1fd7c6d: xor    r13d,r13d
    0x1fd7c70: xor    r14d,r14d
    0x1fd7c73: mov    QWORD PTR [rsp+0x40],rbx
    0x1fd7c78: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fd7c80: mov    rdi,QWORD PTR [rbx+0x98]
    0x1fd7c87: mov    esi,r14d
    0x1fd7c8a: call   1f0bc30 <GameCore::City::CityHexspace::GetPlotFromCityIndex(GameCore::City::Instance const*, int)@plt>
    0x1fd7c8f: test   rax,rax
    0x1fd7c92: je     1fd7d6a
    0x1fd7c98: movsxd r13,r13d
    0x1fd7c9b: mov    rdi,QWORD PTR [rsp+0x38]
    0x1fd7ca0: mov    rsi,r13
    0x1fd7ca3: call   1f18330 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fd7ca8: mov    QWORD PTR [rsp+0x60],rax
    0x1fd7cad: mov    rax,QWORD PTR [rbx+0x98]
    0x1fd7cb4: mov    QWORD PTR [rsp+0x58],rax
    0x1fd7cb9: mov    rdi,QWORD PTR [rsp+0x30]
    0x1fd7cbe: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7cc3: mov    rdi,rax
    0x1fd7cc6: call   1f44d30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1fd7ccb: mov    QWORD PTR [rsp+0x50],rax
    0x1fd7cd0: mov    rdi,QWORD PTR [rsp+0x28]
    0x1fd7cd5: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7cda: mov    rdi,rax
    0x1fd7cdd: call   1f44d30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1fd7ce2: mov    rbx,rax
    0x1fd7ce5: mov    rdi,QWORD PTR [rsp+0x20]
    0x1fd7cea: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7cef: mov    rdi,rax
    0x1fd7cf2: call   1f44d30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1fd7cf7: mov    QWORD PTR [rsp+0x48],rax
    0x1fd7cfc: mov    rdi,QWORD PTR [rsp+0x18]
    0x1fd7d01: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7d06: mov    rdi,rax
    0x1fd7d09: call   1f44d30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1fd7d0e: mov    r15,rax
    0x1fd7d11: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fd7d16: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7d1b: mov    rdi,rax
    0x1fd7d1e: call   1f44d30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1fd7d23: mov    rbp,rax
    0x1fd7d26: mov    rdi,QWORD PTR [rsp+0x8]
    0x1fd7d2b: call   1f66cf0 <FAutoVariable<Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7d30: mov    rdi,rax
    0x1fd7d33: call   1f53be0 <Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1fd7d38: mov    rdi,QWORD PTR [rsp+0x60]
    0x1fd7d3d: mov    rsi,QWORD PTR [rsp+0x58]
    0x1fd7d42: mov    edx,r14d
    0x1fd7d45: mov    ecx,r13d
    0x1fd7d48: mov    r8,QWORD PTR [rsp+0x50]
    0x1fd7d4d: mov    r9,rbx
    0x1fd7d50: mov    rbx,QWORD PTR [rsp+0x40]
    0x1fd7d55: push   rax
    0x1fd7d56: push   rbp
    0x1fd7d57: push   r15
    0x1fd7d59: push   QWORD PTR [rsp+0x60]
    0x1fd7d5d: call   1e0da40 <GameCore::AI::CityPlotEvaluation::Initialize(GameCore::City::Instance const*, int, int, FixedPointT<8u>*, FixedPointT<8u>*, FixedPointT<8u>*, FixedPointT<8u>*, FixedPointT<8u>*, GameCore::AI::CityPlotReservationInfo*)@plt>
    0x1fd7d62: add    rsp,0x20
    0x1fd7d66: add    r13d,0x1
    0x1fd7d6a: add    r14d,0x1
    0x1fd7d6e: cmp    r12d,r14d
    0x1fd7d71: jne    1fd7c80
    0x1fd7d77: add    rbx,0x4d0
    0x1fd7d7e: mov    rdi,rbx
    0x1fd7d81: call   1efd3c0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fd7d86: mov    rbp,rax
    0x1fd7d89: mov    rdi,rbx
    0x1fd7d8c: call   1f8db20 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fd7d91: mov    r14,rax
    0x1fd7d94: cmp    rbp,r14
    0x1fd7d97: je     1fd7db4
    0x1fd7d99: nop    DWORD PTR [rax+0x0]
    0x1fd7da0: mov    rdi,rbp
    0x1fd7da3: mov    rsi,rbx
    0x1fd7da6: call   1e15800 <GameCore::AI::CityPlotEvaluation::FindNeighbors(Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1fd7dab: add    rbp,0x78
    0x1fd7daf: cmp    r14,rbp
    0x1fd7db2: jne    1fd7da0
    0x1fd7db4: add    rsp,0x68
    0x1fd7db8: pop    rbx
    0x1fd7db9: pop    r12
    0x1fd7dbb: pop    r13
    0x1fd7dbd: pop    r14
    0x1fd7dbf: pop    r15
    0x1fd7dc1: pop    rbp
    0x1fd7dc2: ret
    */
    xp2::unimplemented(0x1fd7bc0);
}

// XP2 pending 0x1fd7ec0
void CityBuild::ReconsiderDistrictConstruction(GameCore::DistrictTypes district) {
    /* XP2 assembly
    0x1fd7ec0: push   rbp
    0x1fd7ec1: push   r15
    0x1fd7ec3: push   r14
    0x1fd7ec5: push   rbx
    0x1fd7ec6: push   rax
    0x1fd7ec7: mov    r14d,esi
    0x1fd7eca: add    rdi,0x168
    0x1fd7ed1: call   1f790c0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7ed6: mov    rbp,rax
    0x1fd7ed9: mov    rdi,rbp
    0x1fd7edc: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fd7ee1: mov    rbx,rax
    0x1fd7ee4: mov    rdi,rbp
    0x1fd7ee7: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fd7eec: mov    r15,rax
    0x1fd7eef: cmp    rbx,r15
    0x1fd7ef2: je     1fd7f49
    0x1fd7ef4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd7f00: mov    rdi,rbx
    0x1fd7f03: call   1f4d2c0 <GameCore::AI::Control::UnitRequestContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>()@plt>
    0x1fd7f08: mov    rbp,rax
    0x1fd7f0b: test   rbp,rbp
    0x1fd7f0e: je     1fd7f40
    0x1fd7f10: mov    rdi,rbp
    0x1fd7f13: call   1f86b60 <GameCore::AI::Control::UnitRequestContract::GetDistrict() const@plt>
    0x1fd7f18: cmp    eax,r14d
    0x1fd7f1b: jne    1fd7f40
    0x1fd7f1d: mov    rdi,rbp
    0x1fd7f20: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x1fd7f25: cmp    eax,0x5
    0x1fd7f28: je     1fd7f40
    0x1fd7f2a: mov    rdi,rbp
    0x1fd7f2d: call   1e3f170 <GameCore::AI::Control::Contract::CancelContract()@plt>
    0x1fd7f32: mov    rdi,rbx
    0x1fd7f35: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x1fd7f3a: nop    WORD PTR [rax+rax*1+0x0]
    0x1fd7f40: add    rbx,0x10
    0x1fd7f44: cmp    r15,rbx
    0x1fd7f47: jne    1fd7f00
    0x1fd7f49: add    rsp,0x8
    0x1fd7f4d: pop    rbx
    0x1fd7f4e: pop    r14
    0x1fd7f50: pop    r15
    0x1fd7f52: pop    rbp
    0x1fd7f53: ret
    */
    xp2::unimplemented(0x1fd7ec0);
}

// XP2 pending 0x1fd7f60
void CityBuild::ReconsiderWonderConstruction(GameCore::City::Instance * city, GameCore::BuildingTypes building) {
    /* XP2 assembly
    0x1fd7f60: push   rbp
    0x1fd7f61: push   r15
    0x1fd7f63: push   r14
    0x1fd7f65: push   r12
    0x1fd7f67: push   rbx
    0x1fd7f68: mov    r14d,edx
    0x1fd7f6b: mov    rbp,rsi
    0x1fd7f6e: mov    r12,rdi
    0x1fd7f71: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fd7f76: mov    rdi,rax
    0x1fd7f79: mov    esi,r14d
    0x1fd7f7c: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x1fd7f81: mov    rdi,rax
    0x1fd7f84: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x1fd7f89: test   al,al
    0x1fd7f8b: je     1fd805b
    0x1fd7f91: cmp    QWORD PTR [r12+0x98],rbp
    0x1fd7f99: je     1fd805b
    0x1fd7f9f: mov    rdi,rbp
    0x1fd7fa2: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd7fa7: mov    ebx,eax
    0x1fd7fa9: mov    rdi,QWORD PTR [r12+0x98]
    0x1fd7fb1: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd7fb6: cmp    ebx,eax
    0x1fd7fb8: jne    1fd805b
    0x1fd7fbe: mov    rdi,QWORD PTR [r12+0x98]
    0x1fd7fc6: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd7fcb: mov    edi,eax
    0x1fd7fcd: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fd7fd2: mov    rdi,rax
    0x1fd7fd5: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x1fd7fda: mov    r15,rax
    0x1fd7fdd: lea    rdi,[r12+0x168]
    0x1fd7fe5: call   1f790c0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd7fea: mov    rbp,rax
    0x1fd7fed: mov    rdi,rbp
    0x1fd7ff0: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fd7ff5: mov    rbx,rax
    0x1fd7ff8: mov    rdi,rbp
    0x1fd7ffb: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fd8000: mov    rbp,rax
    0x1fd8003: cmp    rbx,rbp
    0x1fd8006: je     1fd805b
    0x1fd8008: add    r12,0x438
    0x1fd800f: sub    rbp,rbx
    0x1fd8012: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd8020: mov    esi,0x4
    0x1fd8025: mov    rdi,r12
    0x1fd8028: call   1f1ab00 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x1fd802d: mov    esi,DWORD PTR [rax]
    0x1fd802f: mov    rdi,r15
    0x1fd8032: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x1fd8037: mov    rbx,rax
    0x1fd803a: test   rbx,rbx
    0x1fd803d: je     1fd8055
    0x1fd803f: mov    rdi,rbx
    0x1fd8042: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x1fd8047: cmp    DWORD PTR [rax+0x4],r14d
    0x1fd804b: jne    1fd8055
    0x1fd804d: mov    rdi,rbx
    0x1fd8050: call   1f19110 <GameCore::AI::BehaviorTree::BehaviorTree::MarkForDestroy()@plt>
    0x1fd8055: add    rbp,0xfffffffffffffff0
    0x1fd8059: jne    1fd8020
    0x1fd805b: pop    rbx
    0x1fd805c: pop    r12
    0x1fd805e: pop    r14
    0x1fd8060: pop    r15
    0x1fd8062: pop    rbp
    0x1fd8063: ret
    */
    xp2::unimplemented(0x1fd7f60);
}

// XP2 pending 0x1fd80b0
void CityBuild::InitializeLists() {
    /* XP2 assembly
    0x1fd80b0: push   rbp
    0x1fd80b1: push   r15
    0x1fd80b3: push   r14
    0x1fd80b5: push   r13
    0x1fd80b7: push   r12
    0x1fd80b9: push   rbx
    0x1fd80ba: push   rax
    0x1fd80bb: mov    rbx,rdi
    0x1fd80be: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x1fd80c3: mov    rbp,rax
    0x1fd80c6: mov    rdi,QWORD PTR [rbx+0x98]
    0x1fd80cd: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd80d2: mov    rdi,rbp
    0x1fd80d5: mov    esi,eax
    0x1fd80d7: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fd80dc: mov    r14,rax
    0x1fd80df: mov    rdi,r14
    0x1fd80e2: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x1fd80e7: test   al,al
    0x1fd80e9: je     1fd8160
    0x1fd80eb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fd80f0: mov    rdi,rax
    0x1fd80f3: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fd80f8: mov    rdi,rax
    0x1fd80fb: call   1f971d0 <GameCore::AI::GlobalAi::GetCityEventHandler()@plt>
    0x1fd8100: mov    r15,rax
    0x1fd8103: mov    rdi,r14
    0x1fd8106: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x1fd810b: mov    ebp,eax
    0x1fd810d: cmp    ebp,0xffffffff
    0x1fd8110: je     1fd8160
    0x1fd8112: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x1fd8117: mov    rdi,rax
    0x1fd811a: mov    esi,ebp
    0x1fd811c: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x1fd8121: mov    rdi,rax
    0x1fd8124: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x1fd8129: mov    r12,rax
    0x1fd812c: lea    rdi,[rbx+0x400]
    0x1fd8133: call   1ed1620 <FAutoVariable<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd8138: mov    r13,rax
    0x1fd813b: mov    rdi,r14
    0x1fd813e: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x1fd8143: mov    ebp,eax
    0x1fd8145: mov    rdi,r14
    0x1fd8148: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x1fd814d: mov    rdi,r15
    0x1fd8150: mov    rsi,r13
    0x1fd8153: mov    rdx,r12
    0x1fd8156: mov    ecx,ebp
    0x1fd8158: mov    r8d,eax
    0x1fd815b: call   1ec1b80 <GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::ExecuteLeaderQuery(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x1fd8160: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1fd8165: mov    rdi,rax
    0x1fd8168: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1fd816d: mov    ebp,eax
    0x1fd816f: lea    rdi,[rbx+0x668]
    0x1fd8176: mov    DWORD PTR [rsp+0x4],0x0
    0x1fd817e: lea    rdx,[rsp+0x4]
    0x1fd8183: mov    esi,ebp
    0x1fd8185: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x1fd818a: add    rbx,0x680
    0x1fd8191: mov    DWORD PTR [rsp],0x0
    0x1fd8198: mov    rdx,rsp
    0x1fd819b: mov    rdi,rbx
    0x1fd819e: mov    esi,ebp
    0x1fd81a0: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x1fd81a5: add    rsp,0x8
    0x1fd81a9: pop    rbx
    0x1fd81aa: pop    r12
    0x1fd81ac: pop    r13
    0x1fd81ae: pop    r14
    0x1fd81b0: pop    r15
    0x1fd81b2: pop    rbp
    0x1fd81b3: ret
    */
    xp2::unimplemented(0x1fd80b0);
}

// XP2 pending 0x1fd81c0
void CityBuild::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x1fd81c0: push   rbp
    0x1fd81c1: push   r15
    0x1fd81c3: push   r14
    0x1fd81c5: push   rbx
    0x1fd81c6: push   rax
    0x1fd81c7: mov    r14d,esi
    0x1fd81ca: mov    rbx,rdi
    0x1fd81cd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x1fd81d2: mov    rbp,rax
    0x1fd81d5: mov    rdi,QWORD PTR [rbx+0x98]
    0x1fd81dc: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd81e1: mov    rdi,rbp
    0x1fd81e4: mov    esi,eax
    0x1fd81e6: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fd81eb: mov    r15,rax
    0x1fd81ee: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fd81f3: mov    rdi,rax
    0x1fd81f6: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fd81fb: mov    rdi,rax
    0x1fd81fe: call   1f971d0 <GameCore::AI::GlobalAi::GetCityEventHandler()@plt>
    0x1fd8203: mov    rbp,rax
    0x1fd8206: add    rbx,0x400
    0x1fd820d: mov    rdi,rbx
    0x1fd8210: call   1ed1620 <FAutoVariable<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd8215: mov    rbx,rax
    0x1fd8218: mov    rdi,r15
    0x1fd821b: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x1fd8220: mov    rdi,rbp
    0x1fd8223: mov    rsi,rbx
    0x1fd8226: mov    edx,r14d
    0x1fd8229: mov    ecx,eax
    0x1fd822b: add    rsp,0x8
    0x1fd822f: pop    rbx
    0x1fd8230: pop    r14
    0x1fd8232: pop    r15
    0x1fd8234: pop    rbp
    0x1fd8235: jmp    1f324b0 <GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::ExecuteAgendaQuery(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    */
    xp2::unimplemented(0x1fd81c0);
}

// XP2 pending 0x1fd8240
void CityBuild::InitializePostLoad() {
    /* XP2 assembly
    0x1fd8240: push   r14
    0x1fd8242: push   rbx
    0x1fd8243: push   rax
    0x1fd8244: mov    rbx,rdi
    0x1fd8247: lea    rdi,[rbx+0x148]
    0x1fd824e: call   1e71060 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd8253: mov    rdi,rax
    0x1fd8256: call   1e08150 <GameCore::AI::Control::Handle::InitializePostLoad()@plt>
    0x1fd825b: add    rbx,0x168
    0x1fd8262: mov    rdi,rbx
    0x1fd8265: call   1f790c0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd826a: mov    r14,rax
    0x1fd826d: mov    rdi,r14
    0x1fd8270: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fd8275: mov    rbx,rax
    0x1fd8278: mov    rdi,r14
    0x1fd827b: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fd8280: mov    r14,rax
    0x1fd8283: cmp    rbx,r14
    0x1fd8286: je     1fd82a1
    0x1fd8288: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fd8290: mov    rdi,rbx
    0x1fd8293: call   1e08150 <GameCore::AI::Control::Handle::InitializePostLoad()@plt>
    0x1fd8298: add    rbx,0x10
    0x1fd829c: cmp    r14,rbx
    0x1fd829f: jne    1fd8290
    0x1fd82a1: add    rsp,0x8
    0x1fd82a5: pop    rbx
    0x1fd82a6: pop    r14
    0x1fd82a8: ret
    */
    xp2::unimplemented(0x1fd8240);
}

// XP2 pending 0x1fd82b0
GameCore::Player::ComponentID CityBuild::GetComponentID() const {
    /* XP2 assembly
    0x1fd82b0: push   rbx
    0x1fd82b1: mov    rbx,rdi
    0x1fd82b4: mov    eax,DWORD PTR [rsi+0xc8]
    0x1fd82ba: mov    edx,DWORD PTR [rsi+0x140]
    0x1fd82c0: mov    ecx,0x43
    0x1fd82c5: mov    esi,eax
    0x1fd82c7: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x1fd82cc: mov    rax,rbx
    0x1fd82cf: pop    rbx
    0x1fd82d0: ret
    */
    xp2::unimplemented(0x1fd82b0);
}

// XP2 pending 0x1fd82e0
void CityBuild::DoFoundCity() {
    /* XP2 assembly
    0x1fd82e0: push   rbp
    0x1fd82e1: push   r15
    0x1fd82e3: push   r14
    0x1fd82e5: push   r13
    0x1fd82e7: push   r12
    0x1fd82e9: push   rbx
    0x1fd82ea: sub    rsp,0x98
    0x1fd82f1: mov    r13,rdi
    0x1fd82f4: call   1ece830 <GameCore::AI::CityBuild::InitializePlotAnalyzers()@plt>
    0x1fd82f9: mov    rdi,r13
    0x1fd82fc: call   1e80cb0 <GameCore::AI::CityBuild::CalculateYields()@plt>
    0x1fd8301: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1fd8306: mov    rdi,rax
    0x1fd8309: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1fd830e: mov    ebx,eax
    0x1fd8310: lea    rdi,[rsp+0x20]
    0x1fd8315: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fd831a: lea    rdi,[rsp+0x8]
    0x1fd831f: xorps  xmm0,xmm0
    0x1fd8322: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x1fd8327: lea    rdi,[rsp+0x20]
    0x1fd832c: lea    rdx,[rsp+0x8]
    0x1fd8331: mov    esi,ebx
    0x1fd8333: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x1fd8338: test   ebx,ebx
    0x1fd833a: je     1fd8381
    0x1fd833c: mov    r15d,ebx
    0x1fd833f: xor    ebx,ebx
    0x1fd8341: lea    rbp,[rsp+0x8]
    0x1fd8346: lea    r14,[rsp+0x20]
    0x1fd834b: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fd8350: mov    ecx,0x1
    0x1fd8355: mov    rdi,rbp
    0x1fd8358: mov    rsi,r13
    0x1fd835b: mov    edx,ebx
    0x1fd835d: call   1eee2d0 <GameCore::AI::CityBuild::YieldAdvantage(GameCore::YieldTypes, bool) const@plt>
    0x1fd8362: mov    rdi,r14
    0x1fd8365: mov    rsi,rbx
    0x1fd8368: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fd836d: mov    rdi,rax
    0x1fd8370: mov    rsi,rbp
    0x1fd8373: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd8378: add    rbx,0x1
    0x1fd837c: cmp    rbx,r15
    0x1fd837f: jb     1fd8350
    0x1fd8381: mov    rdi,QWORD PTR [r13+0x98]
    0x1fd8388: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd838d: mov    edi,eax
    0x1fd838f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fd8394: mov    r15,rax
    0x1fd8397: mov    rdi,r15
    0x1fd839a: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x1fd839f: mov    rsi,QWORD PTR [r13+0x98]
    0x1fd83a6: mov    rdi,rax
    0x1fd83a9: call   1f99e20 <GameCore::AI::GrandStrategic::OnFoundCity(GameCore::City::Instance const*)@plt>
    0x1fd83ae: mov    rdi,r15
    0x1fd83b1: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x1fd83b6: mov    rdi,rax
    0x1fd83b9: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x1fd83be: mov    rsi,QWORD PTR [r13+0x98]
    0x1fd83c5: lea    rdx,[r13+0x260]
    0x1fd83cc: mov    rdi,rax
    0x1fd83cf: call   1f17420 <GameCore::AI::UnitProduction::CalculateBestUnitsInCity(GameCore::City::Instance const*, Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x1fd83d4: mov    rbx,QWORD PTR [r13+0x210]
    0x1fd83db: lea    rdi,[r13+0x358]
    0x1fd83e2: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd83e7: lea    rsi,[rsp+0x20]
    0x1fd83ec: mov    rdi,rbx
    0x1fd83ef: mov    rdx,rax
    0x1fd83f2: call   1e29620 <GameCore::AI::CityPlanner::InitializeCityPriorities(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x1fd83f7: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x1fd83fc: mov    rcx,QWORD PTR [rax]
    0x1fd83ff: mov    esi,0xcbf885ac
    0x1fd8404: mov    rdi,rax
    0x1fd8407: call   QWORD PTR [rcx+0x48]
    0x1fd840a: mov    rbx,rax
    0x1fd840d: mov    rdi,QWORD PTR [r13+0x98]
    0x1fd8414: mov    rax,QWORD PTR [rdi]
    0x1fd8417: call   QWORD PTR [rax+0x30]
    0x1fd841a: mov    rbp,rax
    0x1fd841d: test   rbx,rbx
    0x1fd8420: je     1fd859d
    0x1fd8426: lea    rsi,[rip+0xe24925]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x1fd842d: lea    rdi,[rsp+0x8]
    0x1fd8432: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x1fd8437: mov    QWORD PTR [rsp+0x50],rbp
    0x1fd843c: mov    QWORD PTR [rsp+0x58],rbx
    0x1fd8441: mov    QWORD PTR [rsp+0x48],r15
    0x1fd8446: lea    rdi,[rsp+0x10]
    0x1fd844b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x1fd8450: lea    rbp,[r13+0x368]
    0x1fd8457: mov    rdi,rbp
    0x1fd845a: call   1e8d860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fd845f: mov    rbx,rax
    0x1fd8462: mov    rdi,rbp
    0x1fd8465: call   1e5c480 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fd846a: mov    rbp,rax
    0x1fd846d: cmp    rbx,rbp
    0x1fd8470: je     1fd84d5
    0x1fd8472: xor    r12d,r12d
    0x1fd8475: lea    r15,[rsp+0x10]
    0x1fd847a: nop    WORD PTR [rax+rax*1+0x0]
    0x1fd8480: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1fd8485: mov    rdi,rax
    0x1fd8488: mov    esi,r12d
    0x1fd848b: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x1fd8490: mov    rdi,rax
    0x1fd8493: call   1e0fa60 <GameCore::Definition::Yield::GetYieldType() const@plt>
    0x1fd8498: mov    r14,rax
    0x1fd849b: mov    rdi,rbx
    0x1fd849e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1fd84a3: cvtss2sd xmm0,xmm0
    0x1fd84a7: mov    al,0x1
    0x1fd84a9: mov    rdi,r15
    0x1fd84ac: lea    rsi,[rip+0xe24664]        # 2dfcb17 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x347>
    0x1fd84b3: mov    rdx,r14
    0x1fd84b6: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x1fd84bb: lea    rdi,[rsp+0x8]
    0x1fd84c0: mov    rsi,r15
    0x1fd84c3: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x1fd84c8: add    r12d,0x1
    0x1fd84cc: add    rbx,0x4
    0x1fd84d0: cmp    rbp,rbx
    0x1fd84d3: jne    1fd8480
    0x1fd84d5: mov    rbp,QWORD PTR [rsp+0x58]
    0x1fd84da: mov    rax,QWORD PTR [rbp+0x0]
    0x1fd84de: mov    r15,QWORD PTR [rax+0x10]
    0x1fd84e2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fd84e7: mov    rdi,rax
    0x1fd84ea: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x1fd84ef: mov    r14d,eax
    0x1fd84f2: mov    rdi,QWORD PTR [r13+0x98]
    0x1fd84f9: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd84fe: mov    r12d,eax
    0x1fd8501: mov    rax,QWORD PTR [rip+0x1b3e2a8]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x1fd8508: movsxd rsi,DWORD PTR [rax]
    0x1fd850b: lea    rbx,[rsp+0x20]
    0x1fd8510: mov    rdi,rbx
    0x1fd8513: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fd8518: mov    rdi,rax
    0x1fd851b: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1fd8520: cvtss2sd xmm0,xmm0
    0x1fd8524: movsd  QWORD PTR [rsp+0x40],xmm0
    0x1fd852a: mov    rax,QWORD PTR [rip+0x1b34327]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x1fd8531: movsxd rsi,DWORD PTR [rax]
    0x1fd8534: mov    rdi,rbx
    0x1fd8537: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fd853c: mov    rdi,rax
    0x1fd853f: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1fd8544: cvtss2sd xmm0,xmm0
    0x1fd8548: movsd  QWORD PTR [rsp+0x38],xmm0
    0x1fd854e: lea    rdi,[rsp+0x8]
    0x1fd8553: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x1fd8558: mov    rbx,rax
    0x1fd855b: lea    rsi,[rip+0xe245c1]        # 2dfcb23 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x353>
    0x1fd8562: mov    al,0x2
    0x1fd8564: mov    rdi,rbp
    0x1fd8567: mov    edx,r14d
    0x1fd856a: mov    ecx,r12d
    0x1fd856d: mov    r8,QWORD PTR [rsp+0x50]
    0x1fd8572: movsd  xmm0,QWORD PTR [rsp+0x40]
    0x1fd8578: movsd  xmm1,QWORD PTR [rsp+0x38]
    0x1fd857e: mov    r9,rbx
    0x1fd8581: call   r15
    0x1fd8584: lea    rdi,[rsp+0x10]
    0x1fd8589: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fd858e: lea    rdi,[rsp+0x8]
    0x1fd8593: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fd8598: mov    r15,QWORD PTR [rsp+0x48]
    0x1fd859d: lea    rbx,[rsp+0x60]
    0x1fd85a2: mov    rdi,rbx
    0x1fd85a5: call   1fd8df0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::function<GameCore::AI::CityBuild::DoFoundCity()::$_7, void>(GameCore::AI::CityBuild::DoFoundCity()::$_7)>
    0x1fd85aa: mov    rdi,r13
    0x1fd85ad: mov    rsi,rbx
    0x1fd85b0: call   1ea2780 <GameCore::AI::CityBuild::DoOffTurn(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)@plt>
    0x1fd85b5: lea    rdi,[rsp+0x60]
    0x1fd85ba: call   1e87670 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::~function()@plt>
    0x1fd85bf: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fd85c4: mov    rdi,rax
    0x1fd85c7: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fd85cc: mov    rdi,rax
    0x1fd85cf: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x1fd85d4: mov    rdi,r13
    0x1fd85d7: call   1f2e010 <GameCore::AI::CityBuild::AnalyzeTerrain()@plt>
    0x1fd85dc: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x1fd85e1: mov    rcx,QWORD PTR [rax]
    0x1fd85e4: mov    esi,0x8e162635
    0x1fd85e9: mov    rdi,rax
    0x1fd85ec: call   QWORD PTR [rcx+0x38]
    0x1fd85ef: test   eax,eax
    0x1fd85f1: je     1fd85fb
    0x1fd85f3: mov    rdi,r13
    0x1fd85f6: call   1f8cf70 <GameCore::AI::CityBuild::LogAnalyzedPlots()@plt>
    0x1fd85fb: lea    rbx,[r13+0x410]
    0x1fd8602: xor    esi,esi
    0x1fd8604: mov    rdi,rbx
    0x1fd8607: call   1f5ace0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x1fd860c: mov    rdi,rax
    0x1fd860f: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x1fd8614: test   al,al
    0x1fd8616: jne    1fd872b
    0x1fd861c: lea    rdi,[rsp+0x8]
    0x1fd8621: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x1fd8626: mov    rdi,QWORD PTR [r13+0x98]
    0x1fd862d: mov    rax,QWORD PTR [rdi]
    0x1fd8630: call   QWORD PTR [rax+0x30]
    0x1fd8633: mov    rcx,rax
    0x1fd8636: lea    rsi,[rip+0xe24507]        # 2dfcb44 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x374>
    0x1fd863d: lea    rdi,[rsp+0x8]
    0x1fd8642: xor    eax,eax
    0x1fd8644: mov    rdx,rcx
    0x1fd8647: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x1fd864c: mov    rdi,r15
    0x1fd864f: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x1fd8654: mov    r14,rax
    0x1fd8657: xor    esi,esi
    0x1fd8659: mov    rdi,rbx
    0x1fd865c: call   1f5ace0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x1fd8661: mov    rdi,rax
    0x1fd8664: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x1fd8669: lea    rdi,[rsp+0x10]
    0x1fd866e: mov    rsi,rax
    0x1fd8671: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x1fd8676: lea    rdi,[rsp+0x8]
    0x1fd867b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x1fd8680: lea    rdi,[rsp+0x18]
    0x1fd8685: mov    rsi,rax
    0x1fd8688: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x1fd868d: lea    rsi,[rsp+0x10]
    0x1fd8692: lea    rdx,[rsp+0x18]
    0x1fd8697: xor    ecx,ecx
    0x1fd8699: xor    r8d,r8d
    0x1fd869c: mov    rdi,r14
    0x1fd869f: call   1f58360 <GameCore::AI::BehaviorTree::Manager::CreateBehaviorTree(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::BehaviorTree*, char const*)@plt>
    0x1fd86a4: mov    rbx,rax
    0x1fd86a7: lea    rdi,[rsp+0x18]
    0x1fd86ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fd86b1: lea    rdi,[rsp+0x10]
    0x1fd86b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fd86bb: test   rbx,rbx
    0x1fd86be: je     1fd8721
    0x1fd86c0: mov    edx,0x2
    0x1fd86c5: mov    rdi,rbx
    0x1fd86c8: mov    rsi,r15
    0x1fd86cb: call   1ecda90 <GameCore::AI::BehaviorTree::BehaviorTree::AddToAiControl(GameCore::Player::Instance&, GameCore::AI::Control::ControlPriority)@plt>
    0x1fd86d0: mov    rdi,rbx
    0x1fd86d3: call   1e6dd90 <GameCore::AI::BehaviorTree::BehaviorTree::GetTreeId() const@plt>
    0x1fd86d8: mov    r14d,eax
    0x1fd86db: lea    rdi,[r13+0x428]
    0x1fd86e2: call   1eb66f0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fd86e7: xor    esi,esi
    0x1fd86e9: mov    rdi,rax
    0x1fd86ec: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fd86f1: mov    DWORD PTR [rax],r14d
    0x1fd86f4: mov    rdi,r15
    0x1fd86f7: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x1fd86fc: mov    r14,rax
    0x1fd86ff: mov    rdi,QWORD PTR [r13+0x98]
    0x1fd8706: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x1fd870b: mov    ebp,eax
    0x1fd870d: mov    rdi,rbx
    0x1fd8710: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x1fd8715: mov    rdi,r14
    0x1fd8718: mov    esi,ebp
    0x1fd871a: mov    edx,eax
    0x1fd871c: call   1e01a80 <GameCore::AI::Control::Manager::AssignCity(unsigned int, unsigned int) const@plt>
    0x1fd8721: lea    rdi,[rsp+0x8]
    0x1fd8726: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fd872b: lea    rdi,[rsp+0x20]
    0x1fd8730: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fd8735: add    rsp,0x98
    0x1fd873c: pop    rbx
    0x1fd873d: pop    r12
    0x1fd873f: pop    r13
    0x1fd8741: pop    r14
    0x1fd8743: pop    r15
    0x1fd8745: pop    rbp
    0x1fd8746: ret
    0x1fd8747: mov    rbx,rax
    0x1fd874a: lea    rdi,[rsp+0x18]
    0x1fd874f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fd8754: jmp    1fd878e
    0x1fd8756: jmp    1fd878b
    0x1fd8758: mov    rbx,rax
    0x1fd875b: jmp    1fd8798
    0x1fd875d: jmp    1fd87a4
    0x1fd875f: jmp    1fd878b
    0x1fd8761: mov    rbx,rax
    0x1fd8764: jmp    1fd8798
    0x1fd8766: jmp    1fd87a4
    0x1fd8768: mov    rbx,rax
    0x1fd876b: jmp    1fd8798
    0x1fd876d: mov    rbx,rax
    0x1fd8770: lea    rdi,[rsp+0x60]
    0x1fd8775: call   1e87670 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::~function()@plt>
    0x1fd877a: jmp    1fd87a7
    0x1fd877c: jmp    1fd87a4
    0x1fd877e: jmp    1fd87a4
    0x1fd8780: mov    rbx,rax
    0x1fd8783: jmp    1fd8798
    0x1fd8785: jmp    1fd87a4
    0x1fd8787: jmp    1fd87a4
    0x1fd8789: jmp    1fd87a4
    0x1fd878b: mov    rbx,rax
    0x1fd878e: lea    rdi,[rsp+0x10]
    0x1fd8793: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fd8798: lea    rdi,[rsp+0x8]
    0x1fd879d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fd87a2: jmp    1fd87a7
    0x1fd87a4: mov    rbx,rax
    0x1fd87a7: lea    rdi,[rsp+0x20]
    0x1fd87ac: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fd87b1: mov    rdi,rbx
    0x1fd87b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fd82e0);
}

// XP2 pending 0x1fd8a70
GameCore::FixedPoint CityBuild::YieldAdvantage(GameCore::YieldTypes yield, bool fullPotential) const {
    /* XP2 assembly
    0x1fd8a70: push   rbp
    0x1fd8a71: push   r15
    0x1fd8a73: push   r14
    0x1fd8a75: push   r13
    0x1fd8a77: push   r12
    0x1fd8a79: push   rbx
    0x1fd8a7a: sub    rsp,0x58
    0x1fd8a7e: mov    ebx,ecx
    0x1fd8a80: mov    r13d,edx
    0x1fd8a83: mov    r15,rsi
    0x1fd8a86: mov    QWORD PTR [rsp+0x30],rdi
    0x1fd8a8b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fd8a90: mov    rdi,rax
    0x1fd8a93: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fd8a98: mov    r14,rax
    0x1fd8a9b: mov    ebp,0x6
    0x1fd8aa0: test   ebx,ebx
    0x1fd8aa2: je     1fd8aab
    0x1fd8aa4: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x1fd8aa9: mov    ebp,eax
    0x1fd8aab: test   bl,bl
    0x1fd8aad: mov    DWORD PTR [rsp+0x2c],ebx
    0x1fd8ab1: mov    rbx,r15
    0x1fd8ab4: jne    1fd8ac0
    0x1fd8ab6: movss  xmm0,DWORD PTR [rip+0xe23892]        # 2dfc350 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa0>
    0x1fd8abe: jmp    1fd8ac8
    0x1fd8ac0: movss  xmm0,DWORD PTR [rip+0xe23884]        # 2dfc34c <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x9c>
    0x1fd8ac8: lea    rdi,[rsp+0x28]
    0x1fd8acd: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x1fd8ad2: lea    r15,[rsp+0x50]
    0x1fd8ad7: mov    rdi,r15
    0x1fd8ada: mov    rsi,r14
    0x1fd8add: mov    edx,r13d
    0x1fd8ae0: call   1f78370 <GameCore::AI::GlobalAi::GetAverageYield(GameCore::YieldTypes) const@plt>
    0x1fd8ae5: lea    r12,[rsp+0x10]
    0x1fd8aea: mov    rdi,r12
    0x1fd8aed: mov    esi,ebp
    0x1fd8aef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd8af4: lea    rdi,[rsp+0x18]
    0x1fd8af9: mov    rsi,r15
    0x1fd8afc: mov    rdx,r12
    0x1fd8aff: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fd8b04: lea    rbp,[rsp+0x48]
    0x1fd8b09: mov    rdi,rbp
    0x1fd8b0c: mov    rsi,r14
    0x1fd8b0f: mov    edx,r13d
    0x1fd8b12: call   1f68c90 <GameCore::AI::GlobalAi::GetAverageYieldError(GameCore::YieldTypes) const@plt>
    0x1fd8b17: lea    rdi,[rsp+0x10]
    0x1fd8b1c: mov    rsi,rbp
    0x1fd8b1f: lea    rdx,[rsp+0x28]
    0x1fd8b24: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fd8b29: mov    r12,rbx
    0x1fd8b2c: mov    rdi,QWORD PTR [r12+0x98]
    0x1fd8b34: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd8b39: mov    edi,eax
    0x1fd8b3b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fd8b40: mov    rdi,rax
    0x1fd8b43: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x1fd8b48: mov    rdi,rax
    0x1fd8b4b: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x1fd8b50: mov    rbp,rax
    0x1fd8b53: mov    rdi,rbp
    0x1fd8b56: call   1f6f210 <GameCore::AI::CivKnowledge::NumKnownCities() const@plt>
    0x1fd8b5b: mov    ebx,eax
    0x1fd8b5d: mov    rdi,r14
    0x1fd8b60: call   1f23370 <GameCore::AI::GlobalAi::GetNumStartingCities() const@plt>
    0x1fd8b65: cmp    ebx,eax
    0x1fd8b67: jb     1fd8ba9
    0x1fd8b69: lea    rbx,[rsp+0x8]
    0x1fd8b6e: mov    rdi,rbx
    0x1fd8b71: mov    rsi,rbp
    0x1fd8b74: mov    edx,r13d
    0x1fd8b77: call   1ea2db0 <GameCore::AI::CivKnowledge::GetAverageYield(GameCore::YieldTypes) const@plt>
    0x1fd8b7c: lea    rdi,[rsp+0x18]
    0x1fd8b81: mov    rsi,rbx
    0x1fd8b84: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd8b89: lea    rbx,[rsp+0x8]
    0x1fd8b8e: mov    rdi,rbx
    0x1fd8b91: mov    rsi,rbp
    0x1fd8b94: mov    edx,r13d
    0x1fd8b97: call   1e76b60 <GameCore::AI::CivKnowledge::GetYieldError(GameCore::YieldTypes) const@plt>
    0x1fd8b9c: lea    rdi,[rsp+0x10]
    0x1fd8ba1: mov    rsi,rbx
    0x1fd8ba4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd8ba9: mov    rsi,QWORD PTR [r12+0x98]
    0x1fd8bb1: lea    r14,[rsp+0x40]
    0x1fd8bb6: mov    rdi,r14
    0x1fd8bb9: mov    edx,r13d
    0x1fd8bbc: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x1fd8bc1: movzx  eax,BYTE PTR [rsp+0x2c]
    0x1fd8bc6: lea    rax,[rax+rax*2]
    0x1fd8bca: lea    rbx,[r12+rax*8]
    0x1fd8bce: add    rbx,0x668
    0x1fd8bd5: movsxd rbp,r13d
    0x1fd8bd8: mov    rdi,rbx
    0x1fd8bdb: mov    rsi,rbp
    0x1fd8bde: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fd8be3: mov    esi,DWORD PTR [rax]
    0x1fd8be5: lea    r15,[rsp+0x20]
    0x1fd8bea: mov    rdi,r15
    0x1fd8bed: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd8bf2: mov    rdi,r14
    0x1fd8bf5: mov    rsi,r15
    0x1fd8bf8: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fd8bfd: test   al,al
    0x1fd8bff: je     1fd8c18
    0x1fd8c01: mov    rsi,QWORD PTR [r12+0x98]
    0x1fd8c09: lea    rdi,[rsp+0x8]
    0x1fd8c0e: mov    edx,r13d
    0x1fd8c11: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x1fd8c16: jmp    1fd8c2f
    0x1fd8c18: mov    rdi,rbx
    0x1fd8c1b: mov    rsi,rbp
    0x1fd8c1e: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fd8c23: mov    esi,DWORD PTR [rax]
    0x1fd8c25: lea    rdi,[rsp+0x8]
    0x1fd8c2a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd8c2f: mov    rbp,QWORD PTR [rsp+0x30]
    0x1fd8c34: lea    rbx,[rsp+0x20]
    0x1fd8c39: xorps  xmm0,xmm0
    0x1fd8c3c: mov    rdi,rbx
    0x1fd8c3f: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x1fd8c44: lea    rdi,[rsp+0x10]
    0x1fd8c49: mov    rsi,rbx
    0x1fd8c4c: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fd8c51: test   al,al
    0x1fd8c53: je     1fd8c7e
    0x1fd8c55: lea    rbx,[rsp+0x38]
    0x1fd8c5a: lea    rsi,[rsp+0x8]
    0x1fd8c5f: lea    rdx,[rsp+0x18]
    0x1fd8c64: mov    rdi,rbx
    0x1fd8c67: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x1fd8c6c: lea    rdx,[rsp+0x10]
    0x1fd8c71: mov    rdi,rbp
    0x1fd8c74: mov    rsi,rbx
    0x1fd8c77: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x1fd8c7c: jmp    1fd8c90
    0x1fd8c7e: lea    rsi,[rsp+0x8]
    0x1fd8c83: lea    rdx,[rsp+0x18]
    0x1fd8c88: mov    rdi,rbp
    0x1fd8c8b: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x1fd8c90: mov    rax,rbp
    0x1fd8c93: add    rsp,0x58
    0x1fd8c97: pop    rbx
    0x1fd8c98: pop    r12
    0x1fd8c9a: pop    r13
    0x1fd8c9c: pop    r14
    0x1fd8c9e: pop    r15
    0x1fd8ca0: pop    rbp
    0x1fd8ca1: ret
    */
    xp2::unimplemented(0x1fd8a70);
}

// XP2 pending 0x1fd8e00
void CityBuild::AnalyzeTerrain() {
    /* XP2 assembly
    0x1fd8e00: push   rbp
    0x1fd8e01: push   r15
    0x1fd8e03: push   r14
    0x1fd8e05: push   r13
    0x1fd8e07: push   r12
    0x1fd8e09: push   rbx
    0x1fd8e0a: sub    rsp,0x48
    0x1fd8e0e: mov    r12,rdi
    0x1fd8e11: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x1fd8e16: mov    rdi,QWORD PTR [r12+0x98]
    0x1fd8e1e: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd8e23: mov    edi,eax
    0x1fd8e25: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fd8e2a: mov    QWORD PTR [rsp+0x28],rax
    0x1fd8e2f: lea    rbx,[rsp+0x18]
    0x1fd8e34: mov    rdi,rbx
    0x1fd8e37: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1fd8e3c: lea    rdi,[r12+0x218]
    0x1fd8e44: mov    QWORD PTR [rsp+0x30],rdi
    0x1fd8e49: mov    rsi,rbx
    0x1fd8e4c: call   1e93aa0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>::operator=(GameCore::PlotCoord&&)@plt>
    0x1fd8e51: mov    DWORD PTR [rsp+0x18],0xffffffff
    0x1fd8e59: lea    rdi,[r12+0x248]
    0x1fd8e61: lea    rsi,[rsp+0x18]
    0x1fd8e66: mov    QWORD PTR [rsp+0x38],rdi
    0x1fd8e6b: call   1fb0510 <FAutoVariable<GameCore::ImprovementTypes, GameCore::AI::CityBuild>::operator=(GameCore::ImprovementTypes&&)@plt>
    0x1fd8e70: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1fd8e75: mov    rdi,rax
    0x1fd8e78: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x1fd8e7d: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x1fd8e82: mov    rsi,QWORD PTR [rip+0x1b334ff]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd8e89: lea    rdi,[rsp+0x18]
    0x1fd8e8e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fd8e93: lea    rbp,[r12+0x4d0]
    0x1fd8e9b: mov    rdi,rbp
    0x1fd8e9e: call   1efd3c0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fd8ea3: mov    rbx,rax
    0x1fd8ea6: mov    rdi,rbp
    0x1fd8ea9: call   1f8db20 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fd8eae: mov    r15,rax
    0x1fd8eb1: cmp    rbx,r15
    0x1fd8eb4: je     1fd904d
    0x1fd8eba: mov    DWORD PTR [rsp+0x14],0x0
    0x1fd8ec2: lea    rbp,[rsp+0x40]
    0x1fd8ec7: lea    r13,[rsp+0x10]
    0x1fd8ecc: mov    QWORD PTR [rsp+0x20],r12
    0x1fd8ed1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd8ee0: mov    rdi,rbx
    0x1fd8ee3: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fd8ee8: cmp    BYTE PTR [rax+0x5a],0x0
    0x1fd8eec: je     1fd9040
    0x1fd8ef2: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x1fd8efa: mov    BYTE PTR [rsp+0xf],0x0
    0x1fd8eff: mov    rdi,rbp
    0x1fd8f02: mov    rsi,rbx
    0x1fd8f05: mov    rcx,r13
    0x1fd8f08: lea    r8,[rsp+0xf]
    0x1fd8f0d: call   1e74a50 <GameCore::AI::CityPlotEvaluation::BestNetPresentValue(int, GameCore::ImprovementTypes&, bool&) const@plt>
    0x1fd8f12: mov    rdi,rbx
    0x1fd8f15: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fd8f1a: mov    rsi,QWORD PTR [rax+0x48]
    0x1fd8f1e: mov    rdi,r12
    0x1fd8f21: call   1e29770 <GameCore::AI::CityBuild::IsValidReservation(GameCore::AI::CityPlotReservationInfo const&) const@plt>
    0x1fd8f26: test   al,al
    0x1fd8f28: jne    1fd9040
    0x1fd8f2e: mov    rdi,rbp
    0x1fd8f31: lea    rsi,[rsp+0x18]
    0x1fd8f36: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fd8f3b: test   al,al
    0x1fd8f3d: je     1fd8f4b
    0x1fd8f3f: cmp    DWORD PTR [rsp+0x10],0xffffffff
    0x1fd8f44: jne    1fd8f61
    0x1fd8f46: jmp    1fd8ff7
    0x1fd8f4b: test   BYTE PTR [rsp+0x14],0x1
    0x1fd8f50: jne    1fd9040
    0x1fd8f56: cmp    DWORD PTR [rsp+0x10],0xffffffff
    0x1fd8f5b: je     1fd9040
    0x1fd8f61: mov    r13,rbp
    0x1fd8f64: mov    rbp,QWORD PTR [rsp+0x28]
    0x1fd8f69: mov    rdi,rbp
    0x1fd8f6c: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x1fd8f71: mov    esi,DWORD PTR [rsp+0x10]
    0x1fd8f75: mov    rdi,rax
    0x1fd8f78: call   1e12310 <GameCore::Player::Techs::HasTechFor(GameCore::ImprovementTypes) const@plt>
    0x1fd8f7d: mov    r12d,eax
    0x1fd8f80: mov    rdi,rbp
    0x1fd8f83: mov    ebp,DWORD PTR [rsp+0x14]
    0x1fd8f87: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x1fd8f8c: mov    esi,DWORD PTR [rsp+0x10]
    0x1fd8f90: mov    rdi,rax
    0x1fd8f93: call   1e1dc50 <GameCore::Player::Culture::HasCivicsFor(GameCore::ImprovementTypes) const@plt>
    0x1fd8f98: mov    r14d,eax
    0x1fd8f9b: and    r14b,r12b
    0x1fd8f9e: test   bpl,0x1
    0x1fd8fa2: je     1fd8fbb
    0x1fd8fa4: test   r14b,r14b
    0x1fd8fa7: jne    1fd8fbb
    0x1fd8fa9: mov    rbp,r13
    0x1fd8fac: mov    r12,QWORD PTR [rsp+0x20]
    0x1fd8fb1: lea    r13,[rsp+0x10]
    0x1fd8fb6: jmp    1fd9040
    0x1fd8fbb: mov    r12d,DWORD PTR [rsp+0x10]
    0x1fd8fc0: mov    rdi,QWORD PTR [rsp+0x28]
    0x1fd8fc5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x1fd8fca: mov    rcx,QWORD PTR [rip+0x1b3b97f]        # 3b14950 <GameCore::UNIT_BUILDER-0xebe2c>
    0x1fd8fd1: mov    edx,DWORD PTR [rcx]
    0x1fd8fd3: xor    ecx,ecx
    0x1fd8fd5: mov    edi,r12d
    0x1fd8fd8: mov    esi,eax
    0x1fd8fda: call   1f64700 <GameCore::Map::Improvement::Builder::CanBuildImprovement(GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::UnitTypes, bool)@plt>
    0x1fd8fdf: test   al,al
    0x1fd8fe1: mov    rbp,r13
    0x1fd8fe4: mov    r12,QWORD PTR [rsp+0x20]
    0x1fd8fe9: lea    r13,[rsp+0x10]
    0x1fd8fee: je     1fd9040
    0x1fd8ff0: mov    eax,r14d
    0x1fd8ff3: mov    DWORD PTR [rsp+0x14],eax
    0x1fd8ff7: lea    rdi,[rsp+0x18]
    0x1fd8ffc: mov    rsi,rbp
    0x1fd8fff: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd9004: mov    rdi,QWORD PTR [rsp+0x38]
    0x1fd9009: mov    rsi,r13
    0x1fd900c: call   1e0bba0 <void CopyAssignment<GameCore::ImprovementTypes, FAutoVariable<GameCore::ImprovementTypes, GameCore::AI::CityBuild> >(FAutoVariable<GameCore::ImprovementTypes, GameCore::AI::CityBuild>&, GameCore::ImprovementTypes const&)@plt>
    0x1fd9011: cmp    BYTE PTR [rsp+0xf],0x0
    0x1fd9016: jne    1fd901f
    0x1fd9018: cmp    DWORD PTR [rsp+0x10],0xffffffff
    0x1fd901d: je     1fd9040
    0x1fd901f: mov    rdi,rbx
    0x1fd9022: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fd9027: lea    rsi,[rax+0x8]
    0x1fd902b: mov    rdi,QWORD PTR [rsp+0x30]
    0x1fd9030: call   1e80bf0 <void CopyAssignment<GameCore::PlotCoord, FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild> >(FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>&, GameCore::PlotCoord const&)@plt>
    0x1fd9035: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd9040: add    rbx,0x78
    0x1fd9044: cmp    r15,rbx
    0x1fd9047: jne    1fd8ee0
    0x1fd904d: add    rsp,0x48
    0x1fd9051: pop    rbx
    0x1fd9052: pop    r12
    0x1fd9054: pop    r13
    0x1fd9056: pop    r14
    0x1fd9058: pop    r15
    0x1fd905a: pop    rbp
    0x1fd905b: ret
    */
    xp2::unimplemented(0x1fd8e00);
}

// XP2 pending 0x1fd9060
void CityBuild::LogAnalyzedPlots() {
    /* XP2 assembly
    0x1fd9060: push   rbp
    0x1fd9061: push   r15
    0x1fd9063: push   r14
    0x1fd9065: push   r13
    0x1fd9067: push   r12
    0x1fd9069: push   rbx
    0x1fd906a: sub    rsp,0x48
    0x1fd906e: mov    r15,rdi
    0x1fd9071: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x1fd9076: mov    rcx,QWORD PTR [rax]
    0x1fd9079: mov    esi,0xcbf885ac
    0x1fd907e: mov    rdi,rax
    0x1fd9081: call   QWORD PTR [rcx+0x48]
    0x1fd9084: mov    r13,rax
    0x1fd9087: test   r13,r13
    0x1fd908a: je     1fd954d
    0x1fd9090: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fd9095: mov    rdi,rax
    0x1fd9098: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x1fd909d: mov    DWORD PTR [rsp+0x1c],eax
    0x1fd90a1: mov    rdi,QWORD PTR [r15+0x98]
    0x1fd90a8: mov    rax,QWORD PTR [rdi]
    0x1fd90ab: call   QWORD PTR [rax+0x30]
    0x1fd90ae: mov    r14,rax
    0x1fd90b1: mov    rcx,QWORD PTR [r13+0x0]
    0x1fd90b5: lea    rsi,[rip+0xe23b88]        # 2dfcc44 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x474>
    0x1fd90bc: xor    eax,eax
    0x1fd90be: mov    rdi,r13
    0x1fd90c1: call   QWORD PTR [rcx+0x10]
    0x1fd90c4: mov    rax,QWORD PTR [r13+0x0]
    0x1fd90c8: mov    rbp,QWORD PTR [rax+0x10]
    0x1fd90cc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fd90d1: mov    rdi,rax
    0x1fd90d4: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x1fd90d9: mov    ebx,eax
    0x1fd90db: mov    rdi,QWORD PTR [r15+0x98]
    0x1fd90e2: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd90e7: mov    ecx,eax
    0x1fd90e9: lea    rsi,[rip+0xe23b63]        # 2dfcc53 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x483>
    0x1fd90f0: xor    eax,eax
    0x1fd90f2: mov    rdi,r13
    0x1fd90f5: mov    edx,ebx
    0x1fd90f7: mov    r8,r14
    0x1fd90fa: call   rbp
    0x1fd90fc: lea    rbx,[r15+0x4d0]
    0x1fd9103: mov    rdi,rbx
    0x1fd9106: call   1efd3c0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fd910b: mov    rbp,rax
    0x1fd910e: mov    rdi,rbx
    0x1fd9111: call   1f8db20 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fd9116: mov    rbx,rax
    0x1fd9119: cmp    rbp,rbx
    0x1fd911c: je     1fd954d
    0x1fd9122: lea    r14,[rip+0xe23b65]        # 2dfcc8e <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4be>
    0x1fd9129: mov    rdi,rbp
    0x1fd912c: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fd9131: mov    r12,rax
    0x1fd9134: lea    rdi,[r12+0x8]
    0x1fd9139: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x1fd913e: test   al,al
    0x1fd9140: je     1fd9540
    0x1fd9146: mov    QWORD PTR [rsp+0x28],rbx
    0x1fd914b: mov    QWORD PTR [rsp+0x30],rbp
    0x1fd9150: mov    rcx,r15
    0x1fd9153: mov    r15,r13
    0x1fd9156: mov    rax,QWORD PTR [r13+0x0]
    0x1fd915a: mov    rax,QWORD PTR [rax+0x10]
    0x1fd915e: mov    QWORD PTR [rsp+0x40],rax
    0x1fd9163: mov    QWORD PTR [rsp+0x38],rcx
    0x1fd9168: mov    rdi,QWORD PTR [rcx+0x98]
    0x1fd916f: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd9174: mov    DWORD PTR [rsp+0x18],eax
    0x1fd9178: mov    eax,DWORD PTR [r12+0x8]
    0x1fd917d: mov    DWORD PTR [rsp+0x14],eax
    0x1fd9181: mov    eax,DWORD PTR [r12+0xc]
    0x1fd9186: mov    DWORD PTR [rsp+0x10],eax
    0x1fd918a: cmp    BYTE PTR [r12+0x5a],0x0
    0x1fd9190: lea    r13,[rip+0xec71c7]        # 2ea035e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xac2e>
    0x1fd9197: cmove  r13,r14
    0x1fd919b: cmp    BYTE PTR [r12+0x5b],0x0
    0x1fd91a1: lea    r14,[rip+0xe23aee]        # 2dfcc96 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4c6>
    0x1fd91a8: lea    rax,[rip+0xe23aee]        # 2dfcc9d <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4cd>
    0x1fd91af: cmove  r14,rax
    0x1fd91b3: cmp    DWORD PTR [r12+0x4],0xffffffff
    0x1fd91b9: lea    rbp,[rip+0xe23ae6]        # 2dfcca6 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4d6>
    0x1fd91c0: je     1fd91df
    0x1fd91c2: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x1fd91c7: mov    esi,DWORD PTR [r12+0x4]
    0x1fd91cc: mov    rdi,rax
    0x1fd91cf: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x1fd91d4: mov    rdi,rax
    0x1fd91d7: call   1e34400 <GameCore::Definition::Feature::GetFeatureType() const@plt>
    0x1fd91dc: mov    rbp,rax
    0x1fd91df: cmp    DWORD PTR [r12],0xffffffff
    0x1fd91e4: lea    rbx,[rip+0xe23ac6]        # 2dfccb1 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4e1>
    0x1fd91eb: je     1fd9209
    0x1fd91ed: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x1fd91f2: mov    esi,DWORD PTR [r12]
    0x1fd91f6: mov    rdi,rax
    0x1fd91f9: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x1fd91fe: mov    rdi,rax
    0x1fd9201: call   1f7d910 <GameCore::Definition::Resource::GetResourceType() const@plt>
    0x1fd9206: mov    rbx,rax
    0x1fd9209: mov    eax,0x0
    0x1fd920e: mov    rdi,r15
    0x1fd9211: lea    rsi,[rip+0xe23a59]        # 2dfcc71 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4a1>
    0x1fd9218: mov    edx,DWORD PTR [rsp+0x1c]
    0x1fd921c: mov    ecx,DWORD PTR [rsp+0x18]
    0x1fd9220: mov    r8d,DWORD PTR [rsp+0x14]
    0x1fd9225: mov    r9d,DWORD PTR [rsp+0x10]
    0x1fd922a: push   rbx
    0x1fd922b: push   rbp
    0x1fd922c: push   r14
    0x1fd922e: push   r13
    0x1fd9230: call   QWORD PTR [rsp+0x60]
    0x1fd9234: add    rsp,0x20
    0x1fd9238: lea    rdi,[rsp+0x20]
    0x1fd923d: lea    rsi,[rip+0xe23b0e]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x1fd9244: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x1fd9249: lea    rdi,[rsp+0x8]
    0x1fd924e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x1fd9253: xor    ebx,ebx
    0x1fd9255: xor    ebp,ebp
    0x1fd9257: mov    r13,r15
    0x1fd925a: lea    r14,[rip+0xe23a2d]        # 2dfcc8e <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4be>
    0x1fd9261: lea    r15,[rsp+0x20]
    0x1fd9266: jmp    1fd9278
    0x1fd9268: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fd9270: add    rbp,0x1
    0x1fd9274: add    rbx,0x4
    0x1fd9278: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1fd927d: mov    rdi,rax
    0x1fd9280: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x1fd9285: mov    eax,eax
    0x1fd9287: cmp    rbp,rax
    0x1fd928a: jae    1fd92bf
    0x1fd928c: mov    rdi,QWORD PTR [r12+0x20]
    0x1fd9291: add    rdi,rbx
    0x1fd9294: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1fd9299: cvtss2sd xmm0,xmm0
    0x1fd929d: mov    al,0x1
    0x1fd929f: lea    rdi,[rsp+0x8]
    0x1fd92a4: lea    rsi,[rip+0xe23a12]        # 2dfccbd <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4ed>
    0x1fd92ab: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x1fd92b0: mov    rdi,r15
    0x1fd92b3: lea    rsi,[rsp+0x8]
    0x1fd92b8: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x1fd92bd: jmp    1fd9270
    0x1fd92bf: mov    rax,QWORD PTR [r13+0x0]
    0x1fd92c3: mov    rbx,QWORD PTR [rax+0x10]
    0x1fd92c7: mov    rdi,r15
    0x1fd92ca: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x1fd92cf: mov    rcx,rax
    0x1fd92d2: xor    eax,eax
    0x1fd92d4: mov    rdi,r13
    0x1fd92d7: lea    rsi,[rip+0xe239e7]        # 2dfccc5 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4f5>
    0x1fd92de: mov    rdx,rcx
    0x1fd92e1: call   rbx
    0x1fd92e3: mov    rdi,r15
    0x1fd92e6: lea    rsi,[rip+0xe23a65]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x1fd92ed: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x1fd92f2: xor    ebx,ebx
    0x1fd92f4: xor    ebp,ebp
    0x1fd92f6: jmp    1fd9308
    0x1fd92f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fd9300: add    rbp,0x1
    0x1fd9304: add    rbx,0x4
    0x1fd9308: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x1fd930d: mov    rdi,rax
    0x1fd9310: call   1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x1fd9315: mov    eax,eax
    0x1fd9317: cmp    rbp,rax
    0x1fd931a: jae    1fd934f
    0x1fd931c: mov    rdi,QWORD PTR [r12+0x30]
    0x1fd9321: add    rdi,rbx
    0x1fd9324: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1fd9329: cvtss2sd xmm0,xmm0
    0x1fd932d: mov    al,0x1
    0x1fd932f: lea    rdi,[rsp+0x8]
    0x1fd9334: lea    rsi,[rip+0xe23982]        # 2dfccbd <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4ed>
    0x1fd933b: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x1fd9340: mov    rdi,r15
    0x1fd9343: lea    rsi,[rsp+0x8]
    0x1fd9348: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x1fd934d: jmp    1fd9300
    0x1fd934f: mov    rax,QWORD PTR [r13+0x0]
    0x1fd9353: mov    rbx,QWORD PTR [rax+0x10]
    0x1fd9357: mov    rdi,r15
    0x1fd935a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x1fd935f: mov    rcx,rax
    0x1fd9362: xor    eax,eax
    0x1fd9364: mov    rdi,r13
    0x1fd9367: lea    rsi,[rip+0xe2396a]        # 2dfccd8 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x508>
    0x1fd936e: mov    rdx,rcx
    0x1fd9371: call   rbx
    0x1fd9373: mov    rdi,r15
    0x1fd9376: lea    rsi,[rip+0xe239d5]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x1fd937d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x1fd9382: xor    ebx,ebx
    0x1fd9384: xor    ebp,ebp
    0x1fd9386: jmp    1fd9390
    0x1fd9388: add    rbp,0x1
    0x1fd938c: add    rbx,0x4
    0x1fd9390: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fd9395: mov    rdi,rax
    0x1fd9398: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1fd939d: mov    eax,eax
    0x1fd939f: cmp    rbp,rax
    0x1fd93a2: jae    1fd93d7
    0x1fd93a4: mov    rdi,QWORD PTR [r12+0x28]
    0x1fd93a9: add    rdi,rbx
    0x1fd93ac: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1fd93b1: cvtss2sd xmm0,xmm0
    0x1fd93b5: mov    al,0x1
    0x1fd93b7: lea    rdi,[rsp+0x8]
    0x1fd93bc: lea    rsi,[rip+0xe238fa]        # 2dfccbd <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4ed>
    0x1fd93c3: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x1fd93c8: mov    rdi,r15
    0x1fd93cb: lea    rsi,[rsp+0x8]
    0x1fd93d0: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x1fd93d5: jmp    1fd9388
    0x1fd93d7: mov    rax,QWORD PTR [r13+0x0]
    0x1fd93db: mov    rbx,QWORD PTR [rax+0x10]
    0x1fd93df: mov    rdi,r15
    0x1fd93e2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x1fd93e7: mov    rcx,rax
    0x1fd93ea: xor    eax,eax
    0x1fd93ec: mov    rdi,r13
    0x1fd93ef: lea    rsi,[rip+0xe238f8]        # 2dfccee <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x51e>
    0x1fd93f6: mov    rdx,rcx
    0x1fd93f9: call   rbx
    0x1fd93fb: mov    rdi,r15
    0x1fd93fe: lea    rsi,[rip+0xe2394d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x1fd9405: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x1fd940a: cmp    QWORD PTR [r12+0x40],0x0
    0x1fd9410: je     1fd948b
    0x1fd9412: xor    ebx,ebx
    0x1fd9414: xor    ebp,ebp
    0x1fd9416: jmp    1fd9420
    0x1fd9418: add    rbp,0x1
    0x1fd941c: add    rbx,0x4
    0x1fd9420: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fd9425: mov    rdi,rax
    0x1fd9428: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x1fd942d: mov    eax,eax
    0x1fd942f: cmp    rbp,rax
    0x1fd9432: jae    1fd9467
    0x1fd9434: mov    rdi,QWORD PTR [r12+0x40]
    0x1fd9439: add    rdi,rbx
    0x1fd943c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1fd9441: cvtss2sd xmm0,xmm0
    0x1fd9445: mov    al,0x1
    0x1fd9447: lea    rdi,[rsp+0x8]
    0x1fd944c: lea    rsi,[rip+0xe2386a]        # 2dfccbd <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4ed>
    0x1fd9453: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x1fd9458: mov    rdi,r15
    0x1fd945b: lea    rsi,[rsp+0x8]
    0x1fd9460: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x1fd9465: jmp    1fd9418
    0x1fd9467: mov    rax,QWORD PTR [r13+0x0]
    0x1fd946b: mov    rbx,QWORD PTR [rax+0x10]
    0x1fd946f: mov    rdi,r15
    0x1fd9472: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x1fd9477: mov    rcx,rax
    0x1fd947a: xor    eax,eax
    0x1fd947c: mov    rdi,r13
    0x1fd947f: lea    rsi,[rip+0xe2387b]        # 2dfcd01 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x531>
    0x1fd9486: mov    rdx,rcx
    0x1fd9489: call   rbx
    0x1fd948b: mov    rdi,r15
    0x1fd948e: lea    rsi,[rip+0xe238bd]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x1fd9495: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x1fd949a: cmp    QWORD PTR [r12+0x38],0x0
    0x1fd94a0: je     1fd951b
    0x1fd94a2: xor    ebx,ebx
    0x1fd94a4: xor    ebp,ebp
    0x1fd94a6: jmp    1fd94b0
    0x1fd94a8: add    rbp,0x1
    0x1fd94ac: add    rbx,0x4
    0x1fd94b0: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x1fd94b5: mov    rdi,rax
    0x1fd94b8: call   1eaffd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::GetCount() const@plt>
    0x1fd94bd: mov    eax,eax
    0x1fd94bf: cmp    rbp,rax
    0x1fd94c2: jae    1fd94f7
    0x1fd94c4: mov    rdi,QWORD PTR [r12+0x38]
    0x1fd94c9: add    rdi,rbx
    0x1fd94cc: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1fd94d1: cvtss2sd xmm0,xmm0
    0x1fd94d5: mov    al,0x1
    0x1fd94d7: lea    rdi,[rsp+0x8]
    0x1fd94dc: lea    rsi,[rip+0xe237da]        # 2dfccbd <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4ed>
    0x1fd94e3: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x1fd94e8: mov    rdi,r15
    0x1fd94eb: lea    rsi,[rsp+0x8]
    0x1fd94f0: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x1fd94f5: jmp    1fd94a8
    0x1fd94f7: mov    rax,QWORD PTR [r13+0x0]
    0x1fd94fb: mov    rbx,QWORD PTR [rax+0x10]
    0x1fd94ff: mov    rdi,r15
    0x1fd9502: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x1fd9507: mov    rcx,rax
    0x1fd950a: xor    eax,eax
    0x1fd950c: mov    rdi,r13
    0x1fd950f: lea    rsi,[rip+0xe237fa]        # 2dfcd10 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x540>
    0x1fd9516: mov    rdx,rcx
    0x1fd9519: call   rbx
    0x1fd951b: lea    rdi,[rsp+0x8]
    0x1fd9520: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fd9525: mov    rdi,r15
    0x1fd9528: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fd952d: mov    rbp,QWORD PTR [rsp+0x30]
    0x1fd9532: mov    rbx,QWORD PTR [rsp+0x28]
    0x1fd9537: mov    r15,QWORD PTR [rsp+0x38]
    0x1fd953c: nop    DWORD PTR [rax+0x0]
    0x1fd9540: add    rbp,0x78
    0x1fd9544: cmp    rbp,rbx
    0x1fd9547: jne    1fd9129
    0x1fd954d: add    rsp,0x48
    0x1fd9551: pop    rbx
    0x1fd9552: pop    r12
    0x1fd9554: pop    r13
    0x1fd9556: pop    r14
    0x1fd9558: pop    r15
    0x1fd955a: pop    rbp
    0x1fd955b: ret
    0x1fd955c: jmp    1fd956b
    0x1fd955e: jmp    1fd956b
    0x1fd9560: jmp    1fd956b
    0x1fd9562: jmp    1fd956b
    0x1fd9564: mov    rbx,rax
    0x1fd9567: jmp    1fd9578
    0x1fd9569: jmp    1fd956b
    0x1fd956b: mov    rbx,rax
    0x1fd956e: lea    rdi,[rsp+0x8]
    0x1fd9573: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fd9578: lea    rdi,[rsp+0x20]
    0x1fd957d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fd9582: mov    rdi,rbx
    0x1fd9585: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fd9060);
}

// XP2 pending 0x1fda8f0
void CityBuild::PostAutoArchiveCreate() {
    /* XP2 assembly
    0x1fda8f0: push   rbx
    0x1fda8f1: mov    rbx,rdi
    0x1fda8f4: call   1f60f40 <GameCore::AI::CityBuild::InitializeArchive()@plt>
    0x1fda8f9: mov    edi,DWORD PTR [rbx+0xc8]
    0x1fda8ff: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fda904: mov    rdi,rax
    0x1fda907: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fda90c: mov    esi,DWORD PTR [rbx+0xb0]
    0x1fda912: mov    rdi,rax
    0x1fda915: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x1fda91a: mov    QWORD PTR [rbx+0x98],rax
    0x1fda921: mov    rdi,rax
    0x1fda924: mov    rsi,rbx
    0x1fda927: pop    rbx
    0x1fda928: jmp    1f47ee0 <GameCore::City::Instance::SetCityBuildAI(GameCore::AI::CityBuild*)@plt>
    */
    xp2::unimplemented(0x1fda8f0);
}

// XP2 pending 0x1fdb870
void CityBuild::CalculateDefendersNeeded() {
    /* XP2 assembly
    0x1fdb870: push   rbp
    0x1fdb871: push   r15
    0x1fdb873: push   r14
    0x1fdb875: push   r13
    0x1fdb877: push   r12
    0x1fdb879: push   rbx
    0x1fdb87a: sub    rsp,0x48
    0x1fdb87e: mov    r15,rdi
    0x1fdb881: mov    rdi,QWORD PTR [r15+0x98]
    0x1fdb888: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fdb88d: mov    edi,eax
    0x1fdb88f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fdb894: mov    r14,rax
    0x1fdb897: lea    rbx,[rsp+0x40]
    0x1fdb89c: mov    esi,0x1
    0x1fdb8a1: mov    rdi,rbx
    0x1fdb8a4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdb8a9: mov    rax,QWORD PTR [rip+0x1b36be0]        # 3b12490 <GameCore::PSEUDOYIELD_STANDING_ARMY_NUMBER-0xee2dc>
    0x1fdb8b0: mov    edx,DWORD PTR [rax]
    0x1fdb8b2: lea    rdi,[rsp+0x20]
    0x1fdb8b7: mov    r8d,0xffffffff
    0x1fdb8bd: mov    rsi,rbx
    0x1fdb8c0: mov    rcx,r14
    0x1fdb8c3: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x1fdb8c8: mov    rdi,QWORD PTR [r15+0x98]
    0x1fdb8cf: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x1fdb8d4: cvtsi2ss xmm0,eax
    0x1fdb8d8: xorps  xmm1,xmm1
    0x1fdb8db: ucomiss xmm0,xmm1
    0x1fdb8de: jb     1fdb8e6
    0x1fdb8e0: sqrtss xmm0,xmm0
    0x1fdb8e4: jmp    1fdb8eb
    0x1fdb8e6: call   1e66db0 <sqrtf@plt>
    0x1fdb8eb: lea    rbx,[rsp+0x10]
    0x1fdb8f0: mov    rdi,rbx
    0x1fdb8f3: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x1fdb8f8: lea    rbp,[rsp+0x8]
    0x1fdb8fd: lea    rsi,[rsp+0x20]
    0x1fdb902: mov    rdi,rbp
    0x1fdb905: mov    rdx,rbx
    0x1fdb908: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fdb90d: mov    rdi,rbp
    0x1fdb910: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1fdb915: mov    DWORD PTR [rsp+0x28],eax
    0x1fdb919: lea    rdi,[r15+0x100]
    0x1fdb920: lea    rsi,[rsp+0x28]
    0x1fdb925: call   1e814d0 <FAutoVariable<int, GameCore::AI::CityBuild>::operator=(int&&)@plt>
    0x1fdb92a: lea    rdi,[rsp+0x28]
    0x1fdb92f: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fdb934: mov    rdi,r14
    0x1fdb937: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x1fdb93c: mov    rbx,rax
    0x1fdb93f: mov    rdi,rbx
    0x1fdb942: call   1f21ba0 <GameCore::Player::Units::begin()@plt>
    0x1fdb947: mov    QWORD PTR [rsp+0x8],rax
    0x1fdb94c: mov    rdi,rbx
    0x1fdb94f: call   1fb4c90 <GameCore::Player::Units::end()@plt>
    0x1fdb954: mov    QWORD PTR [rsp+0x10],rax
    0x1fdb959: lea    rdi,[rsp+0x8]
    0x1fdb95e: lea    rsi,[rsp+0x10]
    0x1fdb963: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x1fdb968: test   al,al
    0x1fdb96a: je     1fdba2b
    0x1fdb970: lea    rbp,[rsp+0x8]
    0x1fdb975: lea    rbx,[rsp+0x10]
    0x1fdb97a: nop    WORD PTR [rax+rax*1+0x0]
    0x1fdb980: mov    rdi,rbp
    0x1fdb983: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x1fdb988: mov    r13,rax
    0x1fdb98b: mov    rdi,r13
    0x1fdb98e: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x1fdb993: cmp    eax,0x4
    0x1fdb996: jne    1fdba10
    0x1fdb998: mov    rdi,r13
    0x1fdb99b: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x1fdb9a0: mov    r12d,eax
    0x1fdb9a3: mov    rdi,QWORD PTR [r15+0x98]
    0x1fdb9aa: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x1fdb9af: cmp    r12d,eax
    0x1fdb9b2: jne    1fdba10
    0x1fdb9b4: mov    rdi,r13
    0x1fdb9b7: call   1fb4090 <GameCore::Unit::Instance::GetParkCharges() const@plt>
    0x1fdb9bc: test   eax,eax
    0x1fdb9be: jle    1fdb9f0
    0x1fdb9c0: mov    rdi,r14
    0x1fdb9c3: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x1fdb9c8: mov    rdi,rax
    0x1fdb9cb: call   1e179e0 <GameCore::AI::CultureAi::GetBestParkSpot() const@plt>
    0x1fdb9d0: test   eax,eax
    0x1fdb9d2: js     1fdb9f0
    0x1fdb9d4: mov    esi,0x3
    0x1fdb9d9: mov    rdi,r13
    0x1fdb9dc: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x1fdb9e1: mov    esi,0xffffffff
    0x1fdb9e6: mov    rdi,r13
    0x1fdb9e9: call   1f321f0 <GameCore::Unit::Instance::SetBarbarianTribeIndex(int)@plt>
    0x1fdb9ee: jmp    1fdba10
    0x1fdb9f0: mov    QWORD PTR [rsp+0x18],r13
    0x1fdb9f5: lea    rdi,[rsp+0x28]
    0x1fdb9fa: lea    rsi,[rsp+0x18]
    0x1fdb9ff: call   1f56bb0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance*&&)@plt>
    0x1fdba04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdba10: mov    rdi,rbp
    0x1fdba13: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x1fdba18: mov    rdi,rbp
    0x1fdba1b: mov    rsi,rbx
    0x1fdba1e: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x1fdba23: test   al,al
    0x1fdba25: jne    1fdb980
    0x1fdba2b: lea    rbp,[rsp+0x28]
    0x1fdba30: mov    rdi,rbp
    0x1fdba33: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fdba38: mov    rbx,rax
    0x1fdba3b: mov    rdi,rbp
    0x1fdba3e: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fdba43: mov    r12,rax
    0x1fdba46: cmp    rbx,r12
    0x1fdba49: je     1fdba84
    0x1fdba4b: mov    rbp,rbx
    0x1fdba4e: add    rbp,0x8
    0x1fdba52: cmp    rbp,r12
    0x1fdba55: je     1fdba84
    0x1fdba57: nop    WORD PTR [rax+rax*1+0x0]
    0x1fdba60: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fdba64: mov    rsi,QWORD PTR [rbx]
    0x1fdba67: call   1fe0a90 <GameCore::AI::CityBuild::CalculateDefendersNeeded()::$_0::operator()(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*) const>
    0x1fdba6c: mov    r13,rbp
    0x1fdba6f: test   al,al
    0x1fdba71: jne    1fdba76
    0x1fdba73: mov    r13,rbx
    0x1fdba76: add    rbp,0x8
    0x1fdba7a: mov    rbx,r13
    0x1fdba7d: cmp    r12,rbp
    0x1fdba80: jne    1fdba60
    0x1fdba82: jmp    1fdba87
    0x1fdba84: mov    r13,rbx
    0x1fdba87: mov    rdi,r14
    0x1fdba8a: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x1fdba8f: mov    rbx,rax
    0x1fdba92: mov    rdi,rbx
    0x1fdba95: call   1f21ba0 <GameCore::Player::Units::begin()@plt>
    0x1fdba9a: mov    QWORD PTR [rsp+0x8],rax
    0x1fdba9f: mov    rdi,rbx
    0x1fdbaa2: call   1fb4c90 <GameCore::Player::Units::end()@plt>
    0x1fdbaa7: mov    QWORD PTR [rsp+0x10],rax
    0x1fdbaac: lea    rdi,[rsp+0x8]
    0x1fdbab1: lea    rsi,[rsp+0x10]
    0x1fdbab6: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x1fdbabb: test   al,al
    0x1fdbabd: je     1fdbd92
    0x1fdbac3: lea    rbx,[rsp+0x8]
    0x1fdbac8: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fdbad0: mov    rdi,rbx
    0x1fdbad3: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x1fdbad8: mov    r12,rax
    0x1fdbadb: mov    rdi,r12
    0x1fdbade: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x1fdbae3: cmp    eax,0x3
    0x1fdbae6: jne    1fdbbf0
    0x1fdbaec: mov    rdi,r12
    0x1fdbaef: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x1fdbaf4: cmp    eax,0xffffffff
    0x1fdbaf7: jne    1fdbd70
    0x1fdbafd: mov    rdi,r12
    0x1fdbb00: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x1fdbb05: cmp    eax,0x2
    0x1fdbb08: jne    1fdbc4a
    0x1fdbb0e: mov    rdi,r12
    0x1fdbb11: call   1fb4090 <GameCore::Unit::Instance::GetParkCharges() const@plt>
    0x1fdbb16: test   eax,eax
    0x1fdbb18: jle    1fdbb32
    0x1fdbb1a: mov    rdi,r14
    0x1fdbb1d: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x1fdbb22: mov    rdi,rax
    0x1fdbb25: call   1e179e0 <GameCore::AI::CultureAi::GetBestParkSpot() const@plt>
    0x1fdbb2a: test   eax,eax
    0x1fdbb2c: jns    1fdbd70
    0x1fdbb32: lea    rbx,[rsp+0x28]
    0x1fdbb37: mov    rdi,rbx
    0x1fdbb3a: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fdbb3f: cmp    eax,DWORD PTR [r15+0x110]
    0x1fdbb46: jge    1fdbc80
    0x1fdbb4c: mov    esi,0x4
    0x1fdbb51: mov    rdi,r12
    0x1fdbb54: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x1fdbb59: mov    rdi,QWORD PTR [r15+0x98]
    0x1fdbb60: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x1fdbb65: mov    rdi,r12
    0x1fdbb68: mov    esi,eax
    0x1fdbb6a: call   1f321f0 <GameCore::Unit::Instance::SetBarbarianTribeIndex(int)@plt>
    0x1fdbb6f: mov    QWORD PTR [rsp+0x18],r12
    0x1fdbb74: lea    rbx,[rsp+0x28]
    0x1fdbb79: mov    rdi,rbx
    0x1fdbb7c: lea    rsi,[rsp+0x18]
    0x1fdbb81: call   1f56bb0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance*&&)@plt>
    0x1fdbb86: mov    rdi,rbx
    0x1fdbb89: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fdbb8e: mov    rbp,rax
    0x1fdbb91: mov    rdi,rbx
    0x1fdbb94: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fdbb99: mov    r12,rax
    0x1fdbb9c: cmp    rbp,r12
    0x1fdbb9f: je     1fdbd5e
    0x1fdbba5: mov    rbx,rbp
    0x1fdbba8: add    rbx,0x8
    0x1fdbbac: cmp    rbx,r12
    0x1fdbbaf: je     1fdbd5e
    0x1fdbbb5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdbbc0: mov    rdi,QWORD PTR [rbx]
    0x1fdbbc3: mov    rsi,QWORD PTR [rbp+0x0]
    0x1fdbbc7: call   1fe0ac0 <GameCore::AI::CityBuild::CalculateDefendersNeeded()::$_1::operator()(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*) const>
    0x1fdbbcc: mov    r13,rbx
    0x1fdbbcf: test   al,al
    0x1fdbbd1: jne    1fdbbd6
    0x1fdbbd3: mov    r13,rbp
    0x1fdbbd6: add    rbx,0x8
    0x1fdbbda: mov    rbp,r13
    0x1fdbbdd: cmp    r12,rbx
    0x1fdbbe0: jne    1fdbbc0
    0x1fdbbe2: jmp    1fdbd70
    0x1fdbbe7: nop    WORD PTR [rax+rax*1+0x0]
    0x1fdbbf0: mov    rdi,r14
    0x1fdbbf3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x1fdbbf8: mov    rdi,rax
    0x1fdbbfb: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x1fdbc00: mov    ebx,eax
    0x1fdbc02: mov    rdi,r14
    0x1fdbc05: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fdbc0a: mov    rdi,rax
    0x1fdbc0d: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x1fdbc12: add    eax,eax
    0x1fdbc14: cmp    ebx,eax
    0x1fdbc16: jbe    1fdbd70
    0x1fdbc1c: mov    rdi,r12
    0x1fdbc1f: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x1fdbc24: cmp    eax,0x2
    0x1fdbc27: jne    1fdbd70
    0x1fdbc2d: mov    rdi,r12
    0x1fdbc30: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x1fdbc35: mov    edi,eax
    0x1fdbc37: call   1e81280 <GameCore::AI::UnitProduction::DefaultUnitAi(GameCore::UnitTypes)@plt>
    0x1fdbc3c: cmp    eax,0x3
    0x1fdbc3f: je     1fdbaec
    0x1fdbc45: jmp    1fdbd70
    0x1fdbc4a: mov    rdi,r12
    0x1fdbc4d: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x1fdbc52: test   eax,eax
    0x1fdbc54: jne    1fdbd70
    0x1fdbc5a: mov    rdi,QWORD PTR [r15+0x98]
    0x1fdbc61: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x1fdbc66: mov    esi,0xffffffff
    0x1fdbc6b: mov    rdi,rax
    0x1fdbc6e: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x1fdbc73: test   al,al
    0x1fdbc75: jne    1fdbb0e
    0x1fdbc7b: jmp    1fdbd70
    0x1fdbc80: mov    rdi,rbx
    0x1fdbc83: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fdbc88: cmp    r13,rax
    0x1fdbc8b: je     1fdbd70
    0x1fdbc91: mov    rdi,QWORD PTR [r13+0x0]
    0x1fdbc95: xor    esi,esi
    0x1fdbc97: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x1fdbc9c: mov    ebx,eax
    0x1fdbc9e: xor    esi,esi
    0x1fdbca0: mov    rdi,r12
    0x1fdbca3: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x1fdbca8: cmp    ebx,eax
    0x1fdbcaa: jge    1fdbd70
    0x1fdbcb0: mov    rbx,QWORD PTR [r13+0x0]
    0x1fdbcb4: mov    esi,0x3
    0x1fdbcb9: mov    rdi,rbx
    0x1fdbcbc: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x1fdbcc1: mov    esi,0xffffffff
    0x1fdbcc6: mov    rdi,rbx
    0x1fdbcc9: call   1f321f0 <GameCore::Unit::Instance::SetBarbarianTribeIndex(int)@plt>
    0x1fdbcce: mov    esi,0x4
    0x1fdbcd3: mov    rdi,r12
    0x1fdbcd6: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x1fdbcdb: mov    rdi,QWORD PTR [r15+0x98]
    0x1fdbce2: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x1fdbce7: mov    rdi,r12
    0x1fdbcea: mov    esi,eax
    0x1fdbcec: call   1f321f0 <GameCore::Unit::Instance::SetBarbarianTribeIndex(int)@plt>
    0x1fdbcf1: lea    rbx,[rsp+0x28]
    0x1fdbcf6: mov    rdi,rbx
    0x1fdbcf9: mov    rsi,r13
    0x1fdbcfc: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x1fdbd01: mov    QWORD PTR [rsp+0x18],r12
    0x1fdbd06: mov    rdi,rbx
    0x1fdbd09: lea    rsi,[rsp+0x18]
    0x1fdbd0e: call   1f56bb0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance*&&)@plt>
    0x1fdbd13: mov    rdi,rbx
    0x1fdbd16: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fdbd1b: mov    rbp,rax
    0x1fdbd1e: mov    rdi,rbx
    0x1fdbd21: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fdbd26: mov    r12,rax
    0x1fdbd29: cmp    rbp,r12
    0x1fdbd2c: je     1fdbd5e
    0x1fdbd2e: mov    rbx,rbp
    0x1fdbd31: add    rbx,0x8
    0x1fdbd35: cmp    rbx,r12
    0x1fdbd38: je     1fdbd5e
    0x1fdbd3a: mov    rdi,QWORD PTR [rbx]
    0x1fdbd3d: mov    rsi,QWORD PTR [rbp+0x0]
    0x1fdbd41: call   1fe0af0 <GameCore::AI::CityBuild::CalculateDefendersNeeded()::$_2::operator()(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*) const>
    0x1fdbd46: mov    r13,rbx
    0x1fdbd49: test   al,al
    0x1fdbd4b: jne    1fdbd50
    0x1fdbd4d: mov    r13,rbp
    0x1fdbd50: add    rbx,0x8
    0x1fdbd54: mov    rbp,r13
    0x1fdbd57: cmp    r12,rbx
    0x1fdbd5a: jne    1fdbd3a
    0x1fdbd5c: jmp    1fdbd70
    0x1fdbd5e: mov    r13,rbp
    0x1fdbd61: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdbd70: lea    rbx,[rsp+0x8]
    0x1fdbd75: mov    rdi,rbx
    0x1fdbd78: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x1fdbd7d: mov    rdi,rbx
    0x1fdbd80: lea    rsi,[rsp+0x10]
    0x1fdbd85: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x1fdbd8a: test   al,al
    0x1fdbd8c: jne    1fdbad0
    0x1fdbd92: lea    rdi,[rsp+0x28]
    0x1fdbd97: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fdbd9c: mov    ecx,DWORD PTR [r15+0x110]
    0x1fdbda3: sub    ecx,eax
    0x1fdbda5: mov    DWORD PTR [rsp+0x8],ecx
    0x1fdbda9: add    r15,0x118
    0x1fdbdb0: lea    rsi,[rsp+0x8]
    0x1fdbdb5: mov    rdi,r15
    0x1fdbdb8: call   1e814d0 <FAutoVariable<int, GameCore::AI::CityBuild>::operator=(int&&)@plt>
    0x1fdbdbd: lea    rdi,[rsp+0x28]
    0x1fdbdc2: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fdbdc7: add    rsp,0x48
    0x1fdbdcb: pop    rbx
    0x1fdbdcc: pop    r12
    0x1fdbdce: pop    r13
    0x1fdbdd0: pop    r14
    0x1fdbdd2: pop    r15
    0x1fdbdd4: pop    rbp
    0x1fdbdd5: ret
    0x1fdbdd6: jmp    1fdbdf0
    0x1fdbdd8: jmp    1fdbdf0
    0x1fdbdda: jmp    1fdbdf0
    0x1fdbddc: jmp    1fdbdf0
    0x1fdbdde: jmp    1fdbdf0
    0x1fdbde0: jmp    1fdbdf0
    0x1fdbde2: jmp    1fdbdf0
    0x1fdbde4: jmp    1fdbdf0
    0x1fdbde6: jmp    1fdbdf0
    0x1fdbde8: jmp    1fdbdf0
    0x1fdbdea: jmp    1fdbdf0
    0x1fdbdec: jmp    1fdbdf0
    0x1fdbdee: jmp    1fdbdf0
    0x1fdbdf0: mov    rbx,rax
    0x1fdbdf3: lea    rdi,[rsp+0x28]
    0x1fdbdf8: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fdbdfd: mov    rdi,rbx
    0x1fdbe00: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fdb870);
}

// XP2 pending 0x1fdd340
GameCore::AI::Control::ControlPriority CityBuild::CalculateIsUnderThreat() {
    /* XP2 assembly
    0x1fdd340: push   rbp
    0x1fdd341: push   r15
    0x1fdd343: push   r14
    0x1fdd345: push   r13
    0x1fdd347: push   r12
    0x1fdd349: push   rbx
    0x1fdd34a: sub    rsp,0x98
    0x1fdd351: mov    r12,rdi
    0x1fdd354: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdd35c: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fdd361: mov    edi,eax
    0x1fdd363: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fdd368: mov    r14,rax
    0x1fdd36b: mov    rdi,r14
    0x1fdd36e: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x1fdd373: mov    rdi,rax
    0x1fdd376: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x1fdd37b: mov    QWORD PTR [rsp+0x40],rax
    0x1fdd380: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdd388: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x1fdd38d: mov    rbx,rax
    0x1fdd390: lea    rdi,[rsp+0x20]
    0x1fdd395: mov    edx,0x1
    0x1fdd39a: mov    rsi,rbx
    0x1fdd39d: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x1fdd3a2: mov    esi,0x5e97d629
    0x1fdd3a7: mov    rdi,rbx
    0x1fdd3aa: call   1fb9488 <GameCore::District::Instance::GetDamage(GameCore::DefenseTypes) const@plt>
    0x1fdd3af: mov    DWORD PTR [rsp+0x3c],eax
    0x1fdd3b3: mov    BYTE PTR [rsp+0x48],0x0
    0x1fdd3b8: lea    rbp,[r12+0xe8]
    0x1fdd3c0: lea    rsi,[rsp+0x48]
    0x1fdd3c5: mov    rdi,rbp
    0x1fdd3c8: call   1ea9a70 <FAutoVariable<bool, GameCore::AI::CityBuild>::operator=(bool&&)@plt>
    0x1fdd3cd: lea    rdi,[rsp+0x48]
    0x1fdd3d2: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fdd3d7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x1fdd3dc: mov    rdi,rax
    0x1fdd3df: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x1fdd3e4: mov    rbx,rax
    0x1fdd3e7: mov    rdi,rbx
    0x1fdd3ea: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x1fdd3ef: mov    r15,rax
    0x1fdd3f2: mov    rdi,rbx
    0x1fdd3f5: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x1fdd3fa: mov    ebx,0xffffffff
    0x1fdd3ff: mov    QWORD PTR [rsp+0x30],rax
    0x1fdd404: cmp    r15,rax
    0x1fdd407: je     1fdd902
    0x1fdd40d: mov    QWORD PTR [rsp+0x68],rbp
    0x1fdd412: mov    rbp,QWORD PTR [rsp+0x30]
    0x1fdd417: jmp    1fdd480
    0x1fdd419: mov    esi,0x14
    0x1fdd41e: lea    rdi,[rsp+0x8]
    0x1fdd423: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdd428: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdd430: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x1fdd435: xor    edx,edx
    0x1fdd437: xor    ecx,ecx
    0x1fdd439: mov    rdi,rsp
    0x1fdd43c: mov    rsi,rax
    0x1fdd43f: call   1f42b20 <GameCore::District::Instance::GetBaseDefenseStrengthModifiers(GameCore::Combat::Results*, bool) const@plt>
    0x1fdd444: lea    rbx,[rsp+0x8]
    0x1fdd449: mov    rdi,rbx
    0x1fdd44c: mov    rax,rsp
    0x1fdd44f: mov    rsi,rax
    0x1fdd452: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x1fdd457: test   al,al
    0x1fdd459: mov    rax,rsp
    0x1fdd45c: cmovne rbx,rax
    0x1fdd460: lea    rdi,[rsp+0x28]
    0x1fdd465: mov    rsi,rbx
    0x1fdd468: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fdd46d: xor    ebx,ebx
    0x1fdd46f: mov    DWORD PTR [rsp+0x4],0x0
    0x1fdd477: jmp    1fdd53a
    0x1fdd47c: nop    DWORD PTR [rax+0x0]
    0x1fdd480: mov    r13d,DWORD PTR [r15]
    0x1fdd483: mov    rdi,r14
    0x1fdd486: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x1fdd48b: cmp    r13d,eax
    0x1fdd48e: je     1fdd8f0
    0x1fdd494: mov    rdi,r14
    0x1fdd497: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x1fdd49c: mov    rdi,rax
    0x1fdd49f: mov    esi,r13d
    0x1fdd4a2: call   1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x1fdd4a7: test   al,al
    0x1fdd4a9: jne    1fdd8f0
    0x1fdd4af: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x1fdd4b4: mov    rdi,rax
    0x1fdd4b7: mov    esi,r13d
    0x1fdd4ba: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fdd4bf: mov    rbp,rax
    0x1fdd4c2: mov    rdi,r14
    0x1fdd4c5: mov    esi,r13d
    0x1fdd4c8: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x1fdd4cd: test   al,al
    0x1fdd4cf: je     1fdd4e3
    0x1fdd4d1: mov    rdi,rbp
    0x1fdd4d4: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x1fdd4d9: mov    cl,0x1
    0x1fdd4db: mov    DWORD PTR [rsp+0x4],ecx
    0x1fdd4df: test   al,al
    0x1fdd4e1: je     1fdd529
    0x1fdd4e3: mov    rdi,r14
    0x1fdd4e6: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x1fdd4eb: mov    rdi,rax
    0x1fdd4ee: mov    esi,r13d
    0x1fdd4f1: call   1e083b0 <GameCore::Player::Diplomacy::HasBeenDenouncedBy(GameCore::PlayerTypes) const@plt>
    0x1fdd4f6: test   al,al
    0x1fdd4f8: jne    1fdd521
    0x1fdd4fa: mov    rdi,r14
    0x1fdd4fd: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x1fdd502: mov    rdi,rax
    0x1fdd505: mov    esi,r13d
    0x1fdd508: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x1fdd50d: test   al,al
    0x1fdd50f: jne    1fdd521
    0x1fdd511: mov    rdi,rbp
    0x1fdd514: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x1fdd519: test   al,al
    0x1fdd51b: je     1fdd419
    0x1fdd521: mov    DWORD PTR [rsp+0x4],0x0
    0x1fdd529: mov    bl,0x1
    0x1fdd52b: mov    esi,0x5
    0x1fdd530: lea    rdi,[rsp+0x28]
    0x1fdd535: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdd53a: mov    DWORD PTR [rsp+0x38],ebx
    0x1fdd53e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x1fdd543: mov    rdi,rax
    0x1fdd546: mov    esi,r13d
    0x1fdd549: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fdd54e: mov    rdi,rax
    0x1fdd551: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x1fdd556: mov    ebx,eax
    0x1fdd558: mov    rdi,rbp
    0x1fdd55b: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x1fdd560: test   al,al
    0x1fdd562: jne    1fdd574
    0x1fdd564: mov    rdi,rbp
    0x1fdd567: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x1fdd56c: or     al,BYTE PTR [rsp+0x4]
    0x1fdd570: cmp    al,0x1
    0x1fdd572: jne    1fdd5c5
    0x1fdd574: cmp    DWORD PTR [rsp+0x3c],0x0
    0x1fdd579: jg     1fdd5cf
    0x1fdd57b: mov    rdi,r14
    0x1fdd57e: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x1fdd583: mov    rbp,rax
    0x1fdd586: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdd58e: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x1fdd593: lea    rcx,[rsp+0x90]
    0x1fdd59b: mov    rdi,rcx
    0x1fdd59e: mov    rsi,rax
    0x1fdd5a1: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x1fdd5a6: xor    edx,edx
    0x1fdd5a8: mov    r8d,0x5
    0x1fdd5ae: mov    rdi,rbp
    0x1fdd5b1: mov    esi,r13d
    0x1fdd5b4: lea    rcx,[rsp+0x90]
    0x1fdd5bc: call   1ec3430 <GameCore::AI::Military::HasActiveOperationAgainst(GameCore::PlayerTypes, bool, GameCore::PlotCoord, int) const@plt>
    0x1fdd5c1: test   al,al
    0x1fdd5c3: je     1fdd5cf
    0x1fdd5c5: mov    rbp,QWORD PTR [rsp+0x30]
    0x1fdd5ca: jmp    1fdd8f0
    0x1fdd5cf: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdd5d7: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x1fdd5dc: movzx  ecx,bl
    0x1fdd5df: lea    ecx,[rcx+rcx*1]
    0x1fdd5e2: add    ecx,0x3
    0x1fdd5e5: mov    r9d,0x0
    0x1fdd5eb: mov    rdi,QWORD PTR [rsp+0x40]
    0x1fdd5f0: mov    esi,r13d
    0x1fdd5f3: mov    rdx,rax
    0x1fdd5f6: lea    r8,[rsp+0x48]
    0x1fdd5fb: push   0x0
    0x1fdd5fd: push   0x2
    0x1fdd5ff: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x1fdd604: add    rsp,0x10
    0x1fdd608: test   eax,eax
    0x1fdd60a: mov    rbp,QWORD PTR [rsp+0x30]
    0x1fdd60f: jle    1fdd8f0
    0x1fdd615: xor    esi,esi
    0x1fdd617: lea    rdi,[rsp+0x8]
    0x1fdd61c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdd621: lea    rbx,[rsp+0x48]
    0x1fdd626: mov    rdi,rbx
    0x1fdd629: call   1ef0d10 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fdd62e: mov    rbp,rax
    0x1fdd631: mov    rdi,rbx
    0x1fdd634: call   1f8c230 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fdd639: mov    QWORD PTR [rsp+0x60],rax
    0x1fdd63e: cmp    rbp,rax
    0x1fdd641: mov    QWORD PTR [rsp+0x78],r12
    0x1fdd646: mov    QWORD PTR [rsp+0x70],r14
    0x1fdd64b: je     1fdd823
    0x1fdd651: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fdd656: mov    esi,DWORD PTR [rbp+0x0]
    0x1fdd659: mov    rdi,rax
    0x1fdd65c: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x1fdd661: mov    r14,rax
    0x1fdd664: mov    rdi,r14
    0x1fdd667: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x1fdd66c: mov    ebx,eax
    0x1fdd66e: mov    DWORD PTR [rsp+0x18],ebx
    0x1fdd672: mov    rdi,r14
    0x1fdd675: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x1fdd67a: mov    r12d,eax
    0x1fdd67d: mov    DWORD PTR [rsp+0x10],r12d
    0x1fdd682: mov    rdi,r14
    0x1fdd685: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x1fdd68a: test   eax,eax
    0x1fdd68c: jle    1fdd6f0
    0x1fdd68e: mov    rdi,r14
    0x1fdd691: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x1fdd696: mov    esi,eax
    0x1fdd698: add    esi,0x14
    0x1fdd69b: cmp    r12d,esi
    0x1fdd69e: jl     1fdd6a4
    0x1fdd6a0: mov    esi,DWORD PTR [rsp+0x10]
    0x1fdd6a4: cmp    ebx,esi
    0x1fdd6a6: cmovge esi,DWORD PTR [rsp+0x18]
    0x1fdd6ab: mov    rdi,rsp
    0x1fdd6ae: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdd6b3: mov    r12,QWORD PTR [rsp+0x78]
    0x1fdd6b8: mov    rdi,r14
    0x1fdd6bb: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x1fdd6c0: test   rax,rax
    0x1fdd6c3: je     1fdd700
    0x1fdd6c5: mov    rdi,r14
    0x1fdd6c8: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x1fdd6cd: mov    rdi,rax
    0x1fdd6d0: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x1fdd6d5: mov    rcx,QWORD PTR [rip+0x1b34a74]        # 3b12150 <GameCore::PSEUDOYIELD_UNIT_EXPLORER-0xee5cc>
    0x1fdd6dc: cmp    eax,DWORD PTR [rcx]
    0x1fdd6de: sete   bl
    0x1fdd6e1: jmp    1fdd702
    0x1fdd6e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdd6f0: xor    esi,esi
    0x1fdd6f2: cmp    r12d,esi
    0x1fdd6f5: jge    1fdd6a0
    0x1fdd6f7: jmp    1fdd6a4
    0x1fdd6f9: nop    DWORD PTR [rax+0x0]
    0x1fdd700: xor    ebx,ebx
    0x1fdd702: mov    rdi,r14
    0x1fdd705: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x1fdd70a: mov    ecx,eax
    0x1fdd70c: mov    al,0x1
    0x1fdd70e: test   ecx,ecx
    0x1fdd710: jg     1fdd7b1
    0x1fdd716: mov    rdi,r14
    0x1fdd719: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x1fdd71e: test   eax,eax
    0x1fdd720: jle    1fdd765
    0x1fdd722: mov    esi,0xf
    0x1fdd727: lea    r14,[rsp+0x80]
    0x1fdd72f: mov    rdi,r14
    0x1fdd732: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdd737: lea    rax,[rsp+0x88]
    0x1fdd73f: mov    rdi,rax
    0x1fdd742: lea    rsi,[rsp+0x20]
    0x1fdd747: mov    rdx,r14
    0x1fdd74a: mov    r14,rdi
    0x1fdd74d: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x1fdd752: mov    rsi,r14
    0x1fdd755: mov    rdi,rsp
    0x1fdd758: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fdd75d: mov    cl,0x1
    0x1fdd75f: test   al,al
    0x1fdd761: je     1fdd767
    0x1fdd763: jmp    1fdd7af
    0x1fdd765: xor    ecx,ecx
    0x1fdd767: mov    DWORD PTR [rsp+0x2c],ecx
    0x1fdd76b: mov    r14,r12
    0x1fdd76e: mov    esi,0x5
    0x1fdd773: lea    r12,[rsp+0x10]
    0x1fdd778: mov    rdi,r12
    0x1fdd77b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdd780: lea    rax,[rsp+0x18]
    0x1fdd785: mov    rdi,rax
    0x1fdd788: lea    rsi,[rsp+0x20]
    0x1fdd78d: mov    rdx,r12
    0x1fdd790: mov    r12,rdi
    0x1fdd793: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x1fdd798: mov    rsi,r12
    0x1fdd79b: mov    rdi,rsp
    0x1fdd79e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fdd7a3: cmp    BYTE PTR [rsp+0x2c],0x0
    0x1fdd7a8: mov    ecx,eax
    0x1fdd7aa: mov    r12,r14
    0x1fdd7ad: je     1fdd7b1
    0x1fdd7af: mov    eax,ecx
    0x1fdd7b1: xor    al,0x1
    0x1fdd7b3: or     bl,al
    0x1fdd7b5: mov    r14,QWORD PTR [rsp+0x70]
    0x1fdd7ba: lea    rbx,[rsp+0x10]
    0x1fdd7bf: jne    1fdd814
    0x1fdd7c1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x1fdd7c6: mov    rdi,rax
    0x1fdd7c9: mov    esi,r13d
    0x1fdd7cc: call   1f78b70 <GameCore::Player::Manager::IsBarbarian(GameCore::PlayerTypes) const@plt>
    0x1fdd7d1: test   al,al
    0x1fdd7d3: je     1fdd7e9
    0x1fdd7d5: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x1fdd7da: mov    esi,DWORD PTR [rbp+0x0]
    0x1fdd7dd: mov    rdi,rax
    0x1fdd7e0: call   1ecc5c0 <GameCore::Barbarian::Manager::IsDefender(GameCore::UnitTypes) const@plt>
    0x1fdd7e5: test   al,al
    0x1fdd7e7: jne    1fdd814
    0x1fdd7e9: mov    esi,DWORD PTR [rbp+0x4]
    0x1fdd7ec: mov    rdi,rbx
    0x1fdd7ef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdd7f4: mov    rdx,rbx
    0x1fdd7f7: lea    rbx,[rsp+0x18]
    0x1fdd7fc: mov    rdi,rbx
    0x1fdd7ff: mov    rsi,rsp
    0x1fdd802: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fdd807: lea    rdi,[rsp+0x8]
    0x1fdd80c: mov    rsi,rbx
    0x1fdd80f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fdd814: add    rbp,0x10
    0x1fdd818: cmp    QWORD PTR [rsp+0x60],rbp
    0x1fdd81d: jne    1fdd651
    0x1fdd823: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdd82b: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x1fdd830: lea    rbp,[rsp+0x48]
    0x1fdd835: mov    ecx,0x2
    0x1fdd83a: mov    r9d,0x5
    0x1fdd840: mov    rdi,QWORD PTR [rsp+0x40]
    0x1fdd845: mov    esi,r13d
    0x1fdd848: mov    rdx,rax
    0x1fdd84b: mov    r8,rbp
    0x1fdd84e: push   0x0
    0x1fdd850: push   0x2
    0x1fdd852: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x1fdd857: add    rsp,0x10
    0x1fdd85b: mov    rdi,rbp
    0x1fdd85e: call   1ef0d10 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fdd863: mov    rbx,rax
    0x1fdd866: mov    rdi,rbp
    0x1fdd869: call   1f8c230 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fdd86e: cmp    rbx,rax
    0x1fdd871: mov    rdi,QWORD PTR [rsp+0x68]
    0x1fdd876: mov    rbp,QWORD PTR [rsp+0x30]
    0x1fdd87b: mov    r13,rsp
    0x1fdd87e: je     1fdd8ad
    0x1fdd880: xor    ecx,ecx
    0x1fdd882: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdd890: add    ecx,DWORD PTR [rbx+0x4]
    0x1fdd893: add    rbx,0x10
    0x1fdd897: cmp    rax,rbx
    0x1fdd89a: jne    1fdd890
    0x1fdd89c: cmp    ecx,0x2
    0x1fdd89f: jle    1fdd8ad
    0x1fdd8a1: mov    BYTE PTR [rsp],0x1
    0x1fdd8a5: mov    rsi,r13
    0x1fdd8a8: call   1ea9a70 <FAutoVariable<bool, GameCore::AI::CityBuild>::operator=(bool&&)@plt>
    0x1fdd8ad: cmp    BYTE PTR [rsp+0x4],0x0
    0x1fdd8b2: je     1fdd8bf
    0x1fdd8b4: cmp    BYTE PTR [r12+0xf8],0x0
    0x1fdd8bd: jne    1fdd920
    0x1fdd8bf: mov    rdi,r13
    0x1fdd8c2: lea    rsi,[rsp+0x20]
    0x1fdd8c7: lea    rdx,[rsp+0x28]
    0x1fdd8cc: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x1fdd8d1: lea    rdi,[rsp+0x8]
    0x1fdd8d6: mov    rsi,r13
    0x1fdd8d9: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x1fdd8de: test   al,al
    0x1fdd8e0: jne    1fdd920
    0x1fdd8e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdd8f0: add    r15,0x4
    0x1fdd8f4: cmp    r15,rbp
    0x1fdd8f7: jne    1fdd480
    0x1fdd8fd: mov    ebx,0xffffffff
    0x1fdd902: lea    rdi,[rsp+0x48]
    0x1fdd907: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fdd90c: mov    eax,ebx
    0x1fdd90e: add    rsp,0x98
    0x1fdd915: pop    rbx
    0x1fdd916: pop    r12
    0x1fdd918: pop    r13
    0x1fdd91a: pop    r14
    0x1fdd91c: pop    r15
    0x1fdd91e: pop    rbp
    0x1fdd91f: ret
    0x1fdd920: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdd928: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fdd92d: mov    rdi,rax
    0x1fdd930: call   1e69580 <GameCore::City::Districts::GetList() const@plt>
    0x1fdd935: mov    rdi,rax
    0x1fdd938: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fdd93d: xor    ebx,ebx
    0x1fdd93f: cmp    eax,0x2
    0x1fdd942: seta   bpl
    0x1fdd946: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdd94e: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x1fdd953: mov    bl,bpl
    0x1fdd956: or     ebx,0x2
    0x1fdd959: lea    ebp,[rbx+0x2]
    0x1fdd95c: test   al,al
    0x1fdd95e: cmove  ebp,ebx
    0x1fdd961: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdd969: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x1fdd96e: mov    rdi,rax
    0x1fdd971: call   1fab0e0 <GameCore::City::Buildings::HasAnyWonders() const@plt>
    0x1fdd976: mov    ebx,eax
    0x1fdd978: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdd980: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x1fdd985: movzx  ecx,bl
    0x1fdd988: add    ebp,ecx
    0x1fdd98a: cdqe
    0x1fdd98c: imul   rax,rax,0x66666667
    0x1fdd993: mov    rcx,rax
    0x1fdd996: shr    rcx,0x3f
    0x1fdd99a: sar    rax,0x21
    0x1fdd99e: add    eax,ecx
    0x1fdd9a0: add    eax,ebp
    0x1fdd9a2: cmp    eax,0x2
    0x1fdd9a5: mov    ebx,0x1
    0x1fdd9aa: cmovl  ebx,eax
    0x1fdd9ad: cmp    BYTE PTR [rsp+0x38],0x0
    0x1fdd9b2: cmovne ebx,eax
    0x1fdd9b5: jmp    1fdd902
    0x1fdd9ba: jmp    1fdd9ea
    0x1fdd9bc: jmp    1fdd9ea
    0x1fdd9be: jmp    1fdd9ea
    0x1fdd9c0: jmp    1fdd9ea
    0x1fdd9c2: jmp    1fdd9ea
    0x1fdd9c4: jmp    1fdd9ea
    0x1fdd9c6: jmp    1fdd9ea
    0x1fdd9c8: jmp    1fdd9ea
    0x1fdd9ca: jmp    1fdd9ea
    0x1fdd9cc: mov    rbx,rax
    0x1fdd9cf: cmp    BYTE PTR [rsp+0x2c],0x0
    0x1fdd9d4: jmp    1fdd9ed
    0x1fdd9d6: jmp    1fdd9ea
    0x1fdd9d8: jmp    1fdd9ea
    0x1fdd9da: jmp    1fdd9ea
    0x1fdd9dc: jmp    1fdd9ea
    0x1fdd9de: jmp    1fdd9ea
    0x1fdd9e0: jmp    1fdd9ea
    0x1fdd9e2: jmp    1fdd9ea
    0x1fdd9e4: jmp    1fdd9ea
    0x1fdd9e6: jmp    1fdd9ea
    0x1fdd9e8: jmp    1fdd9ea
    0x1fdd9ea: mov    rbx,rax
    0x1fdd9ed: lea    rdi,[rsp+0x48]
    0x1fdd9f2: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fdd9f7: mov    rdi,rbx
    0x1fdd9fa: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fdd340);
}

// XP2 pending 0x1fdda00
void CityBuild::CalculateDistrictValues() {
    /* XP2 assembly
    0x1fdda00: push   rbp
    0x1fdda01: push   r15
    0x1fdda03: push   r14
    0x1fdda05: push   r13
    0x1fdda07: push   r12
    0x1fdda09: push   rbx
    0x1fdda0a: sub    rsp,0x58
    0x1fdda0e: mov    r15,rdi
    0x1fdda11: lea    rbx,[r15+0x4d0]
    0x1fdda18: mov    rdi,rbx
    0x1fdda1b: call   1e23c20 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fdda20: test   eax,eax
    0x1fdda22: je     1fddeb4
    0x1fdda28: xor    esi,esi
    0x1fdda2a: mov    rdi,rbx
    0x1fdda2d: call   1f18330 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fdda32: mov    rdi,rax
    0x1fdda35: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdda3a: mov    r14,rax
    0x1fdda3d: lea    rbp,[r14+0x8]
    0x1fdda41: mov    rdi,QWORD PTR [r15+0x98]
    0x1fdda48: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x1fdda4d: mov    rdi,rbp
    0x1fdda50: mov    rsi,rax
    0x1fdda53: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x1fdda58: test   al,al
    0x1fdda5a: je     1fddeb4
    0x1fdda60: mov    QWORD PTR [rsp+0x10],r14
    0x1fdda65: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fdda6a: mov    r14,rax
    0x1fdda6d: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1fdda72: mov    rdi,rax
    0x1fdda75: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x1fdda7a: mov    ebp,eax
    0x1fdda7c: mov    rdi,rbx
    0x1fdda7f: call   1e23c20 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fdda84: mov    DWORD PTR [rsp+0x1c],eax
    0x1fdda88: lea    rdi,[rsp+0x28]
    0x1fdda8d: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fdda92: lea    rdi,[rsp+0x8]
    0x1fdda97: xor    esi,esi
    0x1fdda99: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdda9e: lea    rdi,[rsp+0x28]
    0x1fddaa3: lea    rdx,[rsp+0x8]
    0x1fddaa8: mov    esi,ebp
    0x1fddaaa: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x1fddaaf: mov    DWORD PTR [rsp+0xc],ebp
    0x1fddab3: mov    rdi,r14
    0x1fddab6: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x1fddabb: mov    r12,rax
    0x1fddabe: mov    rdi,r14
    0x1fddac1: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x1fddac6: mov    QWORD PTR [rsp+0x48],rax
    0x1fddacb: cmp    r12,rax
    0x1fddace: je     1fdddcc
    0x1fddad4: lea    rax,[r15+0x4e8]
    0x1fddadb: mov    QWORD PTR [rsp+0x40],rax
    0x1fddae0: lea    rax,[r15+0x4f8]
    0x1fddae7: mov    QWORD PTR [rsp+0x20],rax
    0x1fddaec: mov    rdi,QWORD PTR [r12]
    0x1fddaf0: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fddaf5: mov    r14d,eax
    0x1fddaf8: mov    rdi,QWORD PTR [r12]
    0x1fddafc: call   1eaa200 <GameCore::Definition::Building::GetMutuallyExclusiveBuildingReference() const@plt>
    0x1fddb01: mov    rbx,rax
    0x1fddb04: mov    rdi,rbx
    0x1fddb07: call   1ee9330 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::begin() const@plt>
    0x1fddb0c: mov    rbp,rax
    0x1fddb0f: mov    rdi,rbx
    0x1fddb12: call   1e7ae10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::end() const@plt>
    0x1fddb17: mov    r13,rax
    0x1fddb1a: cmp    rbp,r13
    0x1fddb1d: je     1fddb65
    0x1fddb1f: nop
    0x1fddb20: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fddb24: test   rdi,rdi
    0x1fddb27: je     1fddb5c
    0x1fddb29: call   1f5ae70 <GameCore::Definition::MutuallyExclusiveBuilding::GetMutuallyExclusiveBuildingReference() const@plt>
    0x1fddb2e: mov    rdi,rax
    0x1fddb31: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fddb36: mov    ebx,eax
    0x1fddb38: mov    rdi,QWORD PTR [r15+0x98]
    0x1fddb3f: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x1fddb44: mov    rdi,rax
    0x1fddb47: mov    esi,ebx
    0x1fddb49: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x1fddb4e: cmp    ebx,r14d
    0x1fddb51: setl   cl
    0x1fddb54: or     cl,al
    0x1fddb56: jne    1fddcb0
    0x1fddb5c: add    rbp,0x8
    0x1fddb60: cmp    r13,rbp
    0x1fddb63: jne    1fddb20
    0x1fddb65: mov    rax,QWORD PTR [rsp+0x10]
    0x1fddb6a: mov    rbp,QWORD PTR [rax+0x28]
    0x1fddb6e: xor    esi,esi
    0x1fddb70: lea    rbx,[rsp+0x8]
    0x1fddb75: mov    rdi,rbx
    0x1fddb78: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fddb7d: movsxd r13,r14d
    0x1fddb80: lea    rdi,[r13*4+0x0]
    0x1fddb88: add    rdi,rbp
    0x1fddb8b: mov    rsi,rbx
    0x1fddb8e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fddb93: test   al,al
    0x1fddb95: je     1fddcb0
    0x1fddb9b: mov    rdi,QWORD PTR [r12]
    0x1fddb9f: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x1fddba4: test   rax,rax
    0x1fddba7: je     1fddcb0
    0x1fddbad: mov    rdi,QWORD PTR [r12]
    0x1fddbb1: call   1edf210 <GameCore::Definition::Building::IsMustPurchase() const@plt>
    0x1fddbb6: test   al,al
    0x1fddbb8: jne    1fddcb0
    0x1fddbbe: mov    rdi,QWORD PTR [r12]
    0x1fddbc2: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x1fddbc7: mov    rdi,rax
    0x1fddbca: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x1fddbcf: mov    r14d,eax
    0x1fddbd2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x1fddbd7: mov    rbp,rax
    0x1fddbda: mov    rdi,QWORD PTR [r15+0x98]
    0x1fddbe1: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fddbe6: mov    rdi,rbp
    0x1fddbe9: mov    esi,eax
    0x1fddbeb: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fddbf0: mov    rdi,rax
    0x1fddbf3: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x1fddbf8: mov    rdi,rax
    0x1fddbfb: mov    esi,r14d
    0x1fddbfe: call   1f30da0 <GameCore::Player::Districts::GetBuildDistrict(GameCore::DistrictTypes) const@plt>
    0x1fddc03: mov    r14d,eax
    0x1fddc06: cmp    r14d,0xffffffff
    0x1fddc0a: je     1fddcb0
    0x1fddc10: mov    rax,QWORD PTR [rsp+0x10]
    0x1fddc15: mov    rbp,QWORD PTR [rax+0x28]
    0x1fddc19: xor    esi,esi
    0x1fddc1b: lea    rbx,[rsp+0x8]
    0x1fddc20: mov    rdi,rbx
    0x1fddc23: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fddc28: lea    rdi,[r13*4+0x0]
    0x1fddc30: add    rdi,rbp
    0x1fddc33: mov    rsi,rbx
    0x1fddc36: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fddc3b: test   al,al
    0x1fddc3d: je     1fddcb0
    0x1fddc3f: mov    rdi,QWORD PTR [r15+0x98]
    0x1fddc46: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fddc4b: mov    edx,0x1
    0x1fddc50: mov    ecx,0x1
    0x1fddc55: mov    rdi,rax
    0x1fddc58: mov    esi,r14d
    0x1fddc5b: call   1fb9148 <GameCore::City::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const@plt>
    0x1fddc60: test   eax,eax
    0x1fddc62: je     1fddc7f
    0x1fddc64: mov    rdi,QWORD PTR [r15+0x98]
    0x1fddc6b: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fddc70: mov    rdi,rax
    0x1fddc73: mov    esi,r14d
    0x1fddc76: call   1fa75c0 <GameCore::City::Districts::AreAllPillaged(GameCore::DistrictTypes) const@plt>
    0x1fddc7b: test   al,al
    0x1fddc7d: je     1fddcb0
    0x1fddc7f: mov    rax,QWORD PTR [rsp+0x10]
    0x1fddc84: mov    rax,QWORD PTR [rax+0x28]
    0x1fddc88: lea    rbx,[rax+r13*4]
    0x1fddc8c: movsxd rsi,r14d
    0x1fddc8f: lea    rdi,[rsp+0x28]
    0x1fddc94: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fddc99: mov    rdi,rax
    0x1fddc9c: mov    rsi,rbx
    0x1fddc9f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fddca4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fddcb0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x1fddcb5: mov    rbx,rax
    0x1fddcb8: mov    rdi,QWORD PTR [r15+0x98]
    0x1fddcbf: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fddcc4: mov    rdi,rbx
    0x1fddcc7: mov    esi,eax
    0x1fddcc9: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fddcce: mov    r14,rax
    0x1fddcd1: mov    rdi,QWORD PTR [r12]
    0x1fddcd5: call   1eb3090 <GameCore::Definition::Building::IsRequiresPlacement() const@plt>
    0x1fddcda: test   al,al
    0x1fddcdc: jne    1fdddbd
    0x1fddce2: mov    rdi,QWORD PTR [r12]
    0x1fddce6: call   1efd9e0 <GameCore::Definition::Building::GetDependentBuildingCollection() const@plt>
    0x1fddceb: mov    rbx,rax
    0x1fddcee: mov    rdi,rbx
    0x1fddcf1: call   1f385e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::begin() const@plt>
    0x1fddcf6: mov    r13,rax
    0x1fddcf9: mov    rdi,rbx
    0x1fddcfc: call   1fb3a90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::end() const@plt>
    0x1fddd01: mov    rbx,rax
    0x1fddd04: cmp    r13,rbx
    0x1fddd07: je     1fdddbd
    0x1fddd0d: nop    DWORD PTR [rax]
    0x1fddd10: mov    rdi,QWORD PTR [r13+0x0]
    0x1fddd14: test   rdi,rdi
    0x1fddd17: je     1fdddb0
    0x1fddd1d: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fddd22: mov    ebp,eax
    0x1fddd24: mov    rdi,r14
    0x1fddd27: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fddd2c: mov    rdi,rax
    0x1fddd2f: mov    esi,ebp
    0x1fddd31: call   1f3ba00 <GameCore::Player::Cities::GetBuildBuilding(GameCore::BuildingTypes) const@plt>
    0x1fddd36: cmp    eax,0xffffffff
    0x1fddd39: je     1fdddb0
    0x1fddd3b: movsxd rsi,eax
    0x1fddd3e: mov    rdi,QWORD PTR [rsp+0x20]
    0x1fddd43: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fddd48: lea    rdi,[rsp+0x8]
    0x1fddd4d: mov    rsi,rax
    0x1fddd50: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fddd55: xor    esi,esi
    0x1fddd57: lea    rbp,[rsp+0x50]
    0x1fddd5c: mov    rdi,rbp
    0x1fddd5f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fddd64: lea    rdi,[rsp+0x8]
    0x1fddd69: mov    rsi,rbp
    0x1fddd6c: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fddd71: test   al,al
    0x1fddd73: je     1fdddb0
    0x1fddd75: mov    rdi,QWORD PTR [rsp+0x40]
    0x1fddd7a: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fddd7f: mov    rbp,rax
    0x1fddd82: mov    rdi,QWORD PTR [r12]
    0x1fddd86: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fddd8b: mov    esi,eax
    0x1fddd8d: mov    rdi,rbp
    0x1fddd90: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fddd95: mov    rdi,rax
    0x1fddd98: lea    rsi,[rsp+0x8]
    0x1fddd9d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fddda2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdddb0: add    r13,0x8
    0x1fdddb4: cmp    rbx,r13
    0x1fdddb7: jne    1fddd10
    0x1fdddbd: add    r12,0x8
    0x1fdddc1: cmp    r12,QWORD PTR [rsp+0x48]
    0x1fdddc6: jne    1fddaec
    0x1fdddcc: cmp    DWORD PTR [rsp+0xc],0x0
    0x1fdddd1: je     1fddeaa
    0x1fdddd7: add    r15,0x510
    0x1fdddde: mov    eax,DWORD PTR [rsp+0x1c]
    0x1fddde2: mov    QWORD PTR [rsp+0x10],rax
    0x1fddde7: mov    eax,DWORD PTR [rsp+0xc]
    0x1fdddeb: mov    QWORD PTR [rsp+0x20],rax
    0x1fdddf0: xor    ebp,ebp
    0x1fdddf2: lea    rdi,[rsp+0x28]
    0x1fdddf7: lea    r12,[rsp+0x8]
    0x1fdddfc: mov    rsi,rbp
    0x1fdddff: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fdde04: mov    rbx,rax
    0x1fdde07: xor    esi,esi
    0x1fdde09: mov    rdi,r12
    0x1fdde0c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdde11: mov    rdi,rbx
    0x1fdde14: mov    rsi,r12
    0x1fdde17: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x1fdde1c: cmp    DWORD PTR [rsp+0x1c],0x0
    0x1fdde21: je     1fdde96
    0x1fdde23: test   al,al
    0x1fdde25: je     1fdde96
    0x1fdde27: mov    r14d,ebp
    0x1fdde2a: xor    r13d,r13d
    0x1fdde2d: nop    DWORD PTR [rax]
    0x1fdde30: mov    rdi,r15
    0x1fdde33: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fdde38: mov    esi,r14d
    0x1fdde3b: mov    rdi,rax
    0x1fdde3e: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fdde43: mov    rbx,rax
    0x1fdde46: xor    esi,esi
    0x1fdde48: mov    rdi,r12
    0x1fdde4b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdde50: mov    rdi,rbx
    0x1fdde53: mov    rsi,r12
    0x1fdde56: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fdde5b: test   al,al
    0x1fdde5d: je     1fdde86
    0x1fdde5f: test   r13,r13
    0x1fdde62: jne    1fdde6e
    0x1fdde64: xor    esi,esi
    0x1fdde66: mov    rdi,rbx
    0x1fdde69: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x1fdde6e: lea    rdi,[rsp+0x28]
    0x1fdde73: mov    rsi,rbp
    0x1fdde76: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fdde7b: mov    rdi,rbx
    0x1fdde7e: mov    rsi,rax
    0x1fdde81: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fdde86: add    r13,0x1
    0x1fdde8a: add    r14d,DWORD PTR [rsp+0xc]
    0x1fdde8f: cmp    r13,QWORD PTR [rsp+0x10]
    0x1fdde94: jb     1fdde30
    0x1fdde96: add    rbp,0x1
    0x1fdde9a: cmp    rbp,QWORD PTR [rsp+0x20]
    0x1fdde9f: lea    rdi,[rsp+0x28]
    0x1fddea4: jb     1fdddfc
    0x1fddeaa: lea    rdi,[rsp+0x28]
    0x1fddeaf: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fddeb4: add    rsp,0x58
    0x1fddeb8: pop    rbx
    0x1fddeb9: pop    r12
    0x1fddebb: pop    r13
    0x1fddebd: pop    r14
    0x1fddebf: pop    r15
    0x1fddec1: pop    rbp
    0x1fddec2: ret
    0x1fddec3: jmp    1fdded9
    0x1fddec5: jmp    1fdded9
    0x1fddec7: jmp    1fdded9
    0x1fddec9: jmp    1fdded9
    0x1fddecb: jmp    1fdded9
    0x1fddecd: jmp    1fdded9
    0x1fddecf: jmp    1fdded9
    0x1fdded1: jmp    1fdded9
    0x1fdded3: jmp    1fdded9
    0x1fdded5: jmp    1fdded9
    0x1fdded7: jmp    1fdded9
    0x1fdded9: mov    rbx,rax
    0x1fddedc: lea    rdi,[rsp+0x28]
    0x1fddee1: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fddee6: mov    rdi,rbx
    0x1fddee9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fdda00);
}

// XP2 pending 0x1fddef0
void CityBuild::AnalyzeCityPlots() {
    /* XP2 assembly
    0x1fddef0: push   rbp
    0x1fddef1: push   r15
    0x1fddef3: push   r14
    0x1fddef5: push   r13
    0x1fddef7: push   r12
    0x1fddef9: push   rbx
    0x1fddefa: sub    rsp,0x28
    0x1fddefe: mov    rbp,rdi
    0x1fddf01: lea    r14,[rbp+0x230]
    0x1fddf08: mov    rdi,r14
    0x1fddf0b: call   1f51050 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>::edit()@plt>
    0x1fddf10: mov    rdi,rax
    0x1fddf13: call   1e3dd70 <GameCore::PlotCoord::SetInvalid()@plt>
    0x1fddf18: lea    rbx,[rbp+0x380]
    0x1fddf1f: mov    rdi,rbx
    0x1fddf22: call   1faecc0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fddf27: mov    rdi,rax
    0x1fddf2a: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fddf2f: mov    r15,rax
    0x1fddf32: mov    QWORD PTR [rsp+0x18],rbx
    0x1fddf37: mov    rdi,rbx
    0x1fddf3a: call   1faecc0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fddf3f: mov    rdi,rax
    0x1fddf42: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fddf47: sub    rax,r15
    0x1fddf4a: test   rax,rax
    0x1fddf4d: jle    1fddf5c
    0x1fddf4f: xor    esi,esi
    0x1fddf51: mov    rdi,r15
    0x1fddf54: mov    rdx,rax
    0x1fddf57: call   1f59c70 <memset@plt>
    0x1fddf5c: mov    rdi,rsp
    0x1fddf5f: xor    esi,esi
    0x1fddf61: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fddf66: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x1fddf6b: mov    QWORD PTR [rsp+0x8],rbp
    0x1fddf70: lea    rbp,[rbp+0x4d0]
    0x1fddf77: mov    rdi,rbp
    0x1fddf7a: call   1efd3c0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fddf7f: mov    r12,rax
    0x1fddf82: mov    rdi,rbp
    0x1fddf85: call   1f8db20 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fddf8a: mov    QWORD PTR [rsp+0x20],rax
    0x1fddf8f: cmp    r12,rax
    0x1fddf92: je     1fde128
    0x1fddf98: mov    QWORD PTR [rsp+0x10],r14
    0x1fddf9d: xor    ebp,ebp
    0x1fddf9f: mov    rbx,QWORD PTR [rsp+0x8]
    0x1fddfa4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fddfb0: mov    rdi,r12
    0x1fddfb3: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fddfb8: mov    r14,rax
    0x1fddfbb: cmp    BYTE PTR [r14+0x5a],0x0
    0x1fddfc0: je     1fddfd3
    0x1fddfc2: cmp    DWORD PTR [r14],0xffffffff
    0x1fddfc6: je     1fddfd3
    0x1fddfc8: cmp    BYTE PTR [r14+0x50],0x0
    0x1fddfcd: je     1fde05d
    0x1fddfd3: cmp    BYTE PTR [r14+0x57],0x0
    0x1fddfd8: je     1fde103
    0x1fddfde: cmp    DWORD PTR [r14],0xffffffff
    0x1fddfe2: je     1fde103
    0x1fddfe8: mov    rax,rbp
    0x1fddfeb: test   rax,rax
    0x1fddfee: je     1fde100
    0x1fddff4: cmp    DWORD PTR [rax],0xffffffff
    0x1fddff7: je     1fde085
    0x1fddffd: cmp    DWORD PTR [rax+0x4],0xffffffff
    0x1fde001: je     1fde00a
    0x1fde003: cmp    DWORD PTR [r14+0x4],0xffffffff
    0x1fde008: je     1fde085
    0x1fde00a: cmp    DWORD PTR [rbx+0x490],0x0
    0x1fde011: je     1fde103
    0x1fde017: xor    r13d,r13d
    0x1fde01a: xor    r15d,r15d
    0x1fde01d: nop    DWORD PTR [rax]
    0x1fde020: mov    rdi,QWORD PTR [r14+0x30]
    0x1fde024: add    rdi,r13
    0x1fde027: mov    rsi,rsp
    0x1fde02a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fde02f: test   al,al
    0x1fde031: je     1fde045
    0x1fde033: mov    rsi,QWORD PTR [r14+0x30]
    0x1fde037: add    rsi,r13
    0x1fde03a: mov    rdi,rsp
    0x1fde03d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fde042: mov    rbp,r14
    0x1fde045: add    r15,0x1
    0x1fde049: mov    eax,DWORD PTR [rbx+0x490]
    0x1fde04f: add    r13,0x4
    0x1fde053: cmp    r15,rax
    0x1fde056: jb     1fde020
    0x1fde058: jmp    1fde103
    0x1fde05d: mov    rdi,QWORD PTR [rsp+0x18]
    0x1fde062: call   1faecc0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fde067: movsxd rsi,DWORD PTR [r14]
    0x1fde06a: mov    rdi,rax
    0x1fde06d: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fde072: add    DWORD PTR [rax],0x1
    0x1fde075: cmp    BYTE PTR [r14+0x57],0x0
    0x1fde07a: jne    1fddfde
    0x1fde080: jmp    1fde103
    0x1fde085: mov    rsi,QWORD PTR [r14+0x30]
    0x1fde089: mov    rdi,rsp
    0x1fde08c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fde091: cmp    DWORD PTR [rbx+0x490],0x2
    0x1fde098: jb     1fde100
    0x1fde09a: mov    ebp,0x4
    0x1fde09f: mov    ebx,0x1
    0x1fde0a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fde0b0: mov    rdi,QWORD PTR [r14+0x30]
    0x1fde0b4: add    rdi,rbp
    0x1fde0b7: mov    rsi,rsp
    0x1fde0ba: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fde0bf: test   al,al
    0x1fde0c1: je     1fde0d2
    0x1fde0c3: mov    rsi,QWORD PTR [r14+0x30]
    0x1fde0c7: add    rsi,rbp
    0x1fde0ca: mov    rdi,rsp
    0x1fde0cd: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fde0d2: add    rbx,0x1
    0x1fde0d6: mov    rax,QWORD PTR [rsp+0x8]
    0x1fde0db: mov    eax,DWORD PTR [rax+0x490]
    0x1fde0e1: add    rbp,0x4
    0x1fde0e5: cmp    rbx,rax
    0x1fde0e8: jb     1fde0b0
    0x1fde0ea: mov    rbp,r14
    0x1fde0ed: mov    rbx,QWORD PTR [rsp+0x8]
    0x1fde0f2: jmp    1fde103
    0x1fde0f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fde100: mov    rbp,r14
    0x1fde103: add    r12,0x78
    0x1fde107: cmp    r12,QWORD PTR [rsp+0x20]
    0x1fde10c: jne    1fddfb0
    0x1fde112: test   rbp,rbp
    0x1fde115: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fde11a: je     1fde128
    0x1fde11c: add    rbp,0x8
    0x1fde120: mov    rsi,rbp
    0x1fde123: call   1e80bf0 <void CopyAssignment<GameCore::PlotCoord, FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild> >(FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>&, GameCore::PlotCoord const&)@plt>
    0x1fde128: add    rsp,0x28
    0x1fde12c: pop    rbx
    0x1fde12d: pop    r12
    0x1fde12f: pop    r13
    0x1fde131: pop    r14
    0x1fde133: pop    r15
    0x1fde135: pop    rbp
    0x1fde136: ret
    */
    xp2::unimplemented(0x1fddef0);
}

// XP2 pending 0x1fde140
void CityBuild::CalculateFoodCurve() {
    /* XP2 assembly
    0x1fde140: push   rbp
    0x1fde141: push   r15
    0x1fde143: push   r14
    0x1fde145: push   r13
    0x1fde147: push   r12
    0x1fde149: push   rbx
    0x1fde14a: sub    rsp,0x78
    0x1fde14e: mov    rbp,rdi
    0x1fde151: lea    rdi,[rbp+0x290]
    0x1fde158: mov    QWORD PTR [rsp+0x48],rdi
    0x1fde15d: call   1faecc0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fde162: mov    rdi,rax
    0x1fde165: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fde16a: lea    rdi,[rbp+0x2b8]
    0x1fde171: mov    QWORD PTR [rsp+0x40],rdi
    0x1fde176: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fde17b: mov    rdi,rax
    0x1fde17e: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fde183: lea    rdi,[rbp+0x2e0]
    0x1fde18a: mov    QWORD PTR [rsp+0x38],rdi
    0x1fde18f: call   1faecc0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fde194: mov    rdi,rax
    0x1fde197: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fde19c: mov    rdi,QWORD PTR [rbp+0x98]
    0x1fde1a3: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x1fde1a8: mov    r14,rax
    0x1fde1ab: lea    rdi,[rsp+0x18]
    0x1fde1b0: mov    rsi,r14
    0x1fde1b3: call   1fb97c8 <GameCore::City::Growth::GetFoodSurplus() const@plt>
    0x1fde1b8: lea    r15,[rsp+0x8]
    0x1fde1bd: mov    rdi,r15
    0x1fde1c0: mov    rsi,r14
    0x1fde1c3: call   1ee3b90 <GameCore::City::Growth::GetHousingGrowthModifier() const@plt>
    0x1fde1c8: lea    rbx,[rsp+0x10]
    0x1fde1cd: mov    esi,0x1
    0x1fde1d2: mov    rdi,rbx
    0x1fde1d5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fde1da: mov    rdi,r15
    0x1fde1dd: mov    rsi,rbx
    0x1fde1e0: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x1fde1e5: test   al,al
    0x1fde1e7: je     1fde290
    0x1fde1ed: mov    rdi,QWORD PTR [rsp+0x48]
    0x1fde1f2: call   1faecc0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fde1f7: mov    rdi,rax
    0x1fde1fa: call   1eb08c0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x1fde1ff: mov    DWORD PTR [rax],0x0
    0x1fde205: lea    r15,[rsp+0x70]
    0x1fde20a: lea    rsi,[rsp+0x18]
    0x1fde20f: mov    rdi,r15
    0x1fde212: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x1fde217: lea    r12,[rsp+0x20]
    0x1fde21c: mov    esi,0x1
    0x1fde221: mov    rdi,r12
    0x1fde224: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fde229: lea    rbx,[rsp+0x28]
    0x1fde22e: lea    rsi,[rsp+0x8]
    0x1fde233: mov    rdi,rbx
    0x1fde236: mov    rdx,r12
    0x1fde239: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x1fde23e: lea    r12,[rsp+0x10]
    0x1fde243: mov    rdi,r12
    0x1fde246: mov    rsi,r15
    0x1fde249: mov    rdx,rbx
    0x1fde24c: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fde251: mov    rdi,QWORD PTR [rsp+0x40]
    0x1fde256: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fde25b: mov    rdi,rax
    0x1fde25e: call   1f92bf0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x1fde263: mov    rdi,rax
    0x1fde266: mov    rsi,r12
    0x1fde269: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fde26e: mov    rdi,QWORD PTR [rbp+0x98]
    0x1fde275: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x1fde27a: mov    ebx,eax
    0x1fde27c: mov    rdi,QWORD PTR [rsp+0x38]
    0x1fde281: call   1faecc0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fde286: mov    rdi,rax
    0x1fde289: call   1eb08c0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x1fde28e: mov    DWORD PTR [rax],ebx
    0x1fde290: mov    rdi,r14
    0x1fde293: call   1fb9318 <GameCore::City::Growth::GetTurnsUntilGrowth() const@plt>
    0x1fde298: mov    ebx,eax
    0x1fde29a: mov    rdi,r14
    0x1fde29d: call   1fb9310 <GameCore::City::Growth::GetHousing() const@plt>
    0x1fde2a2: mov    r12d,eax
    0x1fde2a5: mov    rdi,QWORD PTR [rbp+0x98]
    0x1fde2ac: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x1fde2b1: mov    QWORD PTR [rsp+0x50],rbp
    0x1fde2b6: mov    DWORD PTR [rsp+0x1c],ebx
    0x1fde2ba: cmp    ebx,DWORD PTR [rbp+0x288]
    0x1fde2c0: mov    ebx,eax
    0x1fde2c2: jge    1fde4cb
    0x1fde2c8: add    r12d,0xffffffff
    0x1fde2cc: sub    r12d,ebx
    0x1fde2cf: add    ebx,0x1
    0x1fde2d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fde2e0: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x1fde2e5: lea    r14,[rsp+0x10]
    0x1fde2ea: lea    r13,[rsp+0x68]
    0x1fde2ef: mov    rdi,r13
    0x1fde2f2: mov    rsi,rax
    0x1fde2f5: mov    edx,r12d
    0x1fde2f8: call   1f28790 <GameCore::Rules::Economic::Instance::GetHousingSurplusReduction(int)@plt>
    0x1fde2fd: mov    rdi,r13
    0x1fde300: lea    rsi,[rsp+0x8]
    0x1fde305: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x1fde30a: test   al,al
    0x1fde30c: je     1fde3cf
    0x1fde312: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x1fde317: lea    rdi,[rsp+0x10]
    0x1fde31c: mov    rsi,rax
    0x1fde31f: mov    edx,r12d
    0x1fde322: call   1f28790 <GameCore::Rules::Economic::Instance::GetHousingSurplusReduction(int)@plt>
    0x1fde327: lea    r13,[rsp+0x8]
    0x1fde32c: mov    rdi,r13
    0x1fde32f: mov    rsi,r14
    0x1fde332: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fde337: mov    rdi,QWORD PTR [rsp+0x48]
    0x1fde33c: call   1faecc0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fde341: mov    rdi,rax
    0x1fde344: call   1eb08c0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x1fde349: mov    ecx,DWORD PTR [rsp+0x1c]
    0x1fde34d: mov    DWORD PTR [rax],ecx
    0x1fde34f: lea    r13,[rsp+0x30]
    0x1fde354: mov    rdi,r13
    0x1fde357: lea    rsi,[rsp+0x18]
    0x1fde35c: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x1fde361: mov    esi,0x1
    0x1fde366: lea    r15,[rsp+0x20]
    0x1fde36b: mov    rdi,r15
    0x1fde36e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fde373: mov    r13d,ebx
    0x1fde376: lea    rbx,[rsp+0x28]
    0x1fde37b: mov    rdi,rbx
    0x1fde37e: lea    rsi,[rsp+0x8]
    0x1fde383: mov    rdx,r15
    0x1fde386: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x1fde38b: mov    rdi,r14
    0x1fde38e: lea    rsi,[rsp+0x30]
    0x1fde393: mov    rdx,rbx
    0x1fde396: mov    ebx,r13d
    0x1fde399: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fde39e: mov    rdi,QWORD PTR [rsp+0x40]
    0x1fde3a3: call   1f05750 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fde3a8: mov    rdi,rax
    0x1fde3ab: call   1f92bf0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x1fde3b0: mov    rdi,rax
    0x1fde3b3: mov    rsi,r14
    0x1fde3b6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fde3bb: mov    rdi,QWORD PTR [rsp+0x38]
    0x1fde3c0: call   1faecc0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fde3c5: mov    rdi,rax
    0x1fde3c8: call   1eb08c0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x1fde3cd: mov    DWORD PTR [rax],ebx
    0x1fde3cf: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x1fde3d4: mov    rdi,rax
    0x1fde3d7: mov    esi,ebx
    0x1fde3d9: call   1e7c5f0 <GameCore::Rules::Economic::Instance::GetGrowthThreshold(int)@plt>
    0x1fde3de: lea    rdi,[rsp+0x10]
    0x1fde3e3: mov    esi,eax
    0x1fde3e5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fde3ea: lea    r14,[rsp+0x60]
    0x1fde3ef: mov    rdi,r14
    0x1fde3f2: lea    rsi,[rsp+0x8]
    0x1fde3f7: mov    r13d,ebx
    0x1fde3fa: lea    r15,[rsp+0x18]
    0x1fde3ff: mov    rdx,r15
    0x1fde402: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fde407: xor    esi,esi
    0x1fde409: lea    rbp,[rsp+0x28]
    0x1fde40e: mov    rdi,rbp
    0x1fde411: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fde416: mov    rdi,r14
    0x1fde419: mov    rsi,rbp
    0x1fde41c: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fde421: test   al,al
    0x1fde423: je     1fde4cb
    0x1fde429: lea    rbx,[rsp+0x20]
    0x1fde42e: mov    rdi,rbx
    0x1fde431: lea    rsi,[rsp+0x8]
    0x1fde436: mov    rdx,r15
    0x1fde439: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fde43e: mov    rdi,rbp
    0x1fde441: lea    rsi,[rsp+0x10]
    0x1fde446: mov    rdx,rbx
    0x1fde449: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x1fde44e: mov    rdi,rbp
    0x1fde451: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1fde456: mov    r14d,r12d
    0x1fde459: mov    r12,rbp
    0x1fde45c: mov    ebp,DWORD PTR [rsp+0x1c]
    0x1fde460: add    ebp,eax
    0x1fde462: mov    esi,0x2
    0x1fde467: mov    rdi,rbx
    0x1fde46a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fde46f: mov    rdi,r12
    0x1fde472: mov    rsi,r15
    0x1fde475: mov    rdx,rbx
    0x1fde478: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x1fde47d: xor    esi,esi
    0x1fde47f: lea    rbx,[rsp+0x58]
    0x1fde484: mov    rdi,rbx
    0x1fde487: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fde48c: mov    rdi,r12
    0x1fde48f: mov    rsi,rbx
    0x1fde492: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x1fde497: test   al,al
    0x1fde499: mov    rsi,r12
    0x1fde49c: mov    r12d,r14d
    0x1fde49f: cmovne rsi,rbx
    0x1fde4a3: mov    rdi,r15
    0x1fde4a6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fde4ab: add    r12d,0xffffffff
    0x1fde4af: add    r13d,0x1
    0x1fde4b3: mov    rax,QWORD PTR [rsp+0x50]
    0x1fde4b8: mov    DWORD PTR [rsp+0x1c],ebp
    0x1fde4bc: cmp    ebp,DWORD PTR [rax+0x288]
    0x1fde4c2: mov    ebx,r13d
    0x1fde4c5: jl     1fde2e0
    0x1fde4cb: add    rsp,0x78
    0x1fde4cf: pop    rbx
    0x1fde4d0: pop    r12
    0x1fde4d2: pop    r13
    0x1fde4d4: pop    r14
    0x1fde4d6: pop    r15
    0x1fde4d8: pop    rbp
    0x1fde4d9: ret
    */
    xp2::unimplemented(0x1fde140);
}

// XP2 pending 0x1fde5f0
const GameCore::Map::Plot::Instance * CityBuild::GetBestLocationFor(GameCore::BuildingTypes building, GameCore::PlotCoord * districtLocation, GameCore::FixedPoint * currentValue) const {
    /* XP2 assembly
    0x1fde5f0: push   rbp
    0x1fde5f1: push   r15
    0x1fde5f3: push   r14
    0x1fde5f5: push   r13
    0x1fde5f7: push   r12
    0x1fde5f9: push   rbx
    0x1fde5fa: sub    rsp,0x58
    0x1fde5fe: mov    r15,rcx
    0x1fde601: mov    rbp,rdx
    0x1fde604: mov    r14d,esi
    0x1fde607: mov    r12,rdi
    0x1fde60a: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fde60f: mov    rdi,rax
    0x1fde612: mov    esi,r14d
    0x1fde615: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x1fde61a: mov    rbx,rax
    0x1fde61d: mov    rdi,rbx
    0x1fde620: call   1eb3090 <GameCore::Definition::Building::IsRequiresPlacement() const@plt>
    0x1fde625: test   al,al
    0x1fde627: je     1fde8af
    0x1fde62d: mov    rdi,rbx
    0x1fde630: call   1e131e0 <GameCore::Definition::Building::GetAdjacentDistrictReference() const@plt>
    0x1fde635: mov    QWORD PTR [rsp+0x20],0xffffffffffffffff
    0x1fde63e: test   rax,rax
    0x1fde641: mov    QWORD PTR [rsp+0x38],r15
    0x1fde646: mov    QWORD PTR [rsp+0x30],rbp
    0x1fde64b: je     1fde695
    0x1fde64d: mov    rdi,rbx
    0x1fde650: call   1e131e0 <GameCore::Definition::Building::GetAdjacentDistrictReference() const@plt>
    0x1fde655: mov    rdi,rax
    0x1fde658: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x1fde65d: mov    ebx,eax
    0x1fde65f: cmp    ebx,0xffffffff
    0x1fde662: je     1fde695
    0x1fde664: mov    rdi,QWORD PTR [r12+0x98]
    0x1fde66c: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fde671: xor    edx,edx
    0x1fde673: mov    ecx,0x1
    0x1fde678: mov    rdi,rax
    0x1fde67b: mov    esi,ebx
    0x1fde67d: call   1fb9148 <GameCore::City::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const@plt>
    0x1fde682: test   eax,eax
    0x1fde684: sete   al
    0x1fde687: mov    DWORD PTR [rsp+0xc],eax
    0x1fde68b: movsxd rax,ebx
    0x1fde68e: mov    QWORD PTR [rsp+0x20],rax
    0x1fde693: jmp    1fde69d
    0x1fde695: mov    DWORD PTR [rsp+0xc],0x0
    0x1fde69d: lea    rdi,[rsp+0x8]
    0x1fde6a2: xor    esi,esi
    0x1fde6a4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fde6a9: lea    rdi,[rsp+0x18]
    0x1fde6ae: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1fde6b3: lea    rdi,[rsp+0x28]
    0x1fde6b8: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1fde6bd: lea    rbp,[r12+0x4d0]
    0x1fde6c5: mov    rdi,rbp
    0x1fde6c8: call   1f79fb0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fde6cd: mov    rbx,rax
    0x1fde6d0: mov    QWORD PTR [rsp+0x50],rbp
    0x1fde6d5: mov    rdi,rbp
    0x1fde6d8: call   1eaa9a0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fde6dd: mov    rbp,rax
    0x1fde6e0: cmp    rbx,rbp
    0x1fde6e3: je     1fde85d
    0x1fde6e9: movsxd rax,r14d
    0x1fde6ec: mov    QWORD PTR [rsp+0x40],rax
    0x1fde6f1: mov    QWORD PTR [rsp+0x48],r12
    0x1fde6f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x1fde700: mov    rdi,rbx
    0x1fde703: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fde708: mov    r15,rax
    0x1fde70b: lea    r14,[r15+0x8]
    0x1fde70f: mov    rdi,r14
    0x1fde712: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x1fde717: test   al,al
    0x1fde719: je     1fde850
    0x1fde71f: mov    rsi,QWORD PTR [r15+0x48]
    0x1fde723: mov    rdi,r12
    0x1fde726: call   1e29770 <GameCore::AI::CityBuild::IsValidReservation(GameCore::AI::CityPlotReservationInfo const&) const@plt>
    0x1fde72b: test   al,al
    0x1fde72d: jne    1fde850
    0x1fde733: cmp    BYTE PTR [r15+0x5a],0x0
    0x1fde738: je     1fde850
    0x1fde73e: cmp    BYTE PTR [r15+0x56],0x0
    0x1fde743: je     1fde850
    0x1fde749: mov    rax,QWORD PTR [r15+0x28]
    0x1fde74d: mov    rcx,QWORD PTR [rsp+0x40]
    0x1fde752: lea    rsi,[rax+rcx*4]
    0x1fde756: lea    r12,[rsp+0x10]
    0x1fde75b: mov    rdi,r12
    0x1fde75e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fde763: mov    rdi,r12
    0x1fde766: mov    rsi,QWORD PTR [rip+0x1b2dc1b]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fde76d: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fde772: test   al,al
    0x1fde774: je     1fde83c
    0x1fde77a: lea    rdi,[rsp+0x18]
    0x1fde77f: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x1fde784: test   al,al
    0x1fde786: je     1fde79f
    0x1fde788: lea    rdi,[rsp+0x10]
    0x1fde78d: lea    rsi,[rsp+0x8]
    0x1fde792: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fde797: test   al,al
    0x1fde799: je     1fde83c
    0x1fde79f: cmp    BYTE PTR [rsp+0xc],0x0
    0x1fde7a4: je     1fde802
    0x1fde7a6: xor    r13d,r13d
    0x1fde7a9: nop    DWORD PTR [rax+0x0]
    0x1fde7b0: movsx  rsi,WORD PTR [r15+r13*2+0x10]
    0x1fde7b6: test   rsi,rsi
    0x1fde7b9: js     1fde7f6
    0x1fde7bb: mov    rdi,QWORD PTR [rsp+0x50]
    0x1fde7c0: call   1f03370 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fde7c5: mov    rdi,rax
    0x1fde7c8: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fde7cd: mov    r12,rax
    0x1fde7d0: cmp    BYTE PTR [r12+0x55],0x0
    0x1fde7d6: je     1fde7f6
    0x1fde7d8: mov    rax,QWORD PTR [r12+0x20]
    0x1fde7dd: mov    rcx,QWORD PTR [rsp+0x20]
    0x1fde7e2: lea    rdi,[rax+rcx*4]
    0x1fde7e6: mov    rsi,QWORD PTR [rip+0x1b2db9b]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fde7ed: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fde7f2: test   al,al
    0x1fde7f4: jne    1fde81b
    0x1fde7f6: add    r13,0x1
    0x1fde7fa: cmp    r13,0x6
    0x1fde7fe: jb     1fde7b0
    0x1fde800: jmp    1fde83c
    0x1fde802: mov    rax,QWORD PTR [r14]
    0x1fde805: mov    QWORD PTR [rsp+0x18],rax
    0x1fde80a: lea    rdi,[rsp+0x8]
    0x1fde80f: lea    rsi,[rsp+0x10]
    0x1fde814: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fde819: jmp    1fde83c
    0x1fde81b: mov    rax,QWORD PTR [r14]
    0x1fde81e: mov    QWORD PTR [rsp+0x18],rax
    0x1fde823: lea    rdi,[rsp+0x8]
    0x1fde828: lea    rsi,[rsp+0x10]
    0x1fde82d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fde832: mov    rax,QWORD PTR [r12+0x8]
    0x1fde837: mov    QWORD PTR [rsp+0x28],rax
    0x1fde83c: mov    r12,QWORD PTR [rsp+0x48]
    0x1fde841: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fde850: add    rbx,0x78
    0x1fde854: cmp    rbx,rbp
    0x1fde857: jne    1fde700
    0x1fde85d: lea    rdi,[rsp+0x18]
    0x1fde862: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x1fde867: test   al,al
    0x1fde869: je     1fde8af
    0x1fde86b: mov    rcx,QWORD PTR [rsp+0x30]
    0x1fde870: test   rcx,rcx
    0x1fde873: setne  al
    0x1fde876: and    al,BYTE PTR [rsp+0xc]
    0x1fde87a: cmp    al,0x1
    0x1fde87c: jne    1fde886
    0x1fde87e: mov    rax,QWORD PTR [rsp+0x28]
    0x1fde883: mov    QWORD PTR [rcx],rax
    0x1fde886: mov    rdi,QWORD PTR [rsp+0x38]
    0x1fde88b: test   rdi,rdi
    0x1fde88e: je     1fde89a
    0x1fde890: lea    rsi,[rsp+0x8]
    0x1fde895: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fde89a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1fde89f: mov    rcx,QWORD PTR [rax]
    0x1fde8a2: lea    rsi,[rsp+0x18]
    0x1fde8a7: mov    rdi,rax
    0x1fde8aa: call   QWORD PTR [rcx+0x78]
    0x1fde8ad: jmp    1fde8b1
    0x1fde8af: xor    eax,eax
    0x1fde8b1: add    rsp,0x58
    0x1fde8b5: pop    rbx
    0x1fde8b6: pop    r12
    0x1fde8b8: pop    r13
    0x1fde8ba: pop    r14
    0x1fde8bc: pop    r15
    0x1fde8be: pop    rbp
    0x1fde8bf: ret
    */
    xp2::unimplemented(0x1fde5f0);
}

// XP2 pending 0x1fde8c0
const GameCore::Map::Plot::Instance * CityBuild::GetBestLocationFor(GameCore::DistrictTypes district, bool mustBeClear) const {
    /* XP2 assembly
    0x1fde8c0: push   rbp
    0x1fde8c1: push   r15
    0x1fde8c3: push   r14
    0x1fde8c5: push   r13
    0x1fde8c7: push   r12
    0x1fde8c9: push   rbx
    0x1fde8ca: sub    rsp,0x28
    0x1fde8ce: mov    ebx,edx
    0x1fde8d0: mov    r12d,esi
    0x1fde8d3: mov    r15,rdi
    0x1fde8d6: mov    rdi,QWORD PTR [r15+0x98]
    0x1fde8dd: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fde8e2: xor    edx,edx
    0x1fde8e4: mov    ecx,0x1
    0x1fde8e9: mov    rdi,rax
    0x1fde8ec: mov    esi,r12d
    0x1fde8ef: call   1fb9148 <GameCore::City::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const@plt>
    0x1fde8f4: test   eax,eax
    0x1fde8f6: jle    1fde945
    0x1fde8f8: mov    rdi,QWORD PTR [r15+0x98]
    0x1fde8ff: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fde904: xor    ebx,ebx
    0x1fde906: xor    edx,edx
    0x1fde908: mov    rdi,rax
    0x1fde90b: mov    esi,r12d
    0x1fde90e: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x1fde913: mov    rbp,rax
    0x1fde916: test   rbp,rbp
    0x1fde919: je     1fdea9c
    0x1fde91f: mov    rdi,rbp
    0x1fde922: call   1fb8d68 <GameCore::District::Instance::IsPillaged() const@plt>
    0x1fde927: test   al,al
    0x1fde929: je     1fdea9a
    0x1fde92f: mov    rdi,rbp
    0x1fde932: add    rsp,0x28
    0x1fde936: pop    rbx
    0x1fde937: pop    r12
    0x1fde939: pop    r13
    0x1fde93b: pop    r14
    0x1fde93d: pop    r15
    0x1fde93f: pop    rbp
    0x1fde940: jmp    1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x1fde945: mov    DWORD PTR [rsp+0x24],ebx
    0x1fde949: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x1fde94e: lea    rdi,[rsp+0x18]
    0x1fde953: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1fde958: lea    rdi,[rsp+0x10]
    0x1fde95d: xor    esi,esi
    0x1fde95f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fde964: lea    rbx,[r15+0x4d0]
    0x1fde96b: mov    rdi,rbx
    0x1fde96e: call   1f79fb0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fde973: mov    rbp,rax
    0x1fde976: mov    rdi,rbx
    0x1fde979: call   1eaa9a0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fde97e: mov    rbx,rax
    0x1fde981: cmp    rbp,rbx
    0x1fde984: je     1fdea6f
    0x1fde98a: movsxd r14,r12d
    0x1fde98d: mov    r12b,0x1
    0x1fde990: mov    DWORD PTR [rsp+0xc],0x0
    0x1fde998: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fde9a0: mov    rdi,rbp
    0x1fde9a3: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fde9a8: mov    r13,rax
    0x1fde9ab: lea    rdi,[r13+0x8]
    0x1fde9af: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x1fde9b4: test   al,al
    0x1fde9b6: je     1fdea60
    0x1fde9bc: mov    rsi,QWORD PTR [r13+0x48]
    0x1fde9c0: test   rsi,rsi
    0x1fde9c3: je     1fdea60
    0x1fde9c9: mov    rdi,r15
    0x1fde9cc: call   1e29770 <GameCore::AI::CityBuild::IsValidReservation(GameCore::AI::CityPlotReservationInfo const&) const@plt>
    0x1fde9d1: test   al,al
    0x1fde9d3: jne    1fdea60
    0x1fde9d9: cmp    BYTE PTR [r13+0x5a],0x0
    0x1fde9de: jne    1fde9e7
    0x1fde9e0: cmp    BYTE PTR [r13+0x57],0x0
    0x1fde9e5: je     1fdea60
    0x1fde9e7: cmp    BYTE PTR [r13+0x55],0x0
    0x1fde9ec: je     1fdea60
    0x1fde9ee: mov    rax,QWORD PTR [r13+0x20]
    0x1fde9f2: lea    rdi,[rax+r14*4]
    0x1fde9f6: mov    rsi,QWORD PTR [rip+0x1b2d98b]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fde9fd: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fdea02: test   al,al
    0x1fdea04: je     1fdea60
    0x1fdea06: lea    rdi,[rsp+0x18]
    0x1fdea0b: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x1fdea10: test   al,al
    0x1fdea12: je     1fdea2a
    0x1fdea14: mov    rax,QWORD PTR [r13+0x20]
    0x1fdea18: lea    rdi,[rax+r14*4]
    0x1fdea1c: lea    rsi,[rsp+0x10]
    0x1fdea21: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fdea26: test   al,al
    0x1fdea28: je     1fdea60
    0x1fdea2a: mov    rax,QWORD PTR [r13+0x8]
    0x1fdea2e: mov    QWORD PTR [rsp+0x18],rax
    0x1fdea33: cmp    DWORD PTR [r13+0x4],0xffffffff
    0x1fdea38: sete   r12b
    0x1fdea3c: lea    rsi,[r14*4+0x0]
    0x1fdea44: add    rsi,QWORD PTR [r13+0x20]
    0x1fdea48: lea    rdi,[rsp+0x10]
    0x1fdea4d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fdea52: movzx  eax,BYTE PTR [r13+0x5a]
    0x1fdea57: mov    DWORD PTR [rsp+0xc],eax
    0x1fdea5b: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fdea60: add    rbp,0x78
    0x1fdea64: cmp    rbx,rbp
    0x1fdea67: jne    1fde9a0
    0x1fdea6d: jmp    1fdea7a
    0x1fdea6f: mov    DWORD PTR [rsp+0xc],0x0
    0x1fdea77: mov    r12b,0x1
    0x1fdea7a: lea    rdi,[rsp+0x18]
    0x1fdea7f: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x1fdea84: test   al,al
    0x1fdea86: je     1fdea9a
    0x1fdea88: or     r12b,BYTE PTR [rsp+0xc]
    0x1fdea8d: test   r12b,0x1
    0x1fdea91: jne    1fdeaae
    0x1fdea93: cmp    BYTE PTR [rsp+0x24],0x0
    0x1fdea98: je     1fdeaae
    0x1fdea9a: xor    ebx,ebx
    0x1fdea9c: mov    rax,rbx
    0x1fdea9f: add    rsp,0x28
    0x1fdeaa3: pop    rbx
    0x1fdeaa4: pop    r12
    0x1fdeaa6: pop    r13
    0x1fdeaa8: pop    r14
    0x1fdeaaa: pop    r15
    0x1fdeaac: pop    rbp
    0x1fdeaad: ret
    0x1fdeaae: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1fdeab3: mov    rcx,QWORD PTR [rax]
    0x1fdeab6: lea    rsi,[rsp+0x18]
    0x1fdeabb: mov    rdi,rax
    0x1fdeabe: call   QWORD PTR [rcx+0x78]
    0x1fdeac1: mov    rbx,rax
    0x1fdeac4: jmp    1fdea9c
    */
    xp2::unimplemented(0x1fde8c0);
}

// XP2 pending 0x1fdead0
GameCore::FixedPoint CityBuild::OddsOfBuilding(GameCore::BuildingTypes building, int numTurns) const {
    /* XP2 assembly
    0x1fdead0: push   rbp
    0x1fdead1: push   r15
    0x1fdead3: push   r14
    0x1fdead5: push   rbx
    0x1fdead6: push   rax
    0x1fdead7: mov    r15d,edx
    0x1fdeada: mov    rbp,rsi
    0x1fdeadd: mov    r14,rdi
    0x1fdeae0: mov    rdi,QWORD PTR [rbp+0x98]
    0x1fdeae7: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fdeaec: mov    rdi,rax
    0x1fdeaef: mov    esi,r15d
    0x1fdeaf2: call   1e68120 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::BuildingTypes) const@plt>
    0x1fdeaf7: test   al,al
    0x1fdeaf9: je     1fdeb08
    0x1fdeafb: movss  xmm0,DWORD PTR [rip+0xe1c169]        # 2dfac6c <_fini+0xc98>
    0x1fdeb03: jmp    1fdeb8e
    0x1fdeb08: mov    rdi,QWORD PTR [rbp+0x98]
    0x1fdeb0f: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fdeb14: mov    edi,eax
    0x1fdeb16: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fdeb1b: mov    rdi,rax
    0x1fdeb1e: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x1fdeb23: add    rbp,0x178
    0x1fdeb2a: mov    rdi,rbp
    0x1fdeb2d: call   1e9d170 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fdeb32: mov    rbx,rax
    0x1fdeb35: mov    rdi,rbp
    0x1fdeb38: call   1e36600 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fdeb3d: mov    rbp,rax
    0x1fdeb40: cmp    rbx,rbp
    0x1fdeb43: je     1fdeb7c
    0x1fdeb45: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdeb50: xor    esi,esi
    0x1fdeb52: mov    rdi,rbx
    0x1fdeb55: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x1fdeb5a: test   al,al
    0x1fdeb5c: je     1fdeb73
    0x1fdeb5e: mov    rdi,rbx
    0x1fdeb61: call   1f47b80 <GameCore::AI::Control::UnitRequestContract const* GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>() const@plt>
    0x1fdeb66: mov    rdi,rax
    0x1fdeb69: call   1e6ec90 <GameCore::AI::Control::UnitRequestContract::GetBuilding() const@plt>
    0x1fdeb6e: cmp    eax,r15d
    0x1fdeb71: je     1fdeb86
    0x1fdeb73: add    rbx,0x10
    0x1fdeb77: cmp    rbp,rbx
    0x1fdeb7a: jne    1fdeb50
    0x1fdeb7c: movss  xmm0,DWORD PTR [rip+0xe1d7d0]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x1fdeb84: jmp    1fdeb8e
    0x1fdeb86: movss  xmm0,DWORD PTR [rip+0xe1d7ca]        # 2dfc358 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa8>
    0x1fdeb8e: mov    rdi,r14
    0x1fdeb91: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x1fdeb96: mov    rax,r14
    0x1fdeb99: add    rsp,0x8
    0x1fdeb9d: pop    rbx
    0x1fdeb9e: pop    r14
    0x1fdeba0: pop    r15
    0x1fdeba2: pop    rbp
    0x1fdeba3: ret
    */
    xp2::unimplemented(0x1fdead0);
}

// XP2 pending 0x1fdebb0
GameCore::FixedPoint CityBuild::OddsOfBuilding(GameCore::UnitTypes unit, int numTurns) const {
    /* XP2 assembly
    0x1fdebb0: push   rbp
    0x1fdebb1: push   r15
    0x1fdebb3: push   r14
    0x1fdebb5: push   r12
    0x1fdebb7: push   rbx
    0x1fdebb8: sub    rsp,0x10
    0x1fdebbc: mov    r12d,edx
    0x1fdebbf: mov    rbp,rsi
    0x1fdebc2: mov    r14,rdi
    0x1fdebc5: mov    rdi,QWORD PTR [rbp+0x98]
    0x1fdebcc: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fdebd1: mov    rdi,rax
    0x1fdebd4: mov    esi,r12d
    0x1fdebd7: call   1f6e7b0 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes) const@plt>
    0x1fdebdc: test   al,al
    0x1fdebde: je     1fdebea
    0x1fdebe0: mov    esi,0x1
    0x1fdebe5: jmp    1fdecda
    0x1fdebea: mov    rdi,QWORD PTR [rbp+0x98]
    0x1fdebf1: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fdebf6: mov    DWORD PTR [rsp],0x0
    0x1fdebfd: xor    r15d,r15d
    0x1fdec00: xor    edx,edx
    0x1fdec02: xor    ecx,ecx
    0x1fdec04: xor    r8d,r8d
    0x1fdec07: xor    r9d,r9d
    0x1fdec0a: mov    rdi,rax
    0x1fdec0d: mov    esi,r12d
    0x1fdec10: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x1fdec15: test   al,al
    0x1fdec17: je     1fdecd8
    0x1fdec1d: mov    rdi,QWORD PTR [rbp+0x98]
    0x1fdec24: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fdec29: mov    edi,eax
    0x1fdec2b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fdec30: mov    rdi,rax
    0x1fdec33: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x1fdec38: add    rbp,0x178
    0x1fdec3f: mov    rdi,rbp
    0x1fdec42: call   1e9d170 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fdec47: mov    rbx,rax
    0x1fdec4a: mov    rdi,rbp
    0x1fdec4d: call   1e36600 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fdec52: mov    rbp,rax
    0x1fdec55: cmp    rbx,rbp
    0x1fdec58: je     1fdecb9
    0x1fdec5a: xor    r15d,r15d
    0x1fdec5d: nop    DWORD PTR [rax]
    0x1fdec60: xor    esi,esi
    0x1fdec62: mov    rdi,rbx
    0x1fdec65: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x1fdec6a: test   al,al
    0x1fdec6c: je     1fdecb0
    0x1fdec6e: mov    rdi,rbx
    0x1fdec71: call   1f47b80 <GameCore::AI::Control::UnitRequestContract const* GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>() const@plt>
    0x1fdec76: mov    rdi,rax
    0x1fdec79: call   1e5bb00 <GameCore::AI::Control::UnitRequestContract::GetUnit() const@plt>
    0x1fdec7e: cmp    eax,r12d
    0x1fdec81: jne    1fdecb0
    0x1fdec83: mov    rdi,rbx
    0x1fdec86: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x1fdec8b: mov    rdi,rax
    0x1fdec8e: call   1f353a0 <GameCore::AI::Control::Contract::GetPriority() const@plt>
    0x1fdec93: cmp    r15d,eax
    0x1fdec96: jg     1fdecb0
    0x1fdec98: mov    rdi,rbx
    0x1fdec9b: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x1fdeca0: mov    rdi,rax
    0x1fdeca3: call   1f353a0 <GameCore::AI::Control::Contract::GetPriority() const@plt>
    0x1fdeca8: mov    r15d,eax
    0x1fdecab: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fdecb0: add    rbx,0x10
    0x1fdecb4: cmp    rbp,rbx
    0x1fdecb7: jne    1fdec60
    0x1fdecb9: cvtsi2ss xmm0,r15d
    0x1fdecbe: mulss  xmm0,DWORD PTR [rip+0xe1d696]        # 2dfc35c <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xac>
    0x1fdecc6: addss  xmm0,DWORD PTR [rip+0xe1d686]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x1fdecce: mov    rdi,r14
    0x1fdecd1: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x1fdecd6: jmp    1fdece2
    0x1fdecd8: xor    esi,esi
    0x1fdecda: mov    rdi,r14
    0x1fdecdd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdece2: mov    rax,r14
    0x1fdece5: add    rsp,0x10
    0x1fdece9: pop    rbx
    0x1fdecea: pop    r12
    0x1fdecec: pop    r14
    0x1fdecee: pop    r15
    0x1fdecf0: pop    rbp
    0x1fdecf1: ret
    */
    xp2::unimplemented(0x1fdebb0);
}

// XP2 pending 0x1fded00
GameCore::FixedPoint CityBuild::CachedPresentValueOf(GameCore::UnitTypes unit) const {
    /* XP2 assembly
    0x1fded00: push   rbp
    0x1fded01: push   r14
    0x1fded03: push   rbx
    0x1fded04: sub    rsp,0x10
    0x1fded08: mov    ebp,edx
    0x1fded0a: mov    rbx,rsi
    0x1fded0d: mov    r14,rdi
    0x1fded10: lea    rdi,[rbx+0x4d0]
    0x1fded17: call   1e23c20 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fded1c: test   eax,eax
    0x1fded1e: je     1fded57
    0x1fded20: lea    rdi,[rsp+0x8]
    0x1fded25: xor    esi,esi
    0x1fded27: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fded2c: cmp    ebp,0xffffffff
    0x1fded2f: je     1fded50
    0x1fded31: add    rbx,0x5c0
    0x1fded38: movsxd rsi,ebp
    0x1fded3b: mov    rdi,rbx
    0x1fded3e: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x1fded43: lea    rdi,[rsp+0x8]
    0x1fded48: mov    rsi,rax
    0x1fded4b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fded50: lea    rsi,[rsp+0x8]
    0x1fded55: jmp    1fded5e
    0x1fded57: mov    rsi,QWORD PTR [rip+0x1b2d62a]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fded5e: mov    rdi,r14
    0x1fded61: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fded66: mov    rax,r14
    0x1fded69: add    rsp,0x10
    0x1fded6d: pop    rbx
    0x1fded6e: pop    r14
    0x1fded70: pop    rbp
    0x1fded71: ret
    */
    xp2::unimplemented(0x1fded00);
}

// XP2 pending 0x1fded80
int CityBuild::NumUnimprovedResources(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x1fded80: push   rax
    0x1fded81: add    rdi,0x390
    0x1fded88: movsxd rsi,esi
    0x1fded8b: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fded90: mov    eax,DWORD PTR [rax]
    0x1fded92: pop    rcx
    0x1fded93: ret
    */
    xp2::unimplemented(0x1fded80);
}

// XP2 pending 0x1fdeda0
bool CityBuild::HasFeature(GameCore::FeatureTypes feature, bool mayHaveDistrict, bool mayHaveImprovement) const {
    /* XP2 assembly
    0x1fdeda0: push   rbp
    0x1fdeda1: push   r15
    0x1fdeda3: push   r14
    0x1fdeda5: push   r12
    0x1fdeda7: push   rbx
    0x1fdeda8: mov    r14d,ecx
    0x1fdedab: mov    r15d,edx
    0x1fdedae: mov    r12d,esi
    0x1fdedb1: mov    rbx,rdi
    0x1fdedb4: add    rbx,0x4d0
    0x1fdedbb: mov    rdi,rbx
    0x1fdedbe: call   1f79fb0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fdedc3: mov    rbp,rax
    0x1fdedc6: mov    rdi,rbx
    0x1fdedc9: call   1eaa9a0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fdedce: mov    rbx,rax
    0x1fdedd1: cmp    rbp,rbx
    0x1fdedd4: je     1fdee15
    0x1fdedd6: cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdede0: mov    rdi,rbp
    0x1fdede3: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdede8: cmp    BYTE PTR [rax+0x5a],0x0
    0x1fdedec: je     1fdee0c
    0x1fdedee: cmp    DWORD PTR [rax+0x4],r12d
    0x1fdedf2: jne    1fdee0c
    0x1fdedf4: test   r15b,r15b
    0x1fdedf7: jne    1fdedff
    0x1fdedf9: cmp    BYTE PTR [rax+0x51],0x0
    0x1fdedfd: jne    1fdee0c
    0x1fdedff: mov    cl,0x1
    0x1fdee01: test   r14b,r14b
    0x1fdee04: jne    1fdee17
    0x1fdee06: cmp    BYTE PTR [rax+0x50],0x0
    0x1fdee0a: je     1fdee17
    0x1fdee0c: add    rbp,0x78
    0x1fdee10: cmp    rbx,rbp
    0x1fdee13: jne    1fdede0
    0x1fdee15: xor    ecx,ecx
    0x1fdee17: mov    eax,ecx
    0x1fdee19: pop    rbx
    0x1fdee1a: pop    r12
    0x1fdee1c: pop    r14
    0x1fdee1e: pop    r15
    0x1fdee20: pop    rbp
    0x1fdee21: ret
    */
    xp2::unimplemented(0x1fdeda0);
}

// XP2 pending 0x1fdee30
bool CityBuild::CanBuildUnit(GameCore::UnitTypes unit) const {
    /* XP2 assembly
    0x1fdee30: push   rbx
    0x1fdee31: mov    ebx,esi
    0x1fdee33: mov    rdi,QWORD PTR [rdi+0x98]
    0x1fdee3a: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fdee3f: mov    rdi,rax
    0x1fdee42: mov    esi,ebx
    0x1fdee44: pop    rbx
    0x1fdee45: jmp    1eae410 <GameCore::City::BuildQueue::IsValidDomainForUnit(GameCore::UnitTypes) const@plt>
    */
    xp2::unimplemented(0x1fdee30);
}

// XP2 pending 0x1fdee50
bool CityBuild::BuildDistrict(GameCore::DistrictTypes district, GameCore::FixedPoint presentValue, GameCore::PlotCoord loc) {
    /* XP2 assembly
    0x1fdee50: push   rbp
    0x1fdee51: push   r15
    0x1fdee53: push   r14
    0x1fdee55: push   r13
    0x1fdee57: push   r12
    0x1fdee59: push   rbx
    0x1fdee5a: sub    rsp,0x38
    0x1fdee5e: mov    r13,rcx
    0x1fdee61: mov    r14,rdx
    0x1fdee64: mov    r12d,esi
    0x1fdee67: mov    r15,rdi
    0x1fdee6a: cmp    r12d,0xffffffff
    0x1fdee6e: jne    1fdef44
    0x1fdee74: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1fdee79: mov    rdi,rax
    0x1fdee7c: mov    esi,r12d
    0x1fdee7f: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x1fdee84: mov    rdi,rax
    0x1fdee87: call   1f5fb10 <GameCore::Definition::District::IsOnePerCity() const@plt>
    0x1fdee8c: test   al,al
    0x1fdee8e: je     1fdef44
    0x1fdee94: mov    rdi,QWORD PTR [r15+0x98]
    0x1fdee9b: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fdeea0: xor    edx,edx
    0x1fdeea2: mov    ecx,0x1
    0x1fdeea7: mov    rdi,rax
    0x1fdeeaa: mov    esi,r12d
    0x1fdeead: call   1fb9148 <GameCore::City::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const@plt>
    0x1fdeeb2: test   eax,eax
    0x1fdeeb4: je     1fdef44
    0x1fdeeba: mov    rdi,QWORD PTR [r15+0x98]
    0x1fdeec1: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fdeec6: mov    rdi,rax
    0x1fdeec9: mov    rsi,r13
    0x1fdeecc: call   1f870f0 <GameCore::City::Districts::GetDistrictAt(GameCore::PlotCoord const&) const@plt>
    0x1fdeed1: test   rax,rax
    0x1fdeed4: je     1fdf036
    0x1fdeeda: mov    rdi,QWORD PTR [r15+0x98]
    0x1fdeee1: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fdeee6: mov    rdi,rax
    0x1fdeee9: mov    rsi,r13
    0x1fdeeec: call   1f870f0 <GameCore::City::Districts::GetDistrictAt(GameCore::PlotCoord const&) const@plt>
    0x1fdeef1: mov    rdi,rax
    0x1fdeef4: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x1fdeef9: cmp    eax,r12d
    0x1fdeefc: jne    1fdf036
    0x1fdef02: mov    rdi,QWORD PTR [r15+0x98]
    0x1fdef09: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fdef0e: mov    rdi,rax
    0x1fdef11: mov    rsi,r13
    0x1fdef14: call   1f870f0 <GameCore::City::Districts::GetDistrictAt(GameCore::PlotCoord const&) const@plt>
    0x1fdef19: mov    rdi,rax
    0x1fdef1c: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x1fdef21: test   al,al
    0x1fdef23: je     1fdef44
    0x1fdef25: mov    rdi,QWORD PTR [r15+0x98]
    0x1fdef2c: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fdef31: mov    rdi,rax
    0x1fdef34: mov    esi,r12d
    0x1fdef37: call   1fa75c0 <GameCore::City::Districts::AreAllPillaged(GameCore::DistrictTypes) const@plt>
    0x1fdef3c: test   al,al
    0x1fdef3e: je     1fdf036
    0x1fdef44: mov    rdi,r13
    0x1fdef47: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x1fdef4c: test   al,al
    0x1fdef4e: jne    1fdef7b
    0x1fdef50: mov    edx,0x1
    0x1fdef55: mov    rdi,r15
    0x1fdef58: mov    esi,r12d
    0x1fdef5b: call   1f9c410 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::DistrictTypes, bool) const@plt>
    0x1fdef60: test   rax,rax
    0x1fdef63: je     1fdef7b
    0x1fdef65: lea    rdi,[rsp+0x8]
    0x1fdef6a: mov    rsi,rax
    0x1fdef6d: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x1fdef72: mov    rax,QWORD PTR [rsp+0x8]
    0x1fdef77: mov    QWORD PTR [r13+0x0],rax
    0x1fdef7b: mov    rdi,QWORD PTR [r15+0x98]
    0x1fdef82: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fdef87: mov    rbx,rax
    0x1fdef8a: mov    rdi,r13
    0x1fdef8d: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x1fdef92: xor    ebp,ebp
    0x1fdef94: test   al,al
    0x1fdef96: je     1fdf038
    0x1fdef9c: xor    edx,edx
    0x1fdef9e: xor    r8d,r8d
    0x1fdefa1: mov    rdi,rbx
    0x1fdefa4: mov    esi,r12d
    0x1fdefa7: mov    rcx,r13
    0x1fdefaa: call   1f50720 <GameCore::City::BuildQueue::CanZone(GameCore::DistrictTypes, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*) const@plt>
    0x1fdefaf: test   al,al
    0x1fdefb1: je     1fdf038
    0x1fdefb7: lea    rbx,[rsp+0x8]
    0x1fdefbc: mov    rdi,rbx
    0x1fdefbf: call   1e35180 <GameCore::City::Operations::Request::Request()@plt>
    0x1fdefc4: mov    edi,r12d
    0x1fdefc7: mov    rsi,r13
    0x1fdefca: mov    rdx,rbx
    0x1fdefcd: call   1e74b90 <GameCore::City::Operations::Build::MakeRequest(GameCore::DistrictTypes, GameCore::PlotCoord const&, GameCore::City::Operations::Request*)@plt>
    0x1fdefd2: call   1ec7780 <GameCore::City::Operations::Manager::Get()@plt>
    0x1fdefd7: mov    rbp,QWORD PTR [rax]
    0x1fdefda: mov    rsi,QWORD PTR [r15+0x98]
    0x1fdefe1: lea    rdx,[rsp+0x8]
    0x1fdefe6: xor    ecx,ecx
    0x1fdefe8: xor    r8d,r8d
    0x1fdefeb: mov    rdi,rax
    0x1fdefee: call   QWORD PTR [rbp+0x50]
    0x1fdeff1: test   al,al
    0x1fdeff3: je     1fdf028
    0x1fdeff5: call   1ef0840 <GameCore::City::Operations::Manager::Edit()@plt>
    0x1fdeffa: mov    rbp,QWORD PTR [rax]
    0x1fdeffd: mov    rsi,QWORD PTR [r15+0x98]
    0x1fdf004: lea    rdx,[rsp+0x8]
    0x1fdf009: xor    ecx,ecx
    0x1fdf00b: mov    rdi,rax
    0x1fdf00e: call   QWORD PTR [rbp+0x58]
    0x1fdf011: add    r15,0x3c0
    0x1fdf018: mov    bpl,0x1
    0x1fdf01b: mov    rdi,r15
    0x1fdf01e: mov    rsi,r14
    0x1fdf021: call   1eb53f0 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild> >(FAutoVariable<FixedPointT<8u>, GameCore::AI::CityBuild>&, FixedPointT<8u> const&)@plt>
    0x1fdf026: jmp    1fdf02a
    0x1fdf028: xor    ebp,ebp
    0x1fdf02a: lea    rdi,[rsp+0x8]
    0x1fdf02f: call   1e3d100 <GameCore::City::Operations::Operation::~Operation()@plt>
    0x1fdf034: jmp    1fdf038
    0x1fdf036: xor    ebp,ebp
    0x1fdf038: mov    eax,ebp
    0x1fdf03a: add    rsp,0x38
    0x1fdf03e: pop    rbx
    0x1fdf03f: pop    r12
    0x1fdf041: pop    r13
    0x1fdf043: pop    r14
    0x1fdf045: pop    r15
    0x1fdf047: pop    rbp
    0x1fdf048: ret
    0x1fdf049: mov    rbx,rax
    0x1fdf04c: lea    rdi,[rsp+0x8]
    0x1fdf051: call   1e3d100 <GameCore::City::Operations::Operation::~Operation()@plt>
    0x1fdf056: mov    rdi,rbx
    0x1fdf059: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fdee50);
}

// XP2 pending 0x1fdf060
int CityBuild::EstimateTurnsToBuild(GameCore::UnitTypes unit, bool includeCurrentBuild) const {
    /* XP2 assembly
    0x1fdf060: push   rbp
    0x1fdf061: push   r15
    0x1fdf063: push   r14
    0x1fdf065: push   r13
    0x1fdf067: push   r12
    0x1fdf069: push   rbx
    0x1fdf06a: push   rax
    0x1fdf06b: mov    r15d,edx
    0x1fdf06e: mov    r13d,esi
    0x1fdf071: mov    r12,rdi
    0x1fdf074: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdf07c: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fdf081: mov    rbx,rax
    0x1fdf084: mov    rbp,rsp
    0x1fdf087: xor    esi,esi
    0x1fdf089: mov    rdi,rbp
    0x1fdf08c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdf091: xor    edx,edx
    0x1fdf093: mov    rdi,rbx
    0x1fdf096: mov    esi,r13d
    0x1fdf099: mov    rcx,rbp
    0x1fdf09c: call   1e45b00 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::UnitTypes, GameCore::MilitaryFormationTypes, FixedPointT<8u>) const@plt>
    0x1fdf0a1: mov    r14d,eax
    0x1fdf0a4: test   r15d,r15d
    0x1fdf0a7: je     1fdf0dd
    0x1fdf0a9: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdf0b1: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fdf0b6: mov    rdi,rax
    0x1fdf0b9: mov    esi,r13d
    0x1fdf0bc: call   1f6e7b0 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes) const@plt>
    0x1fdf0c1: test   al,al
    0x1fdf0c3: jne    1fdf0dd
    0x1fdf0c5: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdf0cd: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fdf0d2: mov    rdi,rax
    0x1fdf0d5: call   1e726c0 <GameCore::City::BuildQueue::GetTurnsLeft() const@plt>
    0x1fdf0da: add    r14d,eax
    0x1fdf0dd: mov    eax,r14d
    0x1fdf0e0: add    rsp,0x8
    0x1fdf0e4: pop    rbx
    0x1fdf0e5: pop    r12
    0x1fdf0e7: pop    r13
    0x1fdf0e9: pop    r14
    0x1fdf0eb: pop    r15
    0x1fdf0ed: pop    rbp
    0x1fdf0ee: ret
    */
    xp2::unimplemented(0x1fdf060);
}

// XP2 pending 0x1fdf0f0
int CityBuild::EstimateTurnsToBuild(GameCore::BuildingTypes building, bool includeCurrentBuild) const {
    /* XP2 assembly
    0x1fdf0f0: push   rbp
    0x1fdf0f1: push   r15
    0x1fdf0f3: push   r14
    0x1fdf0f5: push   r12
    0x1fdf0f7: push   rbx
    0x1fdf0f8: sub    rsp,0x10
    0x1fdf0fc: mov    r15d,edx
    0x1fdf0ff: mov    ebp,esi
    0x1fdf101: mov    r12,rdi
    0x1fdf104: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdf10c: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fdf111: mov    rbx,rax
    0x1fdf114: lea    r14,[rsp+0x8]
    0x1fdf119: xor    esi,esi
    0x1fdf11b: mov    rdi,r14
    0x1fdf11e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdf123: mov    ecx,0xffffffff
    0x1fdf128: mov    r8d,0xffffffff
    0x1fdf12e: mov    rdi,rbx
    0x1fdf131: mov    esi,ebp
    0x1fdf133: mov    rdx,r14
    0x1fdf136: call   1e316c0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::BuildingTypes, FixedPointT<8u>, GameCore::FeatureTypes, GameCore::ResourceTypes) const@plt>
    0x1fdf13b: mov    r14d,eax
    0x1fdf13e: test   r15d,r15d
    0x1fdf141: je     1fdf176
    0x1fdf143: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdf14b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fdf150: mov    rdi,rax
    0x1fdf153: mov    esi,ebp
    0x1fdf155: call   1e68120 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::BuildingTypes) const@plt>
    0x1fdf15a: test   al,al
    0x1fdf15c: jne    1fdf176
    0x1fdf15e: mov    rdi,QWORD PTR [r12+0x98]
    0x1fdf166: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fdf16b: mov    rdi,rax
    0x1fdf16e: call   1e726c0 <GameCore::City::BuildQueue::GetTurnsLeft() const@plt>
    0x1fdf173: add    r14d,eax
    0x1fdf176: mov    eax,r14d
    0x1fdf179: add    rsp,0x10
    0x1fdf17d: pop    rbx
    0x1fdf17e: pop    r12
    0x1fdf180: pop    r14
    0x1fdf182: pop    r15
    0x1fdf184: pop    rbp
    0x1fdf185: ret
    */
    xp2::unimplemented(0x1fdf0f0);
}

// XP2 pending 0x1fdf190
bool CityBuild::GetNextFoodBoundary(int startTurn, int & nextBoundary, int & population, GameCore::FixedPoint & foodLoss) const {
    /* XP2 assembly
    0x1fdf190: push   rbp
    0x1fdf191: push   r15
    0x1fdf193: push   r14
    0x1fdf195: push   r13
    0x1fdf197: push   r12
    0x1fdf199: push   rbx
    0x1fdf19a: sub    rsp,0x18
    0x1fdf19e: mov    QWORD PTR [rsp+0x8],r8
    0x1fdf1a3: mov    rbx,rcx
    0x1fdf1a6: mov    QWORD PTR [rsp+0x10],rdx
    0x1fdf1ab: mov    ebp,esi
    0x1fdf1ad: mov    r15,rdi
    0x1fdf1b0: lea    rdi,[r15+0x2c8]
    0x1fdf1b7: call   1e8d860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fdf1bc: mov    r12,rax
    0x1fdf1bf: lea    rdi,[r15+0x2f0]
    0x1fdf1c6: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fdf1cb: mov    r13,rax
    0x1fdf1ce: add    r15,0x2a0
    0x1fdf1d5: mov    rdi,r15
    0x1fdf1d8: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fdf1dd: mov    r14,rax
    0x1fdf1e0: mov    rdi,r15
    0x1fdf1e3: call   1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fdf1e8: cmp    r14,rax
    0x1fdf1eb: je     1fdf20f
    0x1fdf1ed: mov    r15,rbx
    0x1fdf1f0: sub    rax,r14
    0x1fdf1f3: xor    ebx,ebx
    0x1fdf1f5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdf200: cmp    DWORD PTR [r14+rbx*1],ebp
    0x1fdf204: jg     1fdf213
    0x1fdf206: add    rbx,0x4
    0x1fdf20a: cmp    rax,rbx
    0x1fdf20d: jne    1fdf200
    0x1fdf20f: xor    eax,eax
    0x1fdf211: jmp    1fdf238
    0x1fdf213: add    r12,rbx
    0x1fdf216: mov    rdi,QWORD PTR [rsp+0x8]
    0x1fdf21b: mov    rsi,r12
    0x1fdf21e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fdf223: mov    eax,DWORD PTR [r14+rbx*1]
    0x1fdf227: mov    rcx,QWORD PTR [rsp+0x10]
    0x1fdf22c: mov    DWORD PTR [rcx],eax
    0x1fdf22e: mov    eax,DWORD PTR [r13+rbx*1+0x0]
    0x1fdf233: mov    DWORD PTR [r15],eax
    0x1fdf236: mov    al,0x1
    0x1fdf238: add    rsp,0x18
    0x1fdf23c: pop    rbx
    0x1fdf23d: pop    r12
    0x1fdf23f: pop    r13
    0x1fdf241: pop    r14
    0x1fdf243: pop    r15
    0x1fdf245: pop    rbp
    0x1fdf246: ret
    */
    xp2::unimplemented(0x1fdf190);
}

// XP2 pending 0x1fdf2d0
GameCore::ImprovementTypes CityBuild::GetBestImprovementFor(const GameCore::PlotCoord & plot, const GameCore::Unit::Instance * builder, bool canBuildNow) const {
    /* XP2 assembly
    0x1fdf2d0: push   rbp
    0x1fdf2d1: push   r15
    0x1fdf2d3: push   r14
    0x1fdf2d5: push   r13
    0x1fdf2d7: push   r12
    0x1fdf2d9: push   rbx
    0x1fdf2da: sub    rsp,0x48
    0x1fdf2de: mov    DWORD PTR [rsp+0x1c],ecx
    0x1fdf2e2: mov    rbp,rsi
    0x1fdf2e5: mov    QWORD PTR [rsp+0x20],rdi
    0x1fdf2ea: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x1fdf2f2: mov    DWORD PTR [rsp+0x18],0xffffffff
    0x1fdf2fa: test   rdx,rdx
    0x1fdf2fd: je     1fdf30b
    0x1fdf2ff: mov    rdi,rdx
    0x1fdf302: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x1fdf307: mov    DWORD PTR [rsp+0x18],eax
    0x1fdf30b: mov    rax,QWORD PTR [rsp+0x20]
    0x1fdf310: lea    rbx,[rax+0x4d0]
    0x1fdf317: mov    rdi,rbx
    0x1fdf31a: call   1f79fb0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fdf31f: mov    r14,rax
    0x1fdf322: mov    rdi,rbx
    0x1fdf325: call   1eaa9a0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fdf32a: mov    rbx,rax
    0x1fdf32d: cmp    r14,rbx
    0x1fdf330: je     1fdf50d
    0x1fdf336: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x1fdf33e: mov    QWORD PTR [rsp+0x30],rbp
    0x1fdf343: mov    QWORD PTR [rsp+0x28],rbx
    0x1fdf348: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fdf350: mov    rdi,r14
    0x1fdf353: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdf358: lea    rdi,[rax+0x8]
    0x1fdf35c: mov    rsi,rbp
    0x1fdf35f: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x1fdf364: test   al,al
    0x1fdf366: je     1fdf500
    0x1fdf36c: mov    rdi,r14
    0x1fdf36f: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdf374: mov    r12,rax
    0x1fdf377: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x1fdf37c: mov    rdi,rax
    0x1fdf37f: call   1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x1fdf384: mov    r15d,eax
    0x1fdf387: cmp    BYTE PTR [rsp+0x1c],0x0
    0x1fdf38c: je     1fdf480
    0x1fdf392: xor    esi,esi
    0x1fdf394: lea    rdi,[rsp+0x10]
    0x1fdf399: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdf39e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1fdf3a3: mov    rdi,rax
    0x1fdf3a6: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x1fdf3ab: mov    QWORD PTR [rsp+0x40],rax
    0x1fdf3b0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1fdf3b5: mov    rcx,QWORD PTR [rax]
    0x1fdf3b8: mov    rdi,rax
    0x1fdf3bb: mov    rsi,rbp
    0x1fdf3be: call   QWORD PTR [rcx+0x78]
    0x1fdf3c1: mov    QWORD PTR [rsp+0x38],rax
    0x1fdf3c6: mov    rax,QWORD PTR [rsp+0x20]
    0x1fdf3cb: mov    rdi,QWORD PTR [rax+0x98]
    0x1fdf3d2: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fdf3d7: mov    ebp,eax
    0x1fdf3d9: test   r15d,r15d
    0x1fdf3dc: je     1fdf46d
    0x1fdf3e2: mov    ebx,r15d
    0x1fdf3e5: xor    r13d,r13d
    0x1fdf3e8: xor    r15d,r15d
    0x1fdf3eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fdf3f0: mov    rdi,QWORD PTR [r12+0x30]
    0x1fdf3f5: add    rdi,r13
    0x1fdf3f8: lea    rsi,[rsp+0x10]
    0x1fdf3fd: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fdf402: test   al,al
    0x1fdf404: je     1fdf460
    0x1fdf406: mov    ecx,0x1
    0x1fdf40b: mov    edi,r15d
    0x1fdf40e: mov    esi,ebp
    0x1fdf410: mov    edx,DWORD PTR [rsp+0x18]
    0x1fdf414: call   1f64700 <GameCore::Map::Improvement::Builder::CanBuildImprovement(GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::UnitTypes, bool)@plt>
    0x1fdf419: test   al,al
    0x1fdf41b: je     1fdf460
    0x1fdf41d: xor    r8d,r8d
    0x1fdf420: mov    rdi,QWORD PTR [rsp+0x40]
    0x1fdf425: mov    rsi,QWORD PTR [rsp+0x38]
    0x1fdf42a: mov    edx,r15d
    0x1fdf42d: mov    ecx,ebp
    0x1fdf42f: call   1e3fb40 <GameCore::Map::Improvement::Builder::CanHaveImprovement(GameCore::Map::Plot::Instance const*, GameCore::ImprovementTypes, GameCore::PlayerTypes, bool) const@plt>
    0x1fdf434: test   al,al
    0x1fdf436: je     1fdf460
    0x1fdf438: mov    rsi,QWORD PTR [r12+0x30]
    0x1fdf43d: add    rsi,r13
    0x1fdf440: lea    rdi,[rsp+0x10]
    0x1fdf445: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fdf44a: mov    eax,r15d
    0x1fdf44d: mov    DWORD PTR [rsp+0xc],eax
    0x1fdf451: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdf460: add    r15,0x1
    0x1fdf464: add    r13,0x4
    0x1fdf468: cmp    rbx,r15
    0x1fdf46b: jne    1fdf3f0
    0x1fdf46d: mov    rbp,QWORD PTR [rsp+0x30]
    0x1fdf472: mov    rbx,QWORD PTR [rsp+0x28]
    0x1fdf477: jmp    1fdf500
    0x1fdf47c: nop    DWORD PTR [rax+0x0]
    0x1fdf480: mov    r13,QWORD PTR [r12+0x30]
    0x1fdf485: mov    eax,r15d
    0x1fdf488: cmp    r15d,0x2
    0x1fdf48c: jae    1fdf496
    0x1fdf48e: mov    r15,rax
    0x1fdf491: mov    rcx,r13
    0x1fdf494: jmp    1fdf4d2
    0x1fdf496: lea    rbp,[r13+0x4]
    0x1fdf49a: mov    r15,rax
    0x1fdf49d: lea    rbx,[rax*4-0x4]
    0x1fdf4a5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdf4b0: mov    rdi,r13
    0x1fdf4b3: mov    rsi,rbp
    0x1fdf4b6: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x1fdf4bb: mov    rcx,rbp
    0x1fdf4be: test   al,al
    0x1fdf4c0: jne    1fdf4c5
    0x1fdf4c2: mov    rcx,r13
    0x1fdf4c5: add    rbp,0x4
    0x1fdf4c9: mov    r13,rcx
    0x1fdf4cc: add    rbx,0xfffffffffffffffc
    0x1fdf4d0: jne    1fdf4b0
    0x1fdf4d2: mov    rax,QWORD PTR [r12+0x30]
    0x1fdf4d7: lea    rdx,[rax+r15*4]
    0x1fdf4db: cmp    rcx,rdx
    0x1fdf4de: mov    rbp,QWORD PTR [rsp+0x30]
    0x1fdf4e3: mov    rbx,QWORD PTR [rsp+0x28]
    0x1fdf4e8: je     1fdf500
    0x1fdf4ea: sub    rcx,rax
    0x1fdf4ed: shr    rcx,0x2
    0x1fdf4f1: mov    eax,ecx
    0x1fdf4f3: mov    DWORD PTR [rsp+0xc],eax
    0x1fdf4f7: nop    WORD PTR [rax+rax*1+0x0]
    0x1fdf500: add    r14,0x78
    0x1fdf504: cmp    r14,rbx
    0x1fdf507: jne    1fdf350
    0x1fdf50d: mov    eax,DWORD PTR [rsp+0xc]
    0x1fdf511: add    rsp,0x48
    0x1fdf515: pop    rbx
    0x1fdf516: pop    r12
    0x1fdf518: pop    r13
    0x1fdf51a: pop    r14
    0x1fdf51c: pop    r15
    0x1fdf51e: pop    rbp
    0x1fdf51f: ret
    */
    xp2::unimplemented(0x1fdf2d0);
}

// XP2 pending 0x1fdf520
bool CityBuild::IsReserved(const GameCore::PlotCoord & location) const {
    /* XP2 assembly
    0x1fdf520: push   rbp
    0x1fdf521: push   r15
    0x1fdf523: push   r14
    0x1fdf525: push   r12
    0x1fdf527: push   rbx
    0x1fdf528: sub    rsp,0x10
    0x1fdf52c: mov    r12,rsi
    0x1fdf52f: mov    r14,rdi
    0x1fdf532: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1fdf537: mov    rcx,QWORD PTR [rax]
    0x1fdf53a: mov    rdi,rax
    0x1fdf53d: mov    rsi,r12
    0x1fdf540: call   QWORD PTR [rcx+0x78]
    0x1fdf543: mov    r15b,0x1
    0x1fdf546: test   rax,rax
    0x1fdf549: je     1fdf5ea
    0x1fdf54f: mov    rcx,QWORD PTR [rax]
    0x1fdf552: mov    rdi,rax
    0x1fdf555: call   QWORD PTR [rcx+0x38]
    0x1fdf558: lea    rbx,[rsp+0x8]
    0x1fdf55d: mov    rdi,rbx
    0x1fdf560: mov    rsi,rax
    0x1fdf563: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x1fdf568: mov    rdi,rbx
    0x1fdf56b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x1fdf570: mov    ebx,eax
    0x1fdf572: mov    rdi,QWORD PTR [r14+0x98]
    0x1fdf579: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x1fdf57e: cmp    ebx,eax
    0x1fdf580: jne    1fdf5ea
    0x1fdf582: lea    rbx,[r14+0x4d0]
    0x1fdf589: mov    rdi,rbx
    0x1fdf58c: call   1f79fb0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fdf591: mov    rbp,rax
    0x1fdf594: mov    rdi,rbx
    0x1fdf597: call   1eaa9a0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fdf59c: mov    rbx,rax
    0x1fdf59f: cmp    rbp,rbx
    0x1fdf5a2: je     1fdf5ea
    0x1fdf5a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdf5b0: mov    rdi,rbp
    0x1fdf5b3: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdf5b8: lea    rdi,[rax+0x8]
    0x1fdf5bc: mov    rsi,r12
    0x1fdf5bf: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x1fdf5c4: test   al,al
    0x1fdf5c6: jne    1fdf5d3
    0x1fdf5c8: add    rbp,0x78
    0x1fdf5cc: cmp    rbx,rbp
    0x1fdf5cf: jne    1fdf5b0
    0x1fdf5d1: jmp    1fdf5ea
    0x1fdf5d3: mov    rdi,rbp
    0x1fdf5d6: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdf5db: mov    rsi,QWORD PTR [rax+0x48]
    0x1fdf5df: mov    rdi,r14
    0x1fdf5e2: call   1e29770 <GameCore::AI::CityBuild::IsValidReservation(GameCore::AI::CityPlotReservationInfo const&) const@plt>
    0x1fdf5e7: mov    r15d,eax
    0x1fdf5ea: mov    eax,r15d
    0x1fdf5ed: add    rsp,0x10
    0x1fdf5f1: pop    rbx
    0x1fdf5f2: pop    r12
    0x1fdf5f4: pop    r14
    0x1fdf5f6: pop    r15
    0x1fdf5f8: pop    rbp
    0x1fdf5f9: ret
    */
    xp2::unimplemented(0x1fdf520);
}

// XP2 pending 0x1fdf600
int CityBuild::TryReservePlot(const GameCore::PlotCoord & location, GameCore::IDType controller, GameCore::FixedPoint value, unsigned int tag) {
    /* XP2 assembly
    0x1fdf600: push   rbp
    0x1fdf601: push   r15
    0x1fdf603: push   r14
    0x1fdf605: push   r13
    0x1fdf607: push   r12
    0x1fdf609: push   rbx
    0x1fdf60a: sub    rsp,0x28
    0x1fdf60e: mov    DWORD PTR [rsp+0xc],r8d
    0x1fdf613: mov    r14,rcx
    0x1fdf616: mov    r15d,edx
    0x1fdf619: mov    rbp,rsi
    0x1fdf61c: mov    r13,rdi
    0x1fdf61f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1fdf624: mov    rcx,QWORD PTR [rax]
    0x1fdf627: mov    rdi,rax
    0x1fdf62a: mov    rsi,rbp
    0x1fdf62d: call   QWORD PTR [rcx+0x78]
    0x1fdf630: mov    r12,rax
    0x1fdf633: mov    ebx,0xffffffff
    0x1fdf638: test   r12,r12
    0x1fdf63b: je     1fdf799
    0x1fdf641: mov    rax,QWORD PTR [r12]
    0x1fdf645: mov    rdi,r12
    0x1fdf648: call   QWORD PTR [rax+0x38]
    0x1fdf64b: lea    rbp,[rsp+0x20]
    0x1fdf650: mov    rdi,rbp
    0x1fdf653: mov    rsi,rax
    0x1fdf656: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x1fdf65b: mov    rdi,rbp
    0x1fdf65e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x1fdf663: mov    ebp,eax
    0x1fdf665: mov    rdi,QWORD PTR [r13+0x98]
    0x1fdf66c: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x1fdf671: cmp    ebp,eax
    0x1fdf673: jne    1fdf799
    0x1fdf679: mov    DWORD PTR [rsp+0x14],r15d
    0x1fdf67e: mov    QWORD PTR [rsp+0x18],r14
    0x1fdf683: mov    rdi,QWORD PTR [r13+0x98]
    0x1fdf68a: mov    rsi,r12
    0x1fdf68d: call   1f2fda0 <GameCore::City::CityHexspace::GetCityIndexFromPlot(GameCore::City::Instance const*, GameCore::Map::Plot::Instance const*)@plt>
    0x1fdf692: mov    DWORD PTR [rsp+0x10],eax
    0x1fdf696: mov    rbx,r13
    0x1fdf699: lea    rbp,[r13+0x4d0]
    0x1fdf6a0: mov    rdi,rbp
    0x1fdf6a3: call   1efd3c0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fdf6a8: mov    r14,rax
    0x1fdf6ab: mov    rdi,rbp
    0x1fdf6ae: call   1f8db20 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fdf6b3: mov    r15,rax
    0x1fdf6b6: cmp    r14,r15
    0x1fdf6b9: je     1fdf6ef
    0x1fdf6bb: lea    r13,[rsp+0x20]
    0x1fdf6c0: mov    rdi,r14
    0x1fdf6c3: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdf6c8: lea    rbp,[rax+0x8]
    0x1fdf6cc: mov    rdi,r13
    0x1fdf6cf: mov    rsi,r12
    0x1fdf6d2: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x1fdf6d7: mov    rdi,rbp
    0x1fdf6da: mov    rsi,r13
    0x1fdf6dd: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x1fdf6e2: test   al,al
    0x1fdf6e4: jne    1fdf6f9
    0x1fdf6e6: add    r14,0x78
    0x1fdf6ea: cmp    r15,r14
    0x1fdf6ed: jne    1fdf6c0
    0x1fdf6ef: mov    ebx,0xffffffff
    0x1fdf6f4: jmp    1fdf799
    0x1fdf6f9: mov    rdi,r14
    0x1fdf6fc: call   1e8bb80 <GameCore::AI::CityPlotEvaluation::GetReservation()@plt>
    0x1fdf701: mov    r12,rax
    0x1fdf704: mov    r13,r12
    0x1fdf707: mov    ebp,DWORD PTR [rsp+0x14]
    0x1fdf70b: cmp    DWORD PTR [r12],ebp
    0x1fdf70f: je     1fdf778
    0x1fdf711: mov    rdi,rbx
    0x1fdf714: mov    rsi,r13
    0x1fdf717: call   1e29770 <GameCore::AI::CityBuild::IsValidReservation(GameCore::AI::CityPlotReservationInfo const&) const@plt>
    0x1fdf71c: test   al,al
    0x1fdf71e: je     1fdf778
    0x1fdf720: mov    al,BYTE PTR [rip+0x1c211ea]        # 3c00910 <guard variable for GameCore::AI::CityBuild::TryReservePlot(GameCore::PlotCoord const&, unsigned int, FixedPointT<8u>, unsigned int)::DELTA_RESERVATION_VALUE>
    0x1fdf726: test   al,al
    0x1fdf728: mov    r14d,DWORD PTR [rsp+0xc]
    0x1fdf72d: mov    r15,QWORD PTR [rsp+0x18]
    0x1fdf732: je     1fdf7aa
    0x1fdf734: add    r12,0x4
    0x1fdf738: lea    rdx,[rip+0x1c211c9]        # 3c00908 <GameCore::AI::CityBuild::TryReservePlot(GameCore::PlotCoord const&, unsigned int, FixedPointT<8u>, unsigned int)::DELTA_RESERVATION_VALUE>
    0x1fdf73f: lea    rbx,[rsp+0x20]
    0x1fdf744: mov    rdi,rbx
    0x1fdf747: mov    rsi,r12
    0x1fdf74a: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x1fdf74f: mov    rdi,r15
    0x1fdf752: mov    rsi,rbx
    0x1fdf755: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fdf75a: test   al,al
    0x1fdf75c: mov    ebx,0xffffffff
    0x1fdf761: je     1fdf799
    0x1fdf763: mov    DWORD PTR [r13+0x0],ebp
    0x1fdf767: mov    rdi,r12
    0x1fdf76a: mov    rsi,r15
    0x1fdf76d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fdf772: mov    DWORD PTR [r13+0x8],r14d
    0x1fdf776: jmp    1fdf795
    0x1fdf778: mov    DWORD PTR [r13+0x0],ebp
    0x1fdf77c: add    r12,0x4
    0x1fdf780: mov    rdi,r12
    0x1fdf783: mov    rsi,QWORD PTR [rsp+0x18]
    0x1fdf788: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fdf78d: mov    eax,DWORD PTR [rsp+0xc]
    0x1fdf791: mov    DWORD PTR [r13+0x8],eax
    0x1fdf795: mov    ebx,DWORD PTR [rsp+0x10]
    0x1fdf799: mov    eax,ebx
    0x1fdf79b: add    rsp,0x28
    0x1fdf79f: pop    rbx
    0x1fdf7a0: pop    r12
    0x1fdf7a2: pop    r13
    0x1fdf7a4: pop    r14
    0x1fdf7a6: pop    r15
    0x1fdf7a8: pop    rbp
    0x1fdf7a9: ret
    0x1fdf7aa: lea    rdi,[rip+0x1c2115f]        # 3c00910 <guard variable for GameCore::AI::CityBuild::TryReservePlot(GameCore::PlotCoord const&, unsigned int, FixedPointT<8u>, unsigned int)::DELTA_RESERVATION_VALUE>
    0x1fdf7b1: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x1fdf7b6: test   eax,eax
    0x1fdf7b8: je     1fdf734
    0x1fdf7be: lea    rdi,[rip+0x1c21143]        # 3c00908 <GameCore::AI::CityBuild::TryReservePlot(GameCore::PlotCoord const&, unsigned int, FixedPointT<8u>, unsigned int)::DELTA_RESERVATION_VALUE>
    0x1fdf7c5: mov    esi,0x14
    0x1fdf7ca: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdf7cf: lea    rdi,[rip+0x1c2113a]        # 3c00910 <guard variable for GameCore::AI::CityBuild::TryReservePlot(GameCore::PlotCoord const&, unsigned int, FixedPointT<8u>, unsigned int)::DELTA_RESERVATION_VALUE>
    0x1fdf7d6: call   1fb1160 <__cxa_guard_release@plt>
    0x1fdf7db: mov    r14d,DWORD PTR [rsp+0xc]
    0x1fdf7e0: mov    r15,QWORD PTR [rsp+0x18]
    0x1fdf7e5: mov    ebp,DWORD PTR [rsp+0x14]
    0x1fdf7e9: jmp    1fdf734
    0x1fdf7ee: mov    rbx,rax
    0x1fdf7f1: lea    rdi,[rip+0x1c21118]        # 3c00910 <guard variable for GameCore::AI::CityBuild::TryReservePlot(GameCore::PlotCoord const&, unsigned int, FixedPointT<8u>, unsigned int)::DELTA_RESERVATION_VALUE>
    0x1fdf7f8: call   1ee9f90 <__cxa_guard_abort@plt>
    0x1fdf7fd: mov    rdi,rbx
    0x1fdf800: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fdf600);
}

// XP2 pending 0x1fdf810
GameCore::PlotCoord CityBuild::GetReservedPlot(GameCore::IDType controller, unsigned int tag) const {
    /* XP2 assembly
    0x1fdf810: push   rbp
    0x1fdf811: push   r15
    0x1fdf813: push   r14
    0x1fdf815: push   r12
    0x1fdf817: push   rbx
    0x1fdf818: mov    r15d,ecx
    0x1fdf81b: mov    r12d,edx
    0x1fdf81e: mov    rbp,rsi
    0x1fdf821: mov    r14,rdi
    0x1fdf824: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1fdf829: add    rbp,0x4d0
    0x1fdf830: mov    rdi,rbp
    0x1fdf833: call   1f79fb0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fdf838: mov    rbx,rax
    0x1fdf83b: mov    rdi,rbp
    0x1fdf83e: call   1eaa9a0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fdf843: mov    rbp,rax
    0x1fdf846: cmp    rbx,rbp
    0x1fdf849: je     1fdf89f
    0x1fdf84b: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fdf850: mov    rdi,rbx
    0x1fdf853: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdf858: cmp    QWORD PTR [rax+0x48],0x0
    0x1fdf85d: je     1fdf896
    0x1fdf85f: mov    rdi,rbx
    0x1fdf862: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdf867: mov    rax,QWORD PTR [rax+0x48]
    0x1fdf86b: cmp    DWORD PTR [rax],r12d
    0x1fdf86e: jne    1fdf896
    0x1fdf870: test   r15d,r15d
    0x1fdf873: je     1fdf887
    0x1fdf875: mov    rdi,rbx
    0x1fdf878: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdf87d: mov    rax,QWORD PTR [rax+0x48]
    0x1fdf881: cmp    DWORD PTR [rax+0x8],r15d
    0x1fdf885: jne    1fdf896
    0x1fdf887: mov    rdi,rbx
    0x1fdf88a: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdf88f: mov    rax,QWORD PTR [rax+0x8]
    0x1fdf893: mov    QWORD PTR [r14],rax
    0x1fdf896: add    rbx,0x78
    0x1fdf89a: cmp    rbp,rbx
    0x1fdf89d: jne    1fdf850
    0x1fdf89f: mov    rax,r14
    0x1fdf8a2: pop    rbx
    0x1fdf8a3: pop    r12
    0x1fdf8a5: pop    r14
    0x1fdf8a7: pop    r15
    0x1fdf8a9: pop    rbp
    0x1fdf8aa: ret
    */
    xp2::unimplemented(0x1fdf810);
}

// XP2 pending 0x1fdf8b0
void CityBuild::ReleaseReservation(int curHold, GameCore::IDType controller) {
    /* XP2 assembly
    0x1fdf8b0: push   rbp
    0x1fdf8b1: push   r14
    0x1fdf8b3: push   rbx
    0x1fdf8b4: sub    rsp,0x10
    0x1fdf8b8: mov    ebp,edx
    0x1fdf8ba: mov    rbx,rdi
    0x1fdf8bd: lea    rdi,[rbx+0x3e8]
    0x1fdf8c4: movsxd r14,esi
    0x1fdf8c7: mov    rsi,r14
    0x1fdf8ca: call   1f107b0 <Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fdf8cf: cmp    DWORD PTR [rax],ebp
    0x1fdf8d1: jne    1fdf903
    0x1fdf8d3: add    rbx,0x3d8
    0x1fdf8da: mov    rbp,rsp
    0x1fdf8dd: mov    rdi,rbp
    0x1fdf8e0: call   1e7b600 <GameCore::AI::CityPlotReservationInfo::CityPlotReservationInfo()@plt>
    0x1fdf8e5: mov    rdi,rbx
    0x1fdf8e8: call   1f66cf0 <FAutoVariable<Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CityBuild>::edit()@plt>
    0x1fdf8ed: mov    rdi,rax
    0x1fdf8f0: mov    rsi,r14
    0x1fdf8f3: call   1ed03a0 <Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fdf8f8: mov    rdi,rax
    0x1fdf8fb: mov    rsi,rbp
    0x1fdf8fe: call   1e52880 <GameCore::AI::CityPlotReservationInfo::operator=(GameCore::AI::CityPlotReservationInfo&&)@plt>
    0x1fdf903: add    rsp,0x10
    0x1fdf907: pop    rbx
    0x1fdf908: pop    r14
    0x1fdf90a: pop    rbp
    0x1fdf90b: ret
    */
    xp2::unimplemented(0x1fdf8b0);
}

// XP2 pending 0x1fdf910
void CityBuild::GetBestImprovements(int numBestImprovements, GameCore::FixedPoint minScore, xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & buildUnitHash, xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & unitStartingIndex, xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & locations, xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & improvementHashes, xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & scores) const {
    /* XP2 assembly
    0x1fdf910: push   rbp
    0x1fdf911: push   r15
    0x1fdf913: push   r14
    0x1fdf915: push   r13
    0x1fdf917: push   r12
    0x1fdf919: push   rbx
    0x1fdf91a: sub    rsp,0xa8
    0x1fdf921: mov    r14,r9
    0x1fdf924: mov    rbp,r8
    0x1fdf927: mov    QWORD PTR [rsp+0x48],rdx
    0x1fdf92c: mov    DWORD PTR [rsp+0x18],esi
    0x1fdf930: mov    QWORD PTR [rsp+0x30],rdi
    0x1fdf935: mov    rbx,QWORD PTR [rsp+0xe8]
    0x1fdf93d: mov    r15,QWORD PTR [rsp+0xe0]
    0x1fdf945: mov    QWORD PTR [rsp+0x60],rcx
    0x1fdf94a: mov    rdi,rcx
    0x1fdf94d: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fdf952: mov    QWORD PTR [rsp+0x68],rbp
    0x1fdf957: mov    rdi,rbp
    0x1fdf95a: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fdf95f: mov    QWORD PTR [rsp+0x38],r14
    0x1fdf964: mov    rdi,r14
    0x1fdf967: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fdf96c: mov    rdi,r15
    0x1fdf96f: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fdf974: mov    rdi,rbx
    0x1fdf977: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fdf97c: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x1fdf981: mov    rdi,rax
    0x1fdf984: call   1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x1fdf989: mov    DWORD PTR [rsp+0x1c],eax
    0x1fdf98d: mov    DWORD PTR [rsp+0x8],0x0
    0x1fdf995: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fdf99a: mov    rbx,rax
    0x1fdf99d: mov    rdi,rbx
    0x1fdf9a0: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x1fdf9a5: mov    rbp,rax
    0x1fdf9a8: mov    rdi,rbx
    0x1fdf9ab: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x1fdf9b0: mov    QWORD PTR [rsp+0x70],rax
    0x1fdf9b5: cmp    rbp,rax
    0x1fdf9b8: je     1fdfeb0
    0x1fdf9be: mov    rax,QWORD PTR [rsp+0x30]
    0x1fdf9c3: lea    rax,[rax+0x4d0]
    0x1fdf9ca: mov    QWORD PTR [rsp+0x58],rax
    0x1fdf9cf: mov    r13d,DWORD PTR [rsp+0x1c]
    0x1fdf9d4: lea    r15,[rsp+0x10]
    0x1fdf9d9: mov    eax,DWORD PTR [rsp+0x18]
    0x1fdf9dd: mov    QWORD PTR [rsp+0x20],rax
    0x1fdf9e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdf9f0: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fdf9f4: call   1ece700 <GameCore::Definition::Unit::GetBuildCharges() const@plt>
    0x1fdf9f9: test   eax,eax
    0x1fdf9fb: jle    1fdfea1
    0x1fdfa01: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fdfa05: call   1f1f110 <GameCore::Definition::Unit::GetUnitTypeHash() const@plt>
    0x1fdfa0a: mov    DWORD PTR [rsp+0x10],eax
    0x1fdfa0e: mov    rdi,QWORD PTR [rsp+0x60]
    0x1fdfa13: mov    rsi,r15
    0x1fdfa16: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x1fdfa1b: mov    rdi,QWORD PTR [rsp+0x68]
    0x1fdfa20: lea    rsi,[rsp+0x8]
    0x1fdfa25: call   1e1bfd0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int const&)@plt>
    0x1fdfa2a: mov    QWORD PTR [rsp+0x78],rbp
    0x1fdfa2f: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fdfa33: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x1fdfa38: mov    DWORD PTR [rsp+0x2c],eax
    0x1fdfa3c: mov    rdi,r15
    0x1fdfa3f: mov    rsi,QWORD PTR [rsp+0x48]
    0x1fdfa44: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fdfa49: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1fdfa4e: mov    QWORD PTR [rsp+0x50],rax
    0x1fdfa53: mov    rdi,rax
    0x1fdfa56: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x1fdfa5b: mov    QWORD PTR [rsp+0x98],rax
    0x1fdfa63: mov    rax,QWORD PTR [rsp+0x30]
    0x1fdfa68: mov    rdi,QWORD PTR [rax+0x98]
    0x1fdfa6f: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fdfa74: mov    ebx,eax
    0x1fdfa76: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x1fdfa7b: mov    rdi,rax
    0x1fdfa7e: mov    esi,ebx
    0x1fdfa80: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fdfa85: mov    rdi,rax
    0x1fdfa88: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x1fdfa8d: mov    QWORD PTR [rsp+0x88],rax
    0x1fdfa95: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x1fdfa9a: mov    rdi,rax
    0x1fdfa9d: mov    DWORD PTR [rsp+0x28],ebx
    0x1fdfaa1: mov    esi,ebx
    0x1fdfaa3: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fdfaa8: mov    rdi,rax
    0x1fdfaab: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x1fdfab0: mov    QWORD PTR [rsp+0x80],rax
    0x1fdfab8: mov    rbx,QWORD PTR [rsp+0x58]
    0x1fdfabd: mov    rdi,rbx
    0x1fdfac0: call   1f79fb0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fdfac5: mov    r14,rax
    0x1fdfac8: mov    rdi,rbx
    0x1fdfacb: call   1eaa9a0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fdfad0: mov    QWORD PTR [rsp+0x90],rax
    0x1fdfad8: cmp    r14,rax
    0x1fdfadb: mov    rbp,rsp
    0x1fdfade: je     1fdfe82
    0x1fdfae4: mov    rax,QWORD PTR [rsp+0x20]
    0x1fdfae9: lea    eax,[rax-0x1]
    0x1fdfaec: cdqe
    0x1fdfaee: mov    QWORD PTR [rsp+0x40],rax
    0x1fdfaf3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdfb00: mov    rdi,r14
    0x1fdfb03: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdfb08: mov    r12,rax
    0x1fdfb0b: cmp    BYTE PTR [r12+0x5a],0x0
    0x1fdfb11: je     1fdfe70
    0x1fdfb17: cmp    BYTE PTR [r12+0x54],0x0
    0x1fdfb1d: je     1fdfe70
    0x1fdfb23: xor    esi,esi
    0x1fdfb25: mov    rdi,rbp
    0x1fdfb28: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fdfb2d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1fdfb32: mov    rcx,QWORD PTR [rax]
    0x1fdfb35: mov    rsi,r12
    0x1fdfb38: add    rsi,0x8
    0x1fdfb3c: mov    rdi,rax
    0x1fdfb3f: call   QWORD PTR [rcx+0x78]
    0x1fdfb42: mov    QWORD PTR [rsp+0xa0],rax
    0x1fdfb4a: cmp    DWORD PTR [rsp+0x1c],0x0
    0x1fdfb4f: je     1fdfe70
    0x1fdfb55: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x1fdfb5d: xor    ebp,ebp
    0x1fdfb5f: xor    r15d,r15d
    0x1fdfb62: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdfb70: mov    rdi,QWORD PTR [r12+0x30]
    0x1fdfb75: add    rdi,rbp
    0x1fdfb78: mov    rsi,rsp
    0x1fdfb7b: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fdfb80: test   al,al
    0x1fdfb82: je     1fdfc13
    0x1fdfb88: mov    rbx,r13
    0x1fdfb8b: mov    ecx,0x1
    0x1fdfb90: mov    edi,r15d
    0x1fdfb93: mov    r13d,DWORD PTR [rsp+0x28]
    0x1fdfb98: mov    esi,r13d
    0x1fdfb9b: mov    edx,DWORD PTR [rsp+0x2c]
    0x1fdfb9f: call   1f64700 <GameCore::Map::Improvement::Builder::CanBuildImprovement(GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::UnitTypes, bool)@plt>
    0x1fdfba4: test   al,al
    0x1fdfba6: je     1fdfc10
    0x1fdfba8: xor    r8d,r8d
    0x1fdfbab: mov    rdi,QWORD PTR [rsp+0x98]
    0x1fdfbb3: mov    rsi,QWORD PTR [rsp+0xa0]
    0x1fdfbbb: mov    edx,r15d
    0x1fdfbbe: mov    ecx,r13d
    0x1fdfbc1: call   1e3fb40 <GameCore::Map::Improvement::Builder::CanHaveImprovement(GameCore::Map::Plot::Instance const*, GameCore::ImprovementTypes, GameCore::PlayerTypes, bool) const@plt>
    0x1fdfbc6: test   al,al
    0x1fdfbc8: je     1fdfc10
    0x1fdfbca: mov    rdi,QWORD PTR [rsp+0x88]
    0x1fdfbd2: mov    esi,r15d
    0x1fdfbd5: call   1e12310 <GameCore::Player::Techs::HasTechFor(GameCore::ImprovementTypes) const@plt>
    0x1fdfbda: test   al,al
    0x1fdfbdc: je     1fdfc10
    0x1fdfbde: mov    rdi,QWORD PTR [rsp+0x80]
    0x1fdfbe6: mov    esi,r15d
    0x1fdfbe9: call   1e1dc50 <GameCore::Player::Culture::HasCivicsFor(GameCore::ImprovementTypes) const@plt>
    0x1fdfbee: test   al,al
    0x1fdfbf0: mov    r13,rbx
    0x1fdfbf3: je     1fdfc13
    0x1fdfbf5: mov    rsi,QWORD PTR [r12+0x30]
    0x1fdfbfa: add    rsi,rbp
    0x1fdfbfd: mov    rdi,rsp
    0x1fdfc00: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fdfc05: mov    eax,r15d
    0x1fdfc08: mov    DWORD PTR [rsp+0xc],eax
    0x1fdfc0c: jmp    1fdfc13
    0x1fdfc0e: xchg   ax,ax
    0x1fdfc10: mov    r13,rbx
    0x1fdfc13: add    r15,0x1
    0x1fdfc17: add    rbp,0x4
    0x1fdfc1b: cmp    r13,r15
    0x1fdfc1e: jne    1fdfb70
    0x1fdfc24: cmp    DWORD PTR [rsp+0xc],0xffffffff
    0x1fdfc29: lea    r15,[rsp+0x10]
    0x1fdfc2e: mov    rbp,rsp
    0x1fdfc31: je     1fdfe70
    0x1fdfc37: mov    rdi,rbp
    0x1fdfc3a: mov    rsi,r15
    0x1fdfc3d: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fdfc42: test   al,al
    0x1fdfc44: jne    1fdfc72
    0x1fdfc46: mov    rdi,QWORD PTR [rsp+0xe8]
    0x1fdfc4e: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fdfc53: cmp    eax,DWORD PTR [rsp+0x20]
    0x1fdfc57: jae    1fdfe70
    0x1fdfc5d: mov    rdi,rbp
    0x1fdfc60: mov    rsi,QWORD PTR [rsp+0x48]
    0x1fdfc65: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fdfc6a: test   al,al
    0x1fdfc6c: je     1fdfe70
    0x1fdfc72: mov    rbp,QWORD PTR [rsp+0xe8]
    0x1fdfc7a: mov    rdi,rbp
    0x1fdfc7d: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fdfc82: cmp    eax,DWORD PTR [rsp+0x20]
    0x1fdfc86: jae    1fdfd45
    0x1fdfc8c: mov    rdi,rbp
    0x1fdfc8f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fdfc94: mov    rbx,rsp
    0x1fdfc97: mov    rsi,rbx
    0x1fdfc9a: test   eax,eax
    0x1fdfc9c: je     1fdfcb2
    0x1fdfc9e: mov    rdi,r15
    0x1fdfca1: mov    rsi,rbx
    0x1fdfca4: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x1fdfca9: test   al,al
    0x1fdfcab: mov    rsi,rbx
    0x1fdfcae: cmovne rsi,r15
    0x1fdfcb2: mov    rdi,r15
    0x1fdfcb5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fdfcba: mov    r12,QWORD PTR [rsp+0x50]
    0x1fdfcbf: mov    rax,QWORD PTR [r12]
    0x1fdfcc3: mov    rbx,QWORD PTR [rax+0x78]
    0x1fdfcc7: mov    rdi,r14
    0x1fdfcca: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdfccf: lea    rsi,[rax+0x8]
    0x1fdfcd3: mov    rdi,r12
    0x1fdfcd6: call   rbx
    0x1fdfcd8: mov    rdi,rax
    0x1fdfcdb: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x1fdfce0: mov    DWORD PTR [rsp+0x14],eax
    0x1fdfce4: mov    rdi,QWORD PTR [rsp+0x38]
    0x1fdfce9: lea    r12,[rsp+0x14]
    0x1fdfcee: mov    rsi,r12
    0x1fdfcf1: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x1fdfcf6: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x1fdfcfb: mov    rdi,rax
    0x1fdfcfe: mov    esi,DWORD PTR [rsp+0xc]
    0x1fdfd02: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x1fdfd07: mov    rdi,rax
    0x1fdfd0a: call   1e3aec0 <GameCore::Definition::Improvement::GetImprovementTypeHash() const@plt>
    0x1fdfd0f: mov    DWORD PTR [rsp+0x14],eax
    0x1fdfd13: mov    rdi,QWORD PTR [rsp+0xe0]
    0x1fdfd1b: mov    rsi,r12
    0x1fdfd1e: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x1fdfd23: mov    rbx,rsp
    0x1fdfd26: mov    rdi,rbx
    0x1fdfd29: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1fdfd2e: mov    DWORD PTR [rsp+0x14],eax
    0x1fdfd32: mov    rdi,rbp
    0x1fdfd35: mov    rsi,r12
    0x1fdfd38: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x1fdfd3d: mov    rbp,rbx
    0x1fdfd40: jmp    1fdfe70
    0x1fdfd45: mov    rbp,rsp
    0x1fdfd48: mov    rdi,rbp
    0x1fdfd4b: mov    rsi,r15
    0x1fdfd4e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fdfd53: test   al,al
    0x1fdfd55: je     1fdfe70
    0x1fdfd5b: movsxd rsi,DWORD PTR [rsp+0x8]
    0x1fdfd60: mov    r12,QWORD PTR [rsp+0xe8]
    0x1fdfd68: mov    rdi,r12
    0x1fdfd6b: call   1e24b50 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x1fdfd70: mov    rbx,rax
    0x1fdfd73: mov    rdi,r12
    0x1fdfd76: mov    rsi,QWORD PTR [rsp+0x40]
    0x1fdfd7b: call   1e24b50 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x1fdfd80: cmp    rax,rbx
    0x1fdfd83: cmovb  rbx,rax
    0x1fdfd87: movsxd rsi,DWORD PTR [rsp+0x8]
    0x1fdfd8c: mov    rdi,r12
    0x1fdfd8f: call   1e24b50 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x1fdfd94: sub    rbx,rax
    0x1fdfd97: shr    rbx,0x2
    0x1fdfd9b: mov    rbp,QWORD PTR [rsp+0x50]
    0x1fdfda0: mov    rax,QWORD PTR [rbp+0x0]
    0x1fdfda4: mov    r15,QWORD PTR [rax+0x78]
    0x1fdfda8: mov    rdi,r14
    0x1fdfdab: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdfdb0: lea    rsi,[rax+0x8]
    0x1fdfdb4: mov    rdi,rbp
    0x1fdfdb7: call   r15
    0x1fdfdba: mov    rdi,rax
    0x1fdfdbd: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x1fdfdc2: mov    r15d,eax
    0x1fdfdc5: movsxd rsi,DWORD PTR [rsp+0x8]
    0x1fdfdca: movsxd rbp,ebx
    0x1fdfdcd: add    rsi,rbp
    0x1fdfdd0: mov    rdi,QWORD PTR [rsp+0x38]
    0x1fdfdd5: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fdfdda: mov    DWORD PTR [rax],r15d
    0x1fdfddd: lea    r15,[rsp+0x10]
    0x1fdfde2: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x1fdfde7: mov    rdi,rax
    0x1fdfdea: mov    esi,DWORD PTR [rsp+0xc]
    0x1fdfdee: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x1fdfdf3: mov    rdi,rax
    0x1fdfdf6: call   1e3aec0 <GameCore::Definition::Improvement::GetImprovementTypeHash() const@plt>
    0x1fdfdfb: mov    ebx,eax
    0x1fdfdfd: movsxd rsi,DWORD PTR [rsp+0x8]
    0x1fdfe02: add    rsi,rbp
    0x1fdfe05: mov    rdi,QWORD PTR [rsp+0xe0]
    0x1fdfe0d: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fdfe12: mov    DWORD PTR [rax],ebx
    0x1fdfe14: mov    rdi,rsp
    0x1fdfe17: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1fdfe1c: mov    ebx,eax
    0x1fdfe1e: movsxd rsi,DWORD PTR [rsp+0x8]
    0x1fdfe23: add    rsi,rbp
    0x1fdfe26: mov    rbp,rsp
    0x1fdfe29: mov    rdi,r12
    0x1fdfe2c: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fdfe31: mov    DWORD PTR [rax],ebx
    0x1fdfe33: movsxd rsi,DWORD PTR [rsp+0x8]
    0x1fdfe38: mov    rdi,r12
    0x1fdfe3b: call   1e24b50 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x1fdfe40: mov    rbx,rax
    0x1fdfe43: mov    rdi,r12
    0x1fdfe46: mov    rsi,QWORD PTR [rsp+0x40]
    0x1fdfe4b: call   1e24b50 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x1fdfe50: cmp    rax,rbx
    0x1fdfe53: cmovb  rbx,rax
    0x1fdfe57: mov    esi,DWORD PTR [rbx]
    0x1fdfe59: mov    rdi,r15
    0x1fdfe5c: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x1fdfe61: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdfe70: add    r14,0x78
    0x1fdfe74: cmp    r14,QWORD PTR [rsp+0x90]
    0x1fdfe7c: jne    1fdfb00
    0x1fdfe82: mov    rdi,QWORD PTR [rsp+0xe8]
    0x1fdfe8a: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fdfe8f: mov    DWORD PTR [rsp+0x8],eax
    0x1fdfe93: add    eax,DWORD PTR [rsp+0x18]
    0x1fdfe97: mov    QWORD PTR [rsp+0x20],rax
    0x1fdfe9c: mov    rbp,QWORD PTR [rsp+0x78]
    0x1fdfea1: add    rbp,0x8
    0x1fdfea5: cmp    rbp,QWORD PTR [rsp+0x70]
    0x1fdfeaa: jne    1fdf9f0
    0x1fdfeb0: add    rsp,0xa8
    0x1fdfeb7: pop    rbx
    0x1fdfeb8: pop    r12
    0x1fdfeba: pop    r13
    0x1fdfebc: pop    r14
    0x1fdfebe: pop    r15
    0x1fdfec0: pop    rbp
    0x1fdfec1: ret
    */
    xp2::unimplemented(0x1fdf910);
}

// XP2 pending 0x1fdfed0
void CityBuild::GetBestQueueItems(unsigned int numItems, GameCore::FixedPoint minScore, xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & itemHashes, xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & scores) const {
    /* XP2 assembly
    0x1fdfed0: push   rbp
    0x1fdfed1: push   r15
    0x1fdfed3: push   r14
    0x1fdfed5: push   r13
    0x1fdfed7: push   r12
    0x1fdfed9: push   rbx
    0x1fdfeda: sub    rsp,0x98
    0x1fdfee1: mov    r12,r8
    0x1fdfee4: mov    r13,rcx
    0x1fdfee7: mov    r14,rdx
    0x1fdfeea: mov    ebx,esi
    0x1fdfeec: mov    rbp,rdi
    0x1fdfeef: mov    rdi,r12
    0x1fdfef2: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fdfef7: mov    rdi,r13
    0x1fdfefa: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fdfeff: lea    r15,[rsp+0x80]
    0x1fdff07: mov    rdi,r15
    0x1fdff0a: call   1fe04d0 <Types::Vector<GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::BuildRecommedation, Types::LinearAlloc::Default<1u, 0u> >::Vector()>
    0x1fdff0f: mov    esi,ebx
    0x1fdff11: mov    rdi,r15
    0x1fdff14: call   1fe0500 <Types::Vector<GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::BuildRecommedation, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)>
    0x1fdff19: mov    QWORD PTR [rsp+0x40],rbp
    0x1fdff1e: mov    rdi,QWORD PTR [rbp+0x98]
    0x1fdff25: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fdff2a: mov    QWORD PTR [rsp+0x10],rax
    0x1fdff2f: lea    rbp,[rsp+0x8]
    0x1fdff34: mov    rdi,rbp
    0x1fdff37: mov    rsi,r14
    0x1fdff3a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fdff3f: mov    QWORD PTR [rsp+0x48],r15
    0x1fdff44: mov    QWORD PTR [rsp+0x50],rbp
    0x1fdff49: mov    DWORD PTR [rsp+0x58],ebx
    0x1fdff4d: mov    rax,QWORD PTR [rsp+0x40]
    0x1fdff52: lea    r14,[rax+0x4d0]
    0x1fdff59: xor    esi,esi
    0x1fdff5b: mov    rdi,r14
    0x1fdff5e: call   1f03370 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fdff63: mov    rdi,rax
    0x1fdff66: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdff6b: cmp    QWORD PTR [rax+0x40],0x0
    0x1fdff70: je     1fe0471
    0x1fdff76: mov    QWORD PTR [rsp+0x68],r13
    0x1fdff7b: mov    QWORD PTR [rsp+0x70],r12
    0x1fdff80: mov    rdi,r14
    0x1fdff83: call   1e23c20 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fdff88: test   eax,eax
    0x1fdff8a: je     1fe01ad
    0x1fdff90: xor    r15d,r15d
    0x1fdff93: xor    esi,esi
    0x1fdff95: mov    rdi,r14
    0x1fdff98: call   1f03370 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fdff9d: mov    rdi,rax
    0x1fdffa0: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fdffa5: mov    r12,rax
    0x1fdffa8: mov    rbx,rsp
    0x1fdffab: lea    rbp,[rsp+0x8]
    0x1fdffb0: xor    r13d,r13d
    0x1fdffb3: jmp    1fdffc8
    0x1fdffb5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fdffc0: add    r13,0x1
    0x1fdffc4: add    r15,0x4
    0x1fdffc8: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fdffcd: mov    rdi,rax
    0x1fdffd0: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x1fdffd5: mov    eax,eax
    0x1fdffd7: cmp    r13,rax
    0x1fdffda: jae    1fe0046
    0x1fdffdc: mov    rsi,QWORD PTR [r12+0x40]
    0x1fdffe1: add    rsi,r15
    0x1fdffe4: mov    rdi,rbx
    0x1fdffe7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fdffec: mov    rdi,rbx
    0x1fdffef: mov    rsi,rbp
    0x1fdfff2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fdfff7: test   al,al
    0x1fdfff9: je     1fdffc0
    0x1fdfffb: sub    rsp,0x8
    0x1fdffff: xor    edx,edx
    0x1fe0001: xor    ecx,ecx
    0x1fe0003: xor    r8d,r8d
    0x1fe0006: xor    r9d,r9d
    0x1fe0009: mov    rdi,QWORD PTR [rsp+0x18]
    0x1fe000e: mov    esi,r13d
    0x1fe0011: push   0x0
    0x1fe0013: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x1fe0018: add    rsp,0x10
    0x1fe001c: test   al,al
    0x1fe001e: je     1fdffc0
    0x1fe0020: lea    rdi,[rsp+0x38]
    0x1fe0025: mov    rsi,rbx
    0x1fe0028: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe002d: xor    esi,esi
    0x1fe002f: lea    rdi,[rsp+0x48]
    0x1fe0034: mov    edx,r13d
    0x1fe0037: lea    rcx,[rsp+0x38]
    0x1fe003c: call   1fe0520 <GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::$_3::operator()(int, int, FixedPointT<8u>) const>
    0x1fe0041: jmp    1fdffc0
    0x1fe0046: xor    ebp,ebp
    0x1fe0048: lea    r13,[rsp+0x78]
    0x1fe004d: lea    r15,[rsp+0x8]
    0x1fe0052: xor    ebx,ebx
    0x1fe0054: mov    QWORD PTR [rsp+0x60],r12
    0x1fe0059: jmp    1fe0068
    0x1fe005b: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fe0060: add    rbx,0x1
    0x1fe0064: add    rbp,0x4
    0x1fe0068: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fe006d: mov    rdi,rax
    0x1fe0070: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1fe0075: mov    eax,eax
    0x1fe0077: cmp    rbx,rax
    0x1fe007a: jae    1fe0127
    0x1fe0080: mov    rsi,QWORD PTR [r12+0x28]
    0x1fe0085: add    rsi,rbp
    0x1fe0088: mov    rdi,r13
    0x1fe008b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe0090: mov    rdi,r13
    0x1fe0093: mov    rsi,r15
    0x1fe0096: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fe009b: test   al,al
    0x1fe009d: je     1fe0060
    0x1fe009f: mov    rax,r15
    0x1fe00a2: mov    r15,rbx
    0x1fe00a5: mov    r12,rbp
    0x1fe00a8: mov    rbp,r14
    0x1fe00ab: mov    r14,r13
    0x1fe00ae: mov    rbx,rax
    0x1fe00b1: mov    r13,rsp
    0x1fe00b4: mov    rdi,r13
    0x1fe00b7: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1fe00bc: xor    edx,edx
    0x1fe00be: xor    r8d,r8d
    0x1fe00c1: xor    r9d,r9d
    0x1fe00c4: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fe00c9: mov    esi,r15d
    0x1fe00cc: mov    rcx,r13
    0x1fe00cf: push   0x0
    0x1fe00d1: push   0x0
    0x1fe00d3: push   0x0
    0x1fe00d5: push   0x0
    0x1fe00d7: call   1e6fea0 <GameCore::City::BuildQueue::CanConstruct(GameCore::BuildingTypes, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*, bool, bool, bool, bool, bool) const@plt>
    0x1fe00dc: add    rsp,0x20
    0x1fe00e0: test   al,al
    0x1fe00e2: mov    rax,rbx
    0x1fe00e5: mov    r13,r14
    0x1fe00e8: mov    r14,rbp
    0x1fe00eb: mov    rbp,r12
    0x1fe00ee: mov    r12,QWORD PTR [rsp+0x60]
    0x1fe00f3: mov    rbx,r15
    0x1fe00f6: mov    r15,rax
    0x1fe00f9: je     1fe0060
    0x1fe00ff: lea    rdi,[rsp+0x30]
    0x1fe0104: mov    rsi,r13
    0x1fe0107: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe010c: mov    esi,0x1
    0x1fe0111: lea    rdi,[rsp+0x48]
    0x1fe0116: mov    edx,ebx
    0x1fe0118: lea    rcx,[rsp+0x30]
    0x1fe011d: call   1fe0520 <GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::$_3::operator()(int, int, FixedPointT<8u>) const>
    0x1fe0122: jmp    1fe0060
    0x1fe0127: xor    r15d,r15d
    0x1fe012a: mov    rbx,rsp
    0x1fe012d: lea    r13,[rsp+0x8]
    0x1fe0132: xor    ebp,ebp
    0x1fe0134: jmp    1fe013e
    0x1fe0136: add    rbp,0x1
    0x1fe013a: add    r15,0x4
    0x1fe013e: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x1fe0143: mov    rdi,rax
    0x1fe0146: call   1eaffd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::GetCount() const@plt>
    0x1fe014b: mov    eax,eax
    0x1fe014d: cmp    rbp,rax
    0x1fe0150: jae    1fe01ad
    0x1fe0152: mov    rsi,QWORD PTR [r12+0x38]
    0x1fe0157: add    rsi,r15
    0x1fe015a: mov    rdi,rbx
    0x1fe015d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe0162: mov    rdi,rbx
    0x1fe0165: mov    rsi,r13
    0x1fe0168: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fe016d: test   al,al
    0x1fe016f: je     1fe0136
    0x1fe0171: xor    edx,edx
    0x1fe0173: xor    ecx,ecx
    0x1fe0175: xor    r8d,r8d
    0x1fe0178: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fe017d: mov    esi,ebp
    0x1fe017f: call   1f89ef0 <GameCore::City::BuildQueue::CanAdvance(GameCore::ProjectTypes, bool, Data::TypedVariantMap*, bool) const@plt>
    0x1fe0184: test   al,al
    0x1fe0186: je     1fe0136
    0x1fe0188: lea    rdi,[rsp+0x28]
    0x1fe018d: mov    rsi,rbx
    0x1fe0190: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe0195: mov    esi,0x2
    0x1fe019a: lea    rdi,[rsp+0x48]
    0x1fe019f: mov    edx,ebp
    0x1fe01a1: lea    rcx,[rsp+0x28]
    0x1fe01a6: call   1fe0520 <GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::$_3::operator()(int, int, FixedPointT<8u>) const>
    0x1fe01ab: jmp    1fe0136
    0x1fe01ad: mov    rdi,r14
    0x1fe01b0: call   1f79fb0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fe01b5: mov    rbp,rax
    0x1fe01b8: mov    rdi,r14
    0x1fe01bb: call   1eaa9a0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fe01c0: mov    r13,rax
    0x1fe01c3: cmp    rbp,r13
    0x1fe01c6: jne    1fe01dd
    0x1fe01c8: jmp    1fe034d
    0x1fe01cd: nop    DWORD PTR [rax]
    0x1fe01d0: add    rbp,0x78
    0x1fe01d4: cmp    rbp,r13
    0x1fe01d7: je     1fe034d
    0x1fe01dd: mov    rdi,rbp
    0x1fe01e0: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fe01e5: mov    r15,rax
    0x1fe01e8: mov    rax,QWORD PTR [rsp+0x40]
    0x1fe01ed: mov    rdi,QWORD PTR [rax+0x98]
    0x1fe01f4: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x1fe01f9: lea    r12,[r15+0x8]
    0x1fe01fd: mov    rdi,r12
    0x1fe0200: mov    rsi,rax
    0x1fe0203: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x1fe0208: test   al,al
    0x1fe020a: jne    1fe01d0
    0x1fe020c: cmp    BYTE PTR [r15+0x5a],0x0
    0x1fe0211: je     1fe01d0
    0x1fe0213: cmp    BYTE PTR [r15+0x56],0x0
    0x1fe0218: je     1fe02bd
    0x1fe021e: xor    ebx,ebx
    0x1fe0220: xor    r14d,r14d
    0x1fe0223: jmp    1fe0238
    0x1fe0225: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fe0230: add    r14,0x1
    0x1fe0234: add    rbx,0x4
    0x1fe0238: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fe023d: mov    rdi,rax
    0x1fe0240: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1fe0245: mov    eax,eax
    0x1fe0247: cmp    r14,rax
    0x1fe024a: jae    1fe02bd
    0x1fe024c: mov    rsi,QWORD PTR [r15+0x28]
    0x1fe0250: add    rsi,rbx
    0x1fe0253: mov    rdi,rsp
    0x1fe0256: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe025b: mov    rdi,rsp
    0x1fe025e: lea    rsi,[rsp+0x8]
    0x1fe0263: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fe0268: test   al,al
    0x1fe026a: je     1fe0230
    0x1fe026c: xor    edx,edx
    0x1fe026e: xor    r8d,r8d
    0x1fe0271: xor    r9d,r9d
    0x1fe0274: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fe0279: mov    esi,r14d
    0x1fe027c: mov    rcx,r12
    0x1fe027f: push   0x0
    0x1fe0281: push   0x0
    0x1fe0283: push   0x0
    0x1fe0285: push   0x0
    0x1fe0287: call   1e6fea0 <GameCore::City::BuildQueue::CanConstruct(GameCore::BuildingTypes, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*, bool, bool, bool, bool, bool) const@plt>
    0x1fe028c: add    rsp,0x20
    0x1fe0290: test   al,al
    0x1fe0292: je     1fe0230
    0x1fe0294: lea    rdi,[rsp+0x20]
    0x1fe0299: mov    rsi,rsp
    0x1fe029c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe02a1: mov    esi,0x1
    0x1fe02a6: lea    rdi,[rsp+0x48]
    0x1fe02ab: mov    edx,r14d
    0x1fe02ae: lea    rcx,[rsp+0x20]
    0x1fe02b3: call   1fe0520 <GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::$_3::operator()(int, int, FixedPointT<8u>) const>
    0x1fe02b8: jmp    1fe0230
    0x1fe02bd: cmp    BYTE PTR [r15+0x55],0x0
    0x1fe02c2: je     1fe01d0
    0x1fe02c8: xor    r14d,r14d
    0x1fe02cb: xor    ebx,ebx
    0x1fe02cd: jmp    1fe02d8
    0x1fe02cf: nop
    0x1fe02d0: add    rbx,0x1
    0x1fe02d4: add    r14,0x4
    0x1fe02d8: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1fe02dd: mov    rdi,rax
    0x1fe02e0: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x1fe02e5: mov    eax,eax
    0x1fe02e7: cmp    rbx,rax
    0x1fe02ea: jae    1fe01d0
    0x1fe02f0: mov    rsi,QWORD PTR [r15+0x20]
    0x1fe02f4: add    rsi,r14
    0x1fe02f7: mov    rdi,rsp
    0x1fe02fa: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe02ff: mov    rdi,rsp
    0x1fe0302: lea    rsi,[rsp+0x8]
    0x1fe0307: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fe030c: test   al,al
    0x1fe030e: je     1fe02d0
    0x1fe0310: xor    edx,edx
    0x1fe0312: xor    r8d,r8d
    0x1fe0315: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fe031a: mov    esi,ebx
    0x1fe031c: mov    rcx,r12
    0x1fe031f: call   1f50720 <GameCore::City::BuildQueue::CanZone(GameCore::DistrictTypes, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*) const@plt>
    0x1fe0324: test   al,al
    0x1fe0326: je     1fe02d0
    0x1fe0328: lea    rdi,[rsp+0x18]
    0x1fe032d: mov    rsi,rsp
    0x1fe0330: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe0335: mov    esi,0x3
    0x1fe033a: lea    rdi,[rsp+0x48]
    0x1fe033f: mov    edx,ebx
    0x1fe0341: lea    rcx,[rsp+0x18]
    0x1fe0346: call   1fe0520 <GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::$_3::operator()(int, int, FixedPointT<8u>) const>
    0x1fe034b: jmp    1fe02d0
    0x1fe034d: lea    rbx,[rsp+0x80]
    0x1fe0355: mov    rdi,rbx
    0x1fe0358: call   1fe07f0 <Types::Vector<GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::BuildRecommedation, Types::LinearAlloc::Default<1u, 0u> >::begin()>
    0x1fe035d: mov    rbp,rax
    0x1fe0360: mov    rdi,rbx
    0x1fe0363: call   1fe0800 <Types::Vector<GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::BuildRecommedation, Types::LinearAlloc::Default<1u, 0u> >::end()>
    0x1fe0368: mov    rdi,rbp
    0x1fe036b: mov    rsi,rax
    0x1fe036e: call   1fe07d0 <void ASL::StdLib::Sort::sort<GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::BuildRecommedation*, GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::$_9>(GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::BuildRecommedation*, GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::BuildRecommedation*, GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::$_9)>
    0x1fe0373: mov    r12,QWORD PTR [rsp+0x70]
    0x1fe0378: lea    rbp,[rsp+0x80]
    0x1fe0380: mov    rdi,rbp
    0x1fe0383: call   1fe07f0 <Types::Vector<GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::BuildRecommedation, Types::LinearAlloc::Default<1u, 0u> >::begin()>
    0x1fe0388: mov    rbx,rax
    0x1fe038b: mov    rdi,rbp
    0x1fe038e: call   1fe0800 <Types::Vector<GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::BuildRecommedation, Types::LinearAlloc::Default<1u, 0u> >::end()>
    0x1fe0393: mov    rbp,rax
    0x1fe0396: cmp    rbx,rbp
    0x1fe0399: mov    r13,QWORD PTR [rsp+0x68]
    0x1fe039e: je     1fe0471
    0x1fe03a4: sub    rbp,rbx
    0x1fe03a7: add    rbx,0x8
    0x1fe03ab: mov    r14,rsp
    0x1fe03ae: lea    r15,[rip+0xe1bfab]        # 2dfc360 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xb0>
    0x1fe03b5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fe03c0: mov    rdi,rbx
    0x1fe03c3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1fe03c8: mov    DWORD PTR [rsp],eax
    0x1fe03cb: mov    rdi,r12
    0x1fe03ce: mov    rsi,r14
    0x1fe03d1: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x1fe03d6: mov    DWORD PTR [rsp],0x0
    0x1fe03dd: mov    eax,DWORD PTR [rbx-0x8]
    0x1fe03e0: cmp    rax,0x3
    0x1fe03e4: ja     1fe0458
    0x1fe03e6: movsxd rax,DWORD PTR [r15+rax*4]
    0x1fe03ea: add    rax,r15
    0x1fe03ed: jmp    rax
    0x1fe03ef: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fe03f4: mov    esi,DWORD PTR [rbx-0x4]
    0x1fe03f7: mov    rdi,rax
    0x1fe03fa: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x1fe03ff: mov    rdi,rax
    0x1fe0402: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x1fe0407: jmp    1fe0455
    0x1fe0409: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fe040e: mov    esi,DWORD PTR [rbx-0x4]
    0x1fe0411: mov    rdi,rax
    0x1fe0414: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x1fe0419: mov    rdi,rax
    0x1fe041c: call   1f3e390 <GameCore::Definition::Building::GetTypeHash() const@plt>
    0x1fe0421: jmp    1fe0455
    0x1fe0423: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x1fe0428: mov    esi,DWORD PTR [rbx-0x4]
    0x1fe042b: mov    rdi,rax
    0x1fe042e: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x1fe0433: mov    rdi,rax
    0x1fe0436: call   1e24ad0 <GameCore::Definition::Project::GetTypeHash() const@plt>
    0x1fe043b: jmp    1fe0455
    0x1fe043d: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1fe0442: mov    esi,DWORD PTR [rbx-0x4]
    0x1fe0445: mov    rdi,rax
    0x1fe0448: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x1fe044d: mov    rdi,rax
    0x1fe0450: call   1e8bac0 <GameCore::Definition::District::GetTypeHash() const@plt>
    0x1fe0455: mov    DWORD PTR [rsp],eax
    0x1fe0458: mov    rdi,r13
    0x1fe045b: mov    rsi,r14
    0x1fe045e: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x1fe0463: add    rbx,0xc
    0x1fe0467: add    rbp,0xfffffffffffffff4
    0x1fe046b: jne    1fe03c0
    0x1fe0471: lea    rdi,[rsp+0x80]
    0x1fe0479: call   1fe0820 <Types::Vector<GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::BuildRecommedation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x1fe047e: add    rsp,0x98
    0x1fe0485: pop    rbx
    0x1fe0486: pop    r12
    0x1fe0488: pop    r13
    0x1fe048a: pop    r14
    0x1fe048c: pop    r15
    0x1fe048e: pop    rbp
    0x1fe048f: ret
    0x1fe0490: jmp    1fe04b2
    0x1fe0492: jmp    1fe04b2
    0x1fe0494: jmp    1fe04b2
    0x1fe0496: jmp    1fe04b2
    0x1fe0498: jmp    1fe04b2
    0x1fe049a: jmp    1fe04b2
    0x1fe049c: jmp    1fe04b2
    0x1fe049e: jmp    1fe04b2
    0x1fe04a0: jmp    1fe04b2
    0x1fe04a2: jmp    1fe04b2
    0x1fe04a4: jmp    1fe04b2
    0x1fe04a6: jmp    1fe04b2
    0x1fe04a8: jmp    1fe04b2
    0x1fe04aa: jmp    1fe04b2
    0x1fe04ac: jmp    1fe04b2
    0x1fe04ae: jmp    1fe04b2
    0x1fe04b0: jmp    1fe04b2
    0x1fe04b2: mov    rbx,rax
    0x1fe04b5: lea    rdi,[rsp+0x80]
    0x1fe04bd: call   1fe0820 <Types::Vector<GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const::BuildRecommedation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x1fe04c2: mov    rdi,rbx
    0x1fe04c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fdfed0);
}

// XP2 pending 0x1fe0830
bool CityBuild::DesiresGarrison(const GameCore::Unit::Instance * unit) const {
    /* XP2 assembly
    0x1fe0830: push   rbp
    0x1fe0831: push   r15
    0x1fe0833: push   r14
    0x1fe0835: push   r12
    0x1fe0837: push   rbx
    0x1fe0838: sub    rsp,0x10
    0x1fe083c: mov    r14,rsi
    0x1fe083f: mov    rbx,rdi
    0x1fe0842: mov    rdi,QWORD PTR [rbx+0x98]
    0x1fe0849: xor    r15d,r15d
    0x1fe084c: xor    esi,esi
    0x1fe084e: call   1e0fb90 <GameCore::City::Instance::IsOccupied(bool) const@plt>
    0x1fe0853: test   al,al
    0x1fe0855: jne    1fe08a2
    0x1fe0857: cmp    DWORD PTR [rbx+0x110],0x2
    0x1fe085e: jle    1fe0865
    0x1fe0860: xor    r15d,r15d
    0x1fe0863: jmp    1fe08a2
    0x1fe0865: mov    rdi,QWORD PTR [rbx+0x98]
    0x1fe086c: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x1fe0871: lea    r15,[rsp+0x8]
    0x1fe0876: mov    rdi,r15
    0x1fe0879: mov    rsi,rax
    0x1fe087c: call   1e9ee30 <GameCore::City::CulturalIdentity::GetLastLoyaltyChnage() const@plt>
    0x1fe0881: mov    r12,rsp
    0x1fe0884: xor    ebp,ebp
    0x1fe0886: xor    esi,esi
    0x1fe0888: mov    rdi,r12
    0x1fe088b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fe0890: mov    rdi,r15
    0x1fe0893: mov    rsi,r12
    0x1fe0896: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x1fe089b: mov    r15b,0x1
    0x1fe089e: test   al,al
    0x1fe08a0: je     1fe08dd
    0x1fe08a2: mov    rdi,QWORD PTR [rbx+0x98]
    0x1fe08a9: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x1fe08ae: mov    rdi,rax
    0x1fe08b1: call   1f56d80 <GameCore::District::Instance::HasGarrisonedUnit() const@plt>
    0x1fe08b6: test   al,al
    0x1fe08b8: je     1fe08d7
    0x1fe08ba: mov    rdi,QWORD PTR [rbx+0x98]
    0x1fe08c1: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x1fe08c6: mov    rdi,rax
    0x1fe08c9: call   1f45db0 <GameCore::District::Instance::GetGarrisonedUnit() const@plt>
    0x1fe08ce: cmp    rax,r14
    0x1fe08d1: sete   bpl
    0x1fe08d5: jmp    1fe08da
    0x1fe08d7: mov    bpl,0x1
    0x1fe08da: test   r15b,r15b
    0x1fe08dd: mov    eax,ebp
    0x1fe08df: add    rsp,0x10
    0x1fe08e3: pop    rbx
    0x1fe08e4: pop    r12
    0x1fe08e6: pop    r14
    0x1fe08e8: pop    r15
    0x1fe08ea: pop    rbp
    0x1fe08eb: ret
    */
    xp2::unimplemented(0x1fe0830);
}

// XP2 pending 0x1fe08f0
void CityBuild::AssignDefender(GameCore::Unit::Instance * defender) {
    /* XP2 assembly
    0x1fe08f0: push   r14
    0x1fe08f2: push   rbx
    0x1fe08f3: push   rax
    0x1fe08f4: mov    rbx,rsi
    0x1fe08f7: mov    r14,rdi
    0x1fe08fa: mov    esi,0xffffffff
    0x1fe08ff: mov    rdi,rbx
    0x1fe0902: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x1fe0907: mov    esi,0x4
    0x1fe090c: mov    rdi,rbx
    0x1fe090f: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x1fe0914: mov    rdi,QWORD PTR [r14+0x98]
    0x1fe091b: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x1fe0920: mov    rdi,rbx
    0x1fe0923: mov    esi,eax
    0x1fe0925: add    rsp,0x8
    0x1fe0929: pop    rbx
    0x1fe092a: pop    r14
    0x1fe092c: jmp    1f321f0 <GameCore::Unit::Instance::SetBarbarianTribeIndex(int)@plt>
    */
    xp2::unimplemented(0x1fe08f0);
}

// XP2 pending 0x1fe0940
GameCore::FixedPoint CityBuild::BestExpectedYieldFor(GameCore::BuildingTypes building) const {
    /* XP2 assembly
    0x1fe0940: push   rbp
    0x1fe0941: push   r14
    0x1fe0943: push   rbx
    0x1fe0944: mov    r14d,edx
    0x1fe0947: mov    rbp,rsi
    0x1fe094a: mov    rbx,rdi
    0x1fe094d: add    rbp,0x4d0
    0x1fe0954: mov    rdi,rbp
    0x1fe0957: call   1e23c20 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fe095c: test   eax,eax
    0x1fe095e: je     1fe097f
    0x1fe0960: xor    esi,esi
    0x1fe0962: mov    rdi,rbp
    0x1fe0965: call   1f03370 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fe096a: mov    rdi,rax
    0x1fe096d: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fe0972: movsxd rsi,r14d
    0x1fe0975: shl    rsi,0x2
    0x1fe0979: add    rsi,QWORD PTR [rax+0x28]
    0x1fe097d: jmp    1fe0986
    0x1fe097f: mov    rsi,QWORD PTR [rip+0x1b2ba02]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fe0986: mov    rdi,rbx
    0x1fe0989: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe098e: mov    rax,rbx
    0x1fe0991: pop    rbx
    0x1fe0992: pop    r14
    0x1fe0994: pop    rbp
    0x1fe0995: ret
    */
    xp2::unimplemented(0x1fe0940);
}

// XP2 pending 0x1fe09a0
GameCore::FixedPoint CityBuild::BestExpectedYieldFor(GameCore::DistrictTypes district, GameCore::PlotCoord & location) const {
    /* XP2 assembly
    0x1fe09a0: push   rbp
    0x1fe09a1: push   r15
    0x1fe09a3: push   r14
    0x1fe09a5: push   r13
    0x1fe09a7: push   r12
    0x1fe09a9: push   rbx
    0x1fe09aa: push   rax
    0x1fe09ab: mov    QWORD PTR [rsp],rcx
    0x1fe09af: mov    r13d,edx
    0x1fe09b2: mov    rbp,rsi
    0x1fe09b5: mov    r15,rdi
    0x1fe09b8: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x1fe09bd: mov    rsi,QWORD PTR [rip+0x1b2b9c4]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fe09c4: mov    rdi,r15
    0x1fe09c7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe09cc: mov    rdi,QWORD PTR [rbp+0x98]
    0x1fe09d3: mov    rax,QWORD PTR [rdi]
    0x1fe09d6: call   QWORD PTR [rax+0x30]
    0x1fe09d9: add    rbp,0x4d0
    0x1fe09e0: mov    rdi,rbp
    0x1fe09e3: call   1f79fb0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fe09e8: mov    rbx,rax
    0x1fe09eb: mov    rdi,rbp
    0x1fe09ee: call   1eaa9a0 <Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fe09f3: mov    r12,rax
    0x1fe09f6: cmp    rbx,r12
    0x1fe09f9: je     1fe0a6c
    0x1fe09fb: movsxd r14,r13d
    0x1fe09fe: xchg   ax,ax
    0x1fe0a00: mov    rdi,rbx
    0x1fe0a03: call   1e865b0 <GameCore::AI::CityPlotEvaluation::GetEvaluation() const@plt>
    0x1fe0a08: mov    r13,rax
    0x1fe0a0b: cmp    BYTE PTR [r13+0x5a],0x0
    0x1fe0a10: jne    1fe0a19
    0x1fe0a12: cmp    BYTE PTR [r13+0x57],0x0
    0x1fe0a17: je     1fe0a63
    0x1fe0a19: cmp    BYTE PTR [r13+0x55],0x0
    0x1fe0a1e: je     1fe0a63
    0x1fe0a20: mov    rax,QWORD PTR [r13+0x20]
    0x1fe0a24: lea    rdi,[rax+r14*4]
    0x1fe0a28: mov    rsi,r15
    0x1fe0a2b: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fe0a30: test   al,al
    0x1fe0a32: je     1fe0a63
    0x1fe0a34: mov    rax,QWORD PTR [r13+0x20]
    0x1fe0a38: lea    rbp,[rax+r14*4]
    0x1fe0a3c: mov    rdi,r15
    0x1fe0a3f: mov    rsi,rbp
    0x1fe0a42: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x1fe0a47: test   al,al
    0x1fe0a49: cmove  rbp,r15
    0x1fe0a4d: mov    rdi,r15
    0x1fe0a50: mov    rsi,rbp
    0x1fe0a53: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fe0a58: mov    rax,QWORD PTR [r13+0x8]
    0x1fe0a5c: mov    rcx,QWORD PTR [rsp]
    0x1fe0a60: mov    QWORD PTR [rcx],rax
    0x1fe0a63: add    rbx,0x78
    0x1fe0a67: cmp    r12,rbx
    0x1fe0a6a: jne    1fe0a00
    0x1fe0a6c: mov    rax,r15
    0x1fe0a6f: add    rsp,0x8
    0x1fe0a73: pop    rbx
    0x1fe0a74: pop    r12
    0x1fe0a76: pop    r13
    0x1fe0a78: pop    r14
    0x1fe0a7a: pop    r15
    0x1fe0a7c: pop    rbp
    0x1fe0a7d: ret
    */
    xp2::unimplemented(0x1fe09a0);
}

// XP2 pending 0x1fe0a80
void CityBuild::Init(int numFlavors) {
    /* XP2 assembly
    0x1fe0a80: ret
    */
    xp2::unimplemented(0x1fe0a80);
}

// XP2 pending 0x1fe23b0
const GameCore::AI::CityPlanner * CityBuild::GetCityPlanner() const {
    /* XP2 assembly
    0x1fe23b0: mov    rax,QWORD PTR [rdi+0x210]
    0x1fe23b7: ret
    */
    xp2::unimplemented(0x1fe23b0);
}

// XP2 pending 0x20039b0
const GameCore::AI::Trade::City & CityBuild::GetTrade() const {
    /* XP2 assembly
    0x20039b0: lea    rax,[rdi+0x318]
    0x20039b7: ret
    */
    xp2::unimplemented(0x20039b0);
}

// XP2 pending 0x200dc70
GameCore::City::Instance * CityBuild::GetCity() {
    /* XP2 assembly
    0x200dc70: mov    rax,QWORD PTR [rdi+0x98]
    0x200dc77: ret
    */
    xp2::unimplemented(0x200dc70);
}

// XP2 pending 0x200dce0
const GameCore::City::Instance * CityBuild::GetCity() const {
    /* XP2 assembly
    0x200dce0: mov    rax,QWORD PTR [rdi+0x98]
    0x200dce7: ret
    */
    xp2::unimplemented(0x200dce0);
}

// XP2 pending 0x20a8e40
const GameCore::PlotCoord & CityBuild::GetBestPlotToBuy() const {
    /* XP2 assembly
    0x20a8e40: lea    rax,[rdi+0x240]
    0x20a8e47: ret
    */
    xp2::unimplemented(0x20a8e40);
}

// XP2 pending 0x20ddce0
GameCore::FixedPoint CityBuild::GetCityPseudoYield(GameCore::PseudoYieldTypes yield) const {
    /* XP2 assembly
    0x20ddce0: push   rbx
    0x20ddce1: mov    rbx,rdi
    0x20ddce4: lea    rdi,[rsi+0x648]
    0x20ddceb: mov    esi,edx
    0x20ddced: call   1e1e410 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::operator[](int) const@plt>
    0x20ddcf2: mov    rdi,rbx
    0x20ddcf5: mov    rsi,rax
    0x20ddcf8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20ddcfd: mov    rax,rbx
    0x20ddd00: pop    rbx
    0x20ddd01: ret
    */
    xp2::unimplemented(0x20ddce0);
}

// XP2 pending 0x20ddd60
GameCore::FixedPoint CityBuild::GetCityYield(GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x20ddd60: push   rbx
    0x20ddd61: mov    rbx,rdi
    0x20ddd64: lea    rdi,[rsi+0x5e8]
    0x20ddd6b: mov    esi,edx
    0x20ddd6d: call   1e30900 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int) const@plt>
    0x20ddd72: mov    rdi,rbx
    0x20ddd75: mov    rsi,rax
    0x20ddd78: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20ddd7d: mov    rax,rbx
    0x20ddd80: pop    rbx
    0x20ddd81: ret
    */
    xp2::unimplemented(0x20ddd60);
}

// XP2 pending 0x214f1e0
int CityBuild::DefendersNeeded() const {
    /* XP2 assembly
    0x214f1e0: mov    eax,DWORD PTR [rdi+0x128]
    0x214f1e6: ret
    */
    xp2::unimplemented(0x214f1e0);
}

// XP2 pending 0x21d52e0
int CityBuild::GetCityThreat() const {
    /* XP2 assembly
    0x21d52e0: mov    eax,DWORD PTR [rdi+0xe0]
    0x21d52e6: ret
    */
    xp2::unimplemented(0x21d52e0);
}

// XP2 pending 0x21d68c0
GameCore::FixedPoint CityBuild::GetCityBaseYield(GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x21d68c0: push   rbx
    0x21d68c1: mov    rbx,rdi
    0x21d68c4: lea    rdi,[rsi+0x618]
    0x21d68cb: mov    esi,edx
    0x21d68cd: call   1e30900 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int) const@plt>
    0x21d68d2: mov    rdi,rbx
    0x21d68d5: mov    rsi,rax
    0x21d68d8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d68dd: mov    rax,rbx
    0x21d68e0: pop    rbx
    0x21d68e1: ret
    */
    xp2::unimplemented(0x21d68c0);
}

// XP2 pending 0x2b146c0
void CityBuild::CacheCityPseudoYield(GameCore::FixedPoint amount, GameCore::PseudoYieldTypes yield) {
    /* XP2 assembly
    0x2b146c0: push   r14
    0x2b146c2: push   rbx
    0x2b146c3: push   rax
    0x2b146c4: mov    ebx,edx
    0x2b146c6: mov    r14,rsi
    0x2b146c9: add    rdi,0x638
    0x2b146d0: call   1e537e0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::AI::CityBuild>::edit()@plt>
    0x2b146d5: mov    rdi,rax
    0x2b146d8: mov    esi,ebx
    0x2b146da: call   1e38660 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::operator[](int)@plt>
    0x2b146df: mov    rdi,rax
    0x2b146e2: mov    rsi,r14
    0x2b146e5: add    rsp,0x8
    0x2b146e9: pop    rbx
    0x2b146ea: pop    r14
    0x2b146ec: jmp    1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2b146c0);
}

} // namespace xp2::GameCore::AI
