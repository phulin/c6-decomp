#include "GameCore/Exports/GameNationalParks.hpp"
#include "GameCore/NationalParkID.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88720
void GameNationalParks::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c88730
void* GameNationalParks::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c88740
GameNationalParks::GameNationalParks(GameCore::Game::NationalParks * pkGameNationalParks)
    : m_pkGameNationalParks(pkGameNationalParks), m_pkCacheGameNationalParks(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c88780
GameNationalParks::GameNationalParks(GameCore::Cache::Game::NationalParks * pkGameNationalParks)
    : m_pkGameNationalParks(nullptr), m_pkCacheGameNationalParks(pkGameNationalParks), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c887c0
GameNationalParks::~GameNationalParks() = default;

// Linux XP2 RVA 0x2c887d0
void * GameNationalParks::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameNationalParks1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameNationalParks1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c88830
void GameNationalParks::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c88840
unsigned int GameNationalParks::GetCount() const {
    /* XP2 assembly
    0x2c88840: mov    rax,QWORD PTR [rdi+0x8]
    0x2c88844: test   rax,rax
    0x2c88847: je     2c88851
    0x2c88849: mov    rdi,rax
    0x2c8884c: jmp    1e9f0f0 <GameCore::Game::NationalParks::GetCount() const@plt>
    0x2c88851: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c88855: test   rdi,rdi
    0x2c88858: je     2c8885f
    0x2c8885a: jmp    1f82e20 <GameCore::Cache::Game::NationalParks::GetCount() const@plt>
    0x2c8885f: xor    eax,eax
    0x2c88861: ret
    */
    xp2::unimplemented(0x2c88840);
}

// XP2 pending 0x2c88870
void GameNationalParks::GetAtIndex(unsigned int uiIndex, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const {
    /* XP2 assembly
    0x2c88870: push   rbx
    0x2c88871: mov    rbx,rdx
    0x2c88874: test   rbx,rbx
    0x2c88877: je     2c888be
    0x2c88879: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8887d: test   rax,rax
    0x2c88880: je     2c888a0
    0x2c88882: mov    rdi,rax
    0x2c88885: call   1ed1b60 <GameCore::Game::NationalParks::GetAtIndex(unsigned int) const@plt>
    0x2c8888a: test   rax,rax
    0x2c8888d: je     2c888be
    0x2c8888f: mov    edx,0x1
    0x2c88894: mov    rdi,rax
    0x2c88897: mov    rsi,rbx
    0x2c8889a: pop    rbx
    0x2c8889b: jmp    1f2a8c0 <GameCore::Cache::Game::NationalParks::Fill(GameCore::Game::ParkData const*, GameCore::GameNationalParks::Reflection::ParkData1&, bool)@plt>
    0x2c888a0: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c888a4: test   rdi,rdi
    0x2c888a7: je     2c888be
    0x2c888a9: call   1ec3220 <GameCore::Cache::Game::NationalParks::GetAtIndex(unsigned int) const@plt>
    0x2c888ae: test   rax,rax
    0x2c888b1: je     2c888be
    0x2c888b3: mov    rdi,rbx
    0x2c888b6: mov    rsi,rax
    0x2c888b9: call   1ea5c10 <GameCore::GameNationalParks::Reflection::ParkData1::operator=(GameCore::GameNationalParks::Reflection::ParkData1 const&)@plt>
    0x2c888be: pop    rbx
    0x2c888bf: ret
    */
    xp2::unimplemented(0x2c88870);
}

// XP2 pending 0x2c888c0
bool GameNationalParks::GetAtLocation(const GameCore::PlotCoord & kLocation, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const {
    /* XP2 assembly
    0x2c888c0: push   r15
    0x2c888c2: push   r14
    0x2c888c4: push   rbx
    0x2c888c5: sub    rsp,0x10
    0x2c888c9: mov    r14,rdx
    0x2c888cc: test   r14,r14
    0x2c888cf: je     2c8893c
    0x2c888d1: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c888d5: test   rbx,rbx
    0x2c888d8: je     2c88909
    0x2c888da: lea    r15,[rsp+0x8]
    0x2c888df: mov    rdi,r15
    0x2c888e2: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c888e7: mov    rdi,rbx
    0x2c888ea: mov    rsi,r15
    0x2c888ed: call   1e009b0 <GameCore::Game::NationalParks::GetAtLocation(GameCore::PlotCoord) const@plt>
    0x2c888f2: test   rax,rax
    0x2c888f5: je     2c8893c
    0x2c888f7: mov    edx,0x1
    0x2c888fc: mov    rdi,rax
    0x2c888ff: mov    rsi,r14
    0x2c88902: call   1f2a8c0 <GameCore::Cache::Game::NationalParks::Fill(GameCore::Game::ParkData const*, GameCore::GameNationalParks::Reflection::ParkData1&, bool)@plt>
    0x2c88907: jmp    2c88938
    0x2c88909: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c8890d: test   rbx,rbx
    0x2c88910: je     2c8893c
    0x2c88912: mov    r15,rsp
    0x2c88915: mov    rdi,r15
    0x2c88918: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c8891d: mov    rdi,rbx
    0x2c88920: mov    rsi,r15
    0x2c88923: call   1f4e1e0 <GameCore::Cache::Game::NationalParks::GetAtLocation(GameCore::PlotCoord) const@plt>
    0x2c88928: test   rax,rax
    0x2c8892b: je     2c8893c
    0x2c8892d: mov    rdi,r14
    0x2c88930: mov    rsi,rax
    0x2c88933: call   1ea5c10 <GameCore::GameNationalParks::Reflection::ParkData1::operator=(GameCore::GameNationalParks::Reflection::ParkData1 const&)@plt>
    0x2c88938: mov    al,0x1
    0x2c8893a: jmp    2c8893e
    0x2c8893c: xor    eax,eax
    0x2c8893e: add    rsp,0x10
    0x2c88942: pop    rbx
    0x2c88943: pop    r14
    0x2c88945: pop    r15
    0x2c88947: ret
    */
    xp2::unimplemented(0x2c888c0);
}

// XP2 pending 0x2c88950
bool GameNationalParks::FindParkID(GameCore::NationalParkID kID, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const {
    /* XP2 assembly
    0x2c88950: push   r15
    0x2c88952: push   r14
    0x2c88954: push   rbx
    0x2c88955: sub    rsp,0x10
    0x2c88959: mov    r14,rdx
    0x2c8895c: test   r14,r14
    0x2c8895f: je     2c889cc
    0x2c88961: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c88965: test   rbx,rbx
    0x2c88968: je     2c88999
    0x2c8896a: lea    r15,[rsp+0x8]
    0x2c8896f: mov    rdi,r15
    0x2c88972: call   1f1ba00 <GameCore::NationalParkID::NationalParkID(GameCore::NationalParkID const&)@plt>
    0x2c88977: mov    rdi,rbx
    0x2c8897a: mov    rsi,r15
    0x2c8897d: call   1ed4720 <GameCore::Game::NationalParks::FindParkID(GameCore::NationalParkID) const@plt>
    0x2c88982: test   rax,rax
    0x2c88985: je     2c889cc
    0x2c88987: mov    edx,0x1
    0x2c8898c: mov    rdi,rax
    0x2c8898f: mov    rsi,r14
    0x2c88992: call   1f2a8c0 <GameCore::Cache::Game::NationalParks::Fill(GameCore::Game::ParkData const*, GameCore::GameNationalParks::Reflection::ParkData1&, bool)@plt>
    0x2c88997: jmp    2c889c8
    0x2c88999: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c8899d: test   rbx,rbx
    0x2c889a0: je     2c889cc
    0x2c889a2: mov    r15,rsp
    0x2c889a5: mov    rdi,r15
    0x2c889a8: call   1f1ba00 <GameCore::NationalParkID::NationalParkID(GameCore::NationalParkID const&)@plt>
    0x2c889ad: mov    rdi,rbx
    0x2c889b0: mov    rsi,r15
    0x2c889b3: call   1eb8c70 <GameCore::Cache::Game::NationalParks::FindParkID(GameCore::NationalParkID) const@plt>
    0x2c889b8: test   rax,rax
    0x2c889bb: je     2c889cc
    0x2c889bd: mov    rdi,r14
    0x2c889c0: mov    rsi,rax
    0x2c889c3: call   1ea5c10 <GameCore::GameNationalParks::Reflection::ParkData1::operator=(GameCore::GameNationalParks::Reflection::ParkData1 const&)@plt>
    0x2c889c8: mov    al,0x1
    0x2c889ca: jmp    2c889ce
    0x2c889cc: xor    eax,eax
    0x2c889ce: add    rsp,0x10
    0x2c889d2: pop    rbx
    0x2c889d3: pop    r14
    0x2c889d5: pop    r15
    0x2c889d7: ret
    */
    xp2::unimplemented(0x2c88950);
}

// XP2 pending 0x2c889e0
bool GameNationalParks::HasParkAtLocation(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2c889e0: push   r14
    0x2c889e2: push   rbx
    0x2c889e3: sub    rsp,0x18
    0x2c889e7: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c889eb: test   rbx,rbx
    0x2c889ee: je     2c88a0a
    0x2c889f0: lea    r14,[rsp+0x10]
    0x2c889f5: mov    rdi,r14
    0x2c889f8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c889fd: mov    rdi,rbx
    0x2c88a00: mov    rsi,r14
    0x2c88a03: call   1e009b0 <GameCore::Game::NationalParks::GetAtLocation(GameCore::PlotCoord) const@plt>
    0x2c88a08: jmp    2c88a2b
    0x2c88a0a: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c88a0e: test   rbx,rbx
    0x2c88a11: je     2c88a39
    0x2c88a13: lea    r14,[rsp+0x8]
    0x2c88a18: mov    rdi,r14
    0x2c88a1b: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c88a20: mov    rdi,rbx
    0x2c88a23: mov    rsi,r14
    0x2c88a26: call   1f4e1e0 <GameCore::Cache::Game::NationalParks::GetAtLocation(GameCore::PlotCoord) const@plt>
    0x2c88a2b: test   rax,rax
    0x2c88a2e: setne  al
    0x2c88a31: add    rsp,0x18
    0x2c88a35: pop    rbx
    0x2c88a36: pop    r14
    0x2c88a38: ret
    0x2c88a39: xor    eax,eax
    0x2c88a3b: jmp    2c88a31
    */
    xp2::unimplemented(0x2c889e0);
}

// Linux XP2 RVA 0x2c88a80
unsigned int GameNationalParks::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c88a90
unsigned int GameNationalParks::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
