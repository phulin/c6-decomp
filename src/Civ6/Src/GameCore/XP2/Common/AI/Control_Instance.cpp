#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/GameCore/AI/Control/Instance.cpp.h"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201cee0
Instance::Instance()
    : m_id(UINT32_MAX),
      m_runPriority(ControlPriority::CP_LOW_PRIORITY),
      m_recruitPriority(ControlPriority::CP_LOW_PRIORITY),
      m_destroy(false),
      m_callbacks(nullptr) {}

// Linux XP2 RVA 0x201cf20
bool Instance::Initialize(GameCore::IDType id, Callbacks* functionoid) {
    if (id != UINT32_MAX && functionoid != nullptr) {
        m_id = id;
        m_callbacks = functionoid;
        return true;
    }
    return false;
}

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201ce70
void Instance::Read(Serialization::IStream& stream) {
    unsigned version;
    int priority;
    stream >> version;
    stream >> m_id;
    stream >> priority;
    m_runPriority = static_cast<ControlPriority>(priority);
    Serialization::ReadVersioned(stream, m_recruitPriority, version, 2, ControlPriority::CP_MEDIUM_PRIORITY);
}

// Linux XP2 RVA 0x201ce00
void Instance::Write(Serialization::OStream& stream) const {
    stream << 2u;
    stream << m_id;
    stream << m_runPriority;
    stream << m_recruitPriority;
}

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control {

Instance::~Instance() = default;

} // namespace GameCore::AI::Control

#include "CivTech/Libs/String/Common/String_Basic.h"
#include "au/GameCore/AI/Control/Callbacks.cpp.h"

namespace GameCore::AI::Control {

const ::String::Basic Callbacks::s_DefaultName("Unknown");

} // namespace GameCore::AI::Control
