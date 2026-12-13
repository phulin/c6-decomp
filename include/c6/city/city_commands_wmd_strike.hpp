#pragma once

#if 0 // XP2 scaffold
// GameCore::City::Commands::WMDStrike
namespace GameCore::City::Commands {
class WMDStrike : public GameCore::City::Commands::BaseHandler {
public:
    // XP2 declaration 0x281fdb0
    virtual ~WMDStrike();  // virtual slot 0
    // XP2 declaration 0x281f180
    static void Register();
    // XP2 declaration 0x281f1b0
    static GameCore::City::Commands::WMDStrike * Create();
private:
    struct ClassParameters;
public:
    // XP2 declaration 0x281f1f0
    WMDStrike();
    // XP2 declaration 0x281f3d0
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x281f7b0
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest);  // virtual slot 4
    // XP2 declaration 0x281f8c0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;  // virtual slot 6
    // XP2 declaration 0x281fdd0
    virtual bool UpdatesEndTurnBlockingState() const;  // virtual slot 7
    // XP2 declaration 0x281fde0
    virtual GameCore::City::Commands::WMDStrike::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 8
    // XP2 declaration 0x281fdf0
    virtual const GameCore::City::Commands::WMDStrike::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 9
    // XP2 declaration 0x281f940
    virtual void SetParameters(const GameCore::PlotCoord & kLocation, GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 11
    // XP2 declaration 0x281f960
    static bool MakeRequest(const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::WMDStrike::ClassParameters
namespace GameCore::City::Commands {
struct WMDStrike::ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Location1, public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x281fd90
    virtual ~ClassParameters();  // virtual slot 0
    // XP2 declaration 0x281fce0
    ClassParameters();
    // XP2 declaration 0x281f270
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 2
    // XP2 declaration 0x281f210
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 3
    // XP2 declaration 0x281f2d0
    virtual bool Read(const Data::TypedVariantMap & kParameters);  // virtual slot 4
    // XP2 declaration 0x281f340
    virtual AutoVariableString toString() const;  // virtual slot 6
    GameCore::WMDTypes eWMDType;  // offset 0x1c
};
}
#endif // XP2 scaffold
