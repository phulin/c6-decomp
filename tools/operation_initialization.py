"""Verify Linux XP2 operation setup, observed enemy copy and teardown boundaries."""
from class_assembly import read_tsv
from inventory import ROOT, require
from operation_team_lifetimes import emitted
from special_members import Native
from tree_creation import ordered


# Representative XP2 callers, including vector construction and copy dispatch.
CALLERS = {
    '0x2168ba0': '0x2168a50', '0x2169260': '0x21691f0', '0x2169ab0': '0x21698e0',
    '0x216fdb0': '0x216fd60', '0x2169d00': '0x21663e0', '0x2007160': '0x20035a0',
    '0x20045b0': '0x2001890', '0x2005c20': '0x2005aa0', '0x2006820': '0x2002c30',
    '0x216fb20': '0x216fab0', '0x1ffec30': '0x2000370', '0x1ffec40': '0x20004f0',
    '0x20042e0': '0x2001030', '0x216f8e0': '0x2167560', '0x1ffdeb0': '0x20089e0',
    '0x2000370': '0x21ac260', '0x20004f0': '0x21ac300', '0x2004570': '0x2001540',
    '0x20086c0': '0x2004520', '0x216fc90': '0x21675c0', '0x21a8720': '0x2b2c900',
    '0x21a8d50': '0x2b2e9f0', '0x2162370': '0x2147a50', '0x2162610': '0x2830c30',
    '0x214f3a0': '0x2830c30', '0x21626b0': '0x2162370',
}


def verify_native(native):
    methods = {r['rva']: r['owner'] + '::' + r['method'] for r in read_tsv(native.folder / 'methods.tsv')}
    for row in read_tsv(ROOT / 'docs/functions/operation_initialization.tsv'):
        owner = row['implementation'].replace('c6::initialization::Player', 'GameCore::Player::Instance')
        require(methods[row['rva']] == owner, row['rva'])
    edges = {(r['source'], r['target']) for r in read_tsv(native.folder.parent / 'graph/direct.tsv')
             if r['target'] in CALLERS}
    for callee, caller in CALLERS.items():
        require((caller, callee) in edges, f'{caller}: missing call to {callee}')
    ordered(native.body('0x2162370'), 'IsHuman', 'SetControlId', 'CopyAssignment', 'GetDistrict',
            'InitializeTeamDefs', 'SetTargetAndRallyPoints', 'CreateOneUseBehaviorTree', '::~BasicT',
            'AddToAiControl', 'AssignOperation', 'GetControlId', 'GetTreeId', 'UpdateEnemyInfo',
            'UpdateUnits', 'ret', '::~BasicT', '_Unwind_Resume')
    ordered(native.body('0x21626b0'), 'SwitchToBackupTarget', 'GetKnowledgeBase', 'GetAliveIDs',
            'GetArmyAt', 'IsAtWarWith', 'GetArmyAt', 'GetKnownCity', 'OwnedBy', 'GetPlotDistance',
            'IsMajor', 'GetDefense', 'GetDefense', 'GetMaxMeleeStrengthTrained', '::~Vector', 'ret',
            '::~Vector', '_Unwind_Resume')
    ordered(native.body('0x2830c30'), 'StartMilitaryOperation', 'SetTargetAndRallyPoints',
            'SetEnemyPlayer', 'FindById', 'GameModifierAnalysis::GameModifierAnalysis',
            'AssignTrigger', 'ChangeOwnerName', '::~GameModifierAnalysis', 'HasAnalyzedForces',
            'EvaluateNewOps', 'WaitForJobs', 'StartMilitaryOperation')
    ordered(native.body('0x2169ab0'), *['::operator='] * 5, 'TeamDefinition,', 'ret')
    ordered(native.body('0x216f8e0'), 'CityID::CityID', 'PlotCoord::PlotCoord', 'DistrictDefenses,',
            'GreatWorkListIndex,', 'IndexList<int', 'ret')


