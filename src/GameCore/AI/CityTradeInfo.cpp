#include "GameCore/AI/CityTradeInfo.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fffbe0
void CityTradeInfo::Clear() {
    m_kFromCity.Reset();
    m_kToCity.Reset();

    m_kTradeYieldValuesForOriginCity.clear();
    const auto originCount = Definitions::GetYieldDefinitions().GetCount();
    m_kTradeYieldValuesForOriginCity.resize(originCount, FixedPointT<8>{0});
    m_kTradeYieldValuesForDestinationCity.clear();
    const auto destinationCount = Definitions::GetYieldDefinitions().GetCount();
    m_kTradeYieldValuesForDestinationCity.resize(destinationCount, FixedPointT<8>{0});

    m_eBestYieldForOriginCity = YieldTypes{-1};
    m_eBestYieldForDestinationCity = YieldTypes{-1};
    m_xTotalValue = 0;
}

// Linux XP2 RVA 0x20038b0
CityTradeInfo::CityTradeInfo() {
    Clear();
}

// Linux XP2 RVA 0x2003920
CityTradeInfo::~CityTradeInfo() = default;

// Linux XP2 RVA 0x2003a70
GameCore::AI::CityTradeInfo & CityTradeInfo::operator=(GameCore::AI::CityTradeInfo &&) = default;

// XP2 pending 0x21b1330
GameCore::AI::CityTradeInfo & CityTradeInfo::operator=(const GameCore::AI::CityTradeInfo &) {
    /* XP2 assembly
    0x21b1330: push   r14
    0x21b1332: push   rbx
    0x21b1333: push   rax
    0x21b1334: mov    rbx,rsi
    0x21b1337: mov    r14,rdi
    0x21b133a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x21b133f: lea    rdi,[r14+0x8]
    0x21b1343: lea    rsi,[rbx+0x8]
    0x21b1347: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x21b134c: lea    rdi,[r14+0x10]
    0x21b1350: lea    rsi,[rbx+0x10]
    0x21b1354: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x21b1359: lea    rdi,[r14+0x30]
    0x21b135d: lea    rsi,[rbx+0x30]
    0x21b1361: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x21b1366: mov    rax,QWORD PTR [rbx+0x50]
    0x21b136a: mov    QWORD PTR [r14+0x50],rax
    0x21b136e: lea    rdi,[r14+0x58]
    0x21b1372: add    rbx,0x58
    0x21b1376: mov    rsi,rbx
    0x21b1379: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21b137e: mov    rax,r14
    0x21b1381: add    rsp,0x8
    0x21b1385: pop    rbx
    0x21b1386: pop    r14
    0x21b1388: ret
    */
    xp2::unimplemented(0x21b1330);
}

} // namespace GameCore::AI
