#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class BuildDistrict : public GameCore::Unit::Operations::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2d968a0
    static void Register();
    // XP2 declaration 0x2d968d0
    static GameCore::Unit::Operations::BuildDistrict * Create();
    // XP2 declaration 0x2d96910
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d96a50
    BuildDistrict();
    // XP2 declaration 0x2d96a70
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d96bd0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d96ed0
    static GameCore::DistrictTypes GetRequestDistrictType(const GameCore::SharedParameters::InstanceRef pkOperationRequest);
    // XP2 declaration 0x2d96ee0
    static void SetAsRequestDistrictType(GameCore::SharedParameters::InstanceRef pkOperationRequest, GameCore::DistrictTypes eDistrictType);
    // XP2 declaration 0x2d96ef0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d96f80
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d97040
    virtual ~BuildDistrict();
    // XP2 declaration 0x2d97060
    // DWARF: virtual GameCore::Unit::Operations::BuildDistrict::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    virtual xp2::Type<"GameCore::Unit::Operations::BuildDistrict::ClassParameters"> * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d97070
    // DWARF: virtual const GameCore::Unit::Operations::BuildDistrict::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    virtual const xp2::Type<"GameCore::Unit::Operations::BuildDistrict::ClassParameters"> * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
};

class BuildDistrict::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2d96940
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2d96980
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d969c0
    // DWARF: virtual bool Read(const Data::TypedVariantMap & kParameters);
    virtual bool Read(const xp2::Type<"Data::TypedVariantMap"> & kParameters);
    // XP2 declaration 0x2d969f0
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2d96f90
    ClassParameters();
    // XP2 declaration 0x2d97020
    virtual ~ClassParameters();
private:
    GameCore::DistrictTypes eDistrictType;  // 0xc
};

} // namespace xp2::GameCore::Unit::Operations