def verify_host(native):
    source = """
#include "GameCore/AI/Operation/Operation.cpp"
#include "GameCore/AI/Operation/OperationDef.cpp"
#include "GameCore/AI/Operation/OperationTarget.cpp"
#include "GameCore/AI/Operation/TeamDefinition.cpp"
#include "GameCore/AI/Operation/TeamRequirement.cpp"
#include "GameCore/AI/CityKnowledge.cpp"
#include "GameCore/AI/ArmyKnowledge.cpp"
#include "GameCore/AI/CivKnowledge.cpp"
#include "GameCore/AI/UnitInfo.cpp"
#include "GameCore/AI/DistrictDefenses.cpp"
#include "GameCore/AI/Targets.cpp"
#include "GameCore/Barbarian/Manager.cpp"
using namespace GameCore::AI;
using Info = CivKnowledge::ArmyUnitInfo;
static_assert(sizeof(Info) == 16 && sizeof(UnitInfo) == 32 && sizeof(DistrictDefenses) == 32);
extern "C" {
void teams(void* p, void* q, Operation::TeamDefinition& d) {
    new (p) Operation::TeamDefinition(d);
    new (q) Operation::TeamDefinition(std::move(d));
    Operation::TeamRequirement r;
}
void records(const DistrictDefenses& district, UnitInfo& unit, Info& info, CityKnowledge& city) {
    DistrictDefenses d, e(district);
    UnitInfo first, second(unit), third(std::move(unit));
    Info a(GameCore::UnitTypes{1}, 1), b(info), c(std::move(info));
    CityKnowledge original, copy(city);
}
void observations() { Targets targets; ArmyKnowledge army; }
}
"""
    bodies = emitted(source)
    names = {a: native.symbols[a][0] for a in CALLERS}
    for caller, addresses in {
        'teams': ['2169260', '2168ba0', '2169d00'],
        'records': ['2006820', '216fb20', '2007160', '20045b0', '2005c20', '2004570', '216fc90',
                    '20086c0', '1ffdeb0', '216f8e0', '20042e0'],
        'observations': ['21a8720', '1ffec30', '1ffec40', '21a8d50'],
    }.items():
        ordered(bodies[caller].splitlines(), *(names['0x' + a] for a in addresses))
    for address in list(CALLERS)[:22]:
        require(names[address] in bodies, f'{address}: missing emitted definition')

    def check(prefix, *actions):
        code, = (body for name, body in bodies.items() if name.startswith(prefix))
        ordered(code.splitlines(), *actions)

    op = 'GameCore::AI::Operation::Operation'
    check(op + '::Initialize(', 'IsHuman', 'SetControlId', 'OperationDef::operator=', 'InitializeTeamDefs',
          'SetTargetAndRallyPoints', 'CreateOneUseBehaviorTree', '::~basic_string', 'AddToAiControl',
          'AssignOperation', 'GetControlId', 'GetTreeId', 'UpdateEnemyInfo', 'UpdateUnits', '_Unwind_Resume')
    check(op + '::SwitchToBackupTarget()', 'OperationTarget::operator=', 'SetTargetPoint', 'SetRallyPoint')
    check(op + '::SetTargetAndRallyPoints(', 'SetRallyPoint', 'SetTargetPoint')
    check(op + '::UpdateEnemyInfo()', 'SwitchToBackupTarget', 'GetTargets', 'GetAliveIDs', 'GetArmyAt',
          'GetKnownCity', 'OwnedBy', 'GetPlotDistance', 'IsMajor', 'GetDefense', 'GetMaxMeleeStrengthTrained',
          '::~vector', '_Unwind_Resume')
    check('c6::BarbarianManager::StartOperationWithCityTarget(', 'StartMilitaryOperation', 'HasAnalyzedForces',
          'EvaluateNewOps', 'WaitForJobs', 'StartMilitaryOperation', 'SetTargetAndRallyPoints', 'SetEnemyPlayer',
          'FindById', 'GameModifierAnalysis::GameModifierAnalysis', 'AssignTrigger', 'ChangeOwnerName',
          '::~GameModifierAnalysis', '_Unwind_Resume')
    check(op + 'Def::operator=', *['::operator='] * 5, 'TeamDefinition,')
    check('GameCore::AI::CityKnowledge::CityKnowledge(GameCore::AI::CityKnowledge const&)',
          'CityID::CityID', 'DistrictDefenses,', 'GreatWorkListIndex,', 'vector<int,')
    check('GameCore::AI::Targets::Targets()', 'CivKnowledge::CivKnowledge', 'Register')
    check('GameCore::AI::Targets::~Targets()', 'Close', 'CivKnowledge::~CivKnowledge')
    check('GameCore::AI::CivKnowledge::~CivKnowledge()', 'Uninitialize', 'ArmyKnowledge', 'CityKnowledge')


if __name__ == '__main__':
    image = Native()
    verify_native(image)
    verify_host(image)
    print('Verified operation startup and enemy refresh, 22 record lifetimes and 26 XP2 callers')
