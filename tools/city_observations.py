"""Check observed city and district moves, native callers and visibility dispatch."""
from class_assembly import read_tsv
from inventory import ROOT, require
from operation_team_lifetimes import emitted
from special_members import Native
from tree_creation import ordered


def verify_native(native):
    methods = {r['rva']: r['owner'] + '::' + r['method'] for r in read_tsv(native.folder / 'methods.tsv')}
    for row in read_tsv(ROOT / 'docs/functions/city_observations.tsv'):
        require(methods[row['rva']] == row['implementation'], row['rva'])
    sites = {
        '0x21aaad2': '0x2001030', '0x21aab54': '0x2001030', '0x20010d5': '0x1ffe090',
        '0x20010e0': '0x2004290', '0x20042c7': '0x20079d0', '0x20010f7': '0x20042e0',
        '0x2001102': '0x1ffe3f0', '0x1ffe425': '0x1ffe280', '0x1ffe588': '0x28c6a40',
        '0x20067cb': '0x20068e0', '0x2007da4': '0x20068e0', '0x1fdb816': '0x21cf260',
    }
    edges = {r['site']: r['target'] for r in read_tsv(native.folder.parent / 'graph/direct.tsv')
             if r['site'] in sites}
    require(edges == sites, 'XP2 observation call sites')
    ordered(native.body('0x21aa9b0'), 'IsVisible', 'UpdateCity', 'IsRevealed', 'UpdateCity',
            'IsBarbarian', 'clear()', 'GetCities', 'GetLocation', 'push_back')
    ordered(native.body('0x21cf260'), 'GetPopulation', 'PSEUDOYIELD_CITY_POPULATION',
            'PSEUDOYIELD_CITY_BASE', 'IsOriginalCapitalCity', 'IsCapitalCity', 'GetNumWonders',
            'YIELD_PRODUCTION', 'YIELD_SCIENCE', 'YIELD_CULTURE', 'CalculateLoyaltyPerTurnAtPlot',
            'GetCityGreatWorks', 'GetGreatWorkValue', 'GetOwnedResources', 'GainResourceValue')
    ordered(native.body('0x20079d0'), 'CityID::CityID', 'PlotCoord::PlotCoord', 'FixedPointT',
            'FixedPointT', 'Vector<int,', 'Vector<GameCore::AI::DistrictDefenses,', 'Vector<int,',
            'Vector<bool,', 'Vector<bool,', 'GreatWorkListIndex,', 'IndexList<int,', 'ret')
    ordered(native.body('0x20068e0'), 'ComponentID::ComponentID', 'PlotCoord::PlotCoord',
            'FixedPointT', 'FixedPointT', 'FixedPointT')
    ordered(native.body('0x1ffe3f0'), 'GetCity', 'CityKnowledge::Update', 'GetBuildingsAtLocation',
            'GetNumGreatWorks', 'GetLocalResourceTypes', 'GetMaxDamage', 'GetDefenseStrength',
            'HasWalls', 'GetAttackStrength', '::~Vector', 'ret', '::~Vector', '_Unwind_Resume')


def verify_host(native):
    bodies = emitted("""
#include "GameCore/AI/CityKnowledge.cpp"
#include "GameCore/AI/CivKnowledge.cpp"
#include "GameCore/AI/DistrictDefenses.cpp"
using namespace GameCore::AI;
extern "C" void relocate(DistrictDefenses& d, CityKnowledge& c) {
    DistrictDefenses district(std::move(d));
    CityKnowledge city(std::move(c));
}
""")
    district, city, destroy = [native.symbols[a][0] for a in ('0x20068e0', '0x20079d0', '0x20042e0')]
    ordered(bodies['relocate'].splitlines(), district, city, destroy)
    # ComponentID, coordinates and Q8 members are trivial copies on this host.
    require('PTR [' in bodies[district] and 'call' not in bodies[district], 'district move')
    ordered(bodies[city].splitlines(), 'CityID::CityID', 'vector<int,', 'vector<GameCore::AI::DistrictDefenses,',
            'vector<int,', 'vector<bool,', 'vector<bool,', 'GreatWorkListIndex,', 'IndexList<int,')
    caller, = (body for name, body in bodies.items() if name.startswith('GameCore::AI::CivKnowledge::UpdateCity(')
               and 'lambda' not in name)
    ordered(caller.splitlines(), 'EditDistrict', 'GetCity', 'GetComponentID', 'CityKnowledge::CityKnowledge',
            'push_back', destroy, 'CityKnowledge::Update', '_Unwind_Resume')


if __name__ == '__main__':
    image = Native()
    verify_native(image)
    verify_host(image)
    print('Verified city observation dispatch, two moves, teardown and twelve XP2 call sites')
