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

// Linux XP2 RVA 0x203d2f0
GreatWorkCollectionAnalysis::GreatWorkCollectionAnalysis(const GameCore::AI::GreatWorkCollectionAnalysis &) = default;

// Linux XP2 RVA 0x203d3f0
GreatWorkCollectionAnalysis::GreatWorkCollectionAnalysis(GameCore::AI::GreatWorkCollectionAnalysis &&) = default;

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
