#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/Player/CityID.hpp"

#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/City/Buildings/Relics.hpp"

namespace GameCore::AI {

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
AutoVariableString CityKnowledge::toString() const {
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

// Linux XP2 RVA 0x1ffdeb0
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
    m_nextCivIdentity = PlayerTypes{-1};
}

// Linux XP2 RVA 0x1ffe090
CityKnowledge::CityKnowledge(const GameCore::Player::CityID & id, const GameCore::City::Instance& city)
    : m_id(id), m_turnsSinceObservation(-1), m_nextCivIdentity(PlayerTypes(-1)) {
    const auto& defs = city.yields.value().rules.defs;
    const auto buildings = city.GetBuildings().entries.size();
    m_hasBuildings.assign(buildings, false);
    m_buildingsInProgress.assign(buildings, false);
    m_cityDistricts.assign(defs.districts.size(), 0);
    m_expectedYield.assign(defs.yields.size(), 0);
    m_ownedResources.edit().assign(defs.resources.size(), 0);
}

// Linux XP2 RVA 0x1ffe270
void CityKnowledge::IncrementTurn() {
    m_turnsSinceObservation = int(unsigned(m_turnsSinceObservation) + 1);
}

// Linux XP2 RVA 0x1ffe280
void CityKnowledge::Update(const GameCore::City::Instance & city, const GameCore::City::Placement& world) {
    m_turnsSinceObservation = 0;
    const auto& game = world.grants.game;
    const auto* plot = city.GetPlot(*game.map);
    m_population = city.city.GetPopulation();
    m_location = city.GetLocation();
    m_isOriginalCapital = city.original_capital;
    m_isCapital = city.IsCapital();
    m_isOccupied = city.GetCulturalIdentity().occupied;
    m_region = UINT32_MAX;
    if (game.map_instance && plot) {
        const auto& owners = game.map_instance->GetRegionBuilder().owners;
        if (plot->index < owners.size() && owners[plot->index])
            m_region = owners[plot->index]->GetID();
    }
    m_cityReligion = ReligionTypes(city.GetReligion().GetMajorityReligion());
    const auto& identity = city.GetCulturalIdentity();
    m_currentLoyalty.SetRaw(identity.GetLoyalty());
    m_loyaltyChangePerTurn.SetRaw(identity.GetLastLoyaltyChnage());
    if (!world.identities) throw std::logic_error("city observation needs cultural identity context");
    m_nextCivIdentity = PlayerTypes(identity.GetPotentialTransferPlayer(*world.identities));
    const auto& yields = city.yields.value();
    for (unsigned i = 0; i < yields.rules.defs.yields.size(); ++i)
        m_expectedYield.at(i) = FixedPointT<8>::AsInt(yields.GetYield(i));
}

// Linux XP2 RVA 0x1ffe3f0
void CityKnowledge::Update(Simulation::DistrictWork& district, Simulation::DistrictConstruction::World& sites, const Simulation::CityRangeAttack::DistrictStrength& strength) {
    auto* city = district.EditCity(sites);
    if (!city) return;
    const auto& builder = sites.terrain.builder;
    if (m_turnsSinceObservation != 0) Update(*city, builder.game);
    m_cityDistricts.at(district.GetType()) = 1;
    std::vector<int> buildings;
    const auto& map = builder.yields.map;
    city->GetBuildings().GetBuildingsAtLocation(district.GetPlot(map)->index, buildings);
    for (int type : buildings) m_hasBuildings.at(type) = true;

    m_greatWorksInCity.clear();
    const auto* production = city->GetBuildQueue().effects.buildings;
    if (production && production->great_works) {
        for (const auto& building : production->great_works->GetGreatWorkBuildings())
            for (const auto& slot : building.slots)
                if (slot.work != -1) m_greatWorksInCity.push_back(GreatWorkListIndex(slot.work));
    }
    city->GetResources().GetLocalResourceTypes(m_ownedResources.edit(), true);
    auto* combat = district.GetCombat();
    if (!combat || combat->GetMaxDamage(Simulation::Defense::garrison, 0) <= 0) return;
    const auto id = district.GetComponentID(builder.yields);
    auto it = std::ranges::find(m_cityDefenses, id, &DistrictDefenses::DistrictId);
    if (it == m_cityDefenses.end()) {
        m_cityDefenses.emplace_back();
        it = std::prev(m_cityDefenses.end());
        it->DistrictId = id;
        it->District = DistrictTypes(district.GetType());
    }
    it->Location = district.GetLocation(map);
    const auto defenses = sites.city_defenses ? sites.city_defenses(*city) : Simulation::CityDefenses{};
    const Simulation::CityRangeAttack::District source{{id.GetOwner(), id.GetID()}, it->Location, *city,
        *combat, defenses, {}, district.IsComplete(), district.IsPillaged(), nullptr, &strength};
    it->GarrisonDefense.SetRaw(source.GetDefenseStrength(false));
    it->OuterDefense = combat->HasWalls(source.OuterHP()) ? it->GarrisonDefense : FixedPointT<8>{};
    it->AttackStrength.SetRaw(source.Strength());
}

// XP2 pending 0x1ffe710
void CityKnowledge::Update(GameCore::BuildingTypes wonder, const Simulation::PlotCoord & location) {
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

// Linux XP2 RVA 0x1ffe7c0
int CityKnowledge::GetNumDefenses() const {
    int count = 0;
    for (const auto& district : m_cityDefenses)
        count += (district.GarrisonDefense.raw > 0) + (district.OuterDefense.raw > 0);
    return count;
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

// Linux XP2 RVA 0x1ffe8c0
int CityKnowledge::GetNumWonders(std::span<const Simulation::BuildingDefinition> buildings) const {
    int count = 0;
    for (unsigned i = 0; i < buildings.size(); ++i)
        if ((m_hasBuildings.at(i) || m_buildingsInProgress.at(i)) && buildings[i].rules.wonder) ++count;
    return count;
}

// Linux XP2 RVA 0x1ffe960
int CityKnowledge::GetDefense(bool fullValue) const {
    int defense = 0;
    for (const auto& district : m_cityDefenses) {
        defense = std::max(defense, district.GarrisonDefense.AsInt() - 10);
        defense = std::max(defense, district.OuterDefense.AsInt());
    }
    if (!fullValue) return defense;
    unsigned sum = 0;
    for (const auto& district : m_cityDefenses)
        sum += district.OuterDefense.raw > 0 ? unsigned(defense + 10) << 8 : unsigned(district.GarrisonDefense.raw);
    return FixedPointT<8>::AsInt(int(sum));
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

// Linux XP2 RVA 0x2002e00
int CityKnowledge::GetNumDefensiveDistricts() const {
    return int(m_cityDefenses.size());
}

// Linux XP2 RVA 0x2003a00
GameCore::Player::CityID CityKnowledge::GetId() const {
    return m_id;
}

// Linux XP2 RVA 0x2003a10
GameCore::PlayerTypes CityKnowledge::GetOwner() const {
    return PlayerTypes(m_id.GetOwner());
}

// Linux XP2 RVA 0x2004100
const Simulation::PlotCoord & CityKnowledge::GetLocation() const {
    return m_location;
}

// Linux XP2 RVA 0x2004110
bool CityKnowledge::OwnedBy(GameCore::PlayerTypes player) const {
    return m_id.GetPlayer() == int(player);
}

// Linux XP2 RVA 0x20042e0
CityKnowledge::~CityKnowledge() = default;

// Linux XP2 RVA 0x20079d0
CityKnowledge::CityKnowledge(GameCore::AI::CityKnowledge &&) noexcept = default;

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

// Linux XP2 RVA 0x206f300
bool CityKnowledge::IsOccupied() const { return m_isOccupied; }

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

// Linux XP2 RVA 0x216f8e0
CityKnowledge::CityKnowledge(const GameCore::AI::CityKnowledge &) = default;

// Linux XP2 RVA 0x21b6ec0
int CityKnowledge::GetPopulation() const { return m_population; }

// Linux XP2 RVA 0x21d6670
bool CityKnowledge::IsOriginalCapitalCity() const { return m_isOriginalCapital; }

// Linux XP2 RVA 0x21d6680
bool CityKnowledge::IsCapitalCity() const { return m_isCapital; }

// Linux XP2 RVA 0x21d6690
int CityKnowledge::GetExpectedYield(GameCore::YieldTypes yieldType) const {
    return m_expectedYield.at(int(yieldType));
}

// Linux XP2 RVA 0x21d66c0
const std::vector<GameCore::GreatWorkListIndex> & CityKnowledge::GetCityGreatWorks() const {
    return m_greatWorksInCity;
}

// Linux XP2 RVA 0x21d66d0
const CityKnowledge::ResourceIndexList<int> & CityKnowledge::GetOwnedResources() const {
    return m_ownedResources;
}

} // namespace GameCore::AI
