#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::UnitEfficiencyInfo
namespace GameCore::AI {
struct UnitEfficiencyInfo {
public:
    // XP2 declaration 0x1ff8680
    ~UnitEfficiencyInfo();
    // XP2 declaration 0x1ffb0c0
    UnitEfficiencyInfo(GameCore::AI::UnitEfficiencyInfo &&);
    // XP2 declaration 0x2134660
    UnitEfficiencyInfo(const GameCore::AI::UnitEfficiencyInfo &);
    // XP2 declaration 0x21c2090
    GameCore::AI::UnitEfficiencyInfo & operator=(GameCore::AI::UnitEfficiencyInfo &&);
    // XP2 declaration 0x21c2b10
    GameCore::AI::UnitEfficiencyInfo & operator=(const GameCore::AI::UnitEfficiencyInfo &);
    GameCore::UnitTypes UnitType;  // offset 0x0
    int MaxDamage;  // offset 0x4
    bool IsObsolete;  // offset 0x8
    bool IsRanged;  // offset 0x9
    bool IsNaval;  // offset 0xa
    bool HasZoneOfControl;  // offset 0xb
    bool CivUnique;  // offset 0xc
    bool ExcludeFromEfficiencyCalculation;  // offset 0xd
    bool CanBuild;  // offset 0xe
    int Speed;  // offset 0x10
    int Range;  // offset 0x14
    int MainCombatStrength;  // offset 0x18
    int Defense;  // offset 0x1c
    int NumInUse;  // offset 0x20
    GameCore::ResourceTypes MaintenainceResource;  // offset 0x24
    int NumResourceNeeded;  // offset 0x28
    GameCore::FixedPoint EfficiencyAgainstAllEnemies;  // offset 0x2c
    GameCore::FixedPoint EfficiencyAgainstEveryone;  // offset 0x30
    Types::InlineVector<GameCore::FixedPoint, MAX_PLAYERS> EfficiencyAgainstPlayer;  // offset 0x38
    GameCore::FixedPoint RawEfficiency;  // offset 0x160
    // XP2 declaration 0x1ffb550
    UnitEfficiencyInfo();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitEfficiencyManager
namespace GameCore::AI {
class UnitEfficiencyManager : private Platform::Job {
public:
    // XP2 declaration 0x21bcda0
    UnitEfficiencyManager();
    // XP2 declaration 0x21bcdd0
    // XP2 declaration 0x21bce40
    virtual ~UnitEfficiencyManager();  // virtual slot 0
    // XP2 declaration 0x21bce60
    void Initialize();
    // XP2 declaration 0x21bcdf0
    void Uninitialize();
    // XP2 declaration 0x21bcfe0
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
    // XP2 declaration 0x21bde50
    GameCore::FixedPoint GetEfficiency(GameCore::UnitTypes aggressor, GameCore::UnitTypes defender) const;
    // XP2 declaration 0x21bde70
    bool HasAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) const;
private:
    // XP2 declaration 0x21bcff0
    void CalculateEfficiencies();
    static const int AI_UNIT_EFFICIENCIES = 2110226293;
    uint m_numUnitTypes;  // offset 0x28
    GameCore::FixedPoint * m_efficiencies;  // offset 0x30
    using UnitAiTypeTracker = Types::DynamicBitField<int>;
    GameCore::AI::UnitEfficiencyManager::UnitAiTypeTracker * m_aiTypes;  // offset 0x38
    int32 * m_aiTypesMem;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitProduction
namespace GameCore::AI {
class UnitProduction {
public:
    // XP2 declaration 0x2134550
    GameCore::AI::UnitProduction & operator=(const GameCore::AI::UnitProduction &);
    // XP2 declaration 0x21bde90
    UnitProduction();
    // XP2 declaration 0x21bdec0
    ~UnitProduction();
    // XP2 declaration 0x21bdee0
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x21bdef0
    void Uninitialize();
    // XP2 declaration 0x21bdf00
    void CalculateBestUnits();
    // XP2 declaration 0x21bee70
    void Reset();
    // XP2 declaration 0x21bee80
    bool IsReady() const;
    // No separate body
    bool HasTargets() const;
    // XP2 declaration 0x21bf5b0
    GameCore::UnitTypes GetBestUnitWith(GameCore::UnitAITypes unitType) const;
    // XP2 declaration 0x21bfb80
    GameCore::UnitTypes GetBestUnitWith(GameCore::UnitAITypes unitType1, GameCore::UnitAITypes unitType2) const;
    // XP2 declaration 0x21beea0
    GameCore::UnitTypes GetBestUnitWith(Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash, GameCore::PlayerTypes enemy) const;
    // XP2 declaration 0x21bfd00
    bool HasUnitTagHashes(GameCore::UnitTypes unit, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash);
    // XP2 declaration 0x21bf500
    GameCore::UnitTypes GetBestUnitWith(uint unitTagHash) const;
    // XP2 declaration 0x21bf7b0
    bool IsUnitOfConcern(GameCore::UnitTypes unit, bool ignoreObsoleteUnits) const;
    // XP2 declaration 0x21bf840
    bool IsObsoleteUnitOfConcern(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x21bf8c0
    GameCore::FixedPoint GetUnitEfficiencyAgainstEnemy(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x21bf970
    GameCore::FixedPoint GetUnitEfficiency(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x21bfa20
    void CalculateBestUnitsInCity(const GameCore::City::Instance * city, GameCore::AI::EfficiencyInfoList & efficiencies) const;
private:
    using iterator = Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1, 0> >::const_iterator;
public:
    // No separate body
    GameCore::AI::UnitProduction::iterator begin();
    // XP2 declaration 0x20dfff0
    GameCore::AI::UnitProduction::const_iterator begin() const;
    // No separate body
    GameCore::AI::UnitProduction::iterator end();
    // XP2 declaration 0x20e0000
    GameCore::AI::UnitProduction::const_iterator end() const;
    // No separate body
    unsigned int size() const;
    // XP2 declaration 0x21bfc80
    static GameCore::UnitAITypes DefaultUnitAi(GameCore::UnitTypes unit);
    // XP2 declaration 0x21bf4a0
    static bool HasUnitAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType);
protected:
    // XP2 declaration 0x21c0030
    virtual void Init(int numFlavors);  // virtual slot 0
private:
    GameCore::Player::Instance * m_player;  // offset 0x8
    GameCore::AI::EfficiencyInfoList m_offenseUnits;  // offset 0x10
    bool m_hasTargets;  // offset 0x28
    // XP2 declaration 0x21bedf0
    static bool OffenseSort(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b);
    // XP2 declaration 0x21c0040
    static bool OffenseSortAgainst(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b, GameCore::PlayerTypes enemy);
    // XP2 declaration 0x21c0120
    static bool DefenseSort(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b);
};
}
#endif // XP2 scaffold
