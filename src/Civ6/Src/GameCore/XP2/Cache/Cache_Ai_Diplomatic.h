#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerDiplomacy::EventStream { class Entry; }
namespace GameCore::Diplomacy::Deal::Item { class Instance; }
namespace Localization { class String; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_AiDiplomatic_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::AI {

class Diplomatic {
public:
    struct Values;
    struct Values {
        GameCore::AiDiplomatic::Reflection::Variants1 m_kVariants;
    };
protected:
    GameCore::Cache::Player::Instance * m_pkParent;
    GameCore::Cache::AI::Diplomatic::Values m_kValues;
public:
    // XP2 declaration 0x2706050
    Diplomatic(GameCore::Cache::Player::Instance * pkParent);
    ~Diplomatic() = default;
    // XP2 declaration 0x2706060
    void Initialize(const GameCore::AI::Diplomatic * pkDiplomaticAI, bool bInitializeChildObjects);
    // XP2 declaration 0x27060b0
    void Uninitialize();
    // XP2 declaration 0x2706070
    void Update(const GameCore::AI::Diplomatic * pkDiplomaticAI, bool bUpdateChildObjects);
    // XP2 declaration 0x27061b0
    void Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27060c0
    static void Fill(const GameCore::AI::Diplomatic * pkDiplomaticAI, GameCore::Cache::AI::Diplomatic::Values & kValues);
    static void Check(const GameCore::AI::Diplomatic *, const GameCore::Cache::AI::Diplomatic::Values &);
    // XP2 declaration 0x27061d0
    int GetDiplomaticStateIndex(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27061f0
    int GetDiplomaticScore(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2706210
    std::vector<std::pair<FixedPointT<8>, Localization::String>, std::allocator<std::pair<FixedPointT<8>, Localization::String> > > GetDiplomaticModifiers(GameCore::PlayerTypes player) const;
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
};

} // namespace GameCore::Cache::AI
