#include "xp2/GameCore/AI/CityKnowledge.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1ffc7e0
void CityKnowledge::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x1ffc7e0: push   r15
    0x1ffc7e2: push   r14
    0x1ffc7e4: push   rbx
    0x1ffc7e5: sub    rsp,0x10
    0x1ffc7e9: mov    rbx,rsi
    0x1ffc7ec: mov    r14,rdi
    0x1ffc7ef: mov    DWORD PTR [rsp+0xc],0x7
    0x1ffc7f7: lea    rsi,[rsp+0xc]
    0x1ffc7fc: mov    rdi,rbx
    0x1ffc7ff: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x1ffc804: mov    rdi,r14
    0x1ffc807: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x1ffc80c: mov    DWORD PTR [rsp+0x8],eax
    0x1ffc810: lea    rsi,[rsp+0x8]
    0x1ffc815: mov    rdi,rbx
    0x1ffc818: call   1ea9310 <void Serialization::EnumToStream<GameCore::PlayerTypes>(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x1ffc81d: mov    rdi,r14
    0x1ffc820: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x1ffc825: mov    DWORD PTR [rsp+0x4],eax
    0x1ffc829: lea    rsi,[rsp+0x4]
    0x1ffc82e: mov    rdi,rbx
    0x1ffc831: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x1ffc836: lea    rsi,[r14+0x18]
    0x1ffc83a: mov    rdi,rbx
    0x1ffc83d: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x1ffc842: lea    rsi,[r14+0x1c]
    0x1ffc846: mov    rdi,rbx
    0x1ffc849: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x1ffc84e: lea    rsi,[r14+0x8]
    0x1ffc852: mov    rdi,rbx
    0x1ffc855: call   1f1db30 <Serialization::operator<<(Serialization::OStream&, GameCore::PlotCoord const&)@plt>
    0x1ffc85a: lea    rsi,[r14+0x10]
    0x1ffc85e: mov    rdi,rbx
    0x1ffc861: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x1ffc866: lea    rsi,[r14+0x14]
    0x1ffc86a: mov    rdi,rbx
    0x1ffc86d: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x1ffc872: lea    rsi,[r14+0x15]
    0x1ffc876: mov    rdi,rbx
    0x1ffc879: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x1ffc87e: lea    rsi,[r14+0x16]
    0x1ffc882: mov    rdi,rbx
    0x1ffc885: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x1ffc88a: lea    rsi,[r14+0x2c]
    0x1ffc88e: mov    rdi,rbx
    0x1ffc891: call   1eabb60 <Serialization::operator<<(Serialization::OStream&, GameCore::ReligionTypes const&)@plt>
    0x1ffc896: lea    rsi,[r14+0x20]
    0x1ffc89a: mov    rdi,rbx
    0x1ffc89d: call   1f90de0 <Serialization::operator<<(Serialization::OStream&, FixedPointT<8u> const&)@plt>
    0x1ffc8a2: lea    rsi,[r14+0x24]
    0x1ffc8a6: mov    rdi,rbx
    0x1ffc8a9: call   1f90de0 <Serialization::operator<<(Serialization::OStream&, FixedPointT<8u> const&)@plt>
    0x1ffc8ae: lea    rsi,[r14+0x28]
    0x1ffc8b2: mov    rdi,rbx
    0x1ffc8b5: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x1ffc8ba: lea    rsi,[r14+0x48]
    0x1ffc8be: mov    rdi,rbx
    0x1ffc8c1: call   1facea0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffc8c6: lea    rdi,[r14+0x30]
    0x1ffc8ca: call   1f94420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x1ffc8cf: mov    r15,rax
    0x1ffc8d2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffc8d7: mov    rdi,rbx
    0x1ffc8da: mov    rsi,r15
    0x1ffc8dd: mov    rdx,rax
    0x1ffc8e0: call   1f26860 <bool Serialization::WriteIndexHashArray<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::OStream&, int const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x1ffc8e5: lea    rdi,[r14+0x78]
    0x1ffc8e9: call   1ed1890 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x1ffc8ee: mov    r15,rax
    0x1ffc8f1: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffc8f6: mov    rdi,rbx
    0x1ffc8f9: mov    rsi,r15
    0x1ffc8fc: mov    rdx,rax
    0x1ffc8ff: call   1e4f9e0 <bool Serialization::WriteIndexHashArray<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::OStream&, bool const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x1ffc904: lea    rdi,[r14+0x90]
    0x1ffc90b: call   1ed1890 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x1ffc910: mov    r15,rax
    0x1ffc913: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffc918: mov    rdi,rbx
    0x1ffc91b: mov    rsi,r15
    0x1ffc91e: mov    rdx,rax
    0x1ffc921: call   1e4f9e0 <bool Serialization::WriteIndexHashArray<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::OStream&, bool const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x1ffc926: lea    rdi,[r14+0x60]
    0x1ffc92a: call   1f94420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x1ffc92f: mov    r15,rax
    0x1ffc932: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1ffc937: mov    rdi,rbx
    0x1ffc93a: mov    rsi,r15
    0x1ffc93d: mov    rdx,rax
    0x1ffc940: call   1e7e440 <bool Serialization::WriteIndexHashArray<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::OStream&, int const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x1ffc945: lea    rsi,[r14+0xa8]
    0x1ffc94c: mov    rdi,rbx
    0x1ffc94f: call   1f52010 <Serialization::OStream& Serialization::operator<< <GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffc954: lea    rsi,[r14+0xc0]
    0x1ffc95b: mov    rdi,rbx
    0x1ffc95e: call   1e9dec0 <Serialization::OStream& Serialization::operator<< <int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions>(Serialization::OStream&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> const&)@plt>
    0x1ffc963: add    rsp,0x10
    0x1ffc967: pop    rbx
    0x1ffc968: pop    r14
    0x1ffc96a: pop    r15
    0x1ffc96c: ret
    */
    xp2::unimplemented(0x1ffc7e0);
}

