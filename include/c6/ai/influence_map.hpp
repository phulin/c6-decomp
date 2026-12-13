#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::InfluenceMap
namespace GameCore::AI {
class InfluenceMap {
public:
    // XP2 declaration 0x2140eb0
    InfluenceMap();
    // XP2 declaration 0x2140fe0
    ~InfluenceMap();
    // XP2 declaration 0x21410c0
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x2141060
    void Uninitialize();
    // XP2 declaration 0x2141230
    void UpdateInfluenceMap();
    // XP2 declaration 0x2141d50
    uint NumCells() const;
    // XP2 declaration 0x2141d60
    int GetInfluence(int index) const;
    // XP2 declaration 0x2141db0
    int GetInfluence(const GameCore::PlotCoord & plot) const;
    // XP2 declaration 0x2141de0
    int GetReligiousInfluence(int index) const;
private:
    using LocationVector = Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> >;
public:
    // XP2 declaration 0x2141e30
    const GameCore::Map::Plot::Instance * GetSafestMovePlotFor(GameCore::Unit::Instance * unit, GameCore::FixedPoint range, const GameCore::AI::InfluenceMap::LocationVector * excludedPlots, bool canSwap, GameCore::PlotCoord goal, int needMovesLeft) const;
    // XP2 declaration 0x2708950
    const short * front() const;
private:
    static const int CITY_INFLUENCE_VALUE = 5;
    // XP2 declaration 0x21411b0
    void Allocate();
    // XP2 declaration 0x2141bf0
    bool ShouldIgnorePlayer(const GameCore::Player::Instance & player) const;
    // XP2 declaration 0x2141c10
    bool ShouldIgnoreUnit(const GameCore::Unit::Instance & unit) const;
    // XP2 declaration 0x2142490
    bool ShouldIgnoreCity(const GameCore::City::Instance & city) const;
    // XP2 declaration 0x2141c80
    bool ShouldIgnoreDistrict(const GameCore::District::Instance & district) const;
    FAutoArchiveClassContainer<GameCore::AI::InfluenceMap> m_syncArchive;  // offset 0x0
    GameCore::Player::Instance * m_player;  // offset 0x98
    GameCore::Message::Handle m_unitDiedHandle;  // offset 0xa0
    FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::InfluenceMap> m_influence;  // offset 0xb0
    FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::InfluenceMap> m_religiousInfluence;  // offset 0xd8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitInfluenceJob
namespace GameCore::AI {
class UnitInfluenceJob : public Platform::Job {
public:
    // XP2 declaration 0x21434a0
    virtual ~UnitInfluenceJob();  // virtual slot 0
    // XP2 declaration 0x2145220
    UnitInfluenceJob(GameCore::AI::UnitInfluenceJob &&);
    // XP2 declaration 0x2142af0
    UnitInfluenceJob();
    // XP2 declaration 0x2142b20
    void Intialize(GameCore::PlayerTypes eForPlayer, GameCore::AI::UnitVector * paUnits, GameCore::AI::AvailableUnitsVector * paAvailableUnits, GameCore::AI::InfluenceVector * paInfluence, GameCore::AI::InfluenceVector * paReligiousInfluence, Platform::CriticalSection * pkInfluenceLock);
    // XP2 declaration 0x21434c0
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
    // XP2 declaration 0x2142b40
    void ExecuteIndex(uint uiIndex);
private:
    GameCore::PlayerTypes m_eForPlayer;  // offset 0x28
    GameCore::AI::UnitVector * m_paUnits;  // offset 0x30
    GameCore::AI::AvailableUnitsVector * m_paAvailableUnits;  // offset 0x38
    GameCore::AI::InfluenceVector * m_paInfluence;  // offset 0x40
    GameCore::AI::InfluenceVector * m_paReligiousInfluence;  // offset 0x48
    Platform::CriticalSection * m_pkInfluenceLock;  // offset 0x50
};
}
#endif // XP2 scaffold
