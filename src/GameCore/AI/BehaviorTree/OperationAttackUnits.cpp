#include "GameCore/AI/BehaviorTree/OperationAttackUnits.hpp"

#include "RecycledIDContainer.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/CombatOrders.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "Hex/GridPolicy_Base.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f11b0
GameCore::AI::BehaviorTree::ACTION_STATE OperationAttackUnits::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f11b0: push   rbp
    0x26f11b1: push   r15
    0x26f11b3: push   r14
    0x26f11b5: push   r12
    0x26f11b7: push   rbx
    0x26f11b8: sub    rsp,0x20
    0x26f11bc: mov    r14,rdx
    0x26f11bf: mov    r15,rsi
    0x26f11c2: mov    r12,rdi
    0x26f11c5: mov    rdi,r14
    0x26f11c8: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f11cd: mov    rbx,rax
    0x26f11d0: test   rbx,rbx
    0x26f11d3: je     26f12a7
    0x26f11d9: mov    rdi,rbx
    0x26f11dc: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f11e1: mov    ebp,0x1
    0x26f11e6: test   al,al
    0x26f11e8: jne    26f12ac
    0x26f11ee: mov    BYTE PTR [r12+0x50],0x0
    0x26f11f4: mov    rdi,rbx
    0x26f11f7: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f11fc: mov    rbp,rax
    0x26f11ff: mov    rdi,rbx
    0x26f1202: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f1207: mov    rbx,rax
    0x26f120a: cmp    rbp,rbx
    0x26f120d: je     26f122e
    0x26f120f: nop
    0x26f1210: mov    rdi,rbp
    0x26f1213: call   1f5c010 <GameCore::AI::Operation::OperationTeam::HasEnemiesInArea() const@plt>
    0x26f1218: test   al,al
    0x26f121a: je     26f1222
    0x26f121c: mov    BYTE PTR [r12+0x50],0x1
    0x26f1222: add    rbp,0x118
    0x26f1229: cmp    rbx,rbp
    0x26f122c: jne    26f1210
    0x26f122e: lea    rdi,[rsp+0x8]
    0x26f1233: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f1238: mov    rdi,r15
    0x26f123b: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26f1240: mov    rbx,rax
    0x26f1243: mov    rdi,r14
    0x26f1246: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f124b: lea    rdx,[rsp+0x8]
    0x26f1250: mov    rdi,rbx
    0x26f1253: mov    esi,eax
    0x26f1255: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f125a: lea    rbx,[r12+0x30]
    0x26f125f: mov    rdi,rbx
    0x26f1262: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1267: test   rax,rax
    0x26f126a: je     26f12bb
    0x26f126c: mov    rdi,rbx
    0x26f126f: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1274: cmp    BYTE PTR [rax],0x1
    0x26f1277: mov    ebp,0x2
    0x26f127c: sbb    ebp,0x0
    0x26f127f: cmp    BYTE PTR [r12+0x50],0x0
    0x26f1285: je     26f129b
    0x26f1287: lea    rdi,[rsp+0x8]
    0x26f128c: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f1291: test   eax,eax
    0x26f1293: mov    eax,0x3
    0x26f1298: cmove  ebp,eax
    0x26f129b: lea    rdi,[rsp+0x8]
    0x26f12a0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f12a5: jmp    26f12ac
    0x26f12a7: mov    ebp,0x3
    0x26f12ac: mov    eax,ebp
    0x26f12ae: add    rsp,0x20
    0x26f12b2: pop    rbx
    0x26f12b3: pop    r12
    0x26f12b5: pop    r14
    0x26f12b7: pop    r15
    0x26f12b9: pop    rbp
    0x26f12ba: ret
    0x26f12bb: mov    ebp,0x1
    0x26f12c0: cmp    BYTE PTR [r12+0x50],0x0
    0x26f12c6: jne    26f1287
    0x26f12c8: jmp    26f129b
    0x26f12ca: jmp    26f12cc
    0x26f12cc: mov    rbx,rax
    0x26f12cf: lea    rdi,[rsp+0x8]
    0x26f12d4: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f12d9: mov    rdi,rbx
    0x26f12dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    using enum ACTION_STATE;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return BT_FAILURE;
    const auto& config = owner.game->GetConfiguration(owner.id);
    if (!config.IsMinor() && config.level != Simulation::Initialization::barbarian) return BT_FAILURE;
    if (operation->IsFinished()) return BT_SUCCESS;

    auto& state = data.get<OperationAttackUnitsData>();
    state.EnemiesNear = false;
    for (const auto& team : *operation)
        if (team.HasEnemiesInArea()) state.EnemiesNear = true;
    IdList units;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), units);
    const auto* running = state.AlwaysRunning.Get();
    if (state.EnemiesNear && units.empty()) return BT_FAILURE;
    return running && *running ? BT_RUNNING : BT_SUCCESS;
}

// XP2 pending 0x26f12f0
const char * OperationAttackUnits::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f12f0: mov    rdi,rcx
    0x26f12f3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f12f0);
}

