#include "GameCore/Cache/Player/InstanceValues.hpp"

namespace GameCore::Cache::Player {

// XP2 pending 0x27e2060
InstanceValues::InstanceValues(GameCore::Cache::Player::Instance * pkParent) : m_kCities(pkParent), m_kDistricts(pkParent), m_kTechs(pkParent), m_kUnits(pkParent), m_kCulture(pkParent), m_kDiplomacy(pkParent), m_kReligion(pkParent), m_kResources(pkParent), m_kTrade(pkParent), m_kTreasury(pkParent), m_kWMDs(pkParent), m_kImprovements(pkParent), m_kStats(pkParent), m_kGreatPeoplePoints(pkParent), m_kInfluence(pkParent), m_kDiplomaticAI(pkParent), m_kGrandStrategicAI(pkParent), m_kInfluenceMap(pkParent), m_kGovernors(pkParent) {
    /* XP2 assembly
    0x27e2060: push   rbp
    0x27e2061: push   r15
    0x27e2063: push   r14
    0x27e2065: push   r13
    0x27e2067: push   r12
    0x27e2069: push   rbx
    0x27e206a: sub    rsp,0x68
    0x27e206e: mov    r14,rsi
    0x27e2071: mov    rbx,rdi
    0x27e2074: call   1ec37b0 <GameCore::Cache::Player::Cities::Cities(GameCore::Cache::Player::Instance*)@plt>
    0x27e2079: lea    r15,[rbx+0x40]
    0x27e207d: mov    rdi,r15
    0x27e2080: mov    rsi,r14
    0x27e2083: call   1e3c180 <GameCore::Cache::Player::Districts::Districts(GameCore::Cache::Player::Instance*)@plt>
    0x27e2088: mov    rbp,rbx
    0x27e208b: sub    rbp,0xffffffffffffff80
    0x27e208f: mov    rdi,rbp
    0x27e2092: mov    rsi,r14
    0x27e2095: mov    QWORD PTR [rsp+0x60],r15
    0x27e209a: call   1e6f820 <GameCore::Cache::Player::Techs::Techs(GameCore::Cache::Player::Instance*)@plt>
    0x27e209f: lea    r12,[rbx+0x198]
    0x27e20a6: mov    rdi,r12
    0x27e20a9: mov    rsi,r14
    0x27e20ac: mov    QWORD PTR [rsp+0x58],rbp
    0x27e20b1: call   1f70980 <GameCore::Cache::Player::Units::Units(GameCore::Cache::Player::Instance*)@plt>
    0x27e20b6: lea    r13,[rbx+0x1d8]
    0x27e20bd: mov    rdi,r13
    0x27e20c0: mov    rsi,r14
    0x27e20c3: mov    QWORD PTR [rsp+0x50],r12
    0x27e20c8: call   1e0ff10 <GameCore::Cache::Player::Culture::Culture(GameCore::Cache::Player::Instance*)@plt>
    0x27e20cd: lea    rdi,[rbx+0x338]
    0x27e20d4: mov    QWORD PTR [rsp+0x40],rdi
    0x27e20d9: mov    rsi,r14
    0x27e20dc: mov    QWORD PTR [rsp+0x48],r13
    0x27e20e1: call   1ebde50 <GameCore::Cache::Player::Diplomacy::Diplomacy(GameCore::Cache::Player::Instance*)@plt>
    0x27e20e6: lea    rdi,[rbx+0x1090]
    0x27e20ed: mov    QWORD PTR [rsp+0x38],rdi
    0x27e20f2: mov    rsi,r14
    0x27e20f5: call   1e90fc0 <GameCore::Cache::Player::Religion::Religion(GameCore::Cache::Player::Instance*)@plt>
    0x27e20fa: lea    rdi,[rbx+0x1128]
    0x27e2101: mov    QWORD PTR [rsp+0x30],rdi
    0x27e2106: mov    rsi,r14
    0x27e2109: call   1f8d820 <GameCore::Cache::Player::Resources::Resources(GameCore::Cache::Player::Instance*)@plt>
    0x27e210e: lea    rdi,[rbx+0x1220]
    0x27e2115: mov    QWORD PTR [rsp+0x28],rdi
    0x27e211a: mov    rsi,r14
    0x27e211d: call   1f62340 <GameCore::Cache::Player::Trade::Trade(GameCore::Cache::Player::Instance*)@plt>
    0x27e2122: lea    rdi,[rbx+0x1260]
    0x27e2129: mov    QWORD PTR [rsp+0x20],rdi
    0x27e212e: mov    rsi,r14
    0x27e2131: call   1f85f40 <GameCore::Cache::Player::Treasury::Treasury(GameCore::Cache::Player::Instance*)@plt>
    0x27e2136: lea    rdi,[rbx+0x1340]
    0x27e213d: mov    QWORD PTR [rsp+0x18],rdi
    0x27e2142: mov    rsi,r14
    0x27e2145: call   1fa6e10 <GameCore::Cache::Player::WMDs::WMDs(GameCore::Cache::Player::Instance*)@plt>
    0x27e214a: lea    rdi,[rbx+0x1360]
    0x27e2151: mov    QWORD PTR [rsp+0x10],rdi
    0x27e2156: mov    rsi,r14
    0x27e2159: call   1ecba90 <GameCore::Cache::Player::Improvements::Improvements(GameCore::Cache::Player::Instance*)@plt>
    0x27e215e: lea    rdi,[rbx+0x1380]
    0x27e2165: mov    QWORD PTR [rsp+0x8],rdi
    0x27e216a: mov    rsi,r14
    0x27e216d: call   1f45050 <GameCore::Cache::Player::Stats::Stats(GameCore::Cache::Player::Instance*)@plt>
    0x27e2172: lea    r12,[rbx+0x1418]
    0x27e2179: mov    rdi,r12
    0x27e217c: mov    rsi,r14
    0x27e217f: call   1e9d720 <GameCore::Cache::Player::GreatPeoplePoints::GreatPeoplePoints(GameCore::Cache::Player::Instance*)@plt>
    0x27e2184: lea    r15,[rbx+0x1450]
    0x27e218b: mov    rdi,r15
    0x27e218e: mov    rsi,r14
    0x27e2191: call   1f9b7c0 <GameCore::Cache::Player::Influence::Influence(GameCore::Cache::Player::Instance*)@plt>
    0x27e2196: lea    rdi,[rbx+0x15c8]
    0x27e219d: mov    rsi,r14
    0x27e21a0: call   1e63f00 <GameCore::Cache::AI::Diplomatic::Diplomatic(GameCore::Cache::Player::Instance*)@plt>
    0x27e21a5: lea    r13,[rbx+0x19d0]
    0x27e21ac: mov    rdi,r13
    0x27e21af: mov    rsi,r14
    0x27e21b2: call   1f463c0 <GameCore::Cache::AI::GrandStrategic::GrandStrategic(GameCore::Cache::Player::Instance*)@plt>
    0x27e21b7: lea    rbp,[rbx+0x1a68]
    0x27e21be: mov    rdi,rbp
    0x27e21c1: mov    rsi,r14
    0x27e21c4: call   1f6ffe0 <GameCore::Cache::AI::InfluenceMap::InfluenceMap(GameCore::Cache::Player::Instance*)@plt>
    0x27e21c9: lea    rdi,[rbx+0x1a88]
    0x27e21d0: mov    rsi,r14
    0x27e21d3: call   1f664b0 <GameCore::Cache::Player::Governors::Governors(GameCore::Cache::Player::Instance*)@plt>
    0x27e21d8: add    rsp,0x68
    0x27e21dc: pop    rbx
    0x27e21dd: pop    r12
    0x27e21df: pop    r13
    0x27e21e1: pop    r14
    0x27e21e3: pop    r15
    0x27e21e5: pop    rbp
    0x27e21e6: ret
    0x27e21e7: mov    r14,rax
    0x27e21ea: mov    rdi,rbp
    0x27e21ed: call   1f4daa0 <GameCore::Cache::AI::InfluenceMap::~InfluenceMap()@plt>
    0x27e21f2: jmp    27e21f7
    0x27e21f4: mov    r14,rax
    0x27e21f7: mov    rdi,r13
    0x27e21fa: call   1e65da0 <GameCore::Cache::AI::GrandStrategic::~GrandStrategic()@plt>
    0x27e21ff: jmp    27e225c
    0x27e2201: mov    r14,rax
    0x27e2204: jmp    27e2264
    0x27e2206: mov    r14,rax
    0x27e2209: jmp    27e226c
    0x27e220b: mov    r14,rax
    0x27e220e: jmp    27e2276
    0x27e2210: mov    r14,rax
    0x27e2213: jmp    27e2280
    0x27e2215: mov    r14,rax
    0x27e2218: jmp    27e228a
    0x27e221a: mov    r14,rax
    0x27e221d: jmp    27e2294
    0x27e221f: mov    r14,rax
    0x27e2222: jmp    27e229e
    0x27e2224: mov    r14,rax
    0x27e2227: jmp    27e22a8
    0x27e2229: mov    r14,rax
    0x27e222c: jmp    27e22b2
    0x27e2231: mov    r14,rax
    0x27e2234: jmp    27e22bc
    0x27e2239: mov    r14,rax
    0x27e223c: jmp    27e22c6
    0x27e2241: mov    r14,rax
    0x27e2244: jmp    27e22d0
    0x27e2249: mov    r14,rax
    0x27e224c: jmp    27e22da
    0x27e2251: mov    r14,rax
    0x27e2254: jmp    27e22e4
    0x27e2259: mov    r14,rax
    0x27e225c: mov    rdi,r15
    0x27e225f: call   1ef0b30 <GameCore::Cache::Player::Influence::~Influence()@plt>
    0x27e2264: mov    rdi,r12
    0x27e2267: call   1e675a0 <GameCore::Cache::Player::GreatPeoplePoints::~GreatPeoplePoints()@plt>
    0x27e226c: mov    rdi,QWORD PTR [rsp+0x8]
    0x27e2271: call   1ee9120 <GameCore::Cache::Player::Stats::~Stats()@plt>
    0x27e2276: mov    rdi,QWORD PTR [rsp+0x10]
    0x27e227b: call   1f83ba0 <GameCore::Cache::Player::Improvements::~Improvements()@plt>
    0x27e2280: mov    rdi,QWORD PTR [rsp+0x18]
    0x27e2285: call   1e90600 <GameCore::Cache::Player::WMDs::~WMDs()@plt>
    0x27e228a: mov    rdi,QWORD PTR [rsp+0x20]
    0x27e228f: call   1f17700 <GameCore::Cache::Player::Treasury::~Treasury()@plt>
    0x27e2294: mov    rdi,QWORD PTR [rsp+0x28]
    0x27e2299: call   1e6add0 <GameCore::Cache::Player::Trade::~Trade()@plt>
    0x27e229e: mov    rdi,QWORD PTR [rsp+0x30]
    0x27e22a3: call   1f19980 <GameCore::Cache::Player::Resources::~Resources()@plt>
    0x27e22a8: mov    rdi,QWORD PTR [rsp+0x38]
    0x27e22ad: call   1eb1b60 <GameCore::Cache::Player::Religion::~Religion()@plt>
    0x27e22b2: mov    rdi,QWORD PTR [rsp+0x40]
    0x27e22b7: call   1f1a8b0 <GameCore::Cache::Player::Diplomacy::~Diplomacy()@plt>
    0x27e22bc: mov    rdi,QWORD PTR [rsp+0x48]
    0x27e22c1: call   1e36520 <GameCore::Cache::Player::Culture::~Culture()@plt>
    0x27e22c6: mov    rdi,QWORD PTR [rsp+0x50]
    0x27e22cb: call   1efe240 <GameCore::Cache::Player::Units::~Units()@plt>
    0x27e22d0: mov    rdi,QWORD PTR [rsp+0x58]
    0x27e22d5: call   1fb3a50 <GameCore::Cache::Player::Techs::~Techs()@plt>
    0x27e22da: mov    rdi,QWORD PTR [rsp+0x60]
    0x27e22df: call   1f93530 <GameCore::Cache::Player::Districts::~Districts()@plt>
    0x27e22e4: mov    rdi,rbx
    0x27e22e7: call   1e271e0 <GameCore::Cache::Player::Cities::~Cities()@plt>
    0x27e22ec: mov    rdi,r14
    0x27e22ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27e2060);
}

// XP2 pending 0x27e33e0
InstanceValues::~InstanceValues() {
    /* XP2 assembly
    0x27e33e0: push   rbx
    0x27e33e1: mov    rbx,rdi
    0x27e33e4: lea    rdi,[rbx+0x1a88]
    0x27e33eb: call   1f0b380 <GameCore::Cache::Player::Governors::~Governors()@plt>
    0x27e33f0: lea    rdi,[rbx+0x1a68]
    0x27e33f7: call   1f4daa0 <GameCore::Cache::AI::InfluenceMap::~InfluenceMap()@plt>
    0x27e33fc: lea    rdi,[rbx+0x19d0]
    0x27e3403: call   1e65da0 <GameCore::Cache::AI::GrandStrategic::~GrandStrategic()@plt>
    0x27e3408: lea    rdi,[rbx+0x1450]
    0x27e340f: call   1ef0b30 <GameCore::Cache::Player::Influence::~Influence()@plt>
    0x27e3414: lea    rdi,[rbx+0x1418]
    0x27e341b: call   1e675a0 <GameCore::Cache::Player::GreatPeoplePoints::~GreatPeoplePoints()@plt>
    0x27e3420: lea    rdi,[rbx+0x1380]
    0x27e3427: call   1ee9120 <GameCore::Cache::Player::Stats::~Stats()@plt>
    0x27e342c: lea    rdi,[rbx+0x1360]
    0x27e3433: call   1f83ba0 <GameCore::Cache::Player::Improvements::~Improvements()@plt>
    0x27e3438: lea    rdi,[rbx+0x1340]
    0x27e343f: call   1e90600 <GameCore::Cache::Player::WMDs::~WMDs()@plt>
    0x27e3444: lea    rdi,[rbx+0x1260]
    0x27e344b: call   1f17700 <GameCore::Cache::Player::Treasury::~Treasury()@plt>
    0x27e3450: lea    rdi,[rbx+0x1220]
    0x27e3457: call   1e6add0 <GameCore::Cache::Player::Trade::~Trade()@plt>
    0x27e345c: lea    rdi,[rbx+0x1128]
    0x27e3463: call   1f19980 <GameCore::Cache::Player::Resources::~Resources()@plt>
    0x27e3468: lea    rdi,[rbx+0x1090]
    0x27e346f: call   1eb1b60 <GameCore::Cache::Player::Religion::~Religion()@plt>
    0x27e3474: lea    rdi,[rbx+0x338]
    0x27e347b: call   1f1a8b0 <GameCore::Cache::Player::Diplomacy::~Diplomacy()@plt>
    0x27e3480: lea    rdi,[rbx+0x1d8]
    0x27e3487: call   1e36520 <GameCore::Cache::Player::Culture::~Culture()@plt>
    0x27e348c: lea    rdi,[rbx+0x198]
    0x27e3493: call   1efe240 <GameCore::Cache::Player::Units::~Units()@plt>
    0x27e3498: mov    rdi,rbx
    0x27e349b: sub    rdi,0xffffffffffffff80
    0x27e349f: call   1fb3a50 <GameCore::Cache::Player::Techs::~Techs()@plt>
    0x27e34a4: lea    rdi,[rbx+0x40]
    0x27e34a8: call   1f93530 <GameCore::Cache::Player::Districts::~Districts()@plt>
    0x27e34ad: mov    rdi,rbx
    0x27e34b0: pop    rbx
    0x27e34b1: jmp    1e271e0 <GameCore::Cache::Player::Cities::~Cities()@plt>
    */
    xp2::unimplemented(0x27e33e0);
}

} // namespace GameCore::Cache::Player
