#pragma once

#include "xp2/types.hpp"
#include "Types/Vector.hpp"
#include "c6/fixed_point.hpp"
#include "GameCore/PlayerTechs/Reflection/Variants1.hpp"

#include <string>
#include <vector>

namespace GameCore::Cache::Player {

class Techs {
public:
    using BoolArray = Types::Vector<bool, Types::LinearAlloc::Default<1, 0>>;
    using FixedPointArray = Types::Vector<c6::FixedPointT<8>, Types::LinearAlloc::Default<1, 0>>;
    using ResearchQueue = Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1, 0>>;

    class Values {
    public:
        // XP2 declaration 0x27ecba0
        Values();
        // XP2 declaration 0x27ecca0
        ~Values();
        BoolArray m_abHasTech;  // 0x0
        BoolArray m_abTechRevealed;  // 0x18
        BoolArray m_abBoostTriggered;  // 0x30
        BoolArray m_abCanTriggerBoost;  // 0x48
        FixedPointArray m_axResearchProgress;  // 0x60
        ResearchQueue m_kResearchQueue;  // 0x78
        xp2::Type<"GameAttribute"> m_ScienceYield;  // 0x90
        GameCore::PlayerTechs::Reflection::Variants1 m_kVariants;  // 0xf0
    };

    // XP2 declaration 0x27a8b00
    // DWARF: const GameCore::Cache::Player::Techs::ResearchQueue & GetResearchQueue() const;
    const ResearchQueue & GetResearchQueue() const;
    int GetTurnsLeft() const;
    // XP2 declaration 0x27a8b40
    bool HasTech(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8be0
    GameCore::FixedPoint GetScienceYield() const;
    GameCore::TechTypes GetResearchingTech() const;
    // XP2 declaration 0x27a8e50
    GameCore::FixedPoint GetResearchProgress(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8ea0
    bool HasBoostBeenTriggered(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8ee0
    bool CanTriggerBoost(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8f20
    bool IsTechRevealed(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27ec5d0
    Techs(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27ec600
    ~Techs();
    // XP2 declaration 0x27ec620
    void Initialize(const GameCore::Player::Techs * pkTechs, bool bInitailizeChildObjects);
    // XP2 declaration 0x27ec630
    void Update(const GameCore::Player::Techs * pkTechs, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27ec6a0
    void Uninitialize();
    // XP2 declaration 0x27ec6b0
    // DWARF: static void Check(const GameCore::Player::Techs * pkTechs, const GameCore::Cache::Player::Techs::Values & kValues);
    static void Check(const GameCore::Player::Techs * pkTechs, const Values & kValues);
    // XP2 declaration 0x27ec760
    // DWARF: static void Fill(const GameCore::Player::Techs * pkTechs, GameCore::Cache::Player::Techs::Values & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Player::Techs * pkTechs, Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x27ec950
    // DWARF: static void GetTurnsLeftForTechs(const GameCore::Player::Techs * pkTechs, std::__1::vector<int, std::__1::allocator<int> > & rTurnsLeftForTech, GameCore::FixedPoint xScienceYield);
    static void GetTurnsLeftForTechs(const GameCore::Player::Techs * pkTechs, std::vector<int> & rTurnsLeftForTech, GameCore::FixedPoint xScienceYield);
    // XP2 declaration 0x27ec9d0
    void Update(const GameCore::Cache::PlayerTechs::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27eca90
    // DWARF: std::__1::string GetScienceYieldToolTip() const;
    std::string GetScienceYieldToolTip() const;
    // XP2 declaration 0x27ecab0
    static void Fill(const GameCore::Player::Techs * pkTechs, GameCore::PlayerTechs::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x27ecae0
    bool IsResearchingTech(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27ecb10
    int GetResearchCost(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27ecb40
    int GetTurnsLeft(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27ecb70
    bool CanResearch(GameCore::TechTypes eTech) const;
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // 0x0
    Values m_kValues;  // 0x8
    std::vector<int> m_TurnsLeftForTech;  // 0x100
};


} // namespace GameCore::Cache::Player
