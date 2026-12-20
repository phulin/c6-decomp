#include "GameCore/City/Trade.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Trade/Route.hpp"

// Linux XP2 RVA 0x28c87e0
int GameCore::City::Trade::GetNumForeignRoutesPassingThrough() const {
    return m_iNumForeignRoutesPassingThrough;
}

namespace GameCore::City {

// Linux XP2 RVA 0x28c79d0
Trade::Trade() { m_vbConstructedTradingPosts.resize(64); }

// Linux XP2 RVA 0x28c8830
void Trade::ChangeNumForeignRoutesPassingThrough(int delta) {
    m_iNumForeignRoutesPassingThrough = std::max(0, static_cast<int>(static_cast<unsigned>(m_iNumForeignRoutesPassingThrough) + delta));
}

// Linux XP2 RVA 0x28c8b10
const GameCore::City::Instance & Trade::GetCity() const { return *m_pCity; }

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x28c7c20
Trade::~Trade() = default;

} // namespace GameCore::City
