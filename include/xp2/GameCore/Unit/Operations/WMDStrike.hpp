#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/SharedParameters/Location0.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class WMDStrike : public GameCore::Unit::Operations::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2db93b0
    static void Register();
    // XP2 declaration 0x2db93e0
    static GameCore::Unit::Operations::WMDStrike * Create();
    // XP2 declaration 0x2db9420
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2db95c0
    WMDStrike();
    // XP2 declaration 0x2db95f0
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2db96a0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2db9ad0
    static bool MakeRequest(GameCore::WMDTypes eWMD, const GameCore::PlotCoord & kTargetLocation, GameCore::Unit::Operations::Request * pkRequest);
    // XP2 declaration 0x2db9bc0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2db9e00
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2db9f70
    virtual ~WMDStrike();
    // XP2 declaration 0x2db9f90
    // DWARF: virtual GameCore::Unit::Operations::WMDStrike::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    virtual xp2::Type<"GameCore::Unit::Operations::WMDStrike::ClassParameters"> * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2db9fa0
    // DWARF: virtual const GameCore::Unit::Operations::WMDStrike::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    virtual const xp2::Type<"GameCore::Unit::Operations::WMDStrike::ClassParameters"> * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
};

class WMDStrike::ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2db9450
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2db94a0
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2db94f0
    // DWARF: virtual bool Read(const Data::TypedVariantMap & kParameters);
    virtual bool Read(const xp2::Type<"Data::TypedVariantMap"> & kParameters);
    // XP2 declaration 0x2db9550
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2db9eb0
    ClassParameters();
    // XP2 declaration 0x2db9f50
    virtual ~ClassParameters();
private:
    GameCore::WMDTypes eWMDType;  // 0x14
};

} // namespace xp2::GameCore::Unit::Operations
