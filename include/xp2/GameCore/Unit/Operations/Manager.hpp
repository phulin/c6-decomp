#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Unit::Operations {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2da12a0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2da1320
    static GameCore::Unit::Operations::Manager * CreateComponent();
    // XP2 declaration 0x2da16b0
    virtual const char * GetHandlerName(GameCore::UnitOperationTypes eOperation) const;
    // XP2 declaration 0x2da2d40
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit) const;
    virtual xp2::Type<"Localization::String"> GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2da2da0
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    virtual xp2::Type<"Localization::String"> GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2da3230
    // XP2 declaration 0x2da3260
    virtual ~Manager();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"GameCore::Unit::Operations::Manager::HandlerArray"> m_aHandlers;  // 0x18
    xp2::Type<"GameCore::Unit::Operations::Manager::HandlerMap"> m_kHandlerMap;  // 0x38
};

} // namespace xp2::GameCore::Unit::Operations
