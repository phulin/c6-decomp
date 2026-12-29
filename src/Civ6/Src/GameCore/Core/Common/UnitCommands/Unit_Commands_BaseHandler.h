#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }

namespace GameCore::Unit::Commands {

using ResultsType = ::Data::TypedVariantMap;

} // namespace GameCore::Unit::Commands

namespace Data { class TypedVariantMap; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { class Manager; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Unit::Commands {

class BaseHandler {
    friend class Manager;
protected:
    GameCore::UnitCommandTypes m_eCommandType;
    uint m_uiCommandTypeHash;
public:
    // XP2 declaration 0x2d7d0c0
    BaseHandler() noexcept;
    BaseHandler(uint);
    // XP2 declaration 0x2d7d1c0
    // XP2 declaration 0x2d7e940
    virtual ~BaseHandler() {}
    // XP2 declaration 0x2d7d1f0
    virtual uint GetHash() const;
    virtual bool CanStart(const GameCore::Unit::Instance *, const GameCore::Unit::Commands::Command &, bool, GameCore::Unit::Commands::ResultsType *) = 0;
    // XP2 declaration 0x2d7d200
    virtual bool GetResults(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d7e730
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) = 0;
    // XP2 declaration 0x2d7e7a0
    virtual bool MakeRequest(const ::Data::TypedVariantMap & kParameters, GameCore::Unit::Commands::Request * pkRequest) const;
    // XP2 declaration 0x2d7e870
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d7e880
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
protected:
    // XP2 declaration 0x2d7e720
    virtual void Register(GameCore::UnitCommandTypes eRegistration);
};

inline BaseHandler::BaseHandler() noexcept = default;
}

namespace GameCore::Unit::Commands {
inline uint BaseHandler::GetHash() const {
    return m_uiCommandTypeHash;
}
}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7d200
inline bool BaseHandler::GetResults(const GameCore::Unit::Instance* pkUnit, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    return false;
}

} // namespace GameCore::Unit::Commands
