#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::AI::Diplomatic
namespace GameCore::Cache::AI {
class Diplomatic {
public:
    // XP2 declaration 0x2706050
    Diplomatic(GameCore::Cache::Player::Instance * pkParent);
    // No separate body
    ~Diplomatic();
    // XP2 declaration 0x2706060
    void Initialize(const GameCore::AI::Diplomatic * pkDiplomaticAI, bool bInitializeChildObjects);
    // XP2 declaration 0x27060b0
    void Uninitialize();
    // XP2 declaration 0x2706070
    void Update(const GameCore::AI::Diplomatic * pkDiplomaticAI, bool bUpdateChildObjects);
    // XP2 declaration 0x27061b0
    void Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool bUpdateChildObjects);
private:
    struct Values;
public:
    // XP2 declaration 0x27060c0
    static void Fill(const GameCore::AI::Diplomatic * pkDiplomaticAI, GameCore::Cache::AI::Diplomatic::Values & kValues);
    // No separate body
    static void Check(const GameCore::AI::Diplomatic *, const GameCore::Cache::AI::Diplomatic::Values &);
    // XP2 declaration 0x27061d0
    int GetDiplomaticStateIndex(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27061f0
    int GetDiplomaticScore(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2706210
    std::__1::vector<std::__1::pair<FixedPointT<8>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8>, Localization::String> > > GetDiplomaticModifiers(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2706280
    GameCore::AI::DiplomaticThreat GetThreatFrom(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27062a0
    GameCore::AI::DiplomaticTrust GetTrustFrom(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27062c0
    const char * GetThreatString(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2706300
    const char * GetTrustString(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2706340
    GameCore::AI::TradeItemDesirability GetDealItemDesirability(const GameCore::Diplomacy::Deal::Item::Instance & dealItem) const;
protected:
    GameCore::Cache::Player::Instance * m_pkParent;  // offset 0x0
    GameCore::Cache::AI::Diplomatic::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::AI::Diplomatic::Values
namespace GameCore::Cache::AI {
struct Diplomatic::Values {
public:
    GameCore::AiDiplomatic::Reflection::Variants1 m_kVariants;  // offset 0x0
};
}
#endif // XP2 scaffold