// XP2 pending 0x1ffc990
void CityKnowledge::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x1ffc990: push   rbp
    0x1ffc991: push   r15
    0x1ffc993: push   r14
    0x1ffc995: push   r12
    0x1ffc997: push   rbx
    0x1ffc998: sub    rsp,0x20
    0x1ffc99c: mov    r14,rsi
    0x1ffc99f: mov    rbx,rdi
    0x1ffc9a2: lea    rsi,[rsp+0xc]
    0x1ffc9a7: mov    rdi,r14
    0x1ffc9aa: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x1ffc9af: lea    rsi,[rsp+0x1c]
    0x1ffc9b4: mov    rdi,r14
    0x1ffc9b7: call   1e592e0 <void Serialization::EnumFromStream<GameCore::PlayerTypes>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x1ffc9bc: lea    rsi,[rsp+0x18]
    0x1ffc9c1: mov    rdi,r14
    0x1ffc9c4: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x1ffc9c9: mov    esi,DWORD PTR [rsp+0x1c]
    0x1ffc9cd: mov    edx,DWORD PTR [rsp+0x18]
    0x1ffc9d1: lea    r15,[rsp+0x10]
    0x1ffc9d6: mov    rdi,r15
    0x1ffc9d9: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x1ffc9de: mov    rdi,rbx
    0x1ffc9e1: mov    rsi,r15
    0x1ffc9e4: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x1ffc9e9: lea    rsi,[rbx+0x18]
    0x1ffc9ed: mov    rdi,r14
    0x1ffc9f0: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x1ffc9f5: lea    rsi,[rbx+0x1c]
    0x1ffc9f9: mov    rdi,r14
    0x1ffc9fc: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x1ffca01: lea    rsi,[rbx+0x8]
    0x1ffca05: mov    rdi,r14
    0x1ffca08: call   1f8f620 <Serialization::operator>>(Serialization::IStream&, GameCore::PlotCoord&)@plt>
    0x1ffca0d: lea    rsi,[rbx+0x10]
    0x1ffca11: mov    rdi,r14
    0x1ffca14: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x1ffca19: lea    rsi,[rbx+0x14]
    0x1ffca1d: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffca21: mov    DWORD PTR [rsp+0x10],0x5
    0x1ffca29: mov    BYTE PTR [rsp+0x8],0x0
    0x1ffca2e: lea    rcx,[rsp+0x10]
    0x1ffca33: lea    r8,[rsp+0x8]
    0x1ffca38: mov    rdi,r14
    0x1ffca3b: call   1e5ab10 <Serialization::IStream& Serialization::ReadVersioned<bool, bool>(Serialization::IStream&, bool&, int, int&&, bool&&)@plt>
    0x1ffca40: lea    rsi,[rbx+0x15]
    0x1ffca44: mov    rdi,r14
    0x1ffca47: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x1ffca4c: lea    rsi,[rbx+0x16]
    0x1ffca50: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffca54: mov    DWORD PTR [rsp+0x10],0x4
    0x1ffca5c: mov    BYTE PTR [rsp+0x8],0x0
    0x1ffca61: lea    rcx,[rsp+0x10]
    0x1ffca66: lea    r8,[rsp+0x8]
    0x1ffca6b: mov    rdi,r14
    0x1ffca6e: call   1e5ab10 <Serialization::IStream& Serialization::ReadVersioned<bool, bool>(Serialization::IStream&, bool&, int, int&&, bool&&)@plt>
    0x1ffca73: lea    rsi,[rbx+0x2c]
    0x1ffca77: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffca7b: mov    DWORD PTR [rsp+0x10],0x2
    0x1ffca83: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x1ffca8b: lea    rcx,[rsp+0x10]
    0x1ffca90: lea    r8,[rsp+0x8]
    0x1ffca95: mov    rdi,r14
    0x1ffca98: call   1ebbfc0 <Serialization::IStream& Serialization::ReadVersioned<GameCore::ReligionTypes, GameCore::ReligionTypes>(Serialization::IStream&, GameCore::ReligionTypes&, int, int&&, GameCore::ReligionTypes&&)@plt>
    0x1ffca9d: lea    r15,[rbx+0x20]
    0x1ffcaa1: mov    ebp,DWORD PTR [rsp+0xc]
    0x1ffcaa5: mov    DWORD PTR [rsp+0x10],0x6
    0x1ffcaad: lea    r12,[rsp+0x8]
    0x1ffcab2: mov    esi,0x64
    0x1ffcab7: mov    rdi,r12
    0x1ffcaba: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffcabf: lea    rcx,[rsp+0x10]
    0x1ffcac4: mov    rdi,r14
    0x1ffcac7: mov    rsi,r15
    0x1ffcaca: mov    edx,ebp
    0x1ffcacc: mov    r8,r12
    0x1ffcacf: call   1e19e40 <Serialization::IStream& Serialization::ReadVersioned<FixedPointT<8u>, FixedPointT<8u> >(Serialization::IStream&, FixedPointT<8u>&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1ffcad4: lea    rbp,[rbx+0x24]
    0x1ffcad8: mov    r15d,DWORD PTR [rsp+0xc]
    0x1ffcadd: mov    DWORD PTR [rsp+0x10],0x6
    0x1ffcae5: lea    r12,[rsp+0x8]
    0x1ffcaea: xor    esi,esi
    0x1ffcaec: mov    rdi,r12
    0x1ffcaef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffcaf4: lea    rcx,[rsp+0x10]
    0x1ffcaf9: mov    rdi,r14
    0x1ffcafc: mov    rsi,rbp
    0x1ffcaff: mov    edx,r15d
    0x1ffcb02: mov    r8,r12
    0x1ffcb05: call   1e19e40 <Serialization::IStream& Serialization::ReadVersioned<FixedPointT<8u>, FixedPointT<8u> >(Serialization::IStream&, FixedPointT<8u>&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1ffcb0a: lea    rsi,[rbx+0x28]
    0x1ffcb0e: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffcb12: mov    DWORD PTR [rsp+0x10],0x6
    0x1ffcb1a: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x1ffcb22: lea    rcx,[rsp+0x10]
    0x1ffcb27: lea    r8,[rsp+0x8]
    0x1ffcb2c: mov    rdi,r14
    0x1ffcb2f: call   1ebf120 <Serialization::IStream& Serialization::ReadVersioned<GameCore::PlayerTypes, GameCore::PlayerTypes>(Serialization::IStream&, GameCore::PlayerTypes&, int, int&&, GameCore::PlayerTypes&&)@plt>
    0x1ffcb34: lea    rsi,[rbx+0x48]
    0x1ffcb38: mov    rdi,r14
    0x1ffcb3b: call   1f05cf0 <Serialization::IStream& Serialization::operator>><GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1ffcb40: lea    rdi,[rbx+0x30]
    0x1ffcb44: call   1ee0900 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::front()@plt>
    0x1ffcb49: mov    rbp,rax
    0x1ffcb4c: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffcb51: mov    rdi,r14
    0x1ffcb54: mov    rsi,rbp
    0x1ffcb57: mov    rdx,rax
    0x1ffcb5a: call   1ec8b80 <bool Serialization::ReadIndexHashArray<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, int*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x1ffcb5f: lea    rdi,[rbx+0x78]
    0x1ffcb63: call   1ea6220 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::front()@plt>
    0x1ffcb68: mov    rbp,rax
    0x1ffcb6b: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffcb70: mov    rdi,r14
    0x1ffcb73: mov    rsi,rbp
    0x1ffcb76: mov    rdx,rax
    0x1ffcb79: call   1eb5e90 <bool Serialization::ReadIndexHashArray<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::IStream&, bool*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x1ffcb7e: lea    rdi,[rbx+0x90]
    0x1ffcb85: call   1ea6220 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::front()@plt>
    0x1ffcb8a: mov    rbp,rax
    0x1ffcb8d: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffcb92: mov    rdi,r14
    0x1ffcb95: mov    rsi,rbp
    0x1ffcb98: mov    rdx,rax
    0x1ffcb9b: call   1eb5e90 <bool Serialization::ReadIndexHashArray<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::IStream&, bool*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x1ffcba0: lea    rdi,[rbx+0x60]
    0x1ffcba4: call   1ee0900 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::front()@plt>
    0x1ffcba9: mov    rbp,rax
    0x1ffcbac: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1ffcbb1: mov    ecx,DWORD PTR [rsp+0xc]
    0x1ffcbb5: mov    DWORD PTR [rsp+0x10],0x3
    0x1ffcbbd: mov    DWORD PTR [rsp+0x8],0x0
    0x1ffcbc5: lea    r8,[rsp+0x10]
    0x1ffcbca: lea    r9,[rsp+0x8]
    0x1ffcbcf: mov    rdi,r14
    0x1ffcbd2: mov    rsi,rbp
    0x1ffcbd5: mov    rdx,rax
    0x1ffcbd8: call   1e0f820 <bool Serialization::ReadIndexHashArrayVersioned<int, int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::IStream&, int*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, int, int&&, int&&)@plt>
    0x1ffcbdd: lea    rsi,[rbx+0xa8]
    0x1ffcbe4: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffcbe8: mov    DWORD PTR [rsp+0x10],0x7
    0x1ffcbf0: lea    rcx,[rsp+0x10]
    0x1ffcbf5: mov    rdi,r14
    0x1ffcbf8: mov    r8,rsi
    0x1ffcbfb: call   1f08490 <Serialization::IStream& Serialization::ReadVersioned<Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&>(Serialization::IStream&, Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&, int, int&&, Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1ffcc00: add    rbx,0xc0
    0x1ffcc07: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffcc0b: mov    DWORD PTR [rsp+0x10],0x7
    0x1ffcc13: lea    rcx,[rsp+0x10]
    0x1ffcc18: mov    rdi,r14
    0x1ffcc1b: mov    rsi,rbx
    0x1ffcc1e: mov    r8,rbx
    0x1ffcc21: call   1f72760 <Serialization::IStream& Serialization::ReadVersioned<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>&>(Serialization::IStream&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>&, int, int&&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>&)@plt>
    0x1ffcc26: add    rsp,0x20
    0x1ffcc2a: pop    rbx
    0x1ffcc2b: pop    r12
    0x1ffcc2d: pop    r14
    0x1ffcc2f: pop    r15
    0x1ffcc31: pop    rbp
    0x1ffcc32: ret
    */
    xp2::unimplemented(0x1ffc990);
}

// XP2 pending 0x1ffd9d0
xp2::Type<"AutoVariableString"> CityKnowledge::toString() const {
    /* XP2 assembly
    0x1ffd9d0: push   rbp
    0x1ffd9d1: push   r15
    0x1ffd9d3: push   r14
    0x1ffd9d5: push   r13
    0x1ffd9d7: push   r12
    0x1ffd9d9: push   rbx
    0x1ffd9da: sub    rsp,0x18
    0x1ffd9de: mov    r15,rsi
    0x1ffd9e1: mov    r14,rdi
    0x1ffd9e4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1ffd9e9: mov    rdi,r15
    0x1ffd9ec: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x1ffd9f1: mov    r12d,eax
    0x1ffd9f4: mov    rdi,r15
    0x1ffd9f7: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x1ffd9fc: mov    ecx,eax
    0x1ffd9fe: mov    r8d,DWORD PTR [r15+0x8]
    0x1ffda02: mov    r9d,DWORD PTR [r15+0xc]
    0x1ffda06: cmp    BYTE PTR [r15+0x15],0x0
    0x1ffda0b: lea    rax,[rip+0xe001d1]        # 2dfdbe3 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb3>
    0x1ffda12: lea    rbp,[rip+0xe001c7]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x1ffda19: cmove  rbp,rax
    0x1ffda1d: mov    r10d,DWORD PTR [r15+0x10]
    0x1ffda21: mov    r11d,DWORD PTR [r15+0x1c]
    0x1ffda25: mov    r13d,DWORD PTR [r15+0x18]
    0x1ffda29: mov    ebx,DWORD PTR [r15+0x2c]
    0x1ffda2d: sub    rsp,0x8
    0x1ffda31: lea    rsi,[rip+0xe00150]        # 2dfdb88 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x58>
    0x1ffda38: mov    eax,0x0
    0x1ffda3d: mov    rdi,r14
    0x1ffda40: mov    edx,r12d
    0x1ffda43: push   rbx
    0x1ffda44: push   r13
    0x1ffda46: push   r11
    0x1ffda48: push   rbp
    0x1ffda49: push   r10
    0x1ffda4b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x1ffda50: add    rsp,0x30
    0x1ffda54: lea    rsi,[r15+0x30]
    0x1ffda58: mov    rdi,r14
    0x1ffda5b: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffda60: lea    rsi,[rip+0xe00183]        # 2dfdbea <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xba>
    0x1ffda67: mov    rdi,r14
    0x1ffda6a: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x1ffda6f: lea    rsi,[r15+0x78]
    0x1ffda73: mov    rdi,r14
    0x1ffda76: call   1e039b0 <AutoVariableString& operator<< <bool, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffda7b: lea    rsi,[r15+0x90]
    0x1ffda82: mov    rdi,r14
    0x1ffda85: call   1e039b0 <AutoVariableString& operator<< <bool, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffda8a: lea    rsi,[rip+0xe00161]        # 2dfdbf2 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xc2>
    0x1ffda91: mov    rdi,r14
    0x1ffda94: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x1ffda99: lea    rsi,[r15+0x60]
    0x1ffda9d: mov    rdi,r14
    0x1ffdaa0: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffdaa5: mov    edx,DWORD PTR [r15+0x2c]
    0x1ffdaa9: lea    rsi,[rip+0xe0014e]        # 2dfdbfe <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xce>
    0x1ffdab0: xor    eax,eax
    0x1ffdab2: mov    rdi,r14
    0x1ffdab5: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x1ffdaba: add    r15,0x48
    0x1ffdabe: mov    rdi,r15
    0x1ffdac1: call   1e0b140 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffdac6: mov    rbx,rax
    0x1ffdac9: mov    rdi,r15
    0x1ffdacc: call   1f6e240 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffdad1: mov    r15,rax
    0x1ffdad4: cmp    rbx,r15
    0x1ffdad7: jne    1ffdae9
    0x1ffdad9: jmp    1ffdb65
    0x1ffdade: xchg   ax,ax
    0x1ffdae0: add    rbx,0x4
    0x1ffdae4: cmp    rbx,r15
    0x1ffdae7: je     1ffdb65
    0x1ffdae9: mov    rdi,rbx
    0x1ffdaec: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x1ffdaf1: mov    r13d,eax
    0x1ffdaf4: mov    rdi,rbx
    0x1ffdaf7: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x1ffdafc: mov    ebp,eax
    0x1ffdafe: mov    r12d,DWORD PTR [rbx+0x8]
    0x1ffdb02: lea    rdi,[rbx+0x14]
    0x1ffdb06: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffdb0b: cvtss2sd xmm0,xmm0
    0x1ffdb0f: movsd  QWORD PTR [rsp+0x10],xmm0
    0x1ffdb15: lea    rdi,[rbx+0x18]
    0x1ffdb19: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffdb1e: cvtss2sd xmm0,xmm0
    0x1ffdb22: movsd  QWORD PTR [rsp+0x8],xmm0
    0x1ffdb28: add    rbx,0x1c
    0x1ffdb2c: mov    rdi,rbx
    0x1ffdb2f: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffdb34: xorps  xmm2,xmm2
    0x1ffdb37: cvtss2sd xmm2,xmm0
    0x1ffdb3b: mov    al,0x3
    0x1ffdb3d: mov    rdi,r14
    0x1ffdb40: mov    r8d,r12d
    0x1ffdb43: lea    rsi,[rip+0xe000cc]        # 2dfdc16 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xe6>
    0x1ffdb4a: mov    edx,r13d
    0x1ffdb4d: mov    ecx,ebp
    0x1ffdb4f: movsd  xmm0,QWORD PTR [rsp+0x10]
    0x1ffdb55: movsd  xmm1,QWORD PTR [rsp+0x8]
    0x1ffdb5b: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x1ffdb60: jmp    1ffdae0
    0x1ffdb65: mov    rax,r14
    0x1ffdb68: add    rsp,0x18
    0x1ffdb6c: pop    rbx
    0x1ffdb6d: pop    r12
    0x1ffdb6f: pop    r13
    0x1ffdb71: pop    r14
    0x1ffdb73: pop    r15
    0x1ffdb75: pop    rbp
    0x1ffdb76: ret
    0x1ffdb77: jmp    1ffdb79
    0x1ffdb79: mov    rbx,rax
    0x1ffdb7c: mov    rdi,r14
    0x1ffdb7f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1ffdb84: mov    rdi,rbx
    0x1ffdb87: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1ffd9d0);
}

// XP2 pending 0x1ffdeb0
CityKnowledge::CityKnowledge() {
    /* XP2 assembly
    0x1ffdeb0: push   rbp
    0x1ffdeb1: push   r15
    0x1ffdeb3: push   r14
    0x1ffdeb5: push   r13
    0x1ffdeb7: push   r12
    0x1ffdeb9: push   rbx
    0x1ffdeba: sub    rsp,0x38
    0x1ffdebe: mov    rbx,rdi
    0x1ffdec1: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x1ffdec6: lea    rdi,[rbx+0x8]
    0x1ffdeca: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1ffdecf: mov    QWORD PTR [rbx+0x18],0x0
    0x1ffded7: lea    rdi,[rbx+0x20]
    0x1ffdedb: xor    esi,esi
    0x1ffdedd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffdee2: lea    rdi,[rbx+0x24]
    0x1ffdee6: xor    esi,esi
    0x1ffdee8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffdeed: mov    DWORD PTR [rbx+0x28],0xffffffff
    0x1ffdef4: lea    rdi,[rbx+0x30]
    0x1ffdef8: mov    QWORD PTR [rsp+0x28],rdi
    0x1ffdefd: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffdf02: lea    rbp,[rbx+0x48]
    0x1ffdf06: mov    rdi,rbp
    0x1ffdf09: call   1f38cb0 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffdf0e: lea    rdi,[rbx+0x60]
    0x1ffdf12: mov    QWORD PTR [rsp+0x20],rdi
    0x1ffdf17: mov    QWORD PTR [rsp+0x30],rbp
    0x1ffdf1c: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffdf21: lea    rdi,[rbx+0x78]
    0x1ffdf25: mov    QWORD PTR [rsp+0x18],rdi
    0x1ffdf2a: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffdf2f: lea    rbp,[rbx+0x90]
    0x1ffdf36: mov    rdi,rbp
    0x1ffdf39: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffdf3e: lea    r14,[rbx+0xa8]
    0x1ffdf45: mov    rdi,r14
    0x1ffdf48: call   1e92f20 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffdf4d: add    rbx,0xc0
    0x1ffdf54: mov    rdi,rbx
    0x1ffdf57: call   1efc2c0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::IndexList()@plt>
    0x1ffdf5c: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffdf61: mov    rdi,rax
    0x1ffdf64: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1ffdf69: mov    r15d,eax
    0x1ffdf6c: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1ffdf71: mov    rdi,rax
    0x1ffdf74: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x1ffdf79: mov    r12d,eax
    0x1ffdf7c: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffdf81: mov    rdi,rax
    0x1ffdf84: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1ffdf89: mov    r13d,eax
    0x1ffdf8c: mov    BYTE PTR [rsp+0xb],0x0
    0x1ffdf91: lea    rdx,[rsp+0xb]
    0x1ffdf96: mov    rdi,QWORD PTR [rsp+0x18]
    0x1ffdf9b: mov    esi,r15d
    0x1ffdf9e: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x1ffdfa3: mov    BYTE PTR [rsp+0xa],0x0
    0x1ffdfa8: lea    rdx,[rsp+0xa]
    0x1ffdfad: mov    rdi,rbp
    0x1ffdfb0: mov    esi,r15d
    0x1ffdfb3: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x1ffdfb8: mov    DWORD PTR [rsp+0x14],0x0
    0x1ffdfc0: lea    rdx,[rsp+0x14]
    0x1ffdfc5: mov    rdi,QWORD PTR [rsp+0x20]
    0x1ffdfca: mov    esi,r12d
    0x1ffdfcd: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x1ffdfd2: mov    DWORD PTR [rsp+0x10],0x0
    0x1ffdfda: lea    rdx,[rsp+0x10]
    0x1ffdfdf: mov    rdi,QWORD PTR [rsp+0x28]
    0x1ffdfe4: mov    esi,r13d
    0x1ffdfe7: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x1ffdfec: mov    rdi,r14
    0x1ffdfef: call   1ea47d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1ffdff4: mov    DWORD PTR [rsp+0xc],0x0
    0x1ffdffc: lea    rsi,[rsp+0xc]
    0x1ffe001: mov    rdi,rbx
    0x1ffe004: call   1f39eb0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::Reset(int const&)@plt>
    0x1ffe009: add    rsp,0x38
    0x1ffe00d: pop    rbx
    0x1ffe00e: pop    r12
    0x1ffe010: pop    r13
    0x1ffe012: pop    r14
    0x1ffe014: pop    r15
    0x1ffe016: pop    rbp
    0x1ffe017: ret
    0x1ffe018: jmp    1ffe044
    0x1ffe01a: jmp    1ffe044
    0x1ffe01c: jmp    1ffe044
    0x1ffe01e: jmp    1ffe044
    0x1ffe020: jmp    1ffe044
    0x1ffe022: mov    r15,rax
    0x1ffe025: jmp    1ffe04f
    0x1ffe027: mov    r15,rax
    0x1ffe02a: jmp    1ffe057
    0x1ffe02c: mov    r15,rax
    0x1ffe02f: jmp    1ffe05f
    0x1ffe031: mov    r15,rax
    0x1ffe034: jmp    1ffe069
    0x1ffe036: mov    r15,rax
    0x1ffe039: jmp    1ffe073
    0x1ffe03b: mov    r15,rax
    0x1ffe03e: jmp    1ffe07d
    0x1ffe040: jmp    1ffe044
    0x1ffe042: jmp    1ffe044
    0x1ffe044: mov    r15,rax
    0x1ffe047: mov    rdi,rbx
    0x1ffe04a: call   1e350e0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::~IndexList()@plt>
    0x1ffe04f: mov    rdi,r14
    0x1ffe052: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe057: mov    rdi,rbp
    0x1ffe05a: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe05f: mov    rdi,QWORD PTR [rsp+0x18]
    0x1ffe064: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe069: mov    rdi,QWORD PTR [rsp+0x20]
    0x1ffe06e: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe073: mov    rdi,QWORD PTR [rsp+0x30]
    0x1ffe078: call   1ec6a40 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe07d: mov    rdi,QWORD PTR [rsp+0x28]
    0x1ffe082: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe087: mov    rdi,r15
    0x1ffe08a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1ffdeb0);
}

// XP2 pending 0x1ffe090
CityKnowledge::CityKnowledge(const GameCore::Player::CityID & id) {
    /* XP2 assembly
    0x1ffe090: push   rbp
    0x1ffe091: push   r15
    0x1ffe093: push   r14
    0x1ffe095: push   r13
    0x1ffe097: push   r12
    0x1ffe099: push   rbx
    0x1ffe09a: sub    rsp,0x38
    0x1ffe09e: mov    rbx,rdi
    0x1ffe0a1: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x1ffe0a6: lea    rdi,[rbx+0x8]
    0x1ffe0aa: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1ffe0af: mov    eax,0xffffffff
    0x1ffe0b4: mov    QWORD PTR [rbx+0x18],rax
    0x1ffe0b8: lea    rdi,[rbx+0x20]
    0x1ffe0bc: xor    esi,esi
    0x1ffe0be: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffe0c3: lea    rdi,[rbx+0x24]
    0x1ffe0c7: xor    esi,esi
    0x1ffe0c9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffe0ce: mov    DWORD PTR [rbx+0x28],0xffffffff
    0x1ffe0d5: lea    rdi,[rbx+0x30]
    0x1ffe0d9: mov    QWORD PTR [rsp+0x28],rdi
    0x1ffe0de: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffe0e3: lea    rbp,[rbx+0x48]
    0x1ffe0e7: mov    rdi,rbp
    0x1ffe0ea: call   1f38cb0 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffe0ef: lea    rdi,[rbx+0x60]
    0x1ffe0f3: mov    QWORD PTR [rsp+0x20],rdi
    0x1ffe0f8: mov    QWORD PTR [rsp+0x30],rbp
    0x1ffe0fd: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffe102: lea    rdi,[rbx+0x78]
    0x1ffe106: mov    QWORD PTR [rsp+0x18],rdi
    0x1ffe10b: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffe110: lea    rbp,[rbx+0x90]
    0x1ffe117: mov    rdi,rbp
    0x1ffe11a: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffe11f: lea    r14,[rbx+0xa8]
    0x1ffe126: mov    rdi,r14
    0x1ffe129: call   1e92f20 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffe12e: add    rbx,0xc0
    0x1ffe135: mov    rdi,rbx
    0x1ffe138: call   1efc2c0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::IndexList()@plt>
    0x1ffe13d: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffe142: mov    rdi,rax
    0x1ffe145: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1ffe14a: mov    r15d,eax
    0x1ffe14d: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1ffe152: mov    rdi,rax
    0x1ffe155: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x1ffe15a: mov    r12d,eax
    0x1ffe15d: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffe162: mov    rdi,rax
    0x1ffe165: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1ffe16a: mov    r13d,eax
    0x1ffe16d: mov    BYTE PTR [rsp+0xb],0x0
    0x1ffe172: lea    rdx,[rsp+0xb]
    0x1ffe177: mov    rdi,QWORD PTR [rsp+0x18]
    0x1ffe17c: mov    esi,r15d
    0x1ffe17f: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x1ffe184: mov    BYTE PTR [rsp+0xa],0x0
    0x1ffe189: lea    rdx,[rsp+0xa]
    0x1ffe18e: mov    rdi,rbp
    0x1ffe191: mov    esi,r15d
    0x1ffe194: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x1ffe199: mov    DWORD PTR [rsp+0x14],0x0
    0x1ffe1a1: lea    rdx,[rsp+0x14]
    0x1ffe1a6: mov    rdi,QWORD PTR [rsp+0x20]
    0x1ffe1ab: mov    esi,r12d
    0x1ffe1ae: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x1ffe1b3: mov    DWORD PTR [rsp+0x10],0x0
    0x1ffe1bb: lea    rdx,[rsp+0x10]
    0x1ffe1c0: mov    rdi,QWORD PTR [rsp+0x28]
    0x1ffe1c5: mov    esi,r13d
    0x1ffe1c8: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x1ffe1cd: mov    rdi,r14
    0x1ffe1d0: call   1ea47d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1ffe1d5: mov    DWORD PTR [rsp+0xc],0x0
    0x1ffe1dd: lea    rsi,[rsp+0xc]
    0x1ffe1e2: mov    rdi,rbx
    0x1ffe1e5: call   1f39eb0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::Reset(int const&)@plt>
    0x1ffe1ea: add    rsp,0x38
    0x1ffe1ee: pop    rbx
    0x1ffe1ef: pop    r12
    0x1ffe1f1: pop    r13
    0x1ffe1f3: pop    r14
    0x1ffe1f5: pop    r15
    0x1ffe1f7: pop    rbp
    0x1ffe1f8: ret
    0x1ffe1f9: jmp    1ffe225
    0x1ffe1fb: jmp    1ffe225
    0x1ffe1fd: jmp    1ffe225
    0x1ffe1ff: jmp    1ffe225
    0x1ffe201: jmp    1ffe225
    0x1ffe203: mov    r15,rax
    0x1ffe206: jmp    1ffe230
    0x1ffe208: mov    r15,rax
    0x1ffe20b: jmp    1ffe238
    0x1ffe20d: mov    r15,rax
    0x1ffe210: jmp    1ffe240
    0x1ffe212: mov    r15,rax
    0x1ffe215: jmp    1ffe24a
    0x1ffe217: mov    r15,rax
    0x1ffe21a: jmp    1ffe254
    0x1ffe21c: mov    r15,rax
    0x1ffe21f: jmp    1ffe25e
    0x1ffe221: jmp    1ffe225
    0x1ffe223: jmp    1ffe225
    0x1ffe225: mov    r15,rax
    0x1ffe228: mov    rdi,rbx
    0x1ffe22b: call   1e350e0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::~IndexList()@plt>
    0x1ffe230: mov    rdi,r14
    0x1ffe233: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe238: mov    rdi,rbp
    0x1ffe23b: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe240: mov    rdi,QWORD PTR [rsp+0x18]
    0x1ffe245: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe24a: mov    rdi,QWORD PTR [rsp+0x20]
    0x1ffe24f: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe254: mov    rdi,QWORD PTR [rsp+0x30]
    0x1ffe259: call   1ec6a40 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe25e: mov    rdi,QWORD PTR [rsp+0x28]
    0x1ffe263: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe268: mov    rdi,r15
    0x1ffe26b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1ffe090);
}

// XP2 pending 0x1ffe270
void CityKnowledge::IncrementTurn() {
    /* XP2 assembly
    0x1ffe270: add    DWORD PTR [rdi+0x18],0x1
    0x1ffe274: ret
    */
    xp2::unimplemented(0x1ffe270);
}

// XP2 pending 0x1ffe280
void CityKnowledge::Update(const GameCore::City::Instance & city) {
    /* XP2 assembly
    0x1ffe280: push   rbp
    0x1ffe281: push   r15
    0x1ffe283: push   r14
    0x1ffe285: push   r13
    0x1ffe287: push   r12
    0x1ffe289: push   rbx
    0x1ffe28a: sub    rsp,0x18
    0x1ffe28e: mov    r14,rsi
    0x1ffe291: mov    r12,rdi
    0x1ffe294: mov    DWORD PTR [r12+0x18],0x0
    0x1ffe29d: mov    rdi,r14
    0x1ffe2a0: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x1ffe2a5: mov    r15,rax
    0x1ffe2a8: mov    rdi,r14
    0x1ffe2ab: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x1ffe2b0: mov    DWORD PTR [r12+0x1c],eax
    0x1ffe2b5: mov    rdi,r14
    0x1ffe2b8: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x1ffe2bd: mov    rax,QWORD PTR [rax]
    0x1ffe2c0: mov    QWORD PTR [r12+0x8],rax
    0x1ffe2c5: mov    rdi,r14
    0x1ffe2c8: call   1f0a7c0 <GameCore::City::Instance::IsOriginalCapital() const@plt>
    0x1ffe2cd: mov    BYTE PTR [r12+0x14],al
    0x1ffe2d2: mov    rdi,r14
    0x1ffe2d5: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x1ffe2da: mov    BYTE PTR [r12+0x15],al
    0x1ffe2df: mov    esi,0x1
    0x1ffe2e4: mov    rdi,r14
    0x1ffe2e7: call   1e0fb90 <GameCore::City::Instance::IsOccupied(bool) const@plt>
    0x1ffe2ec: mov    BYTE PTR [r12+0x16],al
    0x1ffe2f1: mov    rdi,r15
    0x1ffe2f4: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x1ffe2f9: test   rax,rax
    0x1ffe2fc: je     1ffe310
    0x1ffe2fe: mov    rdi,r15
    0x1ffe301: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x1ffe306: mov    rdi,rax
    0x1ffe309: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x1ffe30e: jmp    1ffe315
    0x1ffe310: mov    eax,0xffffffff
    0x1ffe315: mov    DWORD PTR [r12+0x10],eax
    0x1ffe31a: mov    rdi,r14
    0x1ffe31d: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x1ffe322: mov    rdi,rax
    0x1ffe325: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x1ffe32a: mov    DWORD PTR [r12+0x2c],eax
    0x1ffe32f: mov    rdi,r14
    0x1ffe332: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x1ffe337: lea    rbx,[rsp+0x10]
    0x1ffe33c: mov    rdi,rbx
    0x1ffe33f: mov    rsi,rax
    0x1ffe342: call   1ec7fe0 <GameCore::City::CulturalIdentity::GetLoyalty() const@plt>
    0x1ffe347: lea    rdi,[r12+0x20]
    0x1ffe34c: mov    rsi,rbx
    0x1ffe34f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ffe354: mov    rdi,r14
    0x1ffe357: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x1ffe35c: lea    rbx,[rsp+0x8]
    0x1ffe361: mov    rdi,rbx
    0x1ffe364: mov    rsi,rax
    0x1ffe367: call   1e9ee30 <GameCore::City::CulturalIdentity::GetLastLoyaltyChnage() const@plt>
    0x1ffe36c: lea    rdi,[r12+0x24]
    0x1ffe371: mov    rsi,rbx
    0x1ffe374: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ffe379: mov    rdi,r14
    0x1ffe37c: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x1ffe381: mov    rdi,rax
    0x1ffe384: call   1eba910 <GameCore::City::CulturalIdentity::GetPotentialTransferPlayer() const@plt>
    0x1ffe389: mov    DWORD PTR [r12+0x28],eax
    0x1ffe38e: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffe393: mov    rdi,rax
    0x1ffe396: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1ffe39b: test   eax,eax
    0x1ffe39d: je     1ffe3dd
    0x1ffe39f: add    r12,0x30
    0x1ffe3a3: mov    r13d,eax
    0x1ffe3a6: xor    ebx,ebx
    0x1ffe3a8: mov    r15,rsp
    0x1ffe3ab: nop    DWORD PTR [rax+rax*1+0x0]
    0x1ffe3b0: mov    rdi,r15
    0x1ffe3b3: mov    rsi,r14
    0x1ffe3b6: mov    edx,ebx
    0x1ffe3b8: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x1ffe3bd: mov    rdi,r15
    0x1ffe3c0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1ffe3c5: mov    ebp,eax
    0x1ffe3c7: mov    rdi,r12
    0x1ffe3ca: mov    rsi,rbx
    0x1ffe3cd: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffe3d2: mov    DWORD PTR [rax],ebp
    0x1ffe3d4: add    rbx,0x1
    0x1ffe3d8: cmp    r13,rbx
    0x1ffe3db: jne    1ffe3b0
    0x1ffe3dd: add    rsp,0x18
    0x1ffe3e1: pop    rbx
    0x1ffe3e2: pop    r12
    0x1ffe3e4: pop    r13
    0x1ffe3e6: pop    r14
    0x1ffe3e8: pop    r15
    0x1ffe3ea: pop    rbp
    0x1ffe3eb: ret
    */
    xp2::unimplemented(0x1ffe280);
}

// XP2 pending 0x1ffe3f0
void CityKnowledge::Update(const GameCore::District::Instance & district) {
    /* XP2 assembly
    0x1ffe3f0: push   rbp
    0x1ffe3f1: push   r15
    0x1ffe3f3: push   r14
    0x1ffe3f5: push   r13
    0x1ffe3f7: push   r12
    0x1ffe3f9: push   rbx
    0x1ffe3fa: sub    rsp,0x38
    0x1ffe3fe: mov    r13,rsi
    0x1ffe401: mov    r15,rdi
    0x1ffe404: mov    rdi,r13
    0x1ffe407: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x1ffe40c: mov    r12,rax
    0x1ffe40f: test   r12,r12
    0x1ffe412: je     1ffe6cb
    0x1ffe418: cmp    DWORD PTR [r15+0x18],0x0
    0x1ffe41d: je     1ffe42a
    0x1ffe41f: mov    rdi,r15
    0x1ffe422: mov    rsi,r12
    0x1ffe425: call   1f5c2c0 <GameCore::AI::CityKnowledge::Update(GameCore::City::Instance const&)@plt>
    0x1ffe42a: lea    rbx,[r15+0x60]
    0x1ffe42e: mov    rdi,r13
    0x1ffe431: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x1ffe436: movsxd rsi,eax
    0x1ffe439: mov    rdi,rbx
    0x1ffe43c: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffe441: mov    DWORD PTR [rax],0x1
    0x1ffe447: lea    rdi,[rsp+0x20]
    0x1ffe44c: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffe451: mov    rdi,r12
    0x1ffe454: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x1ffe459: mov    rbx,rax
    0x1ffe45c: mov    rdi,r13
    0x1ffe45f: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x1ffe464: mov    rdi,rax
    0x1ffe467: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x1ffe46c: lea    rdx,[rsp+0x20]
    0x1ffe471: mov    rdi,rbx
    0x1ffe474: mov    esi,eax
    0x1ffe476: call   1ec94d0 <GameCore::City::Buildings::GetBuildingsAtLocation(int, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x1ffe47b: lea    rbp,[rsp+0x20]
    0x1ffe480: mov    rdi,rbp
    0x1ffe483: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1ffe488: mov    rbx,rax
    0x1ffe48b: mov    rdi,rbp
    0x1ffe48e: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1ffe493: mov    r14,rax
    0x1ffe496: cmp    rbx,r14
    0x1ffe499: je     1ffe4b7
    0x1ffe49b: lea    rbp,[r15+0x78]
    0x1ffe49f: nop
    0x1ffe4a0: movsxd rsi,DWORD PTR [rbx]
    0x1ffe4a3: mov    rdi,rbp
    0x1ffe4a6: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffe4ab: mov    BYTE PTR [rax],0x1
    0x1ffe4ae: add    rbx,0x4
    0x1ffe4b2: cmp    r14,rbx
    0x1ffe4b5: jne    1ffe4a0
    0x1ffe4b7: mov    QWORD PTR [rsp+0x10],r13
    0x1ffe4bc: lea    r13,[r15+0xa8]
    0x1ffe4c3: mov    rdi,r13
    0x1ffe4c6: call   1ea47d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1ffe4cb: mov    rdi,r12
    0x1ffe4ce: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x1ffe4d3: mov    rbx,rax
    0x1ffe4d6: mov    esi,0xffffffff
    0x1ffe4db: mov    rdi,rbx
    0x1ffe4de: call   1ea78c0 <GameCore::City::Buildings::GetNumGreatWorks(GameCore::GreatWorkObjectTypes) const@plt>
    0x1ffe4e3: test   eax,eax
    0x1ffe4e5: jle    1ffe566
    0x1ffe4e7: mov    rdi,rbx
    0x1ffe4ea: call   1f4b490 <GameCore::City::Buildings::GetGreatWorkBuildings() const@plt>
    0x1ffe4ef: mov    rbp,rax
    0x1ffe4f2: mov    rdi,rbp
    0x1ffe4f5: call   1f5e8f0 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffe4fa: mov    rbx,rax
    0x1ffe4fd: mov    rdi,rbp
    0x1ffe500: call   1f81130 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffe505: mov    QWORD PTR [rsp+0x18],rax
    0x1ffe50a: cmp    rbx,rax
    0x1ffe50d: je     1ffe566
    0x1ffe50f: lea    rbp,[rbx+0x8]
    0x1ffe513: mov    rdi,rbp
    0x1ffe516: call   1e65700 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffe51b: mov    r14,rax
    0x1ffe51e: mov    rdi,rbp
    0x1ffe521: call   1e87de0 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffe526: mov    rbp,rax
    0x1ffe529: cmp    r14,rbp
    0x1ffe52c: je     1ffe55b
    0x1ffe52e: sub    rbp,r14
    0x1ffe531: add    r14,0x4
    0x1ffe535: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1ffe540: cmp    DWORD PTR [r14],0xffffffff
    0x1ffe544: je     1ffe551
    0x1ffe546: mov    rdi,r13
    0x1ffe549: mov    rsi,r14
    0x1ffe54c: call   1f1b900 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GreatWorkListIndex const&)@plt>
    0x1ffe551: add    r14,0x8
    0x1ffe555: add    rbp,0xfffffffffffffff8
    0x1ffe559: jne    1ffe540
    0x1ffe55b: add    rbx,0x20
    0x1ffe55f: cmp    rbx,QWORD PTR [rsp+0x18]
    0x1ffe564: jne    1ffe50f
    0x1ffe566: mov    rdi,r12
    0x1ffe569: call   1f3fc80 <GameCore::City::Instance::GetResources() const@plt>
    0x1ffe56e: mov    rbx,rax
    0x1ffe571: lea    rdi,[r15+0xc0]
    0x1ffe578: call   1f785e0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::edit()@plt>
    0x1ffe57d: mov    edx,0x1
    0x1ffe582: mov    rdi,rbx
    0x1ffe585: mov    rsi,rax
    0x1ffe588: call   1f67ba0 <GameCore::City::Resources::GetLocalResourceTypes(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, bool) const@plt>
    0x1ffe58d: mov    esi,0x5e97d629
    0x1ffe592: mov    rdi,QWORD PTR [rsp+0x10]
    0x1ffe597: call   1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x1ffe59c: test   eax,eax
    0x1ffe59e: jle    1ffe6c1
    0x1ffe5a4: add    r15,0x48
    0x1ffe5a8: mov    rdi,r15
    0x1ffe5ab: call   1e3db70 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1ffe5b0: mov    rbx,rax
    0x1ffe5b3: mov    rdi,r15
    0x1ffe5b6: call   1dff0b0 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1ffe5bb: mov    rbp,rax
    0x1ffe5be: mov    r12,QWORD PTR [rsp+0x10]
    0x1ffe5c3: mov    QWORD PTR [rsp+0x8],r12
    0x1ffe5c8: cmp    rbx,rbp
    0x1ffe5cb: je     1ffe5f8
    0x1ffe5cd: lea    r14,[rsp+0x8]
    0x1ffe5d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1ffe5e0: mov    rdi,r14
    0x1ffe5e3: mov    rsi,rbx
    0x1ffe5e6: call   2002380 <GameCore::AI::CityKnowledge::Update(GameCore::District::Instance const&)::$_1::operator()(GameCore::AI::DistrictDefenses const&) const>
    0x1ffe5eb: test   al,al
    0x1ffe5ed: jne    1ffe5f8
    0x1ffe5ef: add    rbx,0x20
    0x1ffe5f3: cmp    rbp,rbx
    0x1ffe5f6: jne    1ffe5e0
    0x1ffe5f8: mov    rdi,r15
    0x1ffe5fb: call   1dff0b0 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1ffe600: cmp    rbx,rax
    0x1ffe603: jne    1ffe63d
    0x1ffe605: mov    rdi,r15
    0x1ffe608: call   1e58f10 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x1ffe60d: mov    rdi,r15
    0x1ffe610: call   1f155a0 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1ffe615: mov    rbx,rax
    0x1ffe618: lea    rdi,[rsp+0x8]
    0x1ffe61d: mov    rsi,r12
    0x1ffe620: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x1ffe625: lea    rsi,[rsp+0x8]
    0x1ffe62a: mov    rdi,rbx
    0x1ffe62d: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x1ffe632: mov    rdi,r12
    0x1ffe635: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x1ffe63a: mov    DWORD PTR [rbx+0x8],eax
    0x1ffe63d: mov    rdi,r12
    0x1ffe640: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x1ffe645: mov    rax,QWORD PTR [rax]
    0x1ffe648: mov    QWORD PTR [rbx+0xc],rax
    0x1ffe64c: lea    rdi,[rsp+0x8]
    0x1ffe651: xor    edx,edx
    0x1ffe653: mov    rsi,r12
    0x1ffe656: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x1ffe65b: lea    rbp,[rbx+0x14]
    0x1ffe65f: lea    rsi,[rsp+0x8]
    0x1ffe664: mov    rdi,rbp
    0x1ffe667: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ffe66c: mov    rdi,r12
    0x1ffe66f: call   1f4cc70 <GameCore::District::Instance::HasWalls() const@plt>
    0x1ffe674: test   al,al
    0x1ffe676: je     1ffe687
    0x1ffe678: lea    rdi,[rsp+0x8]
    0x1ffe67d: mov    rsi,rbp
    0x1ffe680: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1ffe685: jmp    1ffe693
    0x1ffe687: lea    rdi,[rsp+0x8]
    0x1ffe68c: xor    esi,esi
    0x1ffe68e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffe693: lea    rdi,[rbx+0x18]
    0x1ffe697: lea    rsi,[rsp+0x8]
    0x1ffe69c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ffe6a1: lea    rdi,[rsp+0x8]
    0x1ffe6a6: xor    edx,edx
    0x1ffe6a8: mov    rsi,r12
    0x1ffe6ab: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x1ffe6b0: add    rbx,0x1c
    0x1ffe6b4: lea    rsi,[rsp+0x8]
    0x1ffe6b9: mov    rdi,rbx
    0x1ffe6bc: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ffe6c1: lea    rdi,[rsp+0x20]
    0x1ffe6c6: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe6cb: add    rsp,0x38
    0x1ffe6cf: pop    rbx
    0x1ffe6d0: pop    r12
    0x1ffe6d2: pop    r13
    0x1ffe6d4: pop    r14
    0x1ffe6d6: pop    r15
    0x1ffe6d8: pop    rbp
    0x1ffe6d9: ret
    0x1ffe6da: jmp    1ffe6f0
    0x1ffe6dc: jmp    1ffe6f0
    0x1ffe6de: jmp    1ffe6f0
    0x1ffe6e0: jmp    1ffe6f0
    0x1ffe6e2: jmp    1ffe6f0
    0x1ffe6e4: jmp    1ffe6f0
    0x1ffe6e6: jmp    1ffe6f0
    0x1ffe6e8: jmp    1ffe6f0
    0x1ffe6ea: jmp    1ffe6f0
    0x1ffe6ec: jmp    1ffe6f0
    0x1ffe6ee: jmp    1ffe6f0
    0x1ffe6f0: mov    rbx,rax
    0x1ffe6f3: lea    rdi,[rsp+0x20]
    0x1ffe6f8: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe6fd: mov    rdi,rbx
    0x1ffe700: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1ffe3f0);
}

// XP2 pending 0x1ffe710
void CityKnowledge::Update(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location) {
    /* XP2 assembly
    0x1ffe710: push   rbp
    0x1ffe711: push   r15
    0x1ffe713: push   r14
    0x1ffe715: push   rbx
    0x1ffe716: push   rax
    0x1ffe717: mov    rbp,rdx
    0x1ffe71a: mov    r14d,esi
    0x1ffe71d: mov    r15,rdi
    0x1ffe720: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1ffe725: mov    rcx,QWORD PTR [rax]
    0x1ffe728: mov    rdi,rax
    0x1ffe72b: mov    rsi,rbp
    0x1ffe72e: call   QWORD PTR [rcx+0x78]
    0x1ffe731: mov    rbp,rax
    0x1ffe734: test   rbp,rbp
    0x1ffe737: je     1ffe7af
    0x1ffe739: mov    rax,QWORD PTR [rbp+0x0]
    0x1ffe73d: mov    rdi,rbp
    0x1ffe740: call   QWORD PTR [rax+0x38]
    0x1ffe743: mov    rbx,rsp
    0x1ffe746: mov    rdi,rbx
    0x1ffe749: mov    rsi,rax
    0x1ffe74c: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x1ffe751: mov    rdi,rbx
    0x1ffe754: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x1ffe759: test   rax,rax
    0x1ffe75c: je     1ffe7af
    0x1ffe75e: cmp    DWORD PTR [r15+0x18],0x0
    0x1ffe763: je     1ffe770
    0x1ffe765: mov    rdi,r15
    0x1ffe768: mov    rsi,rax
    0x1ffe76b: call   1f5c2c0 <GameCore::AI::CityKnowledge::Update(GameCore::City::Instance const&)@plt>
    0x1ffe770: mov    rax,QWORD PTR [rbp+0x0]
    0x1ffe774: mov    rdi,rbp
    0x1ffe777: call   QWORD PTR [rax+0x38]
    0x1ffe77a: mov    rdi,rax
    0x1ffe77d: call   1f19bc0 <GameCore::Map::Plot::CityAttributes::IsWonderComplete() const@plt>
    0x1ffe782: mov    ebx,eax
    0x1ffe784: lea    rdi,[r15+0x90]
    0x1ffe78b: movsxd rbp,r14d
    0x1ffe78e: mov    rsi,rbp
    0x1ffe791: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffe796: test   bl,bl
    0x1ffe798: je     1ffe7ac
    0x1ffe79a: mov    BYTE PTR [rax],0x0
    0x1ffe79d: add    r15,0x78
    0x1ffe7a1: mov    rdi,r15
    0x1ffe7a4: mov    rsi,rbp
    0x1ffe7a7: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffe7ac: mov    BYTE PTR [rax],0x1
    0x1ffe7af: add    rsp,0x8
    0x1ffe7b3: pop    rbx
    0x1ffe7b4: pop    r14
    0x1ffe7b6: pop    r15
    0x1ffe7b8: pop    rbp
    0x1ffe7b9: ret
    */
    xp2::unimplemented(0x1ffe710);
}

// XP2 pending 0x1ffe7c0
int CityKnowledge::GetNumDefenses() const {
    /* XP2 assembly
    0x1ffe7c0: push   rbp
    0x1ffe7c1: push   r15
    0x1ffe7c3: push   r14
    0x1ffe7c5: push   r13
    0x1ffe7c7: push   r12
    0x1ffe7c9: push   rbx
    0x1ffe7ca: sub    rsp,0x18
    0x1ffe7ce: mov    rbp,rdi
    0x1ffe7d1: add    rbp,0x48
    0x1ffe7d5: mov    rdi,rbp
    0x1ffe7d8: call   1e0b140 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffe7dd: mov    r13,rax
    0x1ffe7e0: mov    rdi,rbp
    0x1ffe7e3: call   1f6e240 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffe7e8: mov    r14,rax
    0x1ffe7eb: cmp    r13,r14
    0x1ffe7ee: je     1ffe854
    0x1ffe7f0: sub    r14,r13
    0x1ffe7f3: add    r13,0x14
    0x1ffe7f7: xor    ebp,ebp
    0x1ffe7f9: lea    r15,[rsp+0x10]
    0x1ffe7fe: lea    r12,[rsp+0x8]
    0x1ffe803: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1ffe810: xor    esi,esi
    0x1ffe812: mov    rdi,r15
    0x1ffe815: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffe81a: mov    rdi,r13
    0x1ffe81d: mov    rsi,r15
    0x1ffe820: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1ffe825: movzx  ebx,al
    0x1ffe828: add    ebx,ebp
    0x1ffe82a: lea    rbp,[r13+0x4]
    0x1ffe82e: xor    esi,esi
    0x1ffe830: mov    rdi,r12
    0x1ffe833: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffe838: mov    rdi,rbp
    0x1ffe83b: mov    rsi,r12
    0x1ffe83e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1ffe843: movzx  ebp,al
    0x1ffe846: add    ebp,ebx
    0x1ffe848: add    r13,0x20
    0x1ffe84c: add    r14,0xffffffffffffffe0
    0x1ffe850: jne    1ffe810
    0x1ffe852: jmp    1ffe856
    0x1ffe854: xor    ebp,ebp
    0x1ffe856: mov    eax,ebp
    0x1ffe858: add    rsp,0x18
    0x1ffe85c: pop    rbx
    0x1ffe85d: pop    r12
    0x1ffe85f: pop    r13
    0x1ffe861: pop    r14
    0x1ffe863: pop    r15
    0x1ffe865: pop    rbp
    0x1ffe866: ret
    */
    xp2::unimplemented(0x1ffe7c0);
}

// XP2 pending 0x1ffe870
int CityKnowledge::GetNumDistricts() const {
    /* XP2 assembly
    0x1ffe870: push   r14
    0x1ffe872: push   rbx
    0x1ffe873: push   rax
    0x1ffe874: mov    r14,rdi
    0x1ffe877: add    r14,0x60
    0x1ffe87b: mov    rdi,r14
    0x1ffe87e: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffe883: mov    rbx,rax
    0x1ffe886: mov    rdi,r14
    0x1ffe889: call   1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffe88e: mov    rcx,rax
    0x1ffe891: xor    eax,eax
    0x1ffe893: cmp    rbx,rcx
    0x1ffe896: je     1ffe8b4
    0x1ffe898: nop    DWORD PTR [rax+rax*1+0x0]
    0x1ffe8a0: xor    edx,edx
    0x1ffe8a2: cmp    DWORD PTR [rbx],0x1
    0x1ffe8a5: sete   dl
    0x1ffe8a8: add    rax,rdx
    0x1ffe8ab: add    rbx,0x4
    0x1ffe8af: cmp    rcx,rbx
    0x1ffe8b2: jne    1ffe8a0
    0x1ffe8b4: add    rsp,0x8
    0x1ffe8b8: pop    rbx
    0x1ffe8b9: pop    r14
    0x1ffe8bb: ret
    */
    xp2::unimplemented(0x1ffe870);
}

// XP2 pending 0x1ffe8c0
int CityKnowledge::GetNumWonders() const {
    /* XP2 assembly
    0x1ffe8c0: push   rbp
    0x1ffe8c1: push   r15
    0x1ffe8c3: push   r14
    0x1ffe8c5: push   rbx
    0x1ffe8c6: push   rax
    0x1ffe8c7: mov    r14,rdi
    0x1ffe8ca: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffe8cf: mov    rdi,rax
    0x1ffe8d2: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1ffe8d7: test   eax,eax
    0x1ffe8d9: je     1ffe946
    0x1ffe8db: lea    r15,[r14+0x78]
    0x1ffe8df: add    r14,0x90
    0x1ffe8e6: xor    ebx,ebx
    0x1ffe8e8: xor    ebp,ebp
    0x1ffe8ea: nop    WORD PTR [rax+rax*1+0x0]
    0x1ffe8f0: mov    rdi,r15
    0x1ffe8f3: mov    rsi,rbx
    0x1ffe8f6: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffe8fb: cmp    BYTE PTR [rax],0x0
    0x1ffe8fe: jne    1ffe910
    0x1ffe900: mov    rdi,r14
    0x1ffe903: mov    rsi,rbx
    0x1ffe906: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffe90b: cmp    BYTE PTR [rax],0x0
    0x1ffe90e: je     1ffe92c
    0x1ffe910: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffe915: mov    rdi,rax
    0x1ffe918: mov    esi,ebx
    0x1ffe91a: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x1ffe91f: mov    rdi,rax
    0x1ffe922: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x1ffe927: movzx  eax,al
    0x1ffe92a: add    ebp,eax
    0x1ffe92c: add    rbx,0x1
    0x1ffe930: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffe935: mov    rdi,rax
    0x1ffe938: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1ffe93d: mov    eax,eax
    0x1ffe93f: cmp    rbx,rax
    0x1ffe942: jb     1ffe8f0
    0x1ffe944: jmp    1ffe948
    0x1ffe946: xor    ebp,ebp
    0x1ffe948: mov    eax,ebp
    0x1ffe94a: add    rsp,0x8
    0x1ffe94e: pop    rbx
    0x1ffe94f: pop    r14
    0x1ffe951: pop    r15
    0x1ffe953: pop    rbp
    0x1ffe954: ret
    */
    xp2::unimplemented(0x1ffe8c0);
}

// XP2 pending 0x1ffe960
int CityKnowledge::GetDefense(bool fullValue) const {
    /* XP2 assembly
    0x1ffe960: push   rbp
    0x1ffe961: push   r15
    0x1ffe963: push   r14
    0x1ffe965: push   r13
    0x1ffe967: push   r12
    0x1ffe969: push   rbx
    0x1ffe96a: sub    rsp,0x18
    0x1ffe96e: mov    r15d,esi
    0x1ffe971: mov    r14,rdi
    0x1ffe974: add    r14,0x48
    0x1ffe978: mov    rdi,r14
    0x1ffe97b: call   1e0b140 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffe980: mov    rbp,rax
    0x1ffe983: mov    rdi,r14
    0x1ffe986: call   1f6e240 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffe98b: mov    r13,rax
    0x1ffe98e: cmp    rbp,r13
    0x1ffe991: je     1ffe9ef
    0x1ffe993: sub    r13,rbp
    0x1ffe996: add    rbp,0x14
    0x1ffe99a: xor    r12d,r12d
    0x1ffe99d: nop    DWORD PTR [rax]
    0x1ffe9a0: mov    rdi,rbp
    0x1ffe9a3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1ffe9a8: add    eax,0xfffffff6
    0x1ffe9ab: cmp    r12d,eax
    0x1ffe9ae: jg     1ffe9bf
    0x1ffe9b0: mov    rdi,rbp
    0x1ffe9b3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1ffe9b8: mov    r12d,eax
    0x1ffe9bb: add    r12d,0xfffffff6
    0x1ffe9bf: lea    rbx,[rbp+0x4]
    0x1ffe9c3: mov    rdi,rbx
    0x1ffe9c6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1ffe9cb: cmp    r12d,eax
    0x1ffe9ce: jg     1ffe9db
    0x1ffe9d0: mov    rdi,rbx
    0x1ffe9d3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1ffe9d8: mov    r12d,eax
    0x1ffe9db: add    rbp,0x20
    0x1ffe9df: add    r13,0xffffffffffffffe0
    0x1ffe9e3: jne    1ffe9a0
    0x1ffe9e5: test   r15b,r15b
    0x1ffe9e8: jne    1ffe9fb
    0x1ffe9ea: jmp    1ffea91
    0x1ffe9ef: xor    r12d,r12d
    0x1ffe9f2: test   r15b,r15b
    0x1ffe9f5: je     1ffea91
    0x1ffe9fb: mov    rdi,rsp
    0x1ffe9fe: xor    esi,esi
    0x1ffea00: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffea05: mov    rdi,r14
    0x1ffea08: call   1e0b140 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffea0d: mov    rbx,rax
    0x1ffea10: mov    rdi,r14
    0x1ffea13: call   1f6e240 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffea18: mov    rbp,rax
    0x1ffea1b: cmp    rbx,rbp
    0x1ffea1e: je     1ffea86
    0x1ffea20: add    r12d,0xa
    0x1ffea24: sub    rbp,rbx
    0x1ffea27: add    rbx,0x18
    0x1ffea2b: lea    r14,[rsp+0x10]
    0x1ffea30: lea    r15,[rsp+0x8]
    0x1ffea35: mov    r13,rsp
    0x1ffea38: nop    DWORD PTR [rax+rax*1+0x0]
    0x1ffea40: xor    esi,esi
    0x1ffea42: mov    rdi,r14
    0x1ffea45: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffea4a: mov    rdi,rbx
    0x1ffea4d: mov    rsi,r14
    0x1ffea50: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1ffea55: test   al,al
    0x1ffea57: je     1ffea70
    0x1ffea59: mov    rdi,r15
    0x1ffea5c: mov    esi,r12d
    0x1ffea5f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffea64: mov    rdi,r13
    0x1ffea67: mov    rsi,r15
    0x1ffea6a: jmp    1ffea77
    0x1ffea6c: nop    DWORD PTR [rax+0x0]
    0x1ffea70: lea    rsi,[rbx-0x4]
    0x1ffea74: mov    rdi,r13
    0x1ffea77: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1ffea7c: add    rbx,0x20
    0x1ffea80: add    rbp,0xffffffffffffffe0
    0x1ffea84: jne    1ffea40
    0x1ffea86: mov    rdi,rsp
    0x1ffea89: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1ffea8e: mov    r12d,eax
    0x1ffea91: mov    eax,r12d
    0x1ffea94: add    rsp,0x18
    0x1ffea98: pop    rbx
    0x1ffea99: pop    r12
    0x1ffea9b: pop    r13
    0x1ffea9d: pop    r14
    0x1ffea9f: pop    r15
    0x1ffeaa1: pop    rbp
    0x1ffeaa2: ret
    */
    xp2::unimplemented(0x1ffe960);
}

// XP2 pending 0x1ffeab0
void CityKnowledge::LogCityKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
    /* XP2 assembly
    0x1ffeab0: push   rbp
    0x1ffeab1: push   r15
    0x1ffeab3: push   r14
    0x1ffeab5: push   r13
    0x1ffeab7: push   r12
    0x1ffeab9: push   rbx
    0x1ffeaba: sub    rsp,0x48
    0x1ffeabe: mov    r13,rcx
    0x1ffeac1: mov    rbp,rdi
    0x1ffeac4: test   r13,r13
    0x1ffeac7: je     1ffec20
    0x1ffeacd: mov    DWORD PTR [rsp+0x10],esi
    0x1ffead1: mov    DWORD PTR [rsp+0x14],edx
    0x1ffead5: lea    r14,[rbp+0x30]
    0x1ffead9: mov    rdi,r14
    0x1ffeadc: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffeae1: mov    rbx,rax
    0x1ffeae4: mov    rdi,r14
    0x1ffeae7: call   1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffeaec: xor    r12d,r12d
    0x1ffeaef: mov    r15d,0x0
    0x1ffeaf5: cmp    rbx,rax
    0x1ffeaf8: je     1ffeb0c
    0x1ffeafa: xor    r15d,r15d
    0x1ffeafd: nop    DWORD PTR [rax]
    0x1ffeb00: add    r15d,DWORD PTR [rbx]
    0x1ffeb03: add    rbx,0x4
    0x1ffeb07: cmp    rax,rbx
    0x1ffeb0a: jne    1ffeb00
    0x1ffeb0c: lea    r14,[rbp+0xc0]
    0x1ffeb13: mov    rdi,r14
    0x1ffeb16: call   1ea9760 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::begin() const@plt>
    0x1ffeb1b: mov    rbx,rax
    0x1ffeb1e: mov    rdi,r14
    0x1ffeb21: call   1f49b90 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::end() const@plt>
    0x1ffeb26: cmp    rbx,rax
    0x1ffeb29: je     1ffeb3c
    0x1ffeb2b: xor    r12d,r12d
    0x1ffeb2e: xchg   ax,ax
    0x1ffeb30: add    r12d,DWORD PTR [rbx]
    0x1ffeb33: add    rbx,0x4
    0x1ffeb37: cmp    rax,rbx
    0x1ffeb3a: jne    1ffeb30
    0x1ffeb3c: mov    rax,QWORD PTR [r13+0x0]
    0x1ffeb40: mov    rax,QWORD PTR [rax+0x10]
    0x1ffeb44: mov    QWORD PTR [rsp+0x40],rax
    0x1ffeb49: mov    eax,DWORD PTR [rbp+0x8]
    0x1ffeb4c: mov    DWORD PTR [rsp+0xc],eax
    0x1ffeb50: mov    eax,DWORD PTR [rbp+0xc]
    0x1ffeb53: mov    DWORD PTR [rsp+0x8],eax
    0x1ffeb57: mov    eax,DWORD PTR [rbp+0x18]
    0x1ffeb5a: mov    QWORD PTR [rsp+0x38],rax
    0x1ffeb5f: mov    eax,DWORD PTR [rbp+0x1c]
    0x1ffeb62: mov    QWORD PTR [rsp+0x30],rax
    0x1ffeb67: lea    rdi,[rbp+0x20]
    0x1ffeb6b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1ffeb70: mov    QWORD PTR [rsp+0x28],rax
    0x1ffeb75: lea    rdi,[rbp+0x24]
    0x1ffeb79: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffeb7e: cvtss2sd xmm0,xmm0
    0x1ffeb82: movsd  QWORD PTR [rsp+0x18],xmm0
    0x1ffeb88: mov    rdi,rbp
    0x1ffeb8b: call   1e834b0 <GameCore::AI::CityKnowledge::GetNumDefensiveDistricts() const@plt>
    0x1ffeb90: mov    QWORD PTR [rsp+0x20],rax
    0x1ffeb95: mov    rdi,rbp
    0x1ffeb98: call   1e75fb0 <GameCore::AI::CityKnowledge::GetNumDefenses() const@plt>
    0x1ffeb9d: mov    r14d,eax
    0x1ffeba0: xor    esi,esi
    0x1ffeba2: mov    rdi,rbp
    0x1ffeba5: call   1ebd8b0 <GameCore::AI::CityKnowledge::GetDefense(bool) const@plt>
    0x1ffebaa: mov    r10d,eax
    0x1ffebad: cmp    BYTE PTR [rbp+0x14],0x0
    0x1ffebb1: lea    rax,[rip+0xdff100]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x1ffebb8: lea    rbx,[rip+0xdff021]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x1ffebbf: mov    r11,rbx
    0x1ffebc2: cmove  r11,rax
    0x1ffebc6: cmp    BYTE PTR [rbp+0x15],0x0
    0x1ffebca: cmove  rbx,rax
    0x1ffebce: lea    rsi,[rip+0xdff087]        # 2dfdc5c <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x12c>
    0x1ffebd5: mov    al,0x1
    0x1ffebd7: mov    rdi,r13
    0x1ffebda: mov    edx,DWORD PTR [rsp+0x10]
    0x1ffebde: mov    ecx,DWORD PTR [rsp+0x14]
    0x1ffebe2: mov    r8d,DWORD PTR [rsp+0xc]
    0x1ffebe7: mov    r9d,DWORD PTR [rsp+0x8]
    0x1ffebec: movsd  xmm0,QWORD PTR [rsp+0x18]
    0x1ffebf2: push   rbx
    0x1ffebf3: push   r11
    0x1ffebf5: push   r12
    0x1ffebf7: push   r15
    0x1ffebf9: push   r10
    0x1ffebfb: push   r14
    0x1ffebfd: push   QWORD PTR [rsp+0x50]
    0x1ffec01: push   QWORD PTR [rsp+0x60]
    0x1ffec05: push   QWORD PTR [rsp+0x70]
    0x1ffec09: push   QWORD PTR [rsp+0x80]
    0x1ffec10: call   QWORD PTR [rsp+0x90]
    0x1ffec17: add    rsp,0x98
    0x1ffec1e: jmp    1ffec24
    0x1ffec20: add    rsp,0x48
    0x1ffec24: pop    rbx
    0x1ffec25: pop    r12
    0x1ffec27: pop    r13
    0x1ffec29: pop    r14
    0x1ffec2b: pop    r15
    0x1ffec2d: pop    rbp
    0x1ffec2e: ret
    */
    xp2::unimplemented(0x1ffeab0);
}

