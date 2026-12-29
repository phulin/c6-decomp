#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace Data { class TypedVariantVectorMap; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IDiplomacyManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c85700
    static ::Types::GUID GetInterfaceId();
    virtual const char * GetKeyName(uint) = 0;
    virtual bool FindTextKey(char *, uint, const char *, GameCore::PlayerTypes, GameCore::Diplomacy::MoodTypes::Type, GameCore::PlayerTypes) = 0;
    virtual bool FindReasonTextKey(char *, uint, const char *, GameCore::PlayerTypes, GameCore::Diplomacy::AI::AiReasonTypes::Type, GameCore::IDType) = 0;
    virtual bool HasPendingSessionStatements(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection) = 0;
    virtual bool HasOpenSession(GameCore::PlayerTypes, GameCore::PlayerTypes) = 0;
    virtual bool HasPendingAction(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection) = 0;
    virtual bool HasPendingDeal(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection) = 0;
    virtual bool AddStatement(GameCore::Diplomacy::SessionID, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, const ::Data::TypedVariantVectorMap *) = 0;
    virtual bool AddResponse(GameCore::Diplomacy::SessionID, GameCore::PlayerTypes, uint, const ::Data::TypedVariantVectorMap *) = 0;
    virtual bool AddCommand(GameCore::Diplomacy::SessionID, GameCore::Diplomacy::Session::CommandTypes::Type, GameCore::PlayerTypes, const ::Data::TypedVariantVectorMap *) = 0;
    virtual bool RequestSession(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, const ::Data::TypedVariantVectorMap *) = 0;
    virtual bool SendAction(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Action::Types::Type, const ::Data::TypedVariantMap *) = 0;
};

} // namespace GameCore::Interfaces

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IDiplomacyManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0x702240e9, 0xf75b, 0x4088,
            {0x85, 0xef, 0x57, 0xce, 0x52, 0x2d, 0xdf, 0x9e}};
    return id;
}
}
