#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore::City::Commands { struct Command; }
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::City::Commands {

class NameCity : public GameCore::City::Commands::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Instance {
        ::String::BasicU8 sName;
        // XP2 declaration 0x281c3c0
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x281c380
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x281c400
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x281c440
        virtual AutoVariableString toString() const;
    };
public:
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
    // XP2 declaration 0x281c820
    virtual bool UpdatesEndTurnBlockingState() const;
    // XP2 declaration 0x281c830
    virtual GameCore::City::Commands::NameCity::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281c840
    virtual const GameCore::City::Commands::NameCity::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
};

inline NameCity::ClassParameters* NameCity::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}
}
namespace GameCore::City::Commands {
inline const NameCity::ClassParameters* NameCity::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}
}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281c820
inline bool NameCity::UpdatesEndTurnBlockingState() const {
    return true;
}

} // namespace GameCore::City::Commands