// XP2 pending 0x2002e00
int CityKnowledge::GetNumDefensiveDistricts() const {
    /* XP2 assembly
    0x2002e00: add    rdi,0x48
    0x2002e04: jmp    1f1d060 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2002e00);
}

// XP2 pending 0x2003a00
GameCore::Player::CityID CityKnowledge::GetId() const {
    /* XP2 assembly
    0x2003a00: push   rbx
    0x2003a01: mov    rbx,rdi
    0x2003a04: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2003a09: mov    rax,rbx
    0x2003a0c: pop    rbx
    0x2003a0d: ret
    */
    xp2::unimplemented(0x2003a00);
}

// XP2 pending 0x2003a10
GameCore::PlayerTypes CityKnowledge::GetOwner() const {
    /* XP2 assembly
    0x2003a10: jmp    1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    */
    xp2::unimplemented(0x2003a10);
}

// XP2 pending 0x2004100
const GameCore::PlotCoord & CityKnowledge::GetLocation() const {
    /* XP2 assembly
    0x2004100: lea    rax,[rdi+0x8]
    0x2004104: ret
    */
    xp2::unimplemented(0x2004100);
}

// XP2 pending 0x2004110
bool CityKnowledge::OwnedBy(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2004110: push   rbx
    0x2004111: mov    ebx,esi
    0x2004113: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2004118: cmp    eax,ebx
    0x200411a: sete   al
    0x200411d: pop    rbx
    0x200411e: ret
    */
    xp2::unimplemented(0x2004110);
}

