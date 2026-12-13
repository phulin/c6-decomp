#pragma once

#if 0 // XP2 scaffold
// GameCore::City::Commands::NameCity
namespace GameCore::City::Commands {
class NameCity : public GameCore::City::Commands::BaseHandler {
public:
    // XP2 declaration 0x281c800
    virtual ~NameCity();  // virtual slot 0
    // XP2 declaration 0x281c2f0
    static void Register();
    // XP2 declaration 0x281c320
    static GameCore::City::Commands::NameCity * Create();
private:
    struct ClassParameters;
public:
    // XP2 declaration 0x281c360
    NameCity();
    // XP2 declaration 0x281c490
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x281c4a0
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest);  // virtual slot 4
    // XP2 declaration 0x281c690
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;  // virtual slot 6
    // XP2 declaration 0x281c820
    virtual bool UpdatesEndTurnBlockingState() const;  // virtual slot 7
    // XP2 declaration 0x281c830
    virtual GameCore::City::Commands::NameCity::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 8
    // XP2 declaration 0x281c840
    virtual const GameCore::City::Commands::NameCity::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 9
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::NameCity::ClassParameters
namespace GameCore::City::Commands {
struct NameCity::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x281c750
    ClassParameters();
    // XP2 declaration 0x281c850
    // XP2 declaration 0x281c880
    virtual ~ClassParameters();  // virtual slot 0
    // XP2 declaration 0x281c3c0
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 2
    // XP2 declaration 0x281c380
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 3
    // XP2 declaration 0x281c400
    virtual bool Read(const Data::TypedVariantMap & kParameters);  // virtual slot 4
    // XP2 declaration 0x281c440
    virtual AutoVariableString toString() const;  // virtual slot 6
    String::BasicU8 sName;  // offset 0x10
};
}
#endif // XP2 scaffold
