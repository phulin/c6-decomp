#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2aee400
OStream& operator<<(OStream& stream, const GameCore::Player::Eras& value) {
    stream << CurrentVersion;
    stream << value.m_eEra;
    stream << value.m_eGameEra;
    return stream;
}

// Linux XP2 RVA 0x2aee450
IStream& operator>>(IStream& stream, GameCore::Player::Eras& value) {
    int version;
    stream >> version;
    stream >> value.m_eEra;
    ReadVersioned(stream, value.m_eGameEra, version, 2, static_cast<GameCore::EraTypes>(-1));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include <climits>
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2aee4c0
Eras::Eras(GameCore::Player::Instance * pkPlayer)
    : m_syncArchive(*this, "PlayerEras", AutoVariable::GetSyncManager()),
      m_pkPlayer(pkPlayer),
      m_eEra("m_eEra", m_syncArchive, EraTypes::NO_ERA, false),
      m_eGameEra("m_eGameEra", m_syncArchive, EraTypes::NO_ERA, false) {}

// Linux XP2 RVA 0x2aee600
Eras::~Eras() {
    Uninitialize();
}

// Linux XP2 RVA 0x2aee680
void Eras::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_eEra = EraTypes::NO_ERA;
}

// Linux XP2 RVA 0x2aee6c0
void Eras::Initialize(GameCore::Player::Instance * pkPlayer) {
    {
        const GameCore::ParentPtr<GameCore::Player::Instance> player(pkPlayer);
        m_pkPlayer = player;
    }
    if (pkPlayer->IsParticipant()) {
        const ComponentID id(m_pkPlayer->GetID(), 0, ComponentID::PLAYER_ERAS);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }
}

// Linux XP2 RVA 0x2aee770
void Eras::SetEra(GameCore::EraTypes eEra) {
    const auto era = Types::GetIndex(eEra);
    if (m_eEra != era) {
        const auto oldEra = m_eEra.get();
        CopyAssignment(m_eEra, era);

        m_pkPlayer->GetSignals().OnPlayerEraChanged.Dispatch(m_pkPlayer.edit(),
                                                              static_cast<EraTypes>(era));
        if (auto* game = Context::Globals::EditGame()) {
            game->GetSignals().OnPlayerChangeEra.Dispatch(m_pkPlayer->GetID(), oldEra,
                                                           static_cast<EraTypes>(era));
        }

        const auto& cities = m_pkPlayer->GetCities();
        for (auto city = cities.begin(); city != cities.end(); ++city) {
            Reporting::Event::Send(0x8d005711u,
                                   city->GetComponentID(), static_cast<int>(era));
        }

        Reporting::Event::Send(0x8152eau,
                               static_cast<int>(m_pkPlayer->GetID()), static_cast<int>(era));
    }
}

// Linux XP2 RVA 0x2aee920
void Eras::SetStartingEra(GameCore::EraTypes eEra) {
    auto era = eEra;
    const HashID id(static_cast<uint>(eEra));
    if (id.IsHash()) {
        const auto* definition = Definitions::GetEraDefinitions().Find(id.ID);
        era = definition ? static_cast<EraTypes>(definition->GetCollectionIndex()) : EraTypes::NO_ERA;
    }
    SetEra(era);
}

// Linux XP2 RVA 0x2aeea00
bool Eras::HasDarkAge() const {
    if (!Context::Globals::GetGame()) return false;
    if ((m_pkPlayer != nullptr)) return Game::Eras::Get().HasDarkAge(m_pkPlayer->GetID());
    return false;
}

// Linux XP2 RVA 0x2aeea80
void Eras::DoTurnActivate() {
    SetEra(CalculateEra());
    m_eGameEra = Game::Eras::Get().GetCurrentEra();
}

// Linux XP2 RVA 0x2aeead0
GameCore::EraTypes Eras::CalculateEra() {
    auto techEra = Rules::Era::Get().GetFirstEra();
    if (!(m_pkPlayer != nullptr)) return techEra;

    int highestTechChronology = INT_MIN;
    for (const auto* technology : Definitions::GetTechnologyDefinitions()) {
        if (!technology) continue;
        const auto technologyType = static_cast<TechTypes>(technology->GetCollectionIndex());
        if (!m_pkPlayer->GetTechs().HasTech(technologyType)) continue;
        const auto* era = technology->GetEraReference();
        if (!era) continue;
        if (era->GetChronologyIndex() <= highestTechChronology) continue;
        highestTechChronology = era->GetChronologyIndex();
        techEra = static_cast<EraTypes>(era->GetCollectionIndex());
    }

    auto civicEra = Rules::Era::Get().GetFirstEra();
    int highestCivicChronology = INT_MIN;
    for (const auto* civic : Definitions::GetCivicDefinitions()) {
        if (!civic) continue;
        const auto civicType = static_cast<CivicTypes>(civic->GetCollectionIndex());
        if (!m_pkPlayer->GetCulture().HasCivic(civicType)) continue;
        const auto* era = civic->GetEraReference();
        if (!era) continue;
        if (era->GetChronologyIndex() <= highestCivicChronology) continue;
        highestCivicChronology = era->GetChronologyIndex();
        civicEra = static_cast<EraTypes>(era->GetCollectionIndex());
    }

    return Rules::Era::Get().GetMaxEra(techEra, civicEra);
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2aee750
void Eras::Reset() {
    m_eEra = EraTypes::NO_ERA;
}

// Linux XP2 RVA 0x2aee980
bool Eras::HasGoldenAge() const {
    if (!Context::Globals::GetGame()) return false;
    if (!(m_pkPlayer != nullptr)) return false;
    return Game::Eras::Get().HasGoldenAge(m_pkPlayer->GetID());
}

} // namespace GameCore::Player