// XP2 pending 0x20042e0
CityKnowledge::~CityKnowledge() {
    /* XP2 assembly
    0x20042e0: push   rbx
    0x20042e1: mov    rbx,rdi
    0x20042e4: lea    rdi,[rbx+0xc0]
    0x20042eb: call   1e350e0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::~IndexList()@plt>
    0x20042f0: lea    rdi,[rbx+0xa8]
    0x20042f7: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20042fc: lea    rdi,[rbx+0x90]
    0x2004303: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2004308: lea    rdi,[rbx+0x78]
    0x200430c: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2004311: lea    rdi,[rbx+0x60]
    0x2004315: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200431a: lea    rdi,[rbx+0x48]
    0x200431e: call   1ec6a40 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2004323: add    rbx,0x30
    0x2004327: mov    rdi,rbx
    0x200432a: pop    rbx
    0x200432b: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x20042e0);
}

// XP2 pending 0x20079d0
CityKnowledge::CityKnowledge(GameCore::AI::CityKnowledge &&) {
    /* XP2 assembly
    0x20079d0: push   rbp
    0x20079d1: push   r15
    0x20079d3: push   r14
    0x20079d5: push   r13
    0x20079d7: push   r12
    0x20079d9: push   rbx
    0x20079da: sub    rsp,0x18
    0x20079de: mov    r13,rsi
    0x20079e1: mov    rbx,rdi
    0x20079e4: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x20079e9: lea    rdi,[rbx+0x8]
    0x20079ed: lea    rsi,[r13+0x8]
    0x20079f1: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20079f6: movups xmm0,XMMWORD PTR [r13+0x10]
    0x20079fb: movups XMMWORD PTR [rbx+0x10],xmm0
    0x20079ff: lea    rdi,[rbx+0x20]
    0x2007a03: lea    rsi,[r13+0x20]
    0x2007a07: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2007a0c: lea    rdi,[rbx+0x24]
    0x2007a10: lea    rsi,[r13+0x24]
    0x2007a14: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2007a19: mov    rax,QWORD PTR [r13+0x28]
    0x2007a1d: mov    QWORD PTR [rbx+0x28],rax
    0x2007a21: lea    rdi,[rbx+0x30]
    0x2007a25: lea    rsi,[r13+0x30]
    0x2007a29: mov    QWORD PTR [rsp+0x10],rdi
    0x2007a2e: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2007a33: lea    rbp,[rbx+0x48]
    0x2007a37: lea    rsi,[r13+0x48]
    0x2007a3b: mov    rdi,rbp
    0x2007a3e: call   1e9a6d0 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2007a43: lea    r12,[rbx+0x60]
    0x2007a47: lea    rsi,[r13+0x60]
    0x2007a4b: mov    rdi,r12
    0x2007a4e: mov    QWORD PTR [rsp+0x8],rbp
    0x2007a53: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2007a58: lea    rbp,[rbx+0x78]
    0x2007a5c: lea    rsi,[r13+0x78]
    0x2007a60: mov    rdi,rbp
    0x2007a63: call   1fb1700 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2007a68: lea    r14,[rbx+0x90]
    0x2007a6f: lea    rsi,[r13+0x90]
    0x2007a76: mov    rdi,r14
    0x2007a79: call   1fb1700 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2007a7e: lea    r15,[rbx+0xa8]
    0x2007a85: lea    rsi,[r13+0xa8]
    0x2007a8c: mov    rdi,r15
    0x2007a8f: call   1f8b2d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2007a94: add    rbx,0xc0
    0x2007a9b: add    r13,0xc0
    0x2007aa2: mov    rdi,rbx
    0x2007aa5: mov    rsi,r13
    0x2007aa8: call   1e76300 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>&&)@plt>
    0x2007aad: add    rsp,0x18
    0x2007ab1: pop    rbx
    0x2007ab2: pop    r12
    0x2007ab4: pop    r13
    0x2007ab6: pop    r14
    0x2007ab8: pop    r15
    0x2007aba: pop    rbp
    0x2007abb: ret
    0x2007abc: mov    rbx,rax
    0x2007abf: mov    rdi,r15
    0x2007ac2: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2007ac7: jmp    2007acc
    0x2007ac9: mov    rbx,rax
    0x2007acc: mov    rdi,r14
    0x2007acf: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2007ad4: jmp    2007ad9
    0x2007ad6: mov    rbx,rax
    0x2007ad9: mov    rdi,rbp
    0x2007adc: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2007ae1: jmp    2007ae6
    0x2007ae3: mov    rbx,rax
    0x2007ae6: mov    rdi,r12
    0x2007ae9: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2007aee: jmp    2007af3
    0x2007af0: mov    rbx,rax
    0x2007af3: mov    rdi,QWORD PTR [rsp+0x8]
    0x2007af8: call   1ec6a40 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2007afd: mov    rdi,QWORD PTR [rsp+0x10]
    0x2007b02: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2007b07: mov    rdi,rbx
    0x2007b0a: call   1f76d40 <_Unwind_Resume@plt>
    0x2007b0f: mov    rbx,rax
    0x2007b12: jmp    2007afd
    */
    xp2::unimplemented(0x20079d0);
}