// Linux XP2 RVA 0x26f1300
void OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f1300: push   rbp
    0x26f1301: push   r15
    0x26f1303: push   r14
    0x26f1305: push   r13
    0x26f1307: push   r12
    0x26f1309: push   rbx
    0x26f130a: sub    rsp,0x198
    0x26f1311: mov    r14,rcx
    0x26f1314: mov    rbx,rsi
    0x26f1317: mov    r15,rdi
    0x26f131a: lea    rbp,[r15+0x20]
    0x26f131e: mov    rdi,rbp
    0x26f1321: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1326: test   rax,rax
    0x26f1329: je     26f133c
    0x26f132b: mov    rdi,rbp
    0x26f132e: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1333: cmp    BYTE PTR [rax],0x0
    0x26f1336: setne  r13b
    0x26f133a: jmp    26f133f
    0x26f133c: xor    r13d,r13d
    0x26f133f: mov    rdi,rbx
    0x26f1342: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f1347: mov    rbp,rax
    0x26f134a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f134f: mov    QWORD PTR [rsp+0x38],rax
    0x26f1354: mov    rdi,rbp
    0x26f1357: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26f135c: mov    r12d,eax
    0x26f135f: mov    rdi,r14
    0x26f1362: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26f1367: test   al,al
    0x26f1369: jne    26f1c02
    0x26f136f: mov    rdi,rbp
    0x26f1372: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f1377: lea    rbx,[rsp+0x98]
    0x26f137f: mov    rdi,rbx
    0x26f1382: mov    rsi,rax
    0x26f1385: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f138a: mov    rdi,rbx
    0x26f138d: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f1392: test   al,al
    0x26f1394: je     26f140b
    0x26f1396: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f139b: mov    rax,QWORD PTR [rdi]
    0x26f139e: lea    rsi,[rsp+0x98]
    0x26f13a6: call   QWORD PTR [rax+0x78]
    0x26f13a9: test   rax,rax
    0x26f13ac: je     26f140b
    0x26f13ae: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f13b3: mov    rax,QWORD PTR [rdi]
    0x26f13b6: lea    rsi,[rsp+0x98]
    0x26f13be: call   QWORD PTR [rax+0x78]
    0x26f13c1: mov    rcx,QWORD PTR [rax]
    0x26f13c4: mov    rdi,rax
    0x26f13c7: call   QWORD PTR [rcx+0x38]
    0x26f13ca: lea    rbx,[rsp+0xb0]
    0x26f13d2: mov    rdi,rbx
    0x26f13d5: mov    rsi,rax
    0x26f13d8: call   1f92670 <GameCore::Map::Plot::CityAttributes::CityAttributes(GameCore::Map::Plot::CityAttributes const&)@plt>
    0x26f13dd: mov    rdi,rbx
    0x26f13e0: call   1efa070 <GameCore::Map::Plot::CityAttributes::IsCity() const@plt>
    0x26f13e5: test   al,al
    0x26f13e7: je     26f140b
    0x26f13e9: lea    rdi,[rsp+0xb0]
    0x26f13f1: call   1ebcee0 <GameCore::Map::Plot::CityAttributes::GetPlayer() const@plt>
    0x26f13f6: mov    ebx,eax
    0x26f13f8: mov    rdi,r14
    0x26f13fb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f1400: cmp    ebx,eax
    0x26f1402: sete   al
    0x26f1405: mov    DWORD PTR [rsp+0xc],eax
    0x26f1409: jmp    26f1413
    0x26f140b: mov    DWORD PTR [rsp+0xc],0x0
    0x26f1413: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26f1418: mov    rcx,QWORD PTR [rax]
    0x26f141b: mov    esi,0x52137a3f
    0x26f1420: mov    rdi,rax
    0x26f1423: call   QWORD PTR [rcx+0x48]
    0x26f1426: mov    QWORD PTR [rsp+0x10],rax
    0x26f142b: mov    rdi,rbp
    0x26f142e: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f1433: mov    rbx,rax
    0x26f1436: mov    rdi,rbp
    0x26f1439: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f143e: cmp    rbx,rax
    0x26f1441: je     26f1c02
    0x26f1447: lea    rcx,[r15+0x10]
    0x26f144b: mov    QWORD PTR [rsp+0x90],rcx
    0x26f1453: lea    rcx,[r15+0x40]
    0x26f1457: mov    QWORD PTR [rsp+0x88],rcx
    0x26f145f: mov    DWORD PTR [rsp+0x50],r13d
    0x26f1464: mov    QWORD PTR [rsp+0x48],rbp
    0x26f1469: mov    DWORD PTR [rsp+0x54],r12d
    0x26f146e: mov    QWORD PTR [rsp+0x100],rax
    0x26f1476: jmp    26f1590
    0x26f147b: mov    rdi,QWORD PTR [rsp+0x90]
    0x26f1483: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1488: test   rax,rax
    0x26f148b: je     26f149f
    0x26f148d: mov    rdi,QWORD PTR [rsp+0x90]
    0x26f1495: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f149a: cmp    BYTE PTR [rax],0x0
    0x26f149d: je     26f1505
    0x26f149f: lea    rax,[rsp+0x148]
    0x26f14a7: mov    QWORD PTR [rsp+0x130],rax
    0x26f14af: lea    rax,[rsp+0x78]
    0x26f14b4: mov    QWORD PTR [rsp+0x138],rax
    0x26f14bc: mov    DWORD PTR [rsp+0x140],r12d
    0x26f14c4: sub    rsp,0x20
    0x26f14c8: mov    rax,QWORD PTR [rsp+0x160]
    0x26f14d0: mov    QWORD PTR [rsp+0x10],rax
    0x26f14d5: movups xmm0,XMMWORD PTR [rsp+0x150]
    0x26f14dd: movups XMMWORD PTR [rsp],xmm0
    0x26f14e1: lea    rbx,[rsp+0x78]
    0x26f14e6: mov    rdi,rbx
    0x26f14e9: mov    rsi,r13
    0x26f14ec: call   26f1e20 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_2>(GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_2) const>
    0x26f14f1: add    rsp,0x20
    0x26f14f5: mov    rdi,r13
    0x26f14f8: mov    rsi,rbx
    0x26f14fb: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x26f1500: jmp    26f188d
    0x26f1505: mov    rdi,QWORD PTR [rsp+0x88]
    0x26f150d: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1512: test   rax,rax
    0x26f1515: je     26f1564
    0x26f1517: mov    rdi,QWORD PTR [rsp+0x88]
    0x26f151f: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1524: cmp    BYTE PTR [rax],0x0
    0x26f1527: je     26f1564
    0x26f1529: lea    rbp,[rsp+0x178]
    0x26f1531: mov    rdi,rbp
    0x26f1534: lea    rsi,[rsp+0xb0]
    0x26f153c: call   26f1f90 <GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_3::$_3($_3 const&)>
    0x26f1541: lea    rbx,[rsp+0x58]
    0x26f1546: mov    rdi,rbx
    0x26f1549: mov    rsi,r13
    0x26f154c: mov    rdx,rbp
    0x26f154f: call   26f1ee0 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_3>(GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_3) const>
    0x26f1554: mov    rdi,r13
    0x26f1557: mov    rsi,rbx
    0x26f155a: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x26f155f: jmp    26f188d
    0x26f1564: lea    rbx,[rsp+0x58]
    0x26f1569: mov    rdi,rbx
    0x26f156c: mov    rsi,r13
    0x26f156f: call   26f1fc0 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_4>(GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_4) const>
    0x26f1574: mov    rdi,r13
    0x26f1577: mov    rsi,rbx
    0x26f157a: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x26f157f: jmp    26f188d
    0x26f1584: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f1590: mov    rdi,rbx
    0x26f1593: call   1f5c010 <GameCore::AI::Operation::OperationTeam::HasEnemiesInArea() const@plt>
    0x26f1598: test   al,al
    0x26f159a: jne    26f15b4
    0x26f159c: mov    rdi,rbx
    0x26f159f: call   1e9cfb0 <GameCore::AI::Operation::OperationTeam::GetNewUnits() const@plt>
    0x26f15a4: mov    rdi,rax
    0x26f15a7: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f15ac: test   eax,eax
    0x26f15ae: je     26f1bea
    0x26f15b4: mov    esi,0x1
    0x26f15b9: mov    rdi,rbx
    0x26f15bc: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26f15c1: mov    rdi,rax
    0x26f15c4: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x26f15c9: mov    QWORD PTR [rsp+0x30],rbx
    0x26f15ce: mov    ebx,eax
    0x26f15d0: mov    esi,0x1
    0x26f15d5: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f15da: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26f15df: mov    edx,DWORD PTR [rax+0x4]
    0x26f15e2: lea    rdi,[rsp+0xa0]
    0x26f15ea: mov    esi,ebx
    0x26f15ec: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x26f15f1: mov    esi,0x4
    0x26f15f6: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f15fb: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26f1600: mov    rdi,rax
    0x26f1603: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x26f1608: mov    ebx,eax
    0x26f160a: mov    esi,0x4
    0x26f160f: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f1614: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26f1619: mov    edx,DWORD PTR [rax+0x4]
    0x26f161c: lea    rdi,[rsp+0x78]
    0x26f1621: mov    esi,ebx
    0x26f1623: mov    rbx,QWORD PTR [rsp+0x30]
    0x26f1628: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x26f162d: mov    esi,DWORD PTR [rsp+0xa0]
    0x26f1634: mov    edx,DWORD PTR [rsp+0xa4]
    0x26f163b: sub    esi,DWORD PTR [rsp+0x78]
    0x26f163f: sub    edx,DWORD PTR [rsp+0x7c]
    0x26f1643: mov    ecx,DWORD PTR [rsp+0xa8]
    0x26f164a: sub    ecx,DWORD PTR [rsp+0x80]
    0x26f1651: lea    rdi,[rsp+0x148]
    0x26f1659: call   1f75a00 <HEXVec_i::HEXVec_i(int, int, int)@plt>
    0x26f165e: mov    esi,0x1
    0x26f1663: mov    rdi,rbx
    0x26f1666: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26f166b: lea    rdi,[rsp+0x108]
    0x26f1673: mov    rsi,rax
    0x26f1676: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f167b: lea    r13,[rsp+0xd0]
    0x26f1683: mov    rdi,r13
    0x26f1686: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f168b: mov    rdi,rbx
    0x26f168e: call   1e542c0 <GameCore::AI::Operation::OperationTeam::size() const@plt>
    0x26f1693: mov    esi,eax
    0x26f1695: mov    rdi,r13
    0x26f1698: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26f169d: mov    rdi,rbx
    0x26f16a0: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f16a5: mov    rdi,rbx
    0x26f16a8: mov    rbx,rax
    0x26f16ab: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f16b0: mov    r12,rax
    0x26f16b3: cmp    rbx,r12
    0x26f16b6: lea    r13,[rsp+0x158]
    0x26f16be: je     26f176d
    0x26f16c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f16d0: mov    rdi,r14
    0x26f16d3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f16d8: mov    esi,DWORD PTR [rbx]
    0x26f16da: mov    rdi,rax
    0x26f16dd: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f16e2: mov    rbp,rax
    0x26f16e5: test   rbp,rbp
    0x26f16e8: je     26f1760
    0x26f16ea: mov    rdi,rbp
    0x26f16ed: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f16f2: test   al,al
    0x26f16f4: jne    26f1760
    0x26f16f6: mov    rdi,rbp
    0x26f16f9: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f16fe: test   al,al
    0x26f1700: je     26f1760
    0x26f1702: mov    rdi,rbp
    0x26f1705: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f170a: mov    rdi,rax
    0x26f170d: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26f1712: cmp    eax,0x1
    0x26f1715: jne    26f1760
    0x26f1717: mov    rdi,rbp
    0x26f171a: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f171f: test   eax,eax
    0x26f1721: sete   al
    0x26f1724: or     al,BYTE PTR [rsp+0xc]
    0x26f1728: jne    26f1737
    0x26f172a: mov    rdi,rbp
    0x26f172d: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x26f1732: cmp    eax,0x4
    0x26f1735: jne    26f1760
    0x26f1737: mov    QWORD PTR [rsp+0xb0],rbp
    0x26f173f: lea    rdi,[rsp+0xd0]
    0x26f1747: lea    rsi,[rsp+0xb0]
    0x26f174f: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x26f1754: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f1760: add    rbx,0x4
    0x26f1764: cmp    r12,rbx
    0x26f1767: jne    26f16d0
    0x26f176d: mov    rdi,r14
    0x26f1770: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f1775: mov    r12d,eax
    0x26f1778: mov    rdi,r14
    0x26f177b: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26f1780: mov    rbp,rax
    0x26f1783: mov    DWORD PTR [rsp+0xb0],r12d
    0x26f178b: mov    DWORD PTR [rsp+0xb4],0x3
    0x26f1796: lea    rdi,[rsp+0xb8]
    0x26f179e: lea    rsi,[rsp+0x108]
    0x26f17a6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f17ab: mov    QWORD PTR [rsp+0xc0],rbp
    0x26f17b3: lea    rax,[rsp+0x38]
    0x26f17b8: mov    QWORD PTR [rsp+0xc8],rax
    0x26f17c0: mov    rdi,r13
    0x26f17c3: call   1e92b80 <GameCore::AI::TargetList::TargetList()@plt>
    0x26f17c8: mov    rdi,r14
    0x26f17cb: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26f17d0: mov    rdi,rax
    0x26f17d3: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x26f17d8: lea    rbx,[rsp+0x58]
    0x26f17dd: mov    rdi,rbx
    0x26f17e0: mov    rsi,rax
    0x26f17e3: call   26f1cb0 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0>(GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0) const>
    0x26f17e8: mov    rdi,r13
    0x26f17eb: mov    rsi,rbx
    0x26f17ee: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x26f17f3: mov    rdi,rbx
    0x26f17f6: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f17fb: mov    rdi,r15
    0x26f17fe: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1803: mov    ebx,DWORD PTR [rsp+0x54]
    0x26f1807: test   rax,rax
    0x26f180a: je     26f181d
    0x26f180c: mov    rdi,r15
    0x26f180f: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1814: cmp    BYTE PTR [rax],0x0
    0x26f1817: je     26f147b
    0x26f181d: lea    rax,[rsp+0xd0]
    0x26f1825: mov    QWORD PTR [rsp+0x110],rax
    0x26f182d: lea    rax,[rsp+0x38]
    0x26f1832: mov    QWORD PTR [rsp+0x118],rax
    0x26f183a: mov    QWORD PTR [rsp+0x120],rbp
    0x26f1842: mov    DWORD PTR [rsp+0x128],r12d
    0x26f184a: mov    DWORD PTR [rsp+0x12c],ebx
    0x26f1851: sub    rsp,0x20
    0x26f1855: movups xmm0,XMMWORD PTR [rsp+0x130]
    0x26f185d: movups xmm1,XMMWORD PTR [rsp+0x140]
    0x26f1865: movups XMMWORD PTR [rsp+0x10],xmm1
    0x26f186a: movups XMMWORD PTR [rsp],xmm0
    0x26f186e: lea    rbx,[rsp+0x78]
    0x26f1873: mov    rdi,rbx
    0x26f1876: mov    rsi,r13
    0x26f1879: call   26f1d60 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_1>(GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_1) const>
    0x26f187e: add    rsp,0x20
    0x26f1882: mov    rdi,r13
    0x26f1885: mov    rsi,rbx
    0x26f1888: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x26f188d: mov    rdi,rbx
    0x26f1890: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f1895: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f189a: mov    rdi,rax
    0x26f189d: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f18a2: mov    DWORD PTR [rsp+0x1c],eax
    0x26f18a6: mov    rdi,r13
    0x26f18a9: call   1facfd0 <GameCore::AI::TargetList::size() const@plt>
    0x26f18ae: cmp    QWORD PTR [rsp+0x10],0x0
    0x26f18b4: mov    QWORD PTR [rsp+0xe8],r15
    0x26f18bc: je     26f1a0e
    0x26f18c2: test   eax,eax
    0x26f18c4: je     26f1a0e
    0x26f18ca: mov    rdi,QWORD PTR [rsp+0x10]
    0x26f18cf: mov    rax,QWORD PTR [rdi]
    0x26f18d2: call   QWORD PTR [rax+0x38]
    0x26f18d5: test   al,al
    0x26f18d7: je     26f1a0e
    0x26f18dd: xor    ebp,ebp
    0x26f18df: jmp    26f18f8
    0x26f18e1: mov    ebp,DWORD PTR [rsp+0x28]
    0x26f18e5: add    ebp,0x1
    0x26f18e8: mov    r14,r13
    0x26f18eb: lea    r13,[rsp+0x158]
    0x26f18f3: lea    rbx,[rsp+0x58]
    0x26f18f8: mov    rdi,r13
    0x26f18fb: call   1facfd0 <GameCore::AI::TargetList::size() const@plt>
    0x26f1900: cmp    ebp,eax
    0x26f1902: jae    26f1a0e
    0x26f1908: mov    rdi,r13
    0x26f190b: mov    r13,r14
    0x26f190e: mov    DWORD PTR [rsp+0x28],ebp
    0x26f1912: mov    esi,ebp
    0x26f1914: call   1e51610 <GameCore::AI::TargetList::operator[](unsigned int) const@plt>
    0x26f1919: add    rax,0x10
    0x26f191d: mov    rdi,rax
    0x26f1920: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x26f1925: mov    rbp,rax
    0x26f1928: mov    rax,QWORD PTR [rsp+0x10]
    0x26f192d: mov    rax,QWORD PTR [rax]
    0x26f1930: mov    rax,QWORD PTR [rax+0x10]
    0x26f1934: mov    QWORD PTR [rsp+0x20],rax
    0x26f1939: test   rbp,rbp
    0x26f193c: je     26f19ca
    0x26f1942: mov    rdi,r13
    0x26f1945: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f194a: mov    DWORD PTR [rsp+0x40],eax
    0x26f194e: mov    rdi,QWORD PTR [rsp+0x48]
    0x26f1953: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f1958: mov    rdi,rax
    0x26f195b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f1960: mov    r14,rax
    0x26f1963: mov    rdi,rbp
    0x26f1966: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x26f196b: mov    r15d,eax
    0x26f196e: mov    rdi,rbp
    0x26f1971: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f1976: mov    rdi,rax
    0x26f1979: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f197e: mov    r12,rax
    0x26f1981: mov    rdi,rbp
    0x26f1984: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f1989: mov    ebx,DWORD PTR [rax]
    0x26f198b: mov    rdi,rbp
    0x26f198e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f1993: mov    ebp,DWORD PTR [rax+0x4]
    0x26f1996: mov    eax,0x0
    0x26f199b: mov    rdi,QWORD PTR [rsp+0x10]
    0x26f19a0: lea    rsi,[rip+0x8147c1]        # 2f06168 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x88>
    0x26f19a7: mov    edx,DWORD PTR [rsp+0x1c]
    0x26f19ab: mov    ecx,DWORD PTR [rsp+0x40]
    0x26f19af: mov    r8,r14
    0x26f19b2: mov    r9d,DWORD PTR [rsp+0x28]
    0x26f19b7: push   rbp
    0x26f19b8: push   rbx
    0x26f19b9: push   r12
    0x26f19bb: push   r15
    0x26f19bd: call   QWORD PTR [rsp+0x40]
    0x26f19c1: add    rsp,0x20
    0x26f19c5: jmp    26f18e1
    0x26f19ca: mov    rdi,r13
    0x26f19cd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f19d2: mov    ebx,eax
    0x26f19d4: mov    rdi,QWORD PTR [rsp+0x48]
    0x26f19d9: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f19de: mov    rdi,rax
    0x26f19e1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f19e6: mov    rbp,rax
    0x26f19e9: xor    eax,eax
    0x26f19eb: mov    rdi,QWORD PTR [rsp+0x10]
    0x26f19f0: lea    rsi,[rip+0x8147b5]        # 2f061ac <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0xcc>
    0x26f19f7: mov    edx,DWORD PTR [rsp+0x1c]
    0x26f19fb: mov    ecx,ebx
    0x26f19fd: mov    r8,rbp
    0x26f1a00: mov    r9d,DWORD PTR [rsp+0x28]
    0x26f1a05: call   QWORD PTR [rsp+0x20]
    0x26f1a09: jmp    26f18e1
    0x26f1a0e: mov    rdi,rbx
    0x26f1a11: call   1ea6d30 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f1a16: mov    rdi,r14
    0x26f1a19: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26f1a1e: mov    rbx,rax
    0x26f1a21: cmp    BYTE PTR [rsp+0x50],0x0
    0x26f1a26: je     26f1a34
    0x26f1a28: xor    eax,eax
    0x26f1a2a: lea    rbp,[rsp+0xd0]
    0x26f1a32: jmp    26f1a4a
    0x26f1a34: lea    rbp,[rsp+0xd0]
    0x26f1a3c: mov    rdi,rbp
    0x26f1a3f: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f1a44: cmp    eax,0x1
    0x26f1a47: sete   al
    0x26f1a4a: movzx  r8d,al
    0x26f1a4e: mov    r9d,0x1
    0x26f1a54: mov    rdi,rbx
    0x26f1a57: mov    rsi,rbp
    0x26f1a5a: mov    rdx,r13
    0x26f1a5d: lea    rbp,[rsp+0x58]
    0x26f1a62: mov    rcx,rbp
    0x26f1a65: call   1e06a70 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)@plt>
    0x26f1a6a: mov    QWORD PTR [rsp+0x20],r14
    0x26f1a6f: mov    rdi,rbp
    0x26f1a72: call   1fb3b60 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f1a77: mov    rbx,rax
    0x26f1a7a: mov    rdi,rbp
    0x26f1a7d: call   1e141a0 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f1a82: mov    QWORD PTR [rsp+0x28],rax
    0x26f1a87: cmp    rbx,rax
    0x26f1a8a: je     26f1b96
    0x26f1a90: cmp    QWORD PTR [rsp+0x10],0x0
    0x26f1a96: je     26f1b87
    0x26f1a9c: mov    eax,DWORD PTR [rbx+0x2c]
    0x26f1a9f: test   eax,eax
    0x26f1aa1: js     26f1b87
    0x26f1aa7: mov    rdi,QWORD PTR [rsp+0x20]
    0x26f1aac: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f1ab1: mov    rbp,rax
    0x26f1ab4: mov    rdi,rbx
    0x26f1ab7: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26f1abc: mov    rdi,rbp
    0x26f1abf: mov    esi,eax
    0x26f1ac1: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f1ac6: mov    r15,rax
    0x26f1ac9: test   r15,r15
    0x26f1acc: je     26f1b87
    0x26f1ad2: mov    rax,QWORD PTR [rsp+0x10]
    0x26f1ad7: mov    rax,QWORD PTR [rax]
    0x26f1ada: mov    rax,QWORD PTR [rax+0x10]
    0x26f1ade: mov    QWORD PTR [rsp+0x40],rax
    0x26f1ae3: mov    rdi,QWORD PTR [rsp+0x20]
    0x26f1ae8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f1aed: mov    ebp,eax
    0x26f1aef: mov    rdi,QWORD PTR [rsp+0x48]
    0x26f1af4: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f1af9: mov    rdi,rax
    0x26f1afc: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f1b01: mov    r12,rax
    0x26f1b04: mov    rdi,r15
    0x26f1b07: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f1b0c: mov    rdi,rax
    0x26f1b0f: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f1b14: mov    r13,rax
    0x26f1b17: mov    rdi,r15
    0x26f1b1a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f1b1f: mov    r14d,DWORD PTR [rax]
    0x26f1b22: mov    rdi,r15
    0x26f1b25: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f1b2a: mov    eax,DWORD PTR [rax+0x4]
    0x26f1b2d: mov    QWORD PTR [rsp+0xf8],rax
    0x26f1b35: mov    eax,DWORD PTR [rbx+0x10]
    0x26f1b38: mov    QWORD PTR [rsp+0xf0],rax
    0x26f1b40: mov    r15d,DWORD PTR [rbx+0x14]
    0x26f1b44: mov    r10d,DWORD PTR [rbx+0x18]
    0x26f1b48: mov    r11d,DWORD PTR [rbx+0x1c]
    0x26f1b4c: mov    eax,0x0
    0x26f1b51: mov    rdi,QWORD PTR [rsp+0x10]
    0x26f1b56: lea    rsi,[rip+0x81468b]        # 2f061e8 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x108>
    0x26f1b5d: mov    edx,DWORD PTR [rsp+0x1c]
    0x26f1b61: mov    ecx,ebp
    0x26f1b63: mov    r8,r12
    0x26f1b66: mov    r9,r13
    0x26f1b69: push   r11
    0x26f1b6b: push   r10
    0x26f1b6d: push   r15
    0x26f1b6f: push   QWORD PTR [rsp+0x108]
    0x26f1b76: push   QWORD PTR [rsp+0x118]
    0x26f1b7d: push   r14
    0x26f1b7f: call   QWORD PTR [rsp+0x70]
    0x26f1b83: add    rsp,0x30
    0x26f1b87: add    rbx,0x38
    0x26f1b8b: cmp    QWORD PTR [rsp+0x28],rbx
    0x26f1b90: jne    26f1a90
    0x26f1b96: mov    r14,QWORD PTR [rsp+0x20]
    0x26f1b9b: mov    rdi,r14
    0x26f1b9e: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26f1ba3: mov    rdi,rax
    0x26f1ba6: lea    r13,[rsp+0x58]
    0x26f1bab: mov    rsi,r13
    0x26f1bae: call   1e8d030 <GameCore::AI::Tactical::ExecuteAttack(Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26f1bb3: mov    r15,QWORD PTR [rsp+0xe8]
    0x26f1bbb: lea    rbx,[rsp+0xd0]
    0x26f1bc3: lea    rbp,[rsp+0x158]
    0x26f1bcb: lea    rdi,[rsp+0x58]
    0x26f1bd0: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f1bd5: mov    rdi,rbp
    0x26f1bd8: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f1bdd: mov    rdi,rbx
    0x26f1be0: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f1be5: mov    rbx,QWORD PTR [rsp+0x30]
    0x26f1bea: add    rbx,0x118
    0x26f1bf1: mov    rax,QWORD PTR [rsp+0x100]
    0x26f1bf9: cmp    rbx,rax
    0x26f1bfc: jne    26f1590
    0x26f1c02: add    rsp,0x198
    0x26f1c09: pop    rbx
    0x26f1c0a: pop    r12
    0x26f1c0c: pop    r13
    0x26f1c0e: pop    r14
    0x26f1c10: pop    r15
    0x26f1c12: pop    rbp
    0x26f1c13: ret
    0x26f1c14: mov    rbx,rax
    0x26f1c17: jmp    26f1c4d
    0x26f1c19: mov    rbx,rax
    0x26f1c1c: jmp    26f1c4d
    0x26f1c1e: mov    rbx,rax
    0x26f1c21: jmp    26f1c86
    0x26f1c23: mov    rbx,rax
    0x26f1c26: jmp    26f1c86
    0x26f1c28: mov    rbx,rax
    0x26f1c2b: jmp    26f1c4d
    0x26f1c2d: mov    rbx,rax
    0x26f1c30: jmp    26f1c86
    0x26f1c32: mov    rbx,rax
    0x26f1c35: jmp    26f1c86
    0x26f1c37: jmp    26f1c95
    0x26f1c39: mov    rbx,rax
    0x26f1c3c: jmp    26f1c4d
    0x26f1c3e: mov    rbx,rax
    0x26f1c41: jmp    26f1c86
    0x26f1c43: mov    rbx,rax
    0x26f1c46: jmp    26f1c86
    0x26f1c48: jmp    26f1c79
    0x26f1c4a: mov    rbx,rax
    0x26f1c4d: lea    rdi,[rsp+0x58]
    0x26f1c52: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f1c57: jmp    26f1c86
    0x26f1c59: jmp    26f1c95
    0x26f1c5b: jmp    26f1c95
    0x26f1c5d: jmp    26f1c95
    0x26f1c5f: mov    rbx,rax
    0x26f1c62: jmp    26f1c86
    0x26f1c64: mov    rbx,rax
    0x26f1c67: jmp    26f1c86
    0x26f1c69: mov    rbx,rax
    0x26f1c6c: jmp    26f1c86
    0x26f1c6e: jmp    26f1c95
    0x26f1c70: jmp    26f1c95
    0x26f1c72: jmp    26f1c95
    0x26f1c74: mov    rbx,rax
    0x26f1c77: jmp    26f1c86
    0x26f1c79: mov    rbx,rax
    0x26f1c7c: lea    rdi,[rsp+0x58]
    0x26f1c81: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f1c86: lea    rdi,[rsp+0x158]
    0x26f1c8e: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f1c93: jmp    26f1c98
    0x26f1c95: mov    rbx,rax
    0x26f1c98: lea    rdi,[rsp+0xd0]
    0x26f1ca0: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f1ca5: mov    rdi,rbx
    0x26f1ca8: call   1f76d40 <_Unwind_Resume@plt>
    */
    const auto& state = data.get<OperationAttackUnitsData>();
    const auto* allow = state.AllowUnequalAttacks.Get();
    const bool allowUnequal = allow && *allow;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return;
    const int enemy = int(operation->GetEnemyPlayer());
    const auto& config = player.game->GetConfiguration(player.id);
    if (config.IsHuman() || (!config.IsMinor() && config.level != Simulation::Initialization::barbarian)) return;

    const auto& map = *player.game->map;
    const auto& targets = player.GetTargets();
    const auto point = operation->GetTargetPoint();
    bool defending = false;
    if (point.IsValid() && map.GetPlot(point)) {
        if (!targets.sites_) throw std::logic_error("unit attacks require live city plots");
        const auto& yields = targets.sites_->terrain.builder.yields;
        const auto& plot = yields.plots.at(yields.map.GetPlotIndex(point));
        defending = plot.IsCity(yields.defs) && plot.GetOwner() == player.id;
    }
    const auto hex = [](PlotCoord p) { return HEXVec_i(Simulation::Hexspace::PlotXToX(p), p.y); };
    const auto atWar = [&](int other) {
        if (!targets.relations) throw std::logic_error("unit attacks require live war relations");
        return targets.relations->IsAtWar(player.id, other);
    };
    for (const auto& team : *operation) {
        if (!team.HasEnemiesInArea() && team.GetNewUnits().empty()) continue;
        const auto target = team.GetOpPosition(Operation::OPERATION_POINTS{1});
        const auto end = hex(target);
        const auto start = hex(team.GetOpPosition(Operation::OPERATION_POINTS{4}));
        Tactical::UnitList units;
        units.reserve(team.size());
        const auto* roster = player.GetUnits();
        for (auto id : team) {
            const auto* unit = RecycledIDContainer<const Unit::Instance>::Find(roster->units, id);
            if (!unit || unit->operations.IsDelayedDeath()) continue;
            const auto& moving = roster->movement.units.at(unit->GetID());
            if (!moving.CanMove()) continue;
            const auto* formation = roster->movement.GetFormation(unit->GetID());
            if (!formation) throw std::logic_error("unit attacks require live formations");
            if (Simulation::FormationCommands::GetUnitCount(*formation) != 1) continue;
            if (!moving.bombard_combat || defending || unit->ai_type == 4) units.push_back(unit);
        }

        // 0x26f4810 first limits the list to the inclusive unit type interval.
        const auto& all = targets.GetTargetList();
        TargetList candidates;
        candidates.reserve(all.size());
        AiTargetType civilian{-1};
        if (all.size()) {
            civilian = targets.resolve("TARGET_CIVILIAN_UNIT");
            const auto high = targets.resolve("TARGET_HIGH_PRIORITY_UNIT");
            for (auto t : all)
                if (t.TargetType >= civilian && t.TargetType <= high) candidates.push_back(t);
        }
        const auto* nearby = state.NearbyUnits.Get();
        const bool checkUnits = !nearby || *nearby;
        const auto* march = checkUnits ? nullptr : state.LineOfMarch.Get();
        const bool checkMarch = !march || *march;
        const auto* nearTarget = checkMarch ? nullptr : state.NearTarget.Get();
        const auto accept = [&](const AiTarget& t) {
            const int other = t.TargetId.GetOwner();
            if (checkUnits) {
                // 0x26f4830 permits a named opponent outside war and other civilians.
                if (other == player.id || (!atWar(other) && enemy == -1)) return false;
                if (enemy != -1 && other != enemy && t.TargetType != civilian) return false;
                for (const auto* unit : units) {
                    const int distance = map.GetPlotDistance(t.Location, unit->GetLocation());
                    const int moves = roster->movement.units.at(unit->GetID()).GetMovesRemaining();
                    if (distance <= std::max(2, FixedPointT<8>::AsInt(moves))) return true;
                }
                return false;
            }
            if (checkMarch) {
                // 0x26f4960 tests a signed cube-coordinate dot product without wrapping the map.
                if (other == player.id) return false;
                const auto p = hex(t.Location);
                const auto product = [](unsigned a, unsigned b, unsigned origin) {
                    return (a - origin) * (b - origin);
                };
                return int(product(p.i, end.i, start.i) + product(p.j, end.j, start.j) +
                           product(p.k, end.k, start.k)) > 0;
            }
            if (nearTarget && *nearTarget)
                return other != player.id && atWar(other) &&
                       map.GetPlotDistance(t.Location, target) <= int(3u + unsigned(t.TargetRange));
            return true;
        };
        TargetList selected;
        selected.reserve(candidates.size());
        for (auto t : candidates)
            if (accept(t)) selected.push_back(t);
        CombatOrderVector orders;
        player.GetTacticalAI().PlanCombatMoves(units, selected, orders, !allowUnequal && units.size() == 1, true);
        player.GetTacticalAI().ExecuteAttack(orders);
    }
}

} // namespace GameCore::AI::BehaviorTree
