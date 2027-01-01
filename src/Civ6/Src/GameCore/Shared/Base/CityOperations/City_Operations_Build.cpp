#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/XP2/CityOperations/XP2_City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Shared\Base\CityOperations\City_Operations_Build.cpp)", "Shared/Base/CityOperations/City_Operations_Build.cpp");

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::City::Operations {

static const uint BuildClassParameters_CurrentVersion = 1;

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x28216f0
bool Build::ClassParameters::Read(::Serialization::IStream & loadFrom) {
    uint uiVersion;
    loadFrom >> uiVersion;
    loadFrom >> eBuildingType;
    loadFrom >> eUnitType;
    loadFrom >> eMilitaryFormationType;
    loadFrom >> eDistrictType;
    loadFrom >> eProjectType;
    loadFrom >> uiModifiers;
    loadFrom >> kLocation;
    return true;
}

// Linux XP2 RVA 0x2821770
bool Build::ClassParameters::Write(::Serialization::OStream & saveTo) const {
    saveTo << BuildClassParameters_CurrentVersion;
    saveTo << eBuildingType;
    saveTo << eUnitType;
    saveTo << eMilitaryFormationType;
    saveTo << eDistrictType;
    saveTo << eProjectType;
    saveTo << uiModifiers;
    saveTo << kLocation;
    return true;
}

// Linux XP2 RVA 0x28217f0
bool Build::ClassParameters::Read(const ::Data::TypedVariantMap & kParameters) {
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x8ec26d13u))
        eUnitType = GameCore::Types::GetIndex(static_cast<GameCore::UnitTypes>(static_cast<int>(*pkVariant)));
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x5fae19efu))
        eDistrictType = GameCore::Types::GetIndex(static_cast<GameCore::DistrictTypes>(static_cast<int>(*pkVariant)));
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xb5361112u))
        eBuildingType = GameCore::Types::GetIndex(static_cast<GameCore::BuildingTypes>(static_cast<int>(*pkVariant)));
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xa803a54bu))
        eProjectType = GameCore::Types::GetIndex(static_cast<GameCore::ProjectTypes>(static_cast<int>(*pkVariant)));
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x7ec3eadfu))
        eMilitaryFormationType = static_cast<GameCore::MilitaryFormationTypes>(static_cast<int>(*pkVariant));
    return true;
}

// Linux XP2 RVA 0x28218c0
bool Build::ClassParameters::Write(::Data::TypedVariantMap &) const { return false; }

// Linux XP2 RVA 0x28218d0
AutoVariableString Build::ClassParameters::toString() const {
    AutoVariableString retValue;
    retValue.reserve(0x100);
    retValue.sprintf("unit type: %d (%s), district type: %d (%s), building type: %d (%s), project type: %d (%s), mil-formation type: %d, uiModifiers: %u",
        static_cast<int>(eUnitType), GameCore::Types::GetName(eUnitType),
        static_cast<int>(eDistrictType), GameCore::Types::GetName(eDistrictType),
        static_cast<int>(eBuildingType), GameCore::Types::GetName(eBuildingType),
        static_cast<int>(eProjectType), GameCore::Types::GetName(eProjectType),
        static_cast<int>(eMilitaryFormationType), uiModifiers);
    return retValue;
}

// Linux XP2 RVA 0x28219a0
void Build::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x28219d0
GameCore::City::Operations::Build * Build::Create() {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        103, 51, 0) Build();
}

// Linux XP2 RVA 0x2821a10
Build::Build() {
    m_uiOperationTypeHash = 0x2c0f4a46u;
}