// XP2 pending 0x2008390
GameCore::AI::CityKnowledge & CityKnowledge::operator=(GameCore::AI::CityKnowledge &&) {
    /* XP2 assembly
    0x2008390: push   r14
    0x2008392: push   rbx
    0x2008393: push   rax
    0x2008394: mov    rbx,rsi
    0x2008397: mov    r14,rdi
    0x200839a: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x200839f: mov    rax,QWORD PTR [rbx+0x8]
    0x20083a3: mov    QWORD PTR [r14+0x8],rax
    0x20083a7: movups xmm0,XMMWORD PTR [rbx+0x10]
    0x20083ab: movups XMMWORD PTR [r14+0x10],xmm0
    0x20083b0: lea    rdi,[r14+0x20]
    0x20083b4: lea    rsi,[rbx+0x20]
    0x20083b8: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20083bd: lea    rdi,[r14+0x24]
    0x20083c1: lea    rsi,[rbx+0x24]
    0x20083c5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20083ca: mov    rax,QWORD PTR [rbx+0x28]
    0x20083ce: mov    QWORD PTR [r14+0x28],rax
    0x20083d2: lea    rdi,[r14+0x30]
    0x20083d6: lea    rsi,[rbx+0x30]
    0x20083da: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x20083df: lea    rdi,[r14+0x48]
    0x20083e3: lea    rsi,[rbx+0x48]
    0x20083e7: call   1fb1820 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x20083ec: lea    rdi,[r14+0x60]
    0x20083f0: lea    rsi,[rbx+0x60]
    0x20083f4: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x20083f9: lea    rdi,[r14+0x78]
    0x20083fd: lea    rsi,[rbx+0x78]
    0x2008401: call   1e14480 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2008406: lea    rdi,[r14+0x90]
    0x200840d: lea    rsi,[rbx+0x90]
    0x2008414: call   1e14480 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2008419: lea    rdi,[r14+0xa8]
    0x2008420: lea    rsi,[rbx+0xa8]
    0x2008427: call   1eae720 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x200842c: lea    rdi,[r14+0xc0]
    0x2008433: add    rbx,0xc0
    0x200843a: mov    rsi,rbx
    0x200843d: call   1f5d580 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>&&)@plt>
    0x2008442: mov    rax,r14
    0x2008445: add    rsp,0x8
    0x2008449: pop    rbx
    0x200844a: pop    r14
    0x200844c: ret
    */
    xp2::unimplemented(0x2008390);
}

