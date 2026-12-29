#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Barbarian { class Instance; }
namespace GameCore::Player::Operations { struct Request; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player::Operations {

class RansomClan : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x26a63a0
    RansomClan();
    // XP2 declaration 0x26a6b50
    virtual ~RansomClan() = default;
    // XP2 declaration 0x26a63c0
    virtual bool CanStart(bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x26a6590
    virtual void Start();
    // XP2 declaration 0x26a6900
    virtual bool MakeRequest(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest) const;
    // XP2 declaration 0x26a6950
    virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    // XP2 declaration 0x26a6a20
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a6a30
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a6a40
    static GameCore::Player::Operations::BaseHandler * Create();
};

} // namespace GameCore::Player::Operations

#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
