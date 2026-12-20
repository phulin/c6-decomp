#include "GameCore/AI/GreatWorkCollectionAnalysis.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Simulation/CityAIStream.hpp"

namespace GameCore::AI {

// XP2 pending 0x202a540
AutoVariableString GreatWorkCollectionAnalysis::toString() const {
    /* XP2 assembly
    0x202a540: push   r14
    0x202a542: push   rbx
    0x202a543: push   rax
    0x202a544: mov    rbx,rsi
    0x202a547: mov    r14,rdi
    0x202a54a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x202a54f: mov    esi,0x40
    0x202a554: mov    rdi,r14
    0x202a557: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x202a55c: mov    rdi,rbx
    0x202a55f: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x202a564: mov    edx,eax
    0x202a566: mov    ecx,DWORD PTR [rbx+0x8]
    0x202a569: mov    r8d,DWORD PTR [rbx+0xc]
    0x202a56d: lea    rsi,[rip+0xdd7397]        # 2e0190b <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xdb>
    0x202a574: xor    eax,eax
    0x202a576: mov    rdi,r14
    0x202a579: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x202a57e: mov    rax,r14
    0x202a581: add    rsp,0x8
    0x202a585: pop    rbx
    0x202a586: pop    r14
    0x202a588: ret
    0x202a589: mov    rbx,rax
    0x202a58c: mov    rdi,r14
    0x202a58f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202a594: mov    rdi,rbx
    0x202a597: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202a540);
}

// Linux XP2 RVA 0x202af40
GreatWorkCollectionAnalysis::GreatWorkCollectionAnalysis()
    : m_building{-1}, m_collectionType{-1}, m_collectionComplete(false), m_moveToBuilding{-1},
      m_neededGreatWork{-1}, m_destinationSlot(-1), m_isInvalid(false) {}

// Linux XP2 RVA 0x203d0f0
GreatWorkCollectionAnalysis::~GreatWorkCollectionAnalysis() = default;

// XP2 pending 0x203d2f0
GreatWorkCollectionAnalysis::GreatWorkCollectionAnalysis(const GameCore::AI::GreatWorkCollectionAnalysis &) {
    /* XP2 assembly
    0x203d2f0: push   r15
    0x203d2f2: push   r14
    0x203d2f4: push   rbx
    0x203d2f5: mov    r14,rsi
    0x203d2f8: mov    rbx,rdi
    0x203d2fb: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x203d300: mov    al,BYTE PTR [r14+0x10]
    0x203d304: mov    BYTE PTR [rbx+0x10],al
    0x203d307: mov    rax,QWORD PTR [r14+0x8]
    0x203d30b: mov    QWORD PTR [rbx+0x8],rax
    0x203d30f: lea    rdi,[rbx+0x18]
    0x203d313: lea    rsi,[r14+0x18]
    0x203d317: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x203d31c: mov    eax,DWORD PTR [r14+0x20]
    0x203d320: mov    DWORD PTR [rbx+0x20],eax
    0x203d323: lea    rdi,[rbx+0x28]
    0x203d327: lea    rsi,[r14+0x28]
    0x203d32b: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x203d330: mov    rax,QWORD PTR [r14+0x30]
    0x203d334: mov    QWORD PTR [rbx+0x30],rax
    0x203d338: lea    r15,[rbx+0x38]
    0x203d33c: lea    rsi,[r14+0x38]
    0x203d340: mov    rdi,r15
    0x203d343: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x203d348: lea    rdi,[rbx+0x50]
    0x203d34c: lea    rsi,[r14+0x50]
    0x203d350: call   1f6e9d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x203d355: mov    al,BYTE PTR [r14+0x68]
    0x203d359: mov    BYTE PTR [rbx+0x68],al
    0x203d35c: pop    rbx
    0x203d35d: pop    r14
    0x203d35f: pop    r15
    0x203d361: ret
    0x203d362: mov    rbx,rax
    0x203d365: mov    rdi,r15
    0x203d368: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x203d36d: mov    rdi,rbx
    0x203d370: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x203d2f0);
}

// XP2 pending 0x203d3f0
GreatWorkCollectionAnalysis::GreatWorkCollectionAnalysis(GameCore::AI::GreatWorkCollectionAnalysis &&) {
    /* XP2 assembly
    0x203d3f0: push   r15
    0x203d3f2: push   r14
    0x203d3f4: push   rbx
    0x203d3f5: mov    r14,rsi
    0x203d3f8: mov    rbx,rdi
    0x203d3fb: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x203d400: mov    al,BYTE PTR [r14+0x10]
    0x203d404: mov    BYTE PTR [rbx+0x10],al
    0x203d407: mov    rax,QWORD PTR [r14+0x8]
    0x203d40b: mov    QWORD PTR [rbx+0x8],rax
    0x203d40f: lea    rdi,[rbx+0x18]
    0x203d413: lea    rsi,[r14+0x18]
    0x203d417: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x203d41c: mov    eax,DWORD PTR [r14+0x20]
    0x203d420: mov    DWORD PTR [rbx+0x20],eax
    0x203d423: lea    rdi,[rbx+0x28]
    0x203d427: lea    rsi,[r14+0x28]
    0x203d42b: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x203d430: mov    rax,QWORD PTR [r14+0x30]
    0x203d434: mov    QWORD PTR [rbx+0x30],rax
    0x203d438: lea    r15,[rbx+0x38]
    0x203d43c: lea    rsi,[r14+0x38]
    0x203d440: mov    rdi,r15
    0x203d443: call   1f13020 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x203d448: lea    rdi,[rbx+0x50]
    0x203d44c: lea    rsi,[r14+0x50]
    0x203d450: call   1f8b2d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x203d455: mov    al,BYTE PTR [r14+0x68]
    0x203d459: mov    BYTE PTR [rbx+0x68],al
    0x203d45c: pop    rbx
    0x203d45d: pop    r14
    0x203d45f: pop    r15
    0x203d461: ret
    0x203d462: mov    rbx,rax
    0x203d465: mov    rdi,r15
    0x203d468: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x203d46d: mov    rdi,rbx
    0x203d470: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x203d3f0);
}

} // namespace GameCore::AI

namespace Serialization {

// Linux XP2 RVA 0x2028400
OStream& operator<<(OStream& out, const GameCore::AI::GreatWorkCollectionAnalysis& row) {
    using namespace GameCore::Definitions;
    CityAI::requireDefinitions();
    const auto& objects = GetGreatWorkObjectTypeDefinitions();
    CityAI::put(out.bytes, 4u, row.m_homeCity);
    WriteIndexToHash(out.bytes, unsigned(row.m_building), GetBuildingDefinitions());
    WriteIndexToHash(out.bytes, unsigned(row.m_collectionType), objects);
    CityAI::put(out.bytes, row.m_collectionComplete, row.m_moveToCity);
    WriteIndexToHash(out.bytes, unsigned(row.m_moveToBuilding), GetBuildingDefinitions());
    CityAI::put(out.bytes, row.m_moveFromCity, row.m_neededGreatWork, row.m_destinationSlot);
    CityAI::writeIndexed(out.bytes, row.m_ownedGreatWorks, objects);
    CityAI::writeValues(out.bytes, row.m_greatWorksInBuilding);
    CityAI::put(out.bytes, row.m_isInvalid);
    return out;
}

// Linux XP2 RVA 0x20284f0
IStream& operator>>(IStream& in, GameCore::AI::GreatWorkCollectionAnalysis& row) {
    using namespace GameCore::Definitions;
    CityAI::requireDefinitions();
    CityAI::version(in.bytes, 4);
    const auto& objects = GetGreatWorkObjectTypeDefinitions();
    CityAI::get(in.bytes, row.m_homeCity);
    row.m_building = GameCore::BuildingTypes{ReadHashToIndex(in.bytes, GetBuildingDefinitions())};
    row.m_collectionType = GameCore::GreatWorkObjectTypes{ReadHashToIndex(in.bytes, objects)};
    CityAI::get(in.bytes, row.m_collectionComplete, row.m_moveToCity);
    row.m_moveToBuilding = GameCore::BuildingTypes{ReadHashToIndex(in.bytes, GetBuildingDefinitions())};
    CityAI::get(in.bytes, row.m_moveFromCity, row.m_neededGreatWork, row.m_destinationSlot);
    row.m_ownedGreatWorks.assign(objects.GetCount(), 0u);
    CityAI::readIndexed(in.bytes, row.m_ownedGreatWorks, objects);
    CityAI::readValues(in.bytes, row.m_greatWorksInBuilding);
    CityAI::get(in.bytes, row.m_isInvalid);
    return in;
}

} // namespace Serialization