// XP2 pending 0x206f300
bool CityKnowledge::IsOccupied() const {
    /* XP2 assembly
    0x206f300: mov    al,BYTE PTR [rdi+0x16]
    0x206f303: ret
    */
    xp2::unimplemented(0x206f300);
}

// XP2 pending 0x20b3e40
GameCore::FixedPoint CityKnowledge::GetLoyaltyChange() const {
    /* XP2 assembly
    0x20b3e40: push   rbx
    0x20b3e41: mov    rbx,rdi
    0x20b3e44: add    rsi,0x24
    0x20b3e48: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b3e4d: mov    rax,rbx
    0x20b3e50: pop    rbx
    0x20b3e51: ret
    */
    xp2::unimplemented(0x20b3e40);
}

// XP2 pending 0x20b3e60
GameCore::PlayerTypes CityKnowledge::GetNextHighestIdentity() const {
    /* XP2 assembly
    0x20b3e60: mov    eax,DWORD PTR [rdi+0x28]
    0x20b3e63: ret
    */
    xp2::unimplemented(0x20b3e60);
}

// XP2 pending 0x20b3e70
GameCore::FixedPoint CityKnowledge::GetLoyalty() const {
    /* XP2 assembly
    0x20b3e70: push   rbx
    0x20b3e71: mov    rbx,rdi
    0x20b3e74: add    rsi,0x20
    0x20b3e78: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b3e7d: mov    rax,rbx
    0x20b3e80: pop    rbx
    0x20b3e81: ret
    */
    xp2::unimplemented(0x20b3e70);
}

