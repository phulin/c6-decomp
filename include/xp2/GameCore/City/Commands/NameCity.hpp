#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/Commands/BaseHandler.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"

namespace xp2::GameCore::City::Commands {

class NameCity : public GameCore::City::Commands::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x281c2f0
    static void Register();
    // XP2 declaration 0x281c320
    static GameCore::City::Commands::NameCity * Create();
    // XP2 declaration 0x281c360
    NameCity();
    // XP2 declaration 0x281c490
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);
    // XP2 declaration 0x281c4a0
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest);
    // XP2 declaration 0x281c690
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x281c800
    virtual ~NameCity();
    // XP2 declaration 0x281c820
    virtual bool UpdatesEndTurnBlockingState() const;
    // XP2 declaration 0x281c830
    // DWARF: virtual GameCore::City::Commands::NameCity::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    virtual xp2::Type<"GameCore::City::Commands::NameCity::ClassParameters"> * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281c840
    // DWARF: virtual const GameCore::City::Commands::NameCity::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    virtual const xp2::Type<"GameCore::City::Commands::NameCity::ClassParameters"> * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
};

class NameCity::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x281c380
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x281c3c0
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x281c400
    // DWARF: virtual bool Read(const Data::TypedVariantMap & kParameters);
    virtual bool Read(const xp2::Type<"Data::TypedVariantMap"> & kParameters);
    // XP2 declaration 0x281c440
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x281c750
    ClassParameters();
    // XP2 declaration 0x281c850
    // XP2 declaration 0x281c880
    virtual ~ClassParameters();
private:
    String::BasicU8 sName;  // 0x10
};

} // namespace xp2::GameCore::City::Commands