// Linux XP2 RVA 0x2821a30
void Build::Start(GameCore::City::Instance * pkCity, const Request & kOperation) {
    const auto *pkParameters = GetParameters(kOperation);
    if (pkParameters) {
        auto & kQueue = pkCity->EditBuildQueue();
        if (kOperation.eDirective == 1) {
            if (kQueue.CanConstruct(pkParameters->GetBuildingType(), false,
                    pkParameters->GetLocation(), nullptr, false, false, false, false, false)) {
                kQueue.Add(kOperation, kOperation.eInsertMode,
                    kOperation.iQueueDestinationLocation, kOperation.iQueueSourceLocation);
            }
        } else if (kOperation.eDirective == 0) {
            if (kQueue.CanTrain(pkParameters->GetUnitType(), false, nullptr,
                    GameCore::MilitaryFormationTypes(0), false, false)) {
                kQueue.Add(kOperation, kOperation.eInsertMode,
                    kOperation.iQueueDestinationLocation, kOperation.iQueueSourceLocation);
            }
        } else if (kOperation.eDirective == 2) {
            if (kQueue.CanZone(pkParameters->GetDistrictType(), false,
                    pkParameters->GetLocation(), nullptr)) {
                kQueue.Add(kOperation, kOperation.eInsertMode,
                    kOperation.iQueueDestinationLocation, kOperation.iQueueSourceLocation);
            }
        } else if (kOperation.eDirective == 3) {
            if (kQueue.CanAdvance(pkParameters->GetProjectType(), false, nullptr, false)) {
                kQueue.Add(kOperation, kOperation.eInsertMode,
                    kOperation.iQueueDestinationLocation, kOperation.iQueueSourceLocation);
            }
        } else if (kOperation.eDirective == 7) {
            kQueue.Add(kOperation, kOperation.eInsertMode,
                kOperation.iQueueDestinationLocation, kOperation.iQueueSourceLocation);
        } else if (kOperation.eDirective == 8) {
            kQueue.Add(kOperation, kOperation.eInsertMode,
                kOperation.iQueueDestinationLocation, kOperation.iQueueSourceLocation);
        } else if (kOperation.eDirective == 9) {
            kQueue.Add(kOperation, kOperation.eInsertMode,
                kOperation.iQueueDestinationLocation, kOperation.iQueueSourceLocation);
        }
    }
}

// Linux XP2 RVA 0x2821b60
bool Build::CanStart(const GameCore::City::Instance * pkCity, const Operation & kRequest,
    bool bIsExclusionTest, ResultsType * pkResults) const {
    const auto *pkParameters = GetParameters(kRequest);
    if (pkParameters) {
        const auto & kQueue = pkCity->GetBuildQueue();
        if (kRequest.eDirective == 1) {
            return kQueue.CanConstruct(pkParameters->GetBuildingType(), bIsExclusionTest,
                pkParameters->GetLocation(), pkResults, false, false, false, false, false);
        } else if (kRequest.eDirective == 0) {
            return kQueue.CanTrain(pkParameters->GetUnitType(), bIsExclusionTest, pkResults,
                GameCore::MilitaryFormationTypes(0), false, false);
        } else if (kRequest.eDirective == 2) {
            return kQueue.CanZone(pkParameters->GetDistrictType(), bIsExclusionTest,
                pkParameters->GetLocation(), pkResults);
        } else if (kRequest.eDirective == 3) {
            return kQueue.CanAdvance(pkParameters->GetProjectType(), bIsExclusionTest, pkResults, false);
        } else if (kRequest.eDirective == 7) {
            return true;
        } else if (kRequest.eDirective == 8) {
            return true;
        } else if (kRequest.eDirective == 9) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2821c80
GameCore::CityOperationTypes Build::GetOperationType() {
    const auto *pkHandler = Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u));
    return pkHandler ? pkHandler->GetType() : static_cast<GameCore::CityOperationTypes>(-1);
}

