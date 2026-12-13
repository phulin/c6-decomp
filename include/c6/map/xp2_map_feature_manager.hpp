#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::Feature::Eruption
namespace GameCore::Map::Feature {
struct Eruption {
public:
    int m_iTurn;  // offset 0x0
    int m_iDuration;  // offset 0x4
    GameCore::RandomEventSeverityTypes m_eSeverity;  // offset 0x8
    // XP2 declaration 0x2dd9750
    Eruption();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Feature::ExtraYield
namespace GameCore::Map::Feature {
struct ExtraYield {
public:
    GameCore::YieldTypes m_eYield;  // offset 0x0
    int m_iAmount;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Feature::FeatureYields
namespace GameCore::Map::Feature {
class FeatureYields {
public:
    // XP2 declaration 0x2de1480
    ~FeatureYields();
    // XP2 declaration 0x2de18c0
    FeatureYields(GameCore::Map::Feature::FeatureYields &&);
    // XP2 declaration 0x2de1b30
    FeatureYields();
    // XP2 declaration 0x2de1c80
    GameCore::Map::Feature::FeatureYields & operator=(GameCore::Map::Feature::FeatureYields &&);
    // XP2 declaration 0x2dd9890
    AutoVariableString toString() const;
    int m_iPlotIndex;  // offset 0x0
    GameCore::Map::Feature::ExtraYieldList m_aExtraYields;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Feature::IManager
namespace GameCore::Map::Feature {
class IManager {
public:
    // XP2 declaration 0x28150b0
    IManager();
    // No separate body
    virtual bool IsVolcano(int) const = 0;  // virtual slot 0
    // No separate body
    virtual uint GetNumVolcanoes() const = 0;  // virtual slot 1
    // No separate body
    virtual uint GetNumNaturalWonderVolcanoes() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::NamedVolcanoTypes GetVolcanoTypeAtIndex(uint) const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::NamedVolcanoTypes GetVolcanoType(int) const = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::Map::Feature::NamedVolcanoTypesVector GetVolcanosEffecting(int) const = 0;  // virtual slot 5
    // No separate body
    virtual Localization::String GetVolcanoName(int) const = 0;  // virtual slot 6
    // No separate body
    virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes) const = 0;  // virtual slot 7
    // No separate body
    virtual GameCore::PlotCoord GetVolcanoLocation(GameCore::NamedVolcanoTypes) const = 0;  // virtual slot 8
    // No separate body
    virtual const GameCore::Map::Feature::IVolcano * GetVolcanoAt(int) const = 0;  // virtual slot 9
    // No separate body
    virtual int GetPercentVolcanoesActive() const = 0;  // virtual slot 10
    // No separate body
    virtual int GetNumActiveVolcanoes() const = 0;  // virtual slot 11
    // No separate body
    virtual int GetTotalVolcanoes() const = 0;  // virtual slot 12
    // No separate body
    virtual int GetNumNormalVolcanoes(bool) const = 0;  // virtual slot 13
    // No separate body
    virtual int GetNumEruptions() const = 0;  // virtual slot 14
    // No separate body
    virtual bool CanSufferEruption(int) const = 0;  // virtual slot 15
    // No separate body
    virtual bool IsActive(int) const = 0;  // virtual slot 16
    // No separate body
    virtual bool IsErupting(int, GameCore::RandomEventSeverityTypes *, int *) const = 0;  // virtual slot 17
    // No separate body
    virtual bool IsAffectedByEruption(int, GameCore::RandomEventSeverityTypes *, int *) const = 0;  // virtual slot 18
    // No separate body
    virtual GameCore::FixedPoint GetVolcanicPeriod(int, int) const = 0;  // virtual slot 19
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Feature::IVolcano
namespace GameCore::Map::Feature {
class IVolcano {
public:
    // XP2 declaration 0x2dd9be0
    IVolcano();
    // XP2 declaration 0x2ddce30
    IVolcano(const GameCore::Map::Feature::IVolcano &);
    // XP2 declaration 0x2ddd2b0
    GameCore::Map::Feature::IVolcano & operator=(const GameCore::Map::Feature::IVolcano &);
    // XP2 declaration 0x2dd9c20
    // XP2 declaration 0x2dd9c30
    virtual ~IVolcano();  // virtual slot 0
    // No separate body
    virtual bool IsNaturalWonder() const = 0;  // virtual slot 2
    // No separate body
    virtual bool IsActive() const = 0;  // virtual slot 3
    // No separate body
    virtual bool IsErupting(GameCore::RandomEventSeverityTypes *, int *) const = 0;  // virtual slot 4
    // No separate body
    virtual int GetEruptions(GameCore::RandomEventSeverityTypes) const = 0;  // virtual slot 5
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Feature::Ice
namespace GameCore::Map::Feature {
struct Ice {
public:
    // XP2 declaration 0x2dd98e0
    AutoVariableString toString() const;
    int m_iPlotIndex;  // offset 0x0
    GameCore::RandomEventTypes m_eIceLossEvent;  // offset 0x4
    // XP2 declaration 0x2dd9840
    Ice();
};
}
#endif // XP2 scaffold
