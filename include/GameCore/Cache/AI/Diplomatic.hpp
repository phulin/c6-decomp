#pragma once

#include "Localization/String.hpp"
#include "c6/fixed_point.hpp"

#include "xp2/types.hpp"
#include "GameCore/AiDiplomatic/Reflection/Variants1.hpp"

namespace GameCore::Cache::AI {

class Diplomatic {
public:
    struct Values {
        GameCore::AiDiplomatic::Reflection::Variants1 m_kVariants;
    };

    Diplomatic(GameCore::Cache::Player::Instance * pkParent);
    // XP2 declaration 0x2706060
    void Initialize(const GameCore::AI::Diplomatic * pkDiplomaticAI, bool bInitializeChildObjects);
    // XP2 declaration 0x2706070
    void Update(const GameCore::AI::Diplomatic * pkDiplomaticAI, bool bUpdateChildObjects);
    void Uninitialize();
    // XP2 declaration 0x27060c0
    // DWARF: static void Fill(const GameCore::AI::Diplomatic * pkDiplomaticAI, GameCore::Cache::AI::Diplomatic::Values & kValues);
    static void Fill(const GameCore::AI::Diplomatic * pkDiplomaticAI, Values & kValues);
    void Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    int GetDiplomaticStateIndex(GameCore::PlayerTypes ePlayer) const;
    int GetDiplomaticScore(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2706210
    // DWARF: std::__1::vector<std::__1::pair<FixedPointT<8>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8>, Localization::String> > > GetDiplomaticModifiers(GameCore::PlayerTypes player) const;
    std::vector<std::pair<c6::FixedPointT<8>, Localization::String>> GetDiplomaticModifiers(GameCore::PlayerTypes player) const;
    GameCore::AI::DiplomaticThreat GetThreatFrom(GameCore::PlayerTypes ePlayer) const;
    GameCore::AI::DiplomaticTrust GetTrustFrom(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27062c0
    const char * GetThreatString(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2706300
    const char * GetTrustString(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2706340
    GameCore::AI::TradeItemDesirability GetDealItemDesirability(const GameCore::Diplomacy::Deal::Item::Instance & dealItem) const;
private:
    GameCore::Cache::Player::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::AI