// XP2 pending 0x20def20
int CityKnowledge::TimeSinceSeen() const {
    /* XP2 assembly
    0x20def20: mov    eax,DWORD PTR [rdi+0x18]
    0x20def23: ret
    */
    xp2::unimplemented(0x20def20);
}

// XP2 pending 0x20def30
GameCore::ReligionTypes CityKnowledge::GetReligion() const {
    /* XP2 assembly
    0x20def30: mov    eax,DWORD PTR [rdi+0x2c]
    0x20def33: ret
    */
    xp2::unimplemented(0x20def30);
}

// XP2 pending 0x216f8e0
CityKnowledge::CityKnowledge(const GameCore::AI::CityKnowledge &) {
    /* XP2 assembly
    0x216f8e0: push   rbp
    0x216f8e1: push   r15
    0x216f8e3: push   r14
    0x216f8e5: push   r13
    0x216f8e7: push   r12
    0x216f8e9: push   rbx
    0x216f8ea: sub    rsp,0x18
    0x216f8ee: mov    r13,rsi
    0x216f8f1: mov    rbx,rdi
    0x216f8f4: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x216f8f9: lea    rdi,[rbx+0x8]
    0x216f8fd: lea    rsi,[r13+0x8]
    0x216f901: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x216f906: movups xmm0,XMMWORD PTR [r13+0x10]
    0x216f90b: movups XMMWORD PTR [rbx+0x10],xmm0
    0x216f90f: lea    rdi,[rbx+0x20]
    0x216f913: lea    rsi,[r13+0x20]
    0x216f917: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x216f91c: lea    rdi,[rbx+0x24]
    0x216f920: lea    rsi,[r13+0x24]
    0x216f924: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x216f929: mov    rax,QWORD PTR [r13+0x28]
    0x216f92d: mov    QWORD PTR [rbx+0x28],rax
    0x216f931: lea    rdi,[rbx+0x30]
    0x216f935: lea    rsi,[r13+0x30]
    0x216f939: mov    QWORD PTR [rsp+0x10],rdi
    0x216f93e: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216f943: lea    rbp,[rbx+0x48]
    0x216f947: lea    rsi,[r13+0x48]
    0x216f94b: mov    rdi,rbp
    0x216f94e: call   1f6c1f0 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216f953: lea    r12,[rbx+0x60]
    0x216f957: lea    rsi,[r13+0x60]
    0x216f95b: mov    rdi,r12
    0x216f95e: mov    QWORD PTR [rsp+0x8],rbp
    0x216f963: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216f968: lea    rbp,[rbx+0x78]
    0x216f96c: lea    rsi,[r13+0x78]
    0x216f970: mov    rdi,rbp
    0x216f973: call   1f1a6b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216f978: lea    r14,[rbx+0x90]
    0x216f97f: lea    rsi,[r13+0x90]
    0x216f986: mov    rdi,r14
    0x216f989: call   1f1a6b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216f98e: lea    r15,[rbx+0xa8]
    0x216f995: lea    rsi,[r13+0xa8]
    0x216f99c: mov    rdi,r15
    0x216f99f: call   1f6e9d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216f9a4: add    rbx,0xc0
    0x216f9ab: add    r13,0xc0
    0x216f9b2: mov    rdi,rbx
    0x216f9b5: mov    rsi,r13
    0x216f9b8: call   1f90ca0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> const&)@plt>
    0x216f9bd: add    rsp,0x18
    0x216f9c1: pop    rbx
    0x216f9c2: pop    r12
    0x216f9c4: pop    r13
    0x216f9c6: pop    r14
    0x216f9c8: pop    r15
    0x216f9ca: pop    rbp
    0x216f9cb: ret
    0x216f9cc: mov    rbx,rax
    0x216f9cf: mov    rdi,r15
    0x216f9d2: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216f9d7: jmp    216f9dc
    0x216f9d9: mov    rbx,rax
    0x216f9dc: mov    rdi,r14
    0x216f9df: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216f9e4: jmp    216f9e9
    0x216f9e6: mov    rbx,rax
    0x216f9e9: mov    rdi,rbp
    0x216f9ec: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216f9f1: jmp    216f9f6
    0x216f9f3: mov    rbx,rax
    0x216f9f6: mov    rdi,r12
    0x216f9f9: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216f9fe: jmp    216fa03
    0x216fa00: mov    rbx,rax
    0x216fa03: mov    rdi,QWORD PTR [rsp+0x8]
    0x216fa08: call   1ec6a40 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216fa0d: mov    rdi,QWORD PTR [rsp+0x10]
    0x216fa12: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216fa17: mov    rdi,rbx
    0x216fa1a: call   1f76d40 <_Unwind_Resume@plt>
    0x216fa1f: mov    rbx,rax
    0x216fa22: jmp    216fa0d
    */
    xp2::unimplemented(0x216f8e0);
}