// Linux XP2 RVA 0x2821cb0
bool Build::MakeRequest(const ::Data::TypedVariantMap & kParameters, Request * pkRequest) const {
    bool bSuccess;
    BaseHandler::MakeRequest(kParameters, pkRequest);
    pkRequest->pkParameters = MakeParameters();
    ClassParameters & kRequestParameters = *Build::EditParameters(*pkRequest);
    const Data::TypedVariant *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x97b20a17u);
    if (pkVariant)
        kRequestParameters.SetModifiers(static_cast<uint>(*pkVariant));

    pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xac2fdc09u);
    if (pkVariant) {
        if (0x1609071a == static_cast<int>(*pkVariant)) {
            pkRequest->eInsertMode = Request::APPEND;
        } else if (static_cast<int>(*pkVariant) == 0x39d9fbb1) {
            pkRequest->eInsertMode = Request::PREPEND;
        } else if (static_cast<int>(*pkVariant) == 0x97fea5c6) {
            pkRequest->eInsertMode = Request::EXCLUSIVE;
        } else if (static_cast<int>(*pkVariant) == 0x53d9d24d) {
            pkRequest->eInsertMode = Request::POP_BACK;
        } else if (static_cast<int>(*pkVariant) == 0xa7792282) {
            pkRequest->eInsertMode = Request::POP_FRONT;
        } else if (static_cast<int>(*pkVariant) == 0x6f471c0c) {
            pkRequest->eInsertMode = Request::CLEAR;
        } else if (static_cast<int>(*pkVariant) == 0xd3a03c77) {
            pkRequest->eInsertMode = Request::INSERT_AT;
            pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x2ebeeed3u);
            if (!pkVariant) return false;
            pkRequest->iQueueDestinationLocation = static_cast<int>(*pkVariant);
        } else if (static_cast<int>(*pkVariant) == 0x2b00ae42) {
            pkRequest->eInsertMode = Request::REMOVE_AT;
            pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x2ebeeed3u);
            if (!pkVariant) return false;
            pkRequest->iQueueDestinationLocation = static_cast<int>(*pkVariant);
        } else if (static_cast<int>(*pkVariant) == 0xb9dd137c) {
            pkRequest->eInsertMode = Request::SWAP;
            const auto* pkQueueLocation = GameCore::Utilities::FindVariant(kParameters, 0xa03d9c9au);
            if (!pkQueueLocation) return false;
            pkRequest->iQueueDestinationLocation = static_cast<int>(*pkQueueLocation);
            pkQueueLocation = GameCore::Utilities::FindVariant(kParameters, 0xd6587e0du);
            if (!pkQueueLocation) return false;
            pkRequest->iQueueSourceLocation = static_cast<int>(*pkQueueLocation);
        } else if (static_cast<int>(*pkVariant) == 0xf65158f0) {
            pkRequest->eInsertMode = Request::MOVE_TO;
            const auto* pkQueueLocation = GameCore::Utilities::FindVariant(kParameters, 0xa03d9c9au);
            if (!pkQueueLocation) return false;
            pkRequest->iQueueDestinationLocation = static_cast<int>(*pkQueueLocation);
            pkQueueLocation = GameCore::Utilities::FindVariant(kParameters, 0xd6587e0du);
            if (!pkQueueLocation) return false;
            pkRequest->iQueueSourceLocation = static_cast<int>(*pkQueueLocation);
        } else if (static_cast<int>(*pkVariant) == 0xad93938e) {
            pkRequest->eInsertMode = Request::REPLACE_AT;
            const auto* pkQueueLocation = GameCore::Utilities::FindVariant(kParameters, 0xa03d9c9au);
            if (!pkQueueLocation) return false;
            pkRequest->iQueueDestinationLocation = static_cast<int>(*pkQueueLocation);
        } else {
            return false;
        }
    }

    if (pkRequest->eInsertMode == Request::POP_FRONT || pkRequest->eInsertMode == Request::POP_BACK ||
        pkRequest->eInsertMode == Request::REMOVE_AT) {
        pkRequest->eDirective = 7;
    } else if (pkRequest->eInsertMode == Request::SWAP) {
        pkRequest->eDirective = 8;
    } else if (pkRequest->eInsertMode == Request::MOVE_TO) {
        pkRequest->eDirective = 9;
    } else {
        pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xb5361112u);
        if (pkVariant) {
            pkRequest->eDirective = 1;
        } else if ((pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x8ec26d13u))) {
            pkRequest->eDirective = 0;
        } else if ((pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x5fae19efu))) {
            pkRequest->eDirective = 2;
        } else if ((pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xa803a54bu))) {
            pkRequest->eDirective = 3;
        } else {
            pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x053af4aeu);
            if (!pkVariant) return false;
            pkRequest->eDirective = static_cast<uint>(-1);
        }

        if (pkRequest->eDirective == 1 || pkRequest->eDirective == static_cast<uint>(-1)) {
            const auto *building = GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<uint>(*pkVariant));
            if (building) {
                kRequestParameters.SetBuildingType(static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex()));
                pkRequest->eDirective = 1;
            } else if (pkRequest->eDirective == 1) {
                return false;
            }
        }
        if (pkRequest->eDirective == 0 || pkRequest->eDirective == static_cast<uint>(-1)) {
            const auto *unit = GameCore::Definitions::GetUnitDefinitions().Find(static_cast<uint>(*pkVariant));
            if (!unit) return false;
            kRequestParameters.SetUnitType(static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()));
            pkRequest->eDirective = 0;
            pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x7ec3eadfu);
            if (pkVariant) {
                kRequestParameters.SetMilitaryFormationType(
                    static_cast<GameCore::MilitaryFormationTypes>(static_cast<int>(*pkVariant)));
            } else {
                kRequestParameters.SetMilitaryFormationType(static_cast<GameCore::MilitaryFormationTypes>(0));
            }
        }
        if (pkRequest->eDirective == 2 || pkRequest->eDirective == static_cast<uint>(-1)) {
            const auto *district = GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<uint>(*pkVariant));
            if (!district) return false;
            kRequestParameters.SetDistrictType(static_cast<GameCore::DistrictTypes>(district->GetCollectionIndex()));
            pkRequest->eDirective = 2;
        }
        if (pkRequest->eDirective == 3 || pkRequest->eDirective == static_cast<uint>(-1)) {
            const auto *project = GameCore::Definitions::GetProjectDefinitions().Find(static_cast<uint>(*pkVariant));
            if (!project) return false;
            kRequestParameters.SetProjectType(static_cast<GameCore::ProjectTypes>(project->GetCollectionIndex()));
            pkRequest->eDirective = 3;
        }
    }

    bSuccess = true;
    pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x53777b05u);
    if (pkVariant) {
        GameCore::PlotCoord kLocation;
        kLocation.x = static_cast<int>(*pkVariant);
        pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x4a6c4a44u);
        if (pkVariant) {
            kLocation.y = static_cast<int>(*pkVariant);
            kRequestParameters.SetLocation(kLocation);
        }
    }
    return bSuccess;
}

