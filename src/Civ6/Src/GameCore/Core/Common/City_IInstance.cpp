#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInitializationParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "au/GameCore/City/IInstance.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x288cb70
IInstance::IInstance()
    : m_syncArchive(*this, "City", AutoVariable::GetSyncManager()),
      m_id("m_id", m_syncArchive, uint(-1), false),
      m_kLocation("m_kLocation", m_syncArchive),
      m_eOwner("m_eOwner", m_syncArchive),
      m_eOriginalOwner("m_eOriginalOwner", m_syncArchive),
      m_kAttributes("m_kAttributes", m_syncArchive),
      m_kProperties("m_kProperties", m_syncArchive) {}

// Linux XP2 RVA 0x288ce40
void IInstance::Initialize(const IInitializationParameters&) {
    m_kLocation.edit().SetInvalid();
    m_kProperties.edit().Clear(nullptr);
    m_kAttributes.edit().Clear(nullptr);
}

// Linux XP2 RVA 0x288cee0
const GameCore::Map::Plot::Instance * IInstance::GetPlot() const {
    return Map::GetInstance().GetPlot(m_kLocation.get().x, m_kLocation.get().y);
}

} // namespace GameCore::City

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::City {
IInstance::~IInstance() = default;
}