// XP2 pending 0x21b6ec0
int CityKnowledge::GetPopulation() const {
    /* XP2 assembly
    0x21b6ec0: mov    eax,DWORD PTR [rdi+0x1c]
    0x21b6ec3: ret
    */
    xp2::unimplemented(0x21b6ec0);
}

// XP2 pending 0x21d6670
bool CityKnowledge::IsOriginalCapitalCity() const {
    /* XP2 assembly
    0x21d6670: mov    al,BYTE PTR [rdi+0x14]
    0x21d6673: ret
    */
    xp2::unimplemented(0x21d6670);
}

// XP2 pending 0x21d6680
bool CityKnowledge::IsCapitalCity() const {
    /* XP2 assembly
    0x21d6680: mov    al,BYTE PTR [rdi+0x15]
    0x21d6683: ret
    */
    xp2::unimplemented(0x21d6680);
}

// XP2 pending 0x21d6690
int CityKnowledge::GetExpectedYield(GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x21d6690: push   rax
    0x21d6691: add    rdi,0x30
    0x21d6695: movsxd rsi,esi
    0x21d6698: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d669d: mov    eax,DWORD PTR [rax]
    0x21d669f: pop    rcx
    0x21d66a0: ret
    */
    xp2::unimplemented(0x21d6690);
}

// XP2 pending 0x21d66c0
const xp2::Type<"Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1, 0> >"> & CityKnowledge::GetCityGreatWorks() const {
    /* XP2 assembly
    0x21d66c0: lea    rax,[rdi+0xa8]
    0x21d66c7: ret
    */
    xp2::unimplemented(0x21d66c0);
}

// XP2 pending 0x21d66d0
const xp2::Type<"GameCore::AI::CityKnowledge::ResourceIndexList<int>"> & CityKnowledge::GetOwnedResources() const {
    /* XP2 assembly
    0x21d66d0: lea    rax,[rdi+0xc0]
    0x21d66d7: ret
    */
    xp2::unimplemented(0x21d66d0);
}

} // namespace xp2::GameCore::AI