// Linux XP2 RVA 0x2822180
bool Build::MakeRequest(GameCore::BuildingTypes eBuildingType, Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (pkHandler) {
        pkRequest->eOperation = pkHandler->GetType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        EditParameters(*pkRequest)->SetBuildingType(eBuildingType);
        pkRequest->eDirective = 1;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2822230
bool Build::MakeRequest(GameCore::BuildingTypes eBuildingType, const GameCore::PlotCoord & kLocation,
    Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (pkHandler) {
        pkRequest->eOperation = pkHandler->GetType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        EditParameters(*pkRequest)->SetBuildingType(eBuildingType);
        EditParameters(*pkRequest)->SetLocation(kLocation);
        pkRequest->eDirective = 1;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2822300
bool Build::MakeRequest(GameCore::UnitTypes eUnitType, Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (pkHandler) {
        pkRequest->eOperation = pkHandler->GetType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        EditParameters(*pkRequest)->SetUnitType(eUnitType);
        EditParameters(*pkRequest)->SetMilitaryFormationType(static_cast<GameCore::MilitaryFormationTypes>(0));
        pkRequest->eDirective = 0;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28223d0
bool Build::MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eFormation,
    Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (pkHandler) {
        pkRequest->eOperation = pkHandler->GetType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        EditParameters(*pkRequest)->SetUnitType(eUnitType);
        EditParameters(*pkRequest)->SetMilitaryFormationType(eFormation);
        pkRequest->eDirective = 0;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28224a0
bool Build::MakeRequest(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation,
    Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (pkHandler) {
        pkRequest->eOperation = pkHandler->GetType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        EditParameters(*pkRequest)->SetDistrictType(eDistrictType);
        EditParameters(*pkRequest)->SetLocation(kLocation);
        pkRequest->eDirective = 2;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2822570
bool Build::MakeRequest(GameCore::ProjectTypes eProjectType, Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (pkHandler) {
        pkRequest->eOperation = pkHandler->GetType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        EditParameters(*pkRequest)->SetProjectType(eProjectType);
        pkRequest->eDirective = 3;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2822620
bool Build::Write(::Serialization::OStream & saveTo, const Operation & kOperation) const {
    saveTo << CurrentVersion;

    saveTo << kOperation.eOperation;
    saveTo << kOperation.eDirective;
    saveTo << kOperation.iFlags;

    const auto * pkParameters = GetParameters(kOperation.pkParameters.get());
    if (kOperation.eDirective == 1) {
        saveTo << pkParameters->GetBuildingType();
    } else if (kOperation.eDirective == 0) {
        saveTo << pkParameters->GetUnitType();
        saveTo << pkParameters->GetMilitaryFormationType();
    } else if (kOperation.eDirective == 2) {
        saveTo << pkParameters->GetDistrictType();
    } else if (kOperation.eDirective == 3) {
        saveTo << pkParameters->GetProjectType();
    }

    saveTo << pkParameters->uiModifiers;
    saveTo << pkParameters->kLocation;
    return true;
}

// Linux XP2 RVA 0x2822740
bool Build::Read(::Serialization::IStream & loadFrom, Operation & kOperation) {
    int32_t iVersion;
    loadFrom >> iVersion;
    loadFrom >> kOperation.eOperation;
    loadFrom >> kOperation.eDirective;
    loadFrom >> kOperation.iFlags;

    kOperation.pkParameters = MakeParameters();
    auto *pkParameters = EditParameters(kOperation.pkParameters.get());
    if (kOperation.eDirective == 1) {
        GameCore::BuildingTypes eBuildingType;
        loadFrom >> eBuildingType;
        pkParameters->SetBuildingType(eBuildingType);
    } else if (kOperation.eDirective == 0) {
        GameCore::UnitTypes eUnitType;
        loadFrom >> eUnitType;
        pkParameters->SetUnitType(eUnitType);
        if (iVersion >= 2) {
            GameCore::MilitaryFormationTypes eMilitaryFormation;
            loadFrom >> eMilitaryFormation;
            pkParameters->SetMilitaryFormationType(eMilitaryFormation);
        }
    } else if (kOperation.eDirective == 2) {
        GameCore::DistrictTypes eDistrictType;
        loadFrom >> eDistrictType;
        pkParameters->SetDistrictType(eDistrictType);
    } else if (kOperation.eDirective == 3) {
        GameCore::ProjectTypes eProjectType;
        loadFrom >> eProjectType;
        pkParameters->SetProjectType(eProjectType);
    }
    loadFrom >> pkParameters->uiModifiers;
    loadFrom >> pkParameters->kLocation;
    return true;
}

// Linux XP2 RVA 0x28228c0
GameCore::SharedParameters::InstanceRef Build::MakeParameters() const {
    return GameCore::SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        kSourceFile,
        645, 51, 0) ClassParameters());
}

} // namespace GameCore::City::Operations
