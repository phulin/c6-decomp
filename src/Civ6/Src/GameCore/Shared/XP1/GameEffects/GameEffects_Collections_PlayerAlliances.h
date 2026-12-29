#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class PlayerAlliances final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle OnAllianceDeclaredHandle;
    GameCore::Message::Handle OnAllianceEndedHandle;
public:
    // XP2 declaration 0x239e0d0
    // XP2 declaration 0x239e140
    virtual ~PlayerAlliances();
    // XP2 declaration 0x239e160
    static const char * GetTypeName();
    // XP2 declaration 0x239e170
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239e180
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239e370
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
