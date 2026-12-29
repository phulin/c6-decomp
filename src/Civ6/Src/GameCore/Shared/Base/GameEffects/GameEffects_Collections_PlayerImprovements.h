#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class PlayerImprovements final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle OnImprovementConstructedEventHandle;
    GameCore::Message::Handle OnImprovementPillagedEventHandle;
    GameCore::Message::Handle OnImprovementRepairedEventHandle;
    GameCore::Message::Handle OnImprovementDestroyedEventHandle;
    GameCore::Message::Handle OnTileAnnexedEventHandle;
public:
    // XP2 declaration 0x2341790
    // XP2 declaration 0x2341880
    virtual ~PlayerImprovements();
    // XP2 declaration 0x23418a0
    static const char * GetTypeName();
    // XP2 declaration 0x23418b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x23418c0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2341a30
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
