#include "AutoVariableString.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GovernorPromotionAnalysis.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/NameManager.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2116940
void GovernorPromotionAnalysis::Initialize(
    GameCore::GovernorPromotionTypes promotion,
    const GameCore::Player::Instance* player) {
    m_player = player;
    m_promotion = promotion;
    m_forGovernors.clear();

    const auto& governorDefinitions = GameCore::Definitions::GetGovernorDefinitions();
    const auto& kPlayerGovernors = GameCore::Player::Governors::Get(player);
    for (auto* governor : governorDefinitions) {
        if (kPlayerGovernors.CanEverEarnPromotion(
                static_cast<GameCore::GovernorTypes>(governor->GetCollectionIndex()), promotion)) {
            m_forGovernors.push_back(
                static_cast<GameCore::GovernorTypes>(governor->GetCollectionIndex()));
        }
    }
}

// Linux XP2 RVA 0x21169f0
void GovernorPromotionAnalysis::Evaluate() {
    if (m_promotion == GovernorPromotionTypes(-1)) return;
    const FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const auto& modifiers = Context::Globals::GetGame()->GetGlobalAi().GetGovernorPromotionModifierAnalyzers();
    m_value = std::max(ValueManager::Value(m_promotion, discount, 0, 100, *m_player,
                                           &modifiers[static_cast<int>(m_promotion)]), FixedPoint(10));
}

// Linux XP2 RVA 0x2118030
bool GovernorPromotionAnalysis::HasGovernor(GameCore::GovernorTypes eGovernor) const {
    auto begin = m_forGovernors.begin();
    const auto end = m_forGovernors.end();
    if (begin == end) return false;
    do {
        if (*begin == eGovernor) return true;
        ++begin;
    } while (begin != end);
    return false;
}

// Linux XP2 RVA 0x2119370
GameCore::FixedPoint GovernorPromotionAnalysis::Value() const {
    return m_value;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21168f0
GovernorPromotionAnalysis::GovernorPromotionAnalysis()
    : m_player(nullptr),
      m_promotion(static_cast<GameCore::GovernorPromotionTypes>(-1)),
      m_forGovernors(),
      m_value(0) {}

// Linux XP2 RVA 0x2116210
AutoVariableString GovernorPromotionAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Gov Promotion Analysis %d value %d", m_promotion, m_value.AsInt());
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21161c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GovernorPromotionAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
