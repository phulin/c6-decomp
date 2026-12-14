#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/Commands/BaseHandler.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/SharedParameters/Location0.hpp"

namespace xp2::GameCore::City::Commands {

class Purchase : public GameCore::City::Commands::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x281c900
    static void Register();
    // XP2 declaration 0x281c930
    static GameCore::City::Commands::Purchase * Create();
    // XP2 declaration 0x281c970
    Purchase();
    // XP2 declaration 0x281d580
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x281d710
    static bool MakeRequest(GameCore::BuildingTypes eBuildingType, GameCore::City::Commands::Request * pkRequest);
    // XP2 declaration 0x281d880
    static bool MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, GameCore::City::Commands::Request * pkRequest);
    // XP2 declaration 0x281dc80
    virtual ~Purchase();
    // XP2 declaration 0x281dca0
    // DWARF: virtual GameCore::City::Commands::Purchase::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    virtual xp2::Type<"GameCore::City::Commands::Purchase::ClassParameters"> * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281dcb0
    // DWARF: virtual const GameCore::City::Commands::Purchase::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    virtual const xp2::Type<"GameCore::City::Commands::Purchase::ClassParameters"> * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
};

class Purchase::ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x281c990
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x281ca20
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x281cab0
    // DWARF: virtual bool Read(const Data::TypedVariantMap & kParameters);
    virtual bool Read(const xp2::Type<"Data::TypedVariantMap"> & kParameters);
    // XP2 declaration 0x281cbd0
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x281dc60
    virtual ~ClassParameters();
private:
    unsigned int eDirective;  // 0x14
    // GameCore::City::Commands::Purchase::ClassParameters::union  /* anonymous */;
    GameCore::MilitaryFormationTypes eMilitaryFormationType;  // 0x1c
    GameCore::YieldTypes eYieldType;  // 0x20
};

} // namespace xp2::GameCore::City::Commands
