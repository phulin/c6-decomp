#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Techs
namespace GameCore::Cache::Player {
class Techs {
private:
    using ResearchQueue = Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1, 0> >;
    using BoolArray = Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >;
    using FixedPointArray = Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >;
    struct Values;
public:
    // XP2 declaration 0x27ec5d0
    Techs(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27ec600
    ~Techs();
    // XP2 declaration 0x27ec620
    void Initialize(const GameCore::Player::Techs * pkTechs, bool bInitailizeChildObjects);
    // XP2 declaration 0x27ec6a0
    void Uninitialize();
    // XP2 declaration 0x27ec630
    void Update(const GameCore::Player::Techs * pkTechs, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27ec9d0
    void Update(const GameCore::Cache::PlayerTechs::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27a8be0
    GameCore::FixedPoint GetScienceYield() const;
    // XP2 declaration 0x27eca90
    std::__1::string GetScienceYieldToolTip() const;
    // XP2 declaration 0x27ecae0
    bool IsResearchingTech(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8d50
    GameCore::TechTypes GetResearchingTech() const;
    // XP2 declaration 0x27ecb10
    int GetResearchCost(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8e50
    GameCore::FixedPoint GetResearchProgress(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8b30
    int GetTurnsLeft() const;
    // XP2 declaration 0x27ecb40
    int GetTurnsLeft(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27ecb70
    bool CanResearch(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8b00
    const GameCore::Cache::Player::Techs::ResearchQueue & GetResearchQueue() const;
    // XP2 declaration 0x27a8b40
    bool HasTech(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8f20
    bool IsTechRevealed(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8ea0
    bool HasBoostBeenTriggered(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8ee0
    bool CanTriggerBoost(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27ec760
    static void Fill(const GameCore::Player::Techs * pkTechs, GameCore::Cache::Player::Techs::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x27ec6b0
    static void Check(const GameCore::Player::Techs * pkTechs, const GameCore::Cache::Player::Techs::Values & kValues);
    // XP2 declaration 0x27ecab0
    static void Fill(const GameCore::Player::Techs * pkTechs, GameCore::PlayerTechs::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x27ec950
    static void GetTurnsLeftForTechs(const GameCore::Player::Techs * pkTechs, std::__1::vector<int, std::__1::allocator<int> > & rTurnsLeftForTech, GameCore::FixedPoint xScienceYield);
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // offset 0x0
    GameCore::Cache::Player::Techs::Values m_kValues;  // offset 0x8
    std::__1::vector<int, std::__1::allocator<int> > m_TurnsLeftForTech;  // offset 0x100
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Techs::Values
namespace GameCore::Cache::Player {
struct Techs::Values {
public:
    // XP2 declaration 0x27ecba0
    Values();
    // XP2 declaration 0x27ecca0
    ~Values();
    GameCore::Cache::Player::Techs::BoolArray m_abHasTech;  // offset 0x0
    GameCore::Cache::Player::Techs::BoolArray m_abTechRevealed;  // offset 0x18
    GameCore::Cache::Player::Techs::BoolArray m_abBoostTriggered;  // offset 0x30
    GameCore::Cache::Player::Techs::BoolArray m_abCanTriggerBoost;  // offset 0x48
    GameCore::Cache::Player::Techs::FixedPointArray m_axResearchProgress;  // offset 0x60
    GameCore::Cache::Player::Techs::ResearchQueue m_kResearchQueue;  // offset 0x78
    GameAttribute m_ScienceYield;  // offset 0x90
    GameCore::PlayerTechs::Reflection::Variants1 m_kVariants;  // offset 0xf0
};
}
#endif // XP2 scaffold
