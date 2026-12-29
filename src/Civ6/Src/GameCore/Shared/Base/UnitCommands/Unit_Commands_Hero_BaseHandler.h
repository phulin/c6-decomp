#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands {

class HeroBaseHandler : public GameCore::Unit::Commands::BaseHandler {
public:
    enum TargetResult { NO_TARGET = 768815874, VALID_CITY = -633884362, VALID_IMPROVEMENT = 1314642329, VALID_RESOURCE = 750783848, INVALID_CITY_COMMAND_USED = 900386588, INVALID_CITY_AT_WAR = 693176028, INVALID_IMPROVEMENT_COMMAND_USED = 1893894511, INVALID_RESOURCE_IMPROVED = -1969047201, };
protected:
    bool m_bRequiresFullMovement;
    bool m_bRequiresAnyMovement;
    bool m_bEndsTurn;
    bool m_bOneUsePerTurn;
    int m_iChargesRequired;
    int m_iMovesCost;
    int m_iGrievances;
    GameCore::CostProgressionModels m_eProgressionModel;
public:
    // XP2 declaration 0x2d84150
    HeroBaseHandler();
    // XP2 declaration 0x2d84630
    virtual ~HeroBaseHandler() = default;
    // XP2 declaration 0x2d84180
    void Initialize();
    // XP2 declaration 0x2d841f0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d84430
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d844e0
    virtual int GetCurrentScaledValue(GameCore::PlayerTypes ePlayer, int iBaseValue, bool bScaleBySpeed) const;
};

} // namespace GameCore::Unit::Commands

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_AreaDamageHeal.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_CompleteDistrict.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_CreateRandomResource.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_DestroyDevelopment.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_ForceLevyMilitary.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantEnvoy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantRandomTechBoost.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_KillWeakerUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_NavalGoldRaid.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_ResourceInspire.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_RestoreUnitMoves.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_TransformUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
