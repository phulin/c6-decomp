#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/Commands/BaseHandler.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/SharedParameters/Location0.hpp"
#include "xp2/GameCore/SharedParameters/Location1.hpp"

namespace xp2::GameCore::City::Commands {

class WMDStrike : public GameCore::City::Commands::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x281f180
    static void Register();
    // XP2 declaration 0x281f1b0
    static GameCore::City::Commands::WMDStrike * Create();
    // XP2 declaration 0x281f1f0
    WMDStrike();
    // XP2 declaration 0x281f3d0
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);
    // XP2 declaration 0x281f7b0
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest);
    // XP2 declaration 0x281f8c0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x281f940
    virtual void SetParameters(const GameCore::PlotCoord & kLocation, GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281f960
    static bool MakeRequest(const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest);
    // XP2 declaration 0x281fdb0
    virtual ~WMDStrike();
    // XP2 declaration 0x281fdd0
    virtual bool UpdatesEndTurnBlockingState() const;
    // XP2 declaration 0x281fde0
    // DWARF: virtual GameCore::City::Commands::WMDStrike::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    virtual xp2::Type<"GameCore::City::Commands::WMDStrike::ClassParameters"> * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281fdf0
    // DWARF: virtual const GameCore::City::Commands::WMDStrike::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    virtual const xp2::Type<"GameCore::City::Commands::WMDStrike::ClassParameters"> * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
};

class WMDStrike::ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Location1, public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x281f210
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x281f270
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x281f2d0
    // DWARF: virtual bool Read(const Data::TypedVariantMap & kParameters);
    virtual bool Read(const xp2::Type<"Data::TypedVariantMap"> & kParameters);
    // XP2 declaration 0x281f340
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x281fce0
    ClassParameters();
    // XP2 declaration 0x281fd90
    virtual ~ClassParameters();
private:
    GameCore::WMDTypes eWMDType;  // 0x1c
};

} // namespace xp2::GameCore::City::Commands
