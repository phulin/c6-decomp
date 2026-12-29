#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/FlavorManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "au/GameCore/AI/FlavorManager.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ba680
void FlavorManager::Read(Serialization::IStream& stream) {
    unsigned int version;
    stream >> version;

    int owner;
    stream >> owner;
    m_pPlayer = &Context::Globals::GetPlayer(static_cast<PlayerTypes>(owner));

    stream >> m_activeFlavor;
    stream >> m_personalityFlavor;
}

// Linux XP2 RVA 0x20ba600
void FlavorManager::Write(Serialization::OStream& stream) const {
    const unsigned int version = 1;
    stream << version;
    stream << m_pPlayer->GetID();
    stream << m_activeFlavor;
    stream << m_personalityFlavor;
}

// Linux XP2 RVA 0x20ba6e0
FlavorManager::FlavorManager()
    : m_syncArchive(*this, "AI::Economic", AutoVariable::GetSyncManager()),
      m_pPlayer(nullptr),
      m_personalityFlavor("m_personalityFlavor", m_syncArchive),
      m_activeFlavor("m_activeFlavor", m_syncArchive) {}

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {
FlavorManager::~FlavorManager() = default;
}
